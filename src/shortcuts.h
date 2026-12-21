#ifndef SHORTCUTS_H
#define SHORTCUTS_H

#include "dispatch.h"

typedef enum {
  GROUP_FILE,
  GROUP_EDIT,
  GROUP_NAVIGATION,
  GROUP_TABS,
  GROUP_SIDEBAR,
  GROUP_SEARCH,
  GROUP_SPLITS,
  GROUP_FOOTER,
  GROUP_GLOBAL,
  GROUP_MOVE,
  GROUP_GOTO,
  GROUP_FIELD,
  GROUP_QUERY,
  GROUP_ACTIONS,
  GROUP_GIT,
  GROUP_LSP,
  GROUP_EDITOR
} shortcut_group;

typedef enum {
#define SC(id, group, key, alt, label) BIND_##id,
#include "shortcuts.def"
#undef SC
  BIND_COUNT
} shortcut_id;

// These constants also work in switch statements in modal key handlers.
enum {
#define SC(id, group, key, alt, label) K_##id = key, ALT_##id = alt,
#include "shortcuts.def"
#undef SC
};

typedef struct {
  shortcut_group group;
  int key, alternate;
  const char *label;
  char name[16], other[16];
} shortcut;

extern const shortcut *const shortcuts;
extern const char *const shortcut_groups[];
void shortcuts_init(void);
void shortcut_bind(shortcut_id id, command cmd, command_condition when);
void shortcut_bind_global(shortcut_id id, command cmd, command_condition when);
int shortcut_cancel(int key);
const char *shortcut_help_line(int index);
int shortcut_help_count(void);
extern char cancel_keys[32], goto_keys[16], goto_hint[64], move_hint[96];
extern char action_hint[64], new_file_hint[64];

// Edit one UTF-8 field. Return nonzero only when the text changed.
int field_edit(int key, char *text, int capacity, int *length, int *cursor);

#endif
