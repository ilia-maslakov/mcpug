# MC Panel Plugin SDK Guide

## Overview

This SDK lets you build panel plugins for Midnight Commander without the full
MC source tree.  A panel plugin is a shared library (`.so`) that MC loads at
runtime via `dlopen`.  It provides a virtual filesystem-like view inside an MC
panel.

## Quick Start

```bash
# 1. Clone the SDK
git clone <url> mcplug && cd mcplug

# 2. Build the hello-world example
make

# 3. Install it
sudo make install

# 4. Start MC and press F11 → select "Hello World Plugin"
```

## Creating Your Own Plugin

1. Copy `src/panel-plugins/hello/` to a new directory, e.g.
   `src/panel-plugins/myplugin/`.
2. Rename and edit the `.c` file.
3. Adjust the `Makefile` — change `PLUGIN_NAME` and `SRCS`.
4. Add your directory to the top-level `Makefile`'s `PLUGIN_DIRS`.
5. Run `make` to build.

## API Reference

Include the standalone header:

```c
#include "mc-panel-plugin.h"
```

### Entry Point

Every plugin must export:

```c
const mc_panel_plugin_t *mc_panel_plugin_register(void);
```

It returns a pointer to a static `mc_panel_plugin_t` struct describing the
plugin.

### mc_panel_plugin_t

| Field           | Type              | Required | Description                        |
|-----------------|-------------------|----------|------------------------------------|
| `api_version`   | `int`             | yes      | Must be `MC_PANEL_PLUGIN_API_VERSION` (currently 4) |
| `name`          | `const char *`    | yes      | Internal name, e.g. `"myplugin"`   |
| `display_name`  | `const char *`    | yes      | Shown in F11 menu                  |
| `proto`         | `const char *`    | yes      | Panel title protocol prefix        |
| `prefix`        | `const char *`    | no       | URL-like prefix, or `NULL`         |
| `flags`         | `mc_pp_flags_t`   | yes      | Bitmask of capabilities            |

#### Flags

| Flag                | Meaning                            |
|---------------------|------------------------------------|
| `MC_PPF_NAVIGATE`   | Handles `chdir` / `..`             |
| `MC_PPF_GET_FILES`  | Can extract files (`get_local_copy`) |
| `MC_PPF_DELETE`     | Can delete items                   |
| `MC_PPF_CUSTOM_TITLE` | Provides custom panel title      |
| `MC_PPF_CREATE`     | Supports Shift+F4 (create item)    |
| `MC_PPF_PUT_FILES`  | Accepts files via `put_file`/`save_file` |

### Required Callbacks

```c
void *(*open)(mc_panel_host_t *host, const char *open_path);
```
Allocate and return your plugin-private data.

```c
void (*close)(void *plugin_data);
```
Free your plugin-private data.

```c
mc_pp_result_t (*get_items)(void *plugin_data, void *list);
```
Populate the panel listing.  Use `mc_pp_add_entry()` to add entries.
The `..` entry is already created by MC — do **not** add it yourself.

### Optional Callbacks

All optional callbacks may be set to `NULL` if not supported.

- `chdir` — navigate into a directory or `..`
- `enter` — handle Enter on a file
- `view` — custom F3/Shift-F3 behavior
- `get_help_info` — plugin-specific help
- `get_local_copy` — extract a virtual file to a temp path (for F3/F4)
- `put_file` — accept a file from the other panel (F5)
- `save_file` — save an edited file back (F4 → save)
- `delete_items` — delete selected items (F8)
- `get_title` — custom panel title string
- `handle_key` — intercept key presses
- `create_item` — Shift+F4 handler
- `get_columns` / `get_column_value` — custom column definitions
- `get_footer` — text for the panel bottom line
- `get_focus_name` — preferred focus item after reload
- `get_default_format` — default panel format string

### Helper Functions

```c
void mc_pp_add_entry(void *list, const char *name,
                     mode_t mode, off_t size, time_t mtime);
```
Append one entry to the panel listing.  Provided by MC, resolved at load time.

### mc_panel_host_t

The host struct provides callbacks for the plugin to interact with MC:

- `refresh(host)` — request panel refresh
- `set_hint(host, text)` — set status bar hint
- `message(host, flags, title, text)` — show a dialog
- `run_command(host, command, flags)` — run a shell command
- `close_plugin(host, dir_path)` — close plugin and chdir to `dir_path`
- `get_marked_count(host)` — number of marked files
- `get_next_marked(host, &current)` — iterate marked files
- `get_current(host)` — current file name

### Return Codes

| Code                   | Value | Meaning              |
|------------------------|-------|----------------------|
| `MC_PPR_OK`            | 0     | Success              |
| `MC_PPR_FAILED`        | -1    | Operation failed     |
| `MC_PPR_NOT_SUPPORTED` | -2    | Not implemented      |
| `MC_PPR_CLOSE`         | -3    | Close the plugin     |

## Building

Plugins are built with plain `gcc` and `pkg-config`:

```bash
gcc -fPIC -O2 -Wall $(pkg-config --cflags glib-2.0) -I.. -c -o myplugin.o myplugin.c
gcc -shared -o mc-panel-myplugin.so myplugin.o
```

Install to `/usr/lib/mc/panel-plugins/` (or wherever MC looks for plugins).

## Requirements

- GLib 2.x development headers (`libglib2.0-dev` / `glib2-devel`)
- `pkg-config`
- GCC or compatible C compiler
