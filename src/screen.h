#ifndef SCREEN_H
#define SCREEN_H

#include "dispatch.h"

// Append buffer: accumulates all output and writes it in a single write().
typedef struct abuf {
  char *b;
  int len, cap;
} abuf;

void ab_append(abuf *ab, const char *s, int len);
void ab_free(abuf *ab);
void screen_position(abuf *ab, int x, int y);
void screen_repeat(abuf *ab, char c, int count);
void screen_fill(abuf *ab, rect area, char c);
int screen_text(abuf *ab, const char *text, int width);
void screen_field_hint(abuf *ab, int remaining);
void screen_empty(abuf *ab, rect area);

// Width of the line-number column (number plus a space).
int screen_gutter(const view *v);

// Render the whole screen, emitting synchronized output only when it changes.
void screen_refresh(editor *e);

// Forget what the terminal shows, so the next refresh repaints every cell:
// after a resize, or when something else may have written to the terminal.
void screen_invalidate(void);

// Clear the screen (used on exit).
void screen_clear(void);

#endif
