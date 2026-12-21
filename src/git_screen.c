#include "shortcuts.h"
#include "theme.h"
#include "git_panel.h"
#include "screen.h"
#include "utf8.h"

#include <stdio.h>
#include <string.h>

static void style(abuf *ab, const char *code) {
  ab_append(ab, code, (int)strlen(code));
}

static void line(abuf *ab, rect area, int row, const char *text, const char *colour) {
  if (row < 0 || row >= area.height)
    return;
  screen_position(ab, area.x, area.y + row);
  style(ab, colour);
  int used = screen_text(ab, text, area.width);
  screen_repeat(ab, ' ', area.width - used);
  style(ab, theme_colour(THEME_NORMAL));
}

static int selected_colour(const editor *e) {
  return e->sidebar.focused;
}

static void scroll(int *offset, int selected, int count, int height) {
  if (selected < *offset)
    *offset = selected;
  if (selected >= *offset + height)
    *offset = selected - height + 1;
  int last = count > height ? count - height : 0;
  if (*offset > last)
    *offset = last;
  if (*offset < 0)
    *offset = 0;
}

static void files(editor *e, abuf *ab, rect area, int height) {
  git_panel *panel = &e->git;
  git_repository *repo = &panel->repo;
  int total = git_repository_items(repo) + 2 + (repo->conflicts > 0);
  scroll(&panel->offset, git_panel_selected_row(panel), total, height);
  int logical = 0, item = 0;
  for (int section = GIT_CONFLICT; section <= GIT_UNSTAGED; section++) {
    int count = section == GIT_CONFLICT ? repo->conflicts :
                section == GIT_STAGED ? repo->staged : repo->unstaged;
    if (section == GIT_CONFLICT && !count)
      continue;
    char header[80];
    snprintf(header, sizeof header, " %s (%d)", section == GIT_CONFLICT ? "Conflicts" :
             section == GIT_STAGED ? "Staged" : "Changes", count);
    int row = logical++ - panel->offset;
    if (row >= 0 && row < height)
      line(ab, area, row + 2, header, theme_colour(THEME_ACCENT));
    for (int i = 0; i < count; i++, item++) {
      git_item entry = git_repository_item(repo, item);
      row = logical++ - panel->offset;
      if (row < 0 || row >= height)
        continue;
      const git_file *file = entry.file;
      screen_position(ab, area.x, area.y + row + 2);
      style(ab, item == panel->selected ? selected_colour(e) ? theme_colour(THEME_ACTIVE) : theme_colour(THEME_INACTIVE) : theme_colour(THEME_NORMAL));
      char status[8];
      snprintf(status, sizeof status, " %c ", file->conflict ? '!' : file->untracked ? '?' :
               section == GIT_STAGED ? file->index : file->worktree);
      int used = screen_text(ab, status, area.width);
      used += screen_text(ab, file->path, area.width - used);
      if (file->original) {
        used += screen_text(ab, " <- ", area.width - used);
        used += screen_text(ab, file->original, area.width - used);
      }
      screen_repeat(ab, ' ', area.width - used);
      style(ab, theme_colour(THEME_NORMAL));
    }
  }
  if (!repo->count && height > 2)
    line(ab, area, 4, repo->root ? " Working tree clean" : " No repository loaded", theme_colour(THEME_MUTED));
}

static void branches(editor *e, abuf *ab, rect area, int height) {
  git_panel *panel = &e->git;
  int create = panel->mode == GIT_PICK_CHECKOUT;
  int count = panel->repo.branch_count + create;
  scroll(&panel->branch_offset, panel->branch_selected, count, height);
  for (int row = 0; row < height && row + panel->branch_offset < count; row++) {
    int index = row + panel->branch_offset;
    char text[1024];
    if (create && !index)
      snprintf(text, sizeof text, " + New branch...");
    else {
      const git_branch *branch = &panel->repo.branches[index - create];
      snprintf(text, sizeof text, " %s%s", branch->name, branch->remote ? " [remote]" : "");
    }
    line(ab, area, row + 2, text, index == panel->branch_selected ?
          selected_colour(e) ? theme_colour(THEME_ACTIVE) : theme_colour(THEME_INACTIVE) : theme_colour(THEME_NORMAL));
  }
}

static int input_column(const git_panel *panel) {
  int width = 0;
  for (int i = panel->input_offset; i < panel->input_cursor; i = grapheme_next(panel->input, i))
    width += grapheme_width(panel->input, i);
  return width;
}

