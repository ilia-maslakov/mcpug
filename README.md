# mcplug

Standalone SDK for building Midnight Commander panel plugins in C.

The repository includes:
- a self-contained API header: `src/panel-plugins/mc-panel-plugin.h`
- a working example plugin: `src/panel-plugins/hello/`
- a detailed API guide: `doc/panel-plugin-guide.md`

## What is a panel plugin?

A panel plugin is a shared library (`.so`) loaded by Midnight Commander at runtime.
It provides a virtual filesystem-like panel view inside MC.

## Requirements

- GCC or compatible C compiler
- `pkg-config`
- GLib 2.x development files (`libglib2.0-dev` on Debian/Ubuntu)
- Midnight Commander with panel plugin support

## Quick start

```bash
git clone <your-repo-url> mcplug
cd mcplug
make
sudo make install
mc
```

In MC press `F11` and select `Hello World Plugin`.

## Project layout

```text
.
├── Makefile
├── doc/
│   └── panel-plugin-guide.md
└── src/
    └── panel-plugins/
        ├── mc-panel-plugin.h
        └── hello/
            ├── Makefile
            └── hello.c
```

## Build, install, uninstall

```bash
make
sudo make install
sudo make uninstall
make clean
```

Default install path:
`/usr/lib/mc/panel-plugins`

Override path if needed:

```bash
make install INSTALL_DIR=/custom/path
```

## Create your own plugin

1. Copy `src/panel-plugins/hello` to a new directory.
2. Rename and edit the `.c` file.
3. Update `PLUGIN_NAME` and `SRCS` in the plugin `Makefile`.
4. Add your new plugin directory to `PLUGIN_DIRS` in the top-level `Makefile`.
5. Run `make`.

## API

Include:

```c
#include "mc-panel-plugin.h"
```

Each plugin must export:

```c
const mc_panel_plugin_t *mc_panel_plugin_register(void);
```

Required callbacks:
- `open`
- `close`
- `get_items`

Everything else is optional (set to `NULL` if unsupported).

See full API reference in:
`doc/panel-plugin-guide.md`

## GitHub description (ready to paste)

`Standalone SDK for building Midnight Commander panel plugins in C, with a ready-to-run Hello World example and API guide.`
