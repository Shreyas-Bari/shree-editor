# shree-editor

A terminal text editor built from scratch in C — one milestone at a time.

---

## About

**shree-editor** is a fully functional terminal text editor implemented from first principles in C.

The goal isn't just to produce a working editor — it's to deeply understand how text editors work internally. Every feature is studied, documented, and committed as its own milestone, making this repository both a working project and a long-term reference.

Inspired by [Build Your Own Text Editor (Kilo)](https://viewsourcecode.org/snaptoken/kilo/) by Salvatore Sanfilippo, though every milestone here is rewritten independently with expanded notes, diagrams, and design commentary.

---

## Status

| Milestone | Description | Status |
|-----------|-------------|--------|
| 1 | Raw Mode | ✅ Complete |
| 2 | Screen Painting | ✅ Complete |
| 3 | Cursor Movement | 🔜 Next |
| 4 | Text Buffer | ⬜ Planned |
| 5 | File I/O | ⬜ Planned |

---

## Features

**Implemented**
- Raw terminal mode with full flag clearing
- Non-blocking keyboard input (`VMIN=0` / `VTIME=1`)
- Proper terminal restoration on exit via `atexit()`
- Error handling with `errno`
- Screen rendering with VT100 escape sequences
- Custom append buffer (`abuf`) for flicker-free drawing
- Terminal dimension detection via `ioctl(TIOCGWINSZ)`

**Planned**
- Cursor movement
- Text buffer (array-of-rows, with potential Gap Buffer upgrade)
- File open / save
- Status bar
- Incremental search
- Syntax highlighting

---

## Building

```sh
git clone https://github.com/Shreyas-Bari/shree-editor.git
cd shree-editor
make
./editor
```

---

## Project Structure

```
shree-editor/
├── .gitignore
├── Makefile
├── README.md
└── main.c
```

---

## Tech Stack

- **Language:** C
- **Compiler:** GCC
- **APIs:** POSIX, `termios.h`, `ioctl`
- **Environment:** WSL Ubuntu / Linux Terminal

---

## License

MIT