static void footer(editor *e, abuf *ab, rect area) {
  git_panel *panel = &e->git;
  int height = git_panel_footer_height(e), start = area.height - height;
  char hint[80];
  const char *colour = panel->failed ? theme_colour(THEME_WARNING) : theme_colour(THEME_MUTED);
  if (panel->mode == GIT_MESSAGE || panel->mode == GIT_NEW_BRANCH) {
    if (panel->input_offset > panel->input_cursor)
      panel->input_offset = panel->input_cursor;
    while (input_column(panel) >= area.width - 1 && panel->input_offset < panel->input_cursor)
      panel->input_offset = grapheme_next(panel->input, panel->input_offset);
    line(ab, area, start, panel->mode == GIT_MESSAGE ? " Commit message:" : " New branch name:", "\x1b[1m");
    line(ab, area, start + 1, panel->input + panel->input_offset, theme_colour(THEME_INACTIVE));
    snprintf(hint, sizeof hint, "Enter OK  %s cancel", cancel_keys);
    line(ab, area, start + 2, hint, theme_colour(THEME_MUTED));
    line(ab, area, start + 3, panel->message, colour);
  } else if (panel->mode != GIT_FILES) {
    snprintf(hint, sizeof hint, "Enter %s %s back",
             panel->mode == GIT_PICK_MERGE ? "merge" : "checkout", cancel_keys);
    line(ab, area, start, hint, theme_colour(THEME_MUTED));
    line(ab, area, start + 1, "Up/Down choose branch", theme_colour(THEME_MUTED));
    line(ab, area, start + 2, panel->message, colour);
  } else {
    char bindings[7][64];
    snprintf(bindings[0], 64, "Enter/%c diff   %c open", K_DIFF, K_OPEN);
    snprintf(bindings[1], 64, "%c/%c stage/unstage", K_STAGE, K_UNSTAGE);
    snprintf(bindings[2], 64, "%c/%c stage/unstage all", K_STAGE_ALL, K_UNSTAGE_ALL);
    snprintf(bindings[3], 64, "%c commit    %c refresh", K_COMMIT, K_REFRESH);
    snprintf(bindings[4], 64, "%c pull      %c push", K_PULL, K_PUSH);
    snprintf(bindings[5], 64, "%c checkout  %c merge", K_CHECKOUT, K_MERGE);
    snprintf(bindings[6], 64, "%s editor", shortcuts[BIND_RIGHT].other);
    line(ab, area, start, panel->message, colour);
    for (int i = 1; i < height; i++)
      line(ab, area, start + i, bindings[i - 1], theme_colour(THEME_MUTED));
  }
}

void git_panel_draw(editor *e, abuf *ab) {
  if (e->sidebar.kind != SIDEBAR_GIT)
    return;
  rect area = sidebar_area(e);
  if (area.width <= 0)
    return;
  git_panel *panel = &e->git;
  char title[96];
  snprintf(title, sizeof title, " GIT%s%s", e->sidebar.focused ? " *" : "",
           panel->action != GIT_IDLE ? "  working..." : "");
  line(ab, area, 0, title, e->sidebar.focused ? theme_colour(THEME_ACTIVE) : theme_colour(THEME_INACTIVE));
  line(ab, area, 1, panel->repo.head ? panel->repo.head : "Repository status", theme_colour(THEME_ACCENT));
  int height = git_panel_list_height(e);
  if (panel->mode == GIT_PICK_CHECKOUT || panel->mode == GIT_PICK_MERGE)
    branches(e, ab, area, height);
  else
    files(e, ab, area, height);
  footer(e, ab, area);
  style(ab, theme_colour(THEME_MUTED));
  screen_fill(ab, (rect){area.width, area.y, 1, area.height}, '|');
  style(ab, theme_colour(THEME_NORMAL));
}

int git_panel_cursor(const editor *e, int *x, int *y) {
  if (e->sidebar.kind != SIDEBAR_GIT || !git_panel_prompt(e) || e->git.action != GIT_IDLE)
    return 0;
  rect area = sidebar_area(e);
  if (!area.width || git_panel_footer_height(e) < 2)
    return 0;
  *x = area.x + input_column(&e->git);
  *y = area.y + area.height - git_panel_footer_height(e) + 1;
  return 1;
}
