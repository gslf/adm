#include "shortcuts.h"
#include "theme.h"
#include "search.h"
#include "screen.h"
#include "cursor.h"
#include "utf8.h"
#include "path.h"
#include "syntax.h"
#include "lsp.h"
#include "plugins.h"
#include "wrap.h"
#include "frame.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

#ifdef _WIN32
#include <io.h>
#define WRITE _write
#else
#include <unistd.h>
#define WRITE write
#endif

#define SELECT_ON theme_colour(THEME_SELECTION)
#define STATUS_COLOURS theme_colour(THEME_STATUS)
#define WARNING_COLOURS theme_colour(THEME_WARNING)

// The cache belongs to the single terminal UI, like the active theme.
static abuf previous_frame;
static int previous_rows, previous_cols;

static int write_output(const char *text, int length) {
  while (length > 0) {
    int written = (int)WRITE(1, text, length);
    if (written < 0 && errno == EINTR)
      continue;
    if (written <= 0)
      return -1;
    text += written;
    length -= written;
  }
  return 0;
}

void ab_append(abuf *ab, const char *s, int len) {
  if (len <= 0 || len > INT_MAX - ab->len)
    return;
  if (ab->len + len > ab->cap) {
    // Geometric growth: a frame is thousands of small appends.
    int cap = ab->cap ? ab->cap : 4096;
    while (cap < ab->len + len)
      cap = cap > INT_MAX / 2 ? INT_MAX : cap * 2;
    char *nb = realloc(ab->b, cap);
    if (!nb)
      return;
    ab->b = nb;
    ab->cap = cap;
  }
  memcpy(ab->b + ab->len, s, len);
  ab->len += len;
}

void ab_free(abuf *ab) {
  free(ab->b);
  ab->b = NULL;
  ab->len = ab->cap = 0;
}

static void append_str(abuf *ab, const char *s) {
  ab_append(ab, s, (int)strlen(s));
}

void screen_position(abuf *ab, int x, int y) {
  char sequence[40];
  int n = snprintf(sequence, sizeof sequence, "\x1b[%d;%dH", y + 1, x + 1);
  ab_append(ab, sequence, n);
}

void screen_repeat(abuf *ab, char c, int count) {
  char chunk[64];
  memset(chunk, c, sizeof chunk);
  while (count > 0) {
    int n = count < (int)sizeof chunk ? count : (int)sizeof chunk;
    ab_append(ab, chunk, n);
    count -= n;
  }
}

void screen_fill(abuf *ab, rect area, char c) {
  for (int y = 0; y < area.height; y++) {
    screen_position(ab, area.x, area.y + y);
    screen_repeat(ab, c, area.width);
  }
}

int screen_text(abuf *ab, const char *text, int width) {
  int used = 0;
  for (int j = 0; text[j]; ) {
    int control = (unsigned char)text[j] < 32 || text[j] == 127;
    int w = control ? 1 : grapheme_width(text, j);
    int next = control ? j + 1 : grapheme_next(text, j);
    if (used + w > width || next <= j)
      break;
    ab_append(ab, control ? "?" : text + j, control ? 1 : next - j);
    used += w;
    j = next;
  }
  return used;
}

int screen_gutter(const view *v) {
  if (!v->doc)
    return 0;
  int n = v->doc->buf.nlines, digits = 1;
  while (n >= 10) {
    n /= 10;
    digits++;
  }
  return digits + 1;
}

static void draw_top(const editor *e, abuf *ab) {
  char text[512];
  const document *doc = e->view->doc;
  screen_position(ab, 0, 0);
  append_str(ab, STATUS_COLOURS);
  append_str(ab, "\x1b[1m");
  int used = screen_text(ab, " ][adm", e->cols);
  append_str(ab, "\x1b[22m");
  if (e->tab_count > 1) {
    tabs_draw(e, ab, e->cols - used);
    append_str(ab, theme_colour(THEME_NORMAL));
    return;
  }
  const char *name = !doc ? "[Empty]" : doc->label ? doc->label :
                     doc->filename ? path_name(doc->filename) : document_name(doc);
  snprintf(text, sizeof text, "  %s%s", name,
           doc && doc->dirty ? " **" : "");
  used += screen_text(ab, text, e->cols - used);
  screen_repeat(ab, ' ', e->cols - used);
  append_str(ab, theme_colour(THEME_NORMAL));
}

