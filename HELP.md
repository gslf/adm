# ][adm — User guide

## In-editor help

The following quick reference is also displayed by `C-x ?`. Use Up/Down or
PgUp/PgDown to scroll and Esc or `C-g` to close it.

```text
][ adm - Navigation help
Open menus anywhere with C-x or M-x.
Uppercase widens the scope.

MENUS
C-x              Command Center
M-x              Language server
M-c              User Center
Esc / C-g        Cancel

COMMAND CENTER
C-x C-s          Save
C-x a            Create new file
C-x C-c          Quit
C-x SPC / C-SPC  Selection mode
C-x z / C-z      Undo
C-x y / M-z      Redo
C-x w            Word wrap
C-x m            Move between views
C-x l            Go to line or s/m/e
C-x t / C-t      New tab
C-x k            Close tab
C-x f            File Explorer
C-x g            Git Manager
C-x n            Rename selected file
C-x d            Delete selected file
C-x s / C-s      Search file
C-x S            Search workspace
C-x r            Replace in file
C-x R            Replace in workspace
C-x q / C-q      Split above / below
C-x u / C-u      Split side by side
C-x c            Close split
C-x ]            Grow height
C-x [            Shrink height
C-x }            Grow width
C-x {            Shrink width
C-x ?            Help

MOVE
h / C-h          Left split
j / C-j          Split below
k / C-k          Split above
l / C-l          Right split / editor
n / C-n          Next tab
p / C-p          Previous tab
b / C-b          Focus sidebar
Repeat moves until Esc/C-g.
Splits and tabs wrap at the edges.

GOTO
s                start
m                middle
e                end
Type a line number or a letter.
Enter accepts the preview.

TEXT FIELDS
Left / C-b       Move left
Right / C-f      Move right
Home / C-a       Start of field
End / C-e        End of field
Backspace / C-h  Delete backward
Del / C-d        Delete forward

SEARCH INPUT
Tab              Toggle text / regex
Up / C-r         Previous match
Down / C-s       Next match

REPLACE ACTIONS
y                replace
n                next
Y                all
Confirm to write workspace changes.

GIT
d / Enter        Show diff
o                Open file
s                Stage file
u                Unstage file
S                Stage all
U                Unstage all
c                Commit
r                Refresh
<                Pull
>                Push
b                Switch / new branch
m                Merge

LSP
s                Start server
x                Stop server
r                Restart server
h                Symbol information
d                Go to definition
c                Complete at cursor
e                Rename symbol
f                Format file
n                Next diagnostic
p                Previous diagnostic
a                Automatic servers
t                Syntax highlighting
?                LSP help

EDITOR
M-b / C-Left     Previous word
M-f / C-Right    Next word
C-a / Home       Start of line
C-e / End        End of line
M-v / PgUp       Page up
C-v / PgDn       Page down
M-w              Copy
C-w              Cut
C-y              Paste
Left             Move left
Right / C-f      Move right
Up               Move up
Down             Move down
Backspace        Delete backward
Del / C-d        Delete forward

USER CENTER
Up/Down selects a plugin command.
Enter or its key runs it.
See HELP.md for plugin examples.
```

## Controls

`C-` means Ctrl; `M-` means Alt, or Esc followed by the key.

Esc and `C-g` both cancel the current mode, menu or confirmation. `C-x` opens
the Command Center and `M-x` opens the LSP menu from every screen, including search,
replacement, filename and Git prompts, help, MOVE and User Center. Opening
either menu cancels the current prompt without discarding edits already in
buffers or accepting a pending confirmation. `C-x C-c` quits from every mode;
unsaved edits and running Git operations still require confirmation.
Cancelling a workspace replacement stops further writes and reloads clean
buffers for files already changed.

### Changed shortcuts

| Action | Previous keys | Current keys |
|---|---|---|
| Start of file | `M-<` or Ctrl+Home | `C-x l s` then Enter |
| Middle of file | — | `C-x l m` then Enter |
| End of file | `M->` or Ctrl+End | `C-x l e` then Enter |
| Create a file in an empty split | `C-x N` | `C-x a` |
| Redo in the Command Center | `C-x Z` | `C-x y` |
| Rename a symbol | `M-x N` | `M-x e` |
| Replace all matches | `a` | `Y` |
| Git pull / push | `p` / `P` | `<` / `>` |

The direct redo key remains `M-z`. In the editor, `C-y` still pastes.
Home and End still move within a line. List navigation in the sidebars is unchanged.

