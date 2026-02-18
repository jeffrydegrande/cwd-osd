# cwd-osd

A 90s Sony Trinitron-style on-screen display that flashes the current working directory when you switch between terminal windows. Phosphor green text, floating on your desktop, like the channel number on your parents' TV.

Built for **Wayland** (wlr-layer-shell), **niri** compositor, and **Ghostty** terminal. The OSD fires in real-time as you move focus between windows and auto-dismisses when you stop.

## What it looks like

Big green text. No background. Bottom-right corner. Gone in 2.5 seconds.

## Dependencies

- GTK4
- [gtk4-layer-shell](https://github.com/wmww/gtk4-layer-shell)
- [niri](https://github.com/YaLTeR/niri) (compositor)
- [Ghostty](https://ghostty.org/) (terminal)
- A monospace font (Terminus recommended)

On Arch:

```
pacman -S gtk4 gtk4-layer-shell
```

## Build & Install

```
make
make install
```

Installs `cwd-osd` and `cwd-osd-daemon` to `~/.local/bin`, and a systemd user unit.

## Usage

### Standalone OSD

```
cwd-osd "whatever you want"
```

Shows the text as an overlay for 2.5 seconds. Click to dismiss early.

### Daemon (auto-show CWD on terminal focus)

```
cwd-osd-daemon
```

Listens to niri's event stream. When mouse focus hits a Ghostty window, it resolves the shell's working directory and flashes it on screen. Keeps following along as you pan across windows.

### Start with niri via systemd

```
systemctl --user enable --now cwd-osd-daemon
```

The service is bound to `niri.service` — starts and stops with your compositor.

## How CWD detection works

All Ghostty windows share a single process. The daemon can't map a niri window ID to a specific PTY directly, so it finds the right shell by:

1. Walking the process tree to find all shell descendants of the Ghostty PID
2. Checking each shell's PTY device access time
3. Picking the most recently active one
4. Reading its CWD from `/proc/<pid>/cwd`

This is a heuristic. It works well in practice.

## Adapting for other compositors / terminals

The daemon script is ~70 lines of bash. The niri-specific part is the event stream parsing. For Hyprland, Sway, or other wlr compositors, replace the `niri msg event-stream` listener with your compositor's IPC equivalent. The CWD detection logic is compositor-agnostic.

For terminals other than Ghostty, change the `app_id` match in the daemon script.

## License

MIT