static const char *row_colours(const document *doc, int row) {
  if (!doc->diff_lines)
    return theme_colour(THEME_NORMAL);
  switch (doc->diff_lines[row]) {
  case DIFF_ADDED: return theme_colour(THEME_DIFF_ADDED);
  case DIFF_REMOVED: return theme_colour(THEME_DIFF_REMOVED);
  case DIFF_CONTEXT: return theme_colour(THEME_DIFF_CONTEXT);
  case DIFF_HUNK: return theme_colour(THEME_DIFF_HUNK);
  default: return theme_colour(THEME_DIFF_META);
  }
}

// What one buffer line needs to paint any of its visual rows.
typedef struct line_paint {
  const char *text, *colours;
  int len, from, to;
  syntax_span spans[256];
  size_t span_count;
} line_paint;

// Control characters in a document take one placeholder column, as
// utf8_width measures them; sent as they are, they would move the cursor or
// reach the terminal as escape sequences. Tabs keep the terminal's stops.
static int control_character(const char *s, int i) {
  unsigned char c = (unsigned char)s[i];
  if (c < 0x20)
    return c != '\t';
  return c == 0x7f || (c == 0xc2 && (unsigned char)s[i + 1] >= 0x80 &&
                       (unsigned char)s[i + 1] <= 0x9f);
}

// Paint the bytes [start, stop) of a line from column coloff. The end of the
// line is painted as one cell only while a selection covers its newline.
static void draw_segment(const view *v, abuf *ab, const line_paint *p,
                         int start, int stop, int coloff, int width) {
  const char *line = p->text;
  size_t span_index = 0;
  syntax_kind previous_kind = SYNTAX_TEXT;
  int painted = 0, col = 0;
  for (int j = start; ; ) {
    int inside = j >= p->from && j < p->to;
    int at_end = j >= p->len;
    if ((at_end && !inside) || (!at_end && j >= stop))
      break;
    int w = at_end ? 1 : grapheme_width(line, j);
    if (col + w > coloff + width)
      break;
    if (col >= coloff || col + w > coloff) {
      while (span_index < p->span_count && j >= p->spans[span_index].end) span_index++;
      syntax_kind kind = span_index < p->span_count && j >= p->spans[span_index].start
                           ? p->spans[span_index].kind : SYNTAX_TEXT;
      if (inside != painted || (!inside && kind != previous_kind)) {
        append_str(ab, inside ? SELECT_ON : p->colours);
        if (!inside && !v->doc->diff_lines) append_str(ab, syntax_colour(kind));
        painted = inside;
        previous_kind = kind;
      }
      if (at_end || col < coloff)
        ab_append(ab, " ", 1);
      else if (control_character(line, j))
        ab_append(ab, "?", 1);
      else
        ab_append(ab, line + j, grapheme_next(line, j) - j);
    }
    col += w;
    if (at_end)
      break;
    int next = grapheme_next(line, j);
    if (next <= j)
      break;
    j = next;
  }
  if (painted || v->doc->diff_lines || p->span_count)
    append_str(ab, theme_colour(THEME_NORMAL));
}

// Draw a buffer line from its visual row skip onwards at screen row y and
// return the rows used. Wrapped rows share one number, shown on the first.
static int draw_line(const view *v, abuf *ab, rect area, int y, int row,
                     int skip, int wrap, int highlight) {
  if (row >= v->doc->buf.nlines) {
    screen_position(ab, area.x, area.y + y);
    ab_append(ab, "~", area.width > 0 ? 1 : 0);
    return 1;
  }
  line_paint p = {.colours = row_colours(v->doc, row)};
  const char *line = buffer_line(&v->doc->buf, row);
  p.text = line ? line : "";
  p.len = (int)strlen(p.text);
  int sr, sc, er, ec;
  if (view_selection_range(v, &sr, &sc, &er, &ec) && row >= sr && row <= er) {
    p.from = row == sr ? sc : 0;
    p.to = row == er ? ec : p.len + 1;
  }
  p.span_count = highlight ? syntax_line(v->doc, row, p.spans, 256) : 0;
  int gutter = screen_gutter(v);
  int width = area.width - gutter;
  int digits = gutter - 1 < 11 ? gutter - 1 : 11;
  int used = 0;
  for (int start = 0, index = 0; y + used < area.height; index++) {
    int next = wrap && width > 0 ? wrap_next(p.text, start, width) : -1;
    if (index >= skip) {
      screen_position(ab, area.x, area.y + y + used);
      if (v->doc->diff_lines) {
        append_str(ab, p.colours);
        screen_repeat(ab, ' ', area.width);
        screen_position(ab, area.x, area.y + y + used);
      }
      char number[32];
      if (index == 0)
        snprintf(number, sizeof number, "%*d ", digits, row + 1);
      else
        snprintf(number, sizeof number, "%*s ", digits, "");
      screen_text(ab, number, area.width);
      if (width > 0)
        draw_segment(v, ab, &p, start, next < 0 ? p.len : next,
                     wrap ? 0 : v->coloff, width);
      else
        append_str(ab, theme_colour(THEME_NORMAL));
      used++;
    }
    if (next < 0)
      break;
    start = next;
  }
  return used;
}