### Shortcut map

The active context determines what a letter does. For example, `C-x s`
starts a search, while `C-x l s` previews the start of the file inside GOTO.
In built-in command pairs, uppercase applies the same operation more widely.
Plugin keys are configured independently.

| Context | One file or occurrence | Wider scope |
|---|---|---|
| Search | `C-x s` current file | `C-x S` workspace |
| Replace | `C-x r` current file | `C-x R` workspace |
| Replace actions | `y` current match | `Y` all matches in the chosen scope |
| Git | `s` stage or `u` unstage the selected file | `S` stage all or `U` unstage all |

| Context | How to enter | Keys in this context | How to finish |
|---|---|---|---|
| Editor | Focus a document | Arrows move the cursor, printable keys edit text | Changes take effect immediately |
| Command Center | `C-x` | Choose a menu key, including `C-s` to save and `C-c` to quit | A valid key runs the command, Esc or `C-g` closes the menu |
| GOTO | `C-x l` | Line number or `s` start, `m` middle, `e` end | Enter accepts, Esc or `C-g` restores the previous position |
| MOVE | `C-x m` | `h j k l` splits, `n p` tabs, `b` sidebar | Repeat moves until Esc or `C-g` |
| Search and replace | `C-x s/r` for file, `C-x S/R` for workspace | Tab switches pattern type, `C-r/C-s` step through matches | Enter advances, Esc or `C-g` cancels |
| File Explorer | `C-x f` | Arrows navigate, Enter opens, `C-x n/d` rename or delete | `C-l` returns to the editor |
| Git Manager | `C-x g` | Enter shows a diff, `o` opens a file, `s/u` stage or unstage, `S/U` act on all | `C-l` returns to the editor from the list |
| Language server | `M-x` | `h/d/c` info, definition, completion, `n/p` diagnostics, `?` help | Esc or `C-g` closes the current menu or popup |
| User Center | `M-c` | Configured plugin key or arrows and Enter | Run a command or close with Esc or `C-g` |

Several commands share a letter across their direct and menu forms.

| Action | Direct keys | After `C-x` | In MOVE |
|---|---|---|---|
| Focus split, tab or sidebar | `C-h/j/k/l`, `C-n/p`, `C-b` | `m` then a MOVE key | `h/j/k/l`, `n/p`, `b` |
| Create split or tab | `C-q`, `C-u`, `C-t` | `q`, `u`, `t` | `C-q`, `C-u`, `C-t` |
| Select, undo, redo | `C-SPC`, `C-z`, `M-z` | `SPC`, `z`, `y` | — |
| Search file | `C-s` | `s` | — |
| Jump within a file | — | `l` then a number or `s/m/e` | — |

All text fields use the same editing keys, including file names, Git messages
and branch names, LSP symbol names, search, replacement and GOTO. While typing,
`C-b` moves left inside the field and `C-h` deletes the previous character.
The focus shortcuts resume when you finish typing.

| Action | Terminal keys | Ctrl keys |
|---|---|---|
| Move by one character | Left / Right | `C-b` / `C-f` |
| Jump to the start or end of the field | Home / End | `C-a` / `C-e` |
| Delete backward or forward | Backspace / Delete | `C-h` / `C-d` |

### Command Center and editor keys

The Command Center groups commands under **FILE**, **EDIT**, **NAVIGATION**,
**TABS**, **SIDEBAR**, **SEARCH** and **SPLITS**. **NAVIGATION** contains
MOVE for changing focus and GOTO for jumping within the current file.
Groups fill as many columns as the terminal width allows, so an 80×24 terminal
shows every command without scrolling. Narrower terminals first hide the shortcut column, then
stack the groups in one scrolling column. Each row shows the key to press
after `C-x`, the command and, dimmed on the right, the shortcut that runs it
without `C-x`, if it has one: `C-x SPC` toggles selection mode, as `C-SPC` does. A
command that cannot run in the current context, such as Close split with a
single split, stays in place but dimmed; pressing its key leaves the menu
open and says in the bottom bar that it is not available. `C-x ?` opens the
navigation help, as the menu's bottom bar shows.

