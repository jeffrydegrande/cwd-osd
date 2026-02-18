CC ?= gcc
CFLAGS = -std=c11 -Wall -Wextra -O2 $(shell pkg-config --cflags gtk4 gtk4-layer-shell-0)
LDFLAGS = $(shell pkg-config --libs gtk4 gtk4-layer-shell-0)
PREFIX = $(HOME)/.local

cwd-osd: cwd-osd.c
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

install: cwd-osd
	install -Dm755 cwd-osd $(PREFIX)/bin/cwd-osd
	install -Dm755 cwd-osd-daemon.sh $(PREFIX)/bin/cwd-osd-daemon
	install -Dm644 cwd-osd-daemon.service $(HOME)/.config/systemd/user/cwd-osd-daemon.service
	systemctl --user daemon-reload

clean:
	rm -f cwd-osd

.PHONY: install clean