void screen_empty(abuf *ab, rect area) {
  if (area.width <= 0 || area.height <= 0)
    return;
  static const char *mark[] = {
    "____   ____", "    | |    ", "    | |    ", "    | |    ", "____| |____"
  };
  static const char *name[] = {
    "           _           ", "  __ _  __| |_ __ ___  ",
    " / _` |/ _` | '_ ` _ \\ ", "| (_| | (_| | | | | | |",
    " \\__,_|\\__,_|_| |_| |_|"
  };
  int large = area.width >= 36 && area.height >= 7;
  int height = large ? 5 : 1, width = large ? 36 : 7;
  int x = area.x + (area.width > width ? (area.width - width) / 2 : 0);
  int y = area.y + (area.height > height + 2 ? (area.height - height - 2) / 2 : 0);
  for (int row = 0; row < height; row++) {
    screen_position(ab, x, y + row);
    append_str(ab, theme_colour(THEME_LOGO));
    int used = screen_text(ab, large ? mark[row] : "][", area.x + area.width - x);
    append_str(ab, theme_colour(THEME_NORMAL));
    used += screen_text(ab, large ? "  " : " ", area.x + area.width - x - used);
    screen_text(ab, large ? name[row] : "adm", area.x + area.width - x - used);
  }
  if (y + height + 1 < area.y + area.height) {
    const char *hint = new_file_hint;
    int length = (int)strlen(hint);
    int left = area.x + (area.width > length ? (area.width - length) / 2 : 0);
    screen_position(ab, left, y + height + 1);
    screen_text(ab, hint, area.x + area.width - left);
  }
}

static void draw_pane(editor *e, abuf *ab, view *v, int ordinal) {
  if (v->area.width <= 0 || v->area.height <= 0)
    return;
  if (e->windows.count > 1) {
    char title[512];
    snprintf(title, sizeof title, " %c %d  %s%s", v == e->view ? '*' : ' ', ordinal,
             !v->doc ? "[Empty]" : v->doc->label ? v->doc->label : v->doc->filename ? path_name(v->doc->filename) : "[No Name]",
             v->doc && v->doc->dirty ? " **" : "");
    screen_position(ab, v->area.x, v->area.y);
    append_str(ab, v == e->view ? theme_colour(THEME_ACTIVE) : theme_colour(THEME_INACTIVE));
    int used = screen_text(ab, title, v->area.width);
    screen_repeat(ab, ' ', v->area.width - used);
    append_str(ab, theme_colour(THEME_NORMAL));
  }
  rect area = layout_content(e, v);
  if (!v->doc) {
    screen_empty(ab, area);
    return;
  }
  int width = area.width - screen_gutter(v);
  int wrap = e->wrap_enabled && width > 0;
  cursor_scroll_view(v, width, area.height, wrap);
  if (e->syntax_enabled) syntax_prepare(v->doc, v->rowoff + area.height);
  int row = v->rowoff, skip = wrap ? v->wrapoff : 0;
  for (int y = 0; y < area.height; row++, skip = 0)
    y += draw_line(v, ab, area, y, row, skip, wrap, e->syntax_enabled);
}

static void draw_workspace(editor *e, abuf *ab) {
  screen_fill(ab, (rect){0, 1, e->cols, e->rows > 2 ? e->rows - 2 : 0}, ' ');
  int panes[MAX_PANES], count = layout_order(e, panes);
  for (int i = 0; i < count; i++)
    draw_pane(e, ab, &e->windows.panes[panes[i]], i + 1);
  if (e->windows.compact)
    return;
  append_str(ab, theme_colour(THEME_MUTED));
  for (int i = 0; i < MAX_LAYOUT_NODES; i++) {
    const layout_node *n = &e->windows.nodes[i];
    if (!n->used || n->kind == LAYOUT_LEAF)
      continue;
    rect separator = n->area;
    const rect first = e->windows.nodes[n->first].area;
    if (n->kind == LAYOUT_VERTICAL) {
      separator.x += first.width;
      separator.width = 1;
      screen_fill(ab, separator, '|');
    } else {
      separator.y += first.height;
      separator.height = 1;
      screen_fill(ab, separator, '-');
    }
  }
  append_str(ab, theme_colour(THEME_NORMAL));
}

