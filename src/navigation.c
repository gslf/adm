#include "shortcuts.h"
#include "theme.h"
#include "navigation.h"
#include "dispatch.h"
#include "screen.h"

#include <string.h>

static void left(editor *e) { layout_move(e, -1, 0); }
static void down(editor *e) { layout_move(e, 0, 1); }
static void up(editor *e) { layout_move(e, 0, -1); }
static void right(editor *e) { layout_move(e, 1, 0); }
static void next(editor *e) { tabs_focus(e, 1); e->sidebar.focused = 0; }
static void previous(editor *e) { tabs_focus(e, -1); e->sidebar.focused = 0; }
static void side(editor *e) {
  sidebar_show(e, e->sidebar.kind ? e->sidebar.kind :
                 e->sidebar.last ? e->sidebar.last : SIDEBAR_FILES);
}
static void move(editor *e) { e->move_active = 1; }
static void help(editor *e) { e->help_active = 1; e->help_scroll = 0; }

static command movement(int key) {
  switch (key) {
  case K_LEFT: case ALT_LEFT: return left;
  case K_DOWN: case ALT_DOWN: return down;
  case K_UP: case ALT_UP: return up;
  case K_RIGHT: case ALT_RIGHT: return right;
  case K_SIDE: case ALT_SIDE: return side;
  case K_NEXT: case ALT_NEXT: return next;
  case K_PREV: case ALT_PREV: return previous;
  default: return NULL;
  }
}

int navigation_quick_key(int key) {
  return key > 0 && key <= 26 && movement(key) != NULL;
}

void navigation_bindings(void) {
  shortcut_bind_global(BIND_MOVE, move, NULL);
  shortcut_bind_global(BIND_HELP, help, NULL);
  for (int i = 0; i < BIND_COUNT; i++)
    if (shortcuts[i].group == GROUP_MOVE)
      dispatch_bind(shortcuts[i].alternate, movement(shortcuts[i].key));
}

// Blank space between the help text and the edges of its box.
#define HELP_PAD_X 3
#define HELP_PAD_Y 1

static int help_capacity(const editor *e) {
  int rows = e->rows - 4 - 2 * HELP_PAD_Y;
  return rows > 0 ? rows : 1;
}
static void help_clamp(editor *e) {
  int limit = shortcut_help_count() - help_capacity(e);
  if (limit < 0) limit = 0;
  if (e->help_scroll < 0) e->help_scroll = 0;
  if (e->help_scroll > limit) e->help_scroll = limit;
}

int navigation_modal_key(editor *e, int key) {
  if (e->help_active) {
    if (shortcut_cancel(key)) e->help_active = 0;
    else if (key == KEY_DOWN) e->help_scroll++;
    else if (key == KEY_UP) e->help_scroll--;
    else if (key == KEY_PGDOWN) e->help_scroll += help_capacity(e);
    else if (key == KEY_PGUP) e->help_scroll -= help_capacity(e);
    else if (key == KEY_HOME) e->help_scroll = 0;
    else if (key == KEY_END) e->help_scroll = shortcut_help_count();
    help_clamp(e);
    return 1;
  }
  if (!e->move_active) return 0;
  if (shortcut_cancel(key)) e->move_active = 0;
  else {
    command cmd = movement(key);
    if (cmd) cmd(e);
  }
  return 1;
}

// The box fits the widest line plus its padding, which shrinks to a single
// column on terminals too narrow for the whole of it.
void navigation_draw(editor *e, abuf *ab) {
  if (!e->help_active || e->cols < 1 || e->rows < 3) return;
  help_clamp(e);
  int lines = help_capacity(e);
  if (lines > shortcut_help_count()) lines = shortcut_help_count();
  int text = 0;
  for (int i = 0; i < shortcut_help_count(); i++) {
    int length = (int)strlen(shortcut_help_line(i));
    if (length > text) text = length;
  }
  int pad = (e->cols - text) / 2;
  if (pad > HELP_PAD_X) pad = HELP_PAD_X;
  if (pad < 1) pad = e->cols > 2 ? 1 : 0;
  int width = text + 2 * pad;
  if (width > e->cols) width = e->cols;
  int height = lines + 2 * HELP_PAD_Y;
  if (height > e->rows - 2) height = e->rows - 2;
  int x = (e->cols - width) / 2, y = (e->rows - 2 - height) / 2 + 1;
  for (int i = 0; i < height; i++) {
    screen_position(ab, x, y + i);
    theme_append(ab, THEME_ACTIVE);
    int line = i - HELP_PAD_Y, used = 0;
    if (line >= 0 && line < lines) {
      used = pad < width ? pad : width;
      screen_repeat(ab, ' ', used);
      used += screen_text(ab, shortcut_help_line(e->help_scroll + line), width - used);
    }
    screen_repeat(ab, ' ', width - used);
    theme_append(ab, THEME_NORMAL);
  }
}
