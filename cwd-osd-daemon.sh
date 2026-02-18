#!/usr/bin/env bash
#
# Watches niri focus events. When a Ghostty terminal gets focus,
# shows the shell's CWD via cwd-osd.
#

OSD_BIN="$(dirname "$0")/cwd-osd"
command -v cwd-osd >/dev/null && OSD_BIN="cwd-osd"
find_cwd_from_procs() {
    local ghostty_pid="$1"
    local best_pid=""
    local best_atime=0

    for pid in $(pgrep -x 'zsh|bash|fish' 2>/dev/null); do
        # Walk parents to check if this shell descends from ghostty
        local p="$pid"
        local is_descendant=0
        for _ in $(seq 1 10); do
            p=$(awk '{print $4}' "/proc/$p/stat" 2>/dev/null)
            [ -z "$p" ] || [ "$p" = "1" ] && break
            if [ "$p" = "$ghostty_pid" ]; then
                is_descendant=1
                break
            fi
        done
        [ "$is_descendant" -eq 0 ] && continue

        # Use PTY device access time to find the most recently active terminal
        local tty
        tty=$(readlink "/proc/$pid/fd/0" 2>/dev/null)
        [ -z "$tty" ] || [[ "$tty" != /dev/pts/* ]] && continue

        local atime
        atime=$(stat -c %X "$tty" 2>/dev/null)
        [ -z "$atime" ] && continue

        if [ "$atime" -gt "$best_atime" ] 2>/dev/null; then
            best_atime="$atime"
            best_pid="$pid"
        fi
    done

    if [ -n "$best_pid" ]; then
        readlink "/proc/$best_pid/cwd" 2>/dev/null
    fi
}

niri msg event-stream 2>/dev/null | while IFS= read -r line; do
    # Match: Window focus changed: Some(N)
    if [[ "$line" == "Window focus changed:"* ]]; then
        # Query niri for the focused window details
        info=$(niri msg focused-window 2>/dev/null)

        # Only act on Ghostty windows
        [[ "$info" != *"com.mitchellh.ghostty"* ]] && continue

        # Extract PID
        ghostty_pid=$(echo "$info" | awk '/PID:/ {print $2}')
        [ -z "$ghostty_pid" ] && continue

        sleep 0.05

        cwd=$(find_cwd_from_procs "$ghostty_pid")
        [ -z "$cwd" ] && continue

        # Kill previous OSD, show new one
        pgrep -x cwd-osd | xargs -r kill 2>/dev/null
        "$OSD_BIN" "$(basename "$cwd")" &
    fi
done