static void draw_file_manager(editor *e, abuf *ab) {
  rect area = file_manager_area(e);
  if (area.width <= 0)
    return;
  if (search_files_draw(e, ab, area))
    return;
  file_tree *tree = &e->files.tree;
  screen_position(ab, area.x, area.y);
  append_str(ab, e->sidebar.focused ? theme_colour(THEME_ACTIVE) : theme_colour(THEME_INACTIVE));
  int used = screen_text(ab, e->sidebar.focused ? " FILES *" : " FILES", area.width);
  screen_repeat(ab, ' ', area.width - used);
  append_str(ab, theme_colour(THEME_NORMAL));
  int height = area.height - 2;
  file_tree_scroll(tree, height);
  for (int row = 0; row < height && tree->offset + row < tree->count; row++) {
    int index = tree->offset + row;
    const tree_entry *entry = &tree->entries[index];
    screen_position(ab, area.x, area.y + row + 1);
    if (index == tree->selected)
      append_str(ab, e->sidebar.focused ? theme_colour(THEME_ACTIVE) : theme_colour(THEME_INACTIVE));
    int indent = entry->depth < area.width / 2 ? entry->depth * 2 : area.width - 2;
    screen_repeat(ab, ' ', indent);
    used = indent;
    used += screen_text(ab, entry->directory ? entry->expanded ? "v " : "> " : "  ",
                         area.width - used);
    used += screen_text(ab, path_name(entry->path), area.width - used);
    screen_repeat(ab, ' ', area.width - used);
    append_str(ab, theme_colour(THEME_NORMAL));
  }
  screen_position(ab, area.x, area.y + area.height - 1);
  append_str(ab, tree->error[0] ? WARNING_COLOURS : theme_colour(THEME_MUTED));
  char hint[64];
  snprintf(hint, sizeof hint, "Enter: open  %s: commands", shortcuts[BIND_COMMANDS].name);
  screen_text(ab, tree->error[0] ? tree->error : hint, area.width);
  append_str(ab, theme_colour(THEME_MUTED));
  screen_fill(ab, (rect){area.width, area.y, 1, area.height}, '|');
  append_str(ab, theme_colour(THEME_NORMAL));
}

void screen_field_hint(abuf *ab, int remaining) {
  char hint[80];
  int length = snprintf(hint, sizeof hint, "  Enter: confirm  %s: cancel ", cancel_keys);
  if (remaining < length)
    length = snprintf(hint, sizeof hint, "  Enter  %s ", cancel_keys);
  if (remaining < length) {
    screen_repeat(ab, ' ', remaining);
    return;
  }
  screen_repeat(ab, ' ', remaining - length);
  screen_text(ab, hint, length);
}

static void draw_bottom(editor *e, abuf *ab) {
  screen_position(ab, 0, e->rows - 1);
  char text[512];
  int used = 0;
  if (e->confirmation) {
    append_str(ab, WARNING_COLOURS);
    snprintf(text, sizeof text, " %s y=yes / any=no", e->confirmation_prompt);
  } else if (e->move_active) {
    append_str(ab, STATUS_COLOURS);
    if (e->cols >= 55)
      snprintf(text, sizeof text, " MOVE %s   %s", move_hint, cancel_keys);
    else if (e->cols >= 40)
      snprintf(text, sizeof text, " MOVE %c%c%c%c:split %c%c:tab %c:side %s",
               K_LEFT, K_DOWN, K_UP, K_RIGHT, K_NEXT, K_PREV, K_SIDE, cancel_keys);
    else
      snprintf(text, sizeof text, " MOVE %c%c%c%c %c%c %c %s",
               K_LEFT, K_DOWN, K_UP, K_RIGHT, K_NEXT, K_PREV, K_SIDE, cancel_keys);
  } else if (e->help_active) {
    append_str(ab, STATUS_COLOURS);
    snprintf(text, sizeof text, " HELP  Up/Down: scroll  %s: close", cancel_keys);
  } else if (e->notice[0]) {
    append_str(ab, WARNING_COLOURS);
    snprintf(text, sizeof text, " %s", e->notice);
  } else if (!e->view->doc) {
    append_str(ab, STATUS_COLOURS);
    snprintf(text, sizeof text, " [%s]  Select a file  |  %s",
             shortcuts[BIND_COMMANDS].name, new_file_hint);
  } else {
    append_str(ab, STATUS_COLOURS);
    snprintf(text, sizeof text, " [%s] ", shortcuts[BIND_COMMANDS].name);
    used = screen_text(ab, text, e->cols);
    if (e->view->doc->readonly)
      used += screen_text(ab, " DIFF ", e->cols - used);
    if ((e->view->sel_mode || e->view->sel_active) && e->cols - used >= 8) {
      theme_append(ab, THEME_SELECTION);
      append_str(ab, "\x1b[1m SELECT \x1b[22m");
      append_str(ab, STATUS_COLOURS);
      used += 8;
    }
    int length = snprintf(text, sizeof text, " %d:%d  lines %d  chars %zu",
        e->view->cy + 1, cursor_col(e) + 1, e->view->doc->buf.nlines,
        buffer_char_count(&e->view->doc->buf));
    if (e->view->sel_active && length > 0 && length < (int)sizeof text)
      length += snprintf(text + length, sizeof text - length, "  sel %d",
                         selection_char_count(e));
    if (e->windows.count > 1 && length > 0 && length < (int)sizeof text) {
      int panes[MAX_PANES], count = layout_order(e, panes), index = 0;
      while (panes[index] != e->windows.active)
        index++;
      snprintf(text + length, sizeof text - length, "  split %d/%d%s", index + 1,
               count, e->windows.compact ? " compact" : "");
    }
  }
  used += screen_text(ab, text, e->cols - used);
  screen_repeat(ab, ' ', e->cols - used);
  append_str(ab, theme_colour(THEME_NORMAL));
}

