#include "shortcuts.h"
#include "utf8.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static shortcut registry[BIND_COUNT] = {
#define SC(id, group, key, alt, label)                                         \
  [BIND_##id] = {GROUP_##group, key, alt, label, "", ""},
#include "shortcuts.def"
#undef SC
};
const shortcut *const shortcuts = registry;
const char *const shortcut_groups[] = {"FILE",         "EDIT",
                                       "NAVIGATION",   "TABS",
                                       "SIDEBAR",      "SEARCH",
                                       "SPLITS",       "HELP",
                                       "MENUS",        "MOVE",
                                       "GOTO",         "TEXT FIELDS",
                                       "SEARCH INPUT", "REPLACE ACTIONS",
                                       "GIT",          "LSP",
                                       "EDITOR"};

char cancel_keys[32], goto_keys[16], goto_hint[64], move_hint[96];
char action_hint[64], new_file_hint[64];
static char goto_label[48];
static char help[BIND_COUNT + 64][96];
static int lines;

static void add_line(const char *format, ...) {
  if (lines >= (int)(sizeof help / sizeof help[0]))
    return;
  va_list args;
  va_start(args, format);
  vsnprintf(help[lines++], sizeof help[0], format, args);
  va_end(args);
}

static void add_binding(const shortcut *s) {
  const char *prefix =
      s->group <= GROUP_FOOTER ? registry[BIND_COMMANDS].name : "";
  char keys[64];
  snprintf(keys, sizeof keys, "%s%s%s%s%s", prefix, *prefix ? " " : "", s->name,
           *s->other ? " / " : "", s->other);
  add_line("%-17s%s", keys, s->label);
}

static void build_help(void) {
  lines = 0;
  add_line("][ adm - Navigation help");
  add_line("Open menus anywhere with %s or %s.", registry[BIND_COMMANDS].name,
           registry[BIND_LSP].name);
  add_line("Uppercase widens the scope.");
  for (int group = GROUP_GLOBAL; group <= GROUP_EDITOR; group++) {
    add_line("");
    add_line("%s", shortcut_groups[group]);
    for (int i = 0; i < BIND_COUNT; i++)
      if ((int)registry[i].group == group)
        add_binding(&registry[i]);
    if (group == GROUP_GLOBAL) {
      add_line("");
      add_line("COMMAND CENTER");
      for (int i = 0; i < BIND_COUNT; i++)
        if (registry[i].group <= GROUP_FOOTER)
          add_binding(&registry[i]);
    } else if (group == GROUP_MOVE) {
      add_line("Repeat moves until %s.", cancel_keys);
      add_line("Splits and tabs wrap at the edges.");
    } else if (group == GROUP_GOTO) {
      add_line("Type a line number or a letter.");
      add_line("Enter accepts the preview.");
    } else if (group == GROUP_ACTIONS) {
      add_line("Confirm to write workspace changes.");
    }
  }
  add_line("");
  add_line("USER CENTER");
  add_line("Up/Down selects a plugin command.");
  add_line("Enter or its key runs it.");
  add_line("See HELP.md for plugin examples.");
}

const char *shortcut_help_line(int index) {
  return index >= 0 && index < lines ? help[index] : NULL;
}
int shortcut_help_count(void) { return lines; }

void shortcuts_init(void) {
  if (lines)
    return;
  for (int i = 0; i < BIND_COUNT; i++) {
    shortcut *s = &registry[i];
    dispatch_key_name(s->key, s->name, sizeof s->name);
    if (s->alternate != KEY_NONE)
      dispatch_key_name(s->alternate, s->other, sizeof s->other);
  }
  snprintf(cancel_keys, sizeof cancel_keys, "%s/%s", registry[BIND_CANCEL].name,
           registry[BIND_CANCEL].other);
  snprintf(goto_keys, sizeof goto_keys, "%c/%c/%c", K_START, K_MIDDLE, K_END);
  snprintf(goto_label, sizeof goto_label, "%s or %s", registry[BIND_GOTO].label,
           goto_keys);
  registry[BIND_GOTO].label = goto_label;
  snprintf(goto_hint, sizeof goto_hint, "%c: %s   %c: %s   %c: %s", K_START,
           registry[BIND_START].label, K_MIDDLE, registry[BIND_MIDDLE].label,
           K_END, registry[BIND_END].label);
  snprintf(move_hint, sizeof move_hint,
           "%c/%c/%c/%c: split   %c/%c: tab   %c: sidebar", K_LEFT, K_DOWN,
           K_UP, K_RIGHT, K_NEXT, K_PREV, K_SIDE);
  snprintf(action_hint, sizeof action_hint, "%c:%s %c:%s %c:%s", K_ONE,
           registry[BIND_ONE].label, K_SKIP, registry[BIND_SKIP].label, K_ALL,
           registry[BIND_ALL].label);
  snprintf(new_file_hint, sizeof new_file_hint, "%s %c: %s",
           registry[BIND_COMMANDS].name, K_NEW_FILE,
           registry[BIND_NEW_FILE].label);
  build_help();
}

void shortcut_bind(shortcut_id id, command cmd, command_condition when) {
  const shortcut *s = &registry[id];
  if (s->group <= GROUP_FOOTER)
    dispatch_bind_prefix_when(s->key, cmd, s->name, s->label, when);
  else
    dispatch_bind(s->key, cmd);
  if (s->alternate != KEY_NONE)
    dispatch_bind(s->alternate, cmd);
}

void shortcut_bind_global(shortcut_id id, command cmd, command_condition when) {
  const shortcut *s = &registry[id];
  dispatch_bind_prefix_global_when(s->key, cmd, s->name, s->label, when);
  if (s->alternate != KEY_NONE)
    dispatch_bind(s->alternate, cmd);
}

int shortcut_cancel(int key) { return key == K_CANCEL || key == ALT_CANCEL; }

int field_edit(int key, char *text, int capacity, int *length, int *cursor) {
  int at = *cursor, len = *length;
  switch (key) {
  case K_BACK:
  case ALT_BACK:
    *cursor = grapheme_prev(text, at);
    return 0;
  case K_FORWARD:
  case ALT_FORWARD:
    if (at < len)
      *cursor = grapheme_next(text, at);
    return 0;
  case K_HOME:
  case ALT_HOME:
    *cursor = 0;
    return 0;
  case K_LAST:
  case ALT_LAST:
    *cursor = len;
    return 0;
  case K_ERASE:
  case ALT_ERASE:
  case K_REMOVE:
  case ALT_REMOVE: {
    int back = key == K_ERASE || key == ALT_ERASE;
    if (back ? !at : at == len)
      return 0;
    int start = back ? grapheme_prev(text, at) : at;
    int end = back ? at : grapheme_next(text, at);
    memmove(text + start, text + end, (size_t)(len - end + 1));
    *length -= end - start;
    *cursor = start;
    return 1;
  }
  default: {
    if (key < 32 || key >= KEY_SPECIAL)
      return 0;
    char bytes[4];
    int n = utf8_encode(key, bytes);
    if (!n || len + n >= capacity)
      return 0;
    memmove(text + at + n, text + at, (size_t)(len - at + 1));
    memcpy(text + at, bytes, n);
    *cursor += n;
    *length += n;
    return 1;
  }
  }
}