| Key | Action |
|-----|--------|
| Arrows / C-f | Move text cursor; C-f moves right |
| M-b / M-f or Ctrl+Left / Ctrl+Right | Previous / next word |
| C-a / C-e or Home / End | Start / end of line |
| M-v / C-v or PgUp / PgDown | Page up / down |
| C-x l | Go to a line number or use s / m / e for start / middle / end of file |
| C-SPC / C-x SPC | Toggle selection mode |
| M-w / C-w / C-y | Copy / cut / paste |
| Backspace / C-d | Delete backward / forward |
| C-z / M-z | Undo / redo (also C-x z / C-x y) |
| C-s / C-x s | Search text in the current buffer; Tab toggles regex |
| C-x S | Search text or regex in the workspace |
| C-x r / C-x R | Search and replace in the current file / workspace |
| C-g / Esc | Cancel selection or prompt; return from sidebar to editor |
| C-x C-s / C-x C-c | Save current buffer / quit |
| C-x w | Toggle word wrap (on by default) |
| C-q / C-x q | New empty split above-below |
| C-u / C-x u | New empty split side by side |
| C-x m | Enter MOVE mode until Esc or C-g |
| C-h / C-j / C-k / C-l | Move focus left / down / up / right |
| C-b | Focus sidebar |
| C-n / C-p | Next / previous tab |
| C-x ? | Navigation help |
| M-x | Separate LSP menu (Alt-x or Esc then x) |
| C-x ] / C-x [ | Grow / shrink split height |
| C-x } / C-x { | Grow / shrink sidebar width when focused; otherwise split width |
| C-x c | Close current split |
| C-t / C-x t | New empty tab with the File Explorer focused |
| C-x a | Create a named file in an empty split |
| C-x k | Close current tab and all its splits; the last tab quits |
| C-x f | Open File Explorer with focus |
| C-x n | Rename the selected file with Explorer focus |
| C-x d | Delete the selected file with Explorer focus, after confirmation |
| C-x g | Open Git Manager with focus |

`C-x l` opens GOTO. Type a line number (starting at 1) or one lowercase letter.
`s` jumps to the start of the file, `m` to the start of the middle line
(the second of the two middle lines for an even count), and `e` to the end of
the last line. The cursor moves as you type, extending any active selection.
Press Enter to confirm. Esc or `C-g` restores the previous position and
selection. Backspace clears a letter so you can choose a different target.

`C-x m` enters MOVE mode, shown in the bottom bar. Use `h/j/k/l` to focus the
split to the left/below/above/right, `n/p` to switch tabs, and `b` to focus the
sidebar. From the sidebar, `l` returns to the current editor split. Esc or `C-g` leaves
MOVE mode. Other keys do not edit text while MOVE is active.
`C-t`, `C-q` and `C-u` can create tabs and splits without leaving MOVE. Split movement wraps
to the opposite edge, preferring a split in the same row or column; tab navigation
also wraps. With a single split in a row or column, moving along that axis keeps
the current split selected. It follows split geometry even when a
small terminal displays only the active split.

The Ctrl versions (`C-h/j/k/l/b/n/p`) perform the same actions without entering
MOVE. They replace the previous Emacs cursor/backspace shortcuts; arrows and
Backspace retain those editing functions. Enter inserts a newline; `C-j` moves
between splits. Search, GOTO, filename, LSP and Git text-entry prompts retain
ownership of their input keys. `C-x ?` opens scrollable navigation help.

Word wrap is on by default and `C-x w` toggles it for every split and tab.
Long lines break after the blanks between words, and a word wider than the
split breaks between characters. The last column of a wrapped row is kept for
a trailing blank or the cursor at the end of the line. Line numbers still
count buffer lines: a wrapped line shows its number on the first row only and
leaves the gutter blank on its continuation rows, while the bottom bar,
GOTO and search keep reporting buffer lines. Up/Down, page keys and
`C-v`/`M-v` move by visual rows; `C-a`/`C-e` still go to the start and end of
the whole line. With word wrap off, long lines scroll sideways instead.

Quick creation uses ordinary Ctrl keys: `C-q` for an above-below split,
`C-u` for a side-by-side split, and `C-t` for a tab. The Command Center uses the
same letters: `C-x q`, `C-x u`, and `C-x t`. No extended keyboard protocol is
required. `C-w` remains cut, `C-SPC` remains selection, and `C-r` remains previous
search match. The old split suffixes `2/3` and uppercase tab suffix `T` are removed.

The MOVE bar uses spaced labels for splits, tabs and sidebar. It switches to
shorter labels on narrow terminals; `b` focuses the sidebar, `l` returns to the
editor, and Esc or `C-g` exits MOVE. The immediate Ctrl shortcut for sidebar focus is
`C-b`. `s` has no MOVE binding; `C-s` stays incremental search in editing mode.

## Tabs and buffers

Starting adm without a filename shows the empty welcome split and focuses the
File Explorer. A missing filename supplied as an argument starts an empty
document that is created on save.

The workspace is the directory where adm was launched. Passing a directory
instead of a file, such as `adm /usr/bin`, opens that directory as the workspace:
adm starts with the empty welcome split and the File Explorer rooted there, and
the Git Manager, workspace search, language servers and `C-x a` use it too.

Each tab holds up to four splits with its own split layout, focused split, cursors,
selections, and scroll positions. New tabs and new splits start empty, with
no document or buffer attached. They display the centered adm logo and focus the
File Explorer so Enter can open a file into the selected split. Existing splits
keep their documents. The top bar shows tab numbers, highlights the active tab, and marks
tabs containing modified buffers with `*`; it keeps the active tab visible when
there are more tabs than fit on screen.

Opening the same file in another tab or split shares its text and saved state.
Edits immediately update every view, including cursor and selection positions in
inactive tabs. Relative and absolute paths share the same document. On POSIX, symlink aliases
and hard links also share while they reference the same disk file.
Saving uses the document's canonical path. Atomic replacement can separate hard
links on disk.

There is no background buffer list: a document lives only while a tab's split
references it. Closing a tab releases every split in it. Closing splits, closing
tabs, and replacing a view ask before discarding a modified document's last
references. Cancelling preserves the entire layout. Quit checks every tab, and Git worktree operations check unsaved
files across all tabs. Delayed Git diffs target the original tab and split without
switching away from another tab; results for closed or replaced views are rejected.

Files load and save in a stream, so neither operation builds a second whole-file
copy. Shared views also reuse character-count and line-lookup caches. A failed
save preserves the original file and leaves the shared buffer modified. Text is
still held in memory; available RAM limits file size, and exceptionally long lines
and complex regex searches can still require more time. The existing text format converts CRLF to LF
and saves each buffer line with a trailing newline.

## Undo and redo

`C-z` undoes an edit; `M-z` redoes it. The Command Center provides `C-x z`
and `C-x y` when the corresponding action is available. `M-z` also works as
Esc followed by `z`, without an extended terminal keyboard protocol.

History belongs to the document and is shared across all its tabs and splits.
Typing consecutive word characters forms one action; movement, punctuation,
whitespace, a pause, or saving starts another. Consecutive deletions are grouped
in bounded runs. Paste, cut, selection replacement and file replace-all are
single actions. Undo restores the invoking split’s cursor, selection and scroll
position, and rebases the other views. A new edit after undo discards redo.
Returning to the saved state clears the modified marker, even after undo or redo.

The editor keeps up to 1,000 actions per document. It records changed text in a
temporary disk journal rather than copying entire files; abandoned history is
periodically reclaimed. History lasts until the
last view closes or the document reloads from disk. The journal is removed when
the document closes. If an edit cannot be recorded, it is cancelled; if replay
fails, text and history remain unchanged. Workspace replacement writes saved
files directly and is not covered by buffer undo.

## Creating files

In an empty split, press `C-x a`, enter a name, and press Enter to create and open
an empty file. Esc or `C-g` cancels and returns focus to the File Explorer. Simple
names use the selected Explorer folder, or the selected file's parent folder;
the initial selection is the workspace directory. Names containing
directory separators must be absolute paths and ignore the Explorer selection.
The parent directory must already exist. Existing files are never overwritten;
errors keep the name prompt open so it can be corrected.


## Sidebar

The sidebar shows either the File Explorer or Git Manager. Opening either sidebar
always gives it keyboard focus. `C-b` focuses the current sidebar (opening the last
used sidebar, or Files, if necessary); `C-l` returns to the selected editor split.
Opening an already visible sidebar focuses it again.

While the sidebar has focus, `C-x }` expands it and `C-x {` shrinks it, in both
File Explorer and Git Manager. Focus stays in the sidebar. With editor focus,
the same commands resize the selected split. The chosen sidebar width is shared
between both modes and retained when reopening it or resizing the terminal;
its displayed width is clamped to leave space for the editor.

In the **File Explorer** the tree starts in the workspace directory. Use arrows to navigate, expand and collapse folders. Enter toggles folders, opening a file with Enter targets the selected split and returns focus to the editor.

In the **SIDEBAR** group of the **C-x** command menu, **n — Rename selected file**
and **d — Delete selected file** become available, rather than dimmed, while
the Explorer is focused and a file is selected.
**C-x n** renames the selected file in its current folder.
Edit the name and press Enter; Esc or C-g cancels. Existing destinations are never
overwritten. Open tabs and splits retain their shared buffer, unsaved edits,
undo history and cursor positions; saving uses the new path. Syntax and LSP
are refreshed for the new filename, including extension changes.
**C-x d** removes the selected file after confirmation with **y**.
Any other key cancels. The confirmation explicitly warns about unsaved edits;
accepting empties every split referencing that pathname, without closing the
split or tab. These commands act on files only and retain expanded folders.

In the **Git Manager**, Enter opens the selected staged or unstaged diff in the active split, in read-only mode, **o** opens the file for editing. Diffs show removed lines on dark red, added lines on dark green and unchanged context on grey. Git uses saved files, so commits include only staged changes.

Use `s` or `u` to stage or unstage the selected file, `S` or `U` for all
files, `c` to commit and `r` to refresh. The direction keys `<` and `>`
run a fast-forward-only pull and a push, respectively. Press `b` to switch
or create a branch, or `m` to merge. Enter confirms the selected branch.
Esc or `C-g` cancels the picker or text field.


## Search and replace

The workspace is fixed to the directory chosen at startup, even when you open
files outside it or navigate into Explorer subdirectories. `C-s` or `C-x s`
searches the current in-memory buffer, including unsaved edits. `C-x S` searches
saved text files recursively in that workspace. Searches are case sensitive.
Literal text is the default: dots, brackets and other regex characters are
ordinary text. Press Tab while entering the query to switch TEXT / REGEX.

Enter the query in the bottom bar. It shows the current occurrence and total;
`...` means the count is still growing. Up/Down or `C-r`/`C-s` navigate matches,
wrapping at the ends. Enter accepts a file search; Esc restores its original
cursor. In workspace search Enter opens the selected result and keeps navigation
active; Esc ends search and restores the normal Explorer. Search input supports
Left/Right, Home/End, Delete and Backspace, including UTF-8 text.

Workspace search replaces the Explorer tree with matching files only. Each file
uses two rows: its name and occurrence count, followed by its absolute path.
In the results phase `C-b` focuses that list: Up/Down select files, Left/Right
scroll their full paths horizontally and Enter opens the first occurrence in the
selected file. `C-l` returns to the editor; Up/Down then walk individual matches.
Opening a result uses the usual dirty-buffer confirmation and shares documents
already open in other tabs or splits. Results are checked against the current
buffer before highlighting or replacement, so a stale position cannot replace
unrelated text. Workspace counts describe saved files; unsaved edits are searched
with the current-file command. File search waits until an active Git operation
finishes so asynchronous reloads cannot invalidate the buffer during scanning.

`C-x r` (file) and `C-x R` (workspace) first collect the query. Enter moves to the
replacement field, where an empty replacement means deletion. Enter again shows
`y` to replace the selected occurrence, `n` for next, and `Y` for all. Replacement
text is literal: regex captures, backreferences and escape substitutions are not
expanded. Replacing one workspace result requires opening it with Enter first;
that edits the shared buffer and leaves it unsaved, just like typing.

File replace-all changes the shared buffer and leaves it unsaved. It builds each
changed line once and preserves other splits' cursor and selection positions.
Esc or `C-g` stops remaining replacements. Changes already applied remain in the buffer.
Workspace replace-all requires a completed search, asks for confirmation, and
refuses to run while workspace buffers are dirty or Git is active. It searches again in the matched files
and writes each changed file through an exclusive temporary sibling, checking
file identity, size and timestamps against the search snapshot and again before
committing. Files changed since the search are skipped. It preserves BOM, CRLF and
final-newline style. Each file is committed individually; cancellation or a
failure can leave some files already replaced. The final bar reports changed and
skipped files. Clean open documents reload afterward, keeping shared views.

Regex supports UTF-8 literals, `.`, `^`, `$`, character classes and ranges,
negated classes, `\d`, `\w`, `\s` (and their uppercase inverses), `*`, `+`, `?`,
parenthesized groups and `|` alternatives. Matches are line-local, non-overlapping,
leftmost and longest; zero-length matches advance one code point so they cannot
loop forever. Counted repetitions, lookaround and backreferences are not supported.
Malformed or unsupported syntax reports an invalid regex. Query and replacement
fields each accept up to 255 UTF-8 bytes. Matching uses a bounded
state machine rather than recursive backtracking.

Workspace search uses a bounded native worker pool on POSIX and Windows, without
requiring ripgrep or an extended terminal protocol. It chooses up to eight scanners
from the available logical CPUs and queues at most 256 file paths. Files appear in
completion order; each file's occurrences remain contiguous and ordered by position.
Results from different workers never interleave within a file. A worker validates
its file before publishing results, so late binary content or a changed file cannot
invalidate another worker's matches. Partial results appear as files complete and
the TUI stays available. A single huge file can take longer to produce its first
result. Changing the query cancels the previous scan and its queued work.

Literal search uses runtime-selected AVX2/SSE2 on x86, NEON on AArch64, and a portable
`memchr` fallback. Dense false candidates switch to a linear-time matcher so
repetitive text cannot cause unbounded verification work. Mandatory ASCII prefixes
and character-class byte tables filter regex candidates; plain literal regexes use the literal matcher directly. Common lines are scanned in the read
chunk without a separate copy; lines spanning chunks use a growable scratch line.
Each scanner retains bounded hit batches and spills dense results to a temporary
disk index. RAM use does not grow with the number of occurrences, but exceptionally
long lines need scratch memory. Current-buffer searches and workspace writes use
one worker; shared buffer lifetimes and replacement checks retain their usual rules.

Set `ADM_SEARCH_THREADS=1` to use a serial workspace scan, useful for slow disks or
very small workspaces. Values from 1 through 32 override the automatic worker count;
invalid values use the default. More threads do not always improve performance:
filesystem latency, tiny files, dense matches and regex complexity can dominate.
Huge workspaces still take time to read.

For reproducible warm-cache measurements, run
`python3 tests/bench_search.py --mib 128 --repeat 5` (or `make bench-search`). It verifies
occurrence totals and measures traversal plus index creation with 1/2/4/8/automatic
workers. When installed, GNU grep and ripgrep provide additional reference timings;
their output work differs from adm's navigable index. See [search benchmark results](tests/SEARCH_PERFORMANCE.md)
for the measured corpus, limits and implementation references.
Hidden and ignored text files are included. `.git` metadata, symbolic links,
Windows reparse points and special devices are excluded. Workspace replacement
skips hard-linked files to preserve aliases and shared-buffer consistency. NUL-containing binary
files, unreadable or changing files are skipped and reported; temporary-index
failures produce an explicit error instead of claiming a complete count.


## Languages, syntax colours and LSP

adm detects C, C++, JavaScript, Rust and Python from the filename extension.
Syntax colours are enabled by default and work without a language server.
Headers `.h` use C; `.hpp`, `.hh` and `.hxx` use C++. JavaScript includes `.js`,
`.mjs`, `.cjs` and `.jsx`; Python includes `.py`, `.pyw` and `.pyi`.
The highlighter is a lightweight lexical scanner for keywords, types, strings,
comments, numbers, directives and function names, rather than a semantic parser.

`M-x` opens the separate **LSP** menu. It uses ordinary Alt-x, or Esc followed
immediately by x, over SSH; no extended keyboard protocol is required.
The commands refer to the document in the current split, including when the
sidebar has focus. LSP commands are not in the `C-x` Command Center.

| Key after M-x | Action |
|---------------|--------|
| s | Start the current language's server |
| x | Stop that server |
| r | Restart that server |
| h | Show information about the symbol at the cursor |
| d | Show definitions; select with Up/Down and open with Enter |
| c | Request completion; select with Up/Down and insert with Enter |
| n / p | Next / previous diagnostic, wrapping at the ends |
| e | Rename the symbol at the cursor; enter its new name in the bottom bar |
| f | Format the current file, using four-space indentation options |
| a | Toggle automatic startup for languages in visible tabs and splits |
| t | Toggle syntax colours |
| ? | Show LSP help |
| Esc / C-g | Close the menu or result, cancel a name prompt or pending request |

Hover information and help scroll with Up/Down. Menus scroll to fit small
terminals. Diagnostics display the server's message and severity in the bottom
bar. Servers can decline individual features; adm reports that without changing
text. Names and other language-specific rules are validated by the server.

Servers are started on demand with `M-x s`. Automatic startup is initially off;
`M-x a` enables it for this editor session. Stopping a server suppresses automatic
restart until it is explicitly started, restarted, or automatic startup is
re-enabled. C and C++ share one clangd session. The workspace root is always the
workspace directory chosen at startup, regardless of the File Explorer's location.

Install the appropriate server separately and make its executable available on
`PATH`, or set the corresponding environment variable to its executable path:

| Language | Default command | Executable override | Server documentation |
|----------|-----------------|---------------------|----------------------|
| C / C++ | `clangd --log=error` | `ADM_LSP_CLANGD` | [clangd installation and project setup](https://clangd.llvm.org/installation) |
| JavaScript | `typescript-language-server --stdio` | `ADM_LSP_JAVASCRIPT` | [TypeScript Language Server](https://github.com/typescript-language-server/typescript-language-server) |
| Rust | `rust-analyzer` | `ADM_LSP_RUST` | [rust-analyzer installation](https://rust-analyzer.github.io/book/installation.html) |
| Python | `pylsp` | `ADM_LSP_PYTHON` | [Python LSP Server](https://github.com/python-lsp/python-lsp-server) |

Overrides contain an executable path, not a shell command; adm keeps the listed
arguments. For JavaScript, the server also needs Node.js and TypeScript installed.
On Windows adm resolves the npm `.cmd` launcher to its adjacent package and
runs Node directly. `ADM_LSP_JAVASCRIPT` may also point to the package's
`lib/cli.mjs` (or a `.js` entry point) on either platform. C/C++
projects should provide `compile_commands.json` as described in clangd's guide.
A missing or crashed server leaves editing and syntax colours available.

A document shared by several tabs or splits is synchronized once, with
incremental changes where supported. UTF-8 and UTF-16 position encodings are
negotiated. Changes from typing, Undo, Redo, completion, rename and formatting
share the same buffer. Closing its last split sends `didClose` and releases
its LSP and highlighting data along with the document.

Completion, rename and formatting create undoable, unsaved buffer edits.
A multi-file rename prepares and validates **every** affected file before
changing any text. Previously unopened files appear in new visible tabs;
there are no persistent hidden buffers or automatic disk writes. Save each
changed document normally. Undo/Redo operates per document, so a rename across
several files is undone separately in each one. Responses for changed documents,
moved cursors or different splits are ignored. Open documents participating in
rename must still match the versions captured when the request was sent.

To keep memory and input latency bounded, LSP synchronization pauses for
files larger than **1 MiB** or containing invalid UTF-8. They remain editable;
syntax highlighting continues within its own budget. Colouring scans at most
256 KiB and approximately 2 ms per preparation call, caches multiline state in
the shared document and updates it after edits. Lines over 64 KiB display as
plain text; a jump into an uncached part of a large file can initially use local
colouring until the multiline state catches up.

This first LSP implementation supports text edits rather than file creation,
renaming or deletion operations. Workspace edits are limited to 128 files,
8,192 edits, 8 MiB per affected file and 32 MiB of original text overall; JSON-RPC
messages and queued input are capped at 8 MiB. Overlapping edits, invalid
positions, stale versions or changed disk files are rejected as a whole.
Completion snippets and additional edits are declined, rather than partially
applied. Initialization and interactive requests time out, and server I/O uses
bounded, nonblocking queues so a server cannot block typing.

See [LANGUAGES.md](LANGUAGES.md) for adding a language adapter to the shared registry.

## Themes and home configuration

adm reads **`~/.adm.conf`** at startup; on Windows it uses
**`%USERPROFILE%/.adm.conf`** (falling back to `HOME`). No file is required:
the original built-in colour scheme stays available. Settings are read once;
restart adm after changing them. `ADM_CONFIG` can select another configuration
file, useful for a separate profile or testing.

Start with [adm.conf.example](adm.conf.example). To select a preset:

```ini
[theme]
file = /absolute/path/to/adm/themes/nord.theme
```

The [themes](themes) folder contains ten complete ANSI 256-colour palettes:
midnight, nord, dracula, gruvbox, solarized-dark, solarized-light, monokai,
ocean, forest and paper. No extended keyboard protocol or true-colour support
is needed. Your terminal must support 256 colours to display these presets.

Alternatively, copy a preset's `[colors]` section into `~/.adm.conf`: this
keeps the entire configuration in one file. Colour values are **foreground,
background**, each an ANSI index `0`–`255` or `default` for the terminal's
own colour. `[colors]` settings override a selected preset regardless of
section order. Omitted roles retain their built-in values.

```ini
[colors]
normal = 252, 234
keyword = 177, 234
status = 234, 110
```

Available roles: `normal`, `status`, `warning`, `selection`, `active`,
`inactive`, `muted`, `accent`, `logo`, `popup`, `diff_added`, `diff_removed`,
`diff_context`, `diff_hunk`, `diff_meta`, `keyword`, `type`, `string`,
`comment`, `number`, `directive`, `function`. Set every role for a complete
palette, including the background of syntax colours. Theme files contain
only `[colors]`; they cannot declare commands or include another theme.

Paths can be absolute, relative to the containing configuration file, or
start with `~/`. Spaces in paths need no quotes; values are literal, without
shell expansion. Windows paths can use `/` or `\`. A line beginning with
`#` or `;` is a comment. CRLF files and a UTF-8 BOM are accepted. Unknown settings, duplicate
keys, incomplete commands, invalid colours, unreadable themes or oversized
files reject the **whole configuration**, show an error in the bottom bar
and restore built-in colours with no user commands. Files are limited to
64 KiB, individual lines to 4,095 bytes and commands to 64.

## C plugins and User Center

**`M-c`** (Alt-c, or Esc followed by c) opens the **User Center**. Use
Up/Down or Page Up/Page Down to select a command, then Enter to run it;
its configured single-character key also runs it directly from the menu.
Home/End select the first/last command. Esc or C-g closes the menu.
Commands stay separate from `C-x` and the `M-x` LSP menu. Text-entry prompts
retain their own keys. With no plugins configured, the center shows a hint.

A plugin is a native shared library containing one or more C functions.
Register each command in the same home configuration file:

```ini
[command t]
label = Insert UTC timestamp
library = /absolute/path/to/timestamp.so
function = insert_timestamp
```

Keys are distinct printable ASCII characters other than space. Each command
requires `label`, `library` and `function`. A library may provide multiple
commands. Libraries load on first use and remain loaded until adm exits;
missing libraries, symbols or incompatible ABI versions report an error
without editing the document. Load failures can be retried. Configurations
are never loaded automatically from a workspace.

The public API is [src/adm_plugin.h](src/adm_plugin.h). Each library exports
`unsigned adm_plugin_version(void)`, returning `ADM_PLUGIN_ABI_VERSION`, and
configured functions with this signature:

```c
ADM_PLUGIN_EXPORT int my_command(const adm_plugin_api *api, void *context);
```

Return `0` for success, another value for failure. Use `api->notice` for a
message. Check `abi_version` and `struct_size` before using the API. Available
functions expose the current filename, fixed workspace directory, cursor,
line count, bounded line reads, range replacement and cursor positioning.
Positions are zero-based rows and UTF-8 **byte** columns at grapheme
boundaries. Replacement text uses LF for newlines and cannot contain NUL;
reads return the full byte length even if the supplied destination truncates
it. `read_line(context, row, NULL, 0)` can query that length without copying a huge file.
An empty view has no document and cannot be edited: first open/create a file.
Read-only Git diffs and files locked by a Git worktree operation also reject
edits.

Every replacement goes through shared-buffer notifications, syntax/LSP
updates and undo recording. Other tabs and splits show the same edits.
All successful replacements during one command form one undo action.
If a command fails after making edits, those edits remain undoable; command
execution does not automatically roll them back or save files.

Functions run synchronously on the editor thread. The API, context and
borrowed strings are valid only during the call: do not retain them, call
from background threads or install callbacks. Native libraries execute with
adm's privileges and must be trusted; ABI checks cannot contain crashes,
infinite loops or memory corruption inside plugin code. Keep commands short
and avoid copying entire documents when line reads suffice.

[plugins/timestamp.c](plugins/timestamp.c) is a working example. Compile it
for the same OS and architecture as adm (run these from the repository root):

```sh
# Linux and other ELF-based POSIX systems
cc -std=c11 -O2 -fPIC -shared -Isrc plugins/timestamp.c -o plugins/timestamp.so

# macOS
cc -std=c11 -O2 -dynamiclib -Isrc plugins/timestamp.c -o plugins/timestamp.dylib

# Windows with MinGW
cc -std=c11 -O2 -shared -Isrc plugins/timestamp.c -o plugins/timestamp.dll
```

Use the resulting `.so`, `.dylib` or `.dll` path in `[command t]`, restart
adm and invoke `M-c t`. Undo with C-z and redo with M-z. No link against the
adm executable or private editor headers is necessary.