void screen_refresh(editor *e) {
  layout_arrange(e);
  abuf ab = {0};
  // Unsupported private modes are ignored by older terminals. Supporting
  // terminals present the completed frame instead of the blank workspace.
  append_str(&ab, "\x1b[?2026h\x1b[?25l");
  draw_top(e, &ab);
  draw_workspace(e, &ab);
  draw_file_manager(e, &ab);
  git_panel_draw(e, &ab);
  draw_bottom(e, &ab);
  dispatch_draw(e, &ab);
  rect area = layout_content(e, e->view);
  int gutter = screen_gutter(e->view);
  int prompt_x, prompt_y;
  if (lsp_cursor(e, &prompt_x, &prompt_y)) {
    screen_position(&ab, prompt_x, prompt_y);
    append_str(&ab, "\x1b[?25h");
  }
  if (!e->move_active && !e->help_active && !e->prefix_active && !lsp_modal(e) && !plugins_modal(e) && !e->confirmation &&
      (search_cursor(e, &prompt_x, &prompt_y) || new_file_cursor(e, &prompt_x, &prompt_y) || git_panel_cursor(e, &prompt_x, &prompt_y))) {
    screen_position(&ab, prompt_x, prompt_y);
    append_str(&ab, "\x1b[?25h");
  }
  if (e->view->doc && !search_active(e) && !e->move_active && !e->help_active && !e->new_file.active && !e->prefix_active && !lsp_modal(e) && !plugins_modal(e) && !e->confirmation && !e->sidebar.focused &&
      area.width > gutter && area.height > 0) {
    int x, y;
    view_cursor_screen(e->view, area.width - gutter, e->wrap_enabled, &x, &y);
    screen_position(&ab, area.x + gutter + x, area.y + y);
    append_str(&ab, "\x1b[?25h");
  }
  append_str(&ab, "\x1b[?2026l");
  if (previous_rows == e->rows && previous_cols == e->cols &&
      previous_frame.len == ab.len && previous_frame.b &&
      !memcmp(previous_frame.b, ab.b, ab.len)) {
    ab_free(&ab);
    return;
  }
  // Only the cells that differ from the screen are sent. A frame the cache
  // cannot read back is written whole, and the next one repaints everything.
  abuf update = {0};
  int changed = frame_update(&previous_frame, &ab, e->rows, e->cols, &update);
  const abuf *out = changed < 0 ? &ab : &update;
  if (changed == 0 || write_output(out->b, out->len) == 0) {
    if (changed < 0)
      frame_forget();
    else
      frame_shown();
    ab_free(&previous_frame);
    previous_frame = ab;
    previous_rows = e->rows;
    previous_cols = e->cols;
  } else {
    // Do not leave synchronized output enabled after an incomplete write.
    static const char end[] = "\x1b[?2026l\x1b[?25h";
    write_output(end, sizeof end - 1);
    screen_invalidate();
    ab_free(&ab);
  }
  ab_free(&update);
}

void screen_invalidate(void) {
  ab_free(&previous_frame);
  previous_rows = previous_cols = 0;
  frame_forget();
}

void screen_clear(void) {
  screen_invalidate();
  static const char cleanup[] = "\x1b[?2026l\x1b[m\x1b[2J\x1b[H\x1b[?25h";
  write_output(cleanup, sizeof cleanup - 1);
}
