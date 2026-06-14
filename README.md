# kilo-editor

A lightweight, terminal-based text editor built from scratch in C,
inspired by the [Kilo](https://viewsourcecode.org/snaptoken/kilo/) tutorial.
Built as a personal learning project to understand systems programming,
terminal I/O, and memory management.

## Build & Run

```bash
make
./editor
```

## Requirements

- Linux / Ubuntu (or WSL on Windows)
- GCC

## Milestone Log

### Milestone 1 — Raw Mode & Input Processing
- Disabled terminal echo and canonical mode via `termios.h`
- Cleared `ISIG`, `IEXTEN`, `OPOST` and legacy input flags for complete raw mode
- Set `VMIN=0`, `VTIME=1` for non-blocking reads with a 100ms timeout
- Registered terminal state restore via `atexit()` — terminal never left broken on exit
- Keypress debug display shows raw bytes (arrow keys reveal their 3-byte escape sequences)

### Milestone 2 — Screen Painting *(in progress)*
