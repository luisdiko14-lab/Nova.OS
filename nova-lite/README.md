# NOVA-Lite

A tiny, independent x86 PC operating-system demo built from scratch in freestanding C and x86 assembly. It does **not** use Debian, Linux, or the main NOVA desktop.

## Features
- Custom GRUB boot menu with NOVA-Lite branding
- Animated text-mode startup sequence
- Minimal desktop
- Built-in Notepad (type, Enter, Backspace)
- Quick menu (Escape): Notepad, Desktop, Restart
- Keyboard-driven interface
- QEMU boot test and downloadable ISO

## Controls
- **N** — open Notepad
- **Esc** — open/close Quick Menu
- **D** — return to desktop from Quick Menu
- **R** — restart from Quick Menu
- **Notepad:** type to write, Backspace to erase, Esc to return

## Build locally (Debian/Ubuntu)
Install `gcc`, `binutils`, `make`, `grub-pc-bin`, `grub-common`, `xorriso`, and `qemu-system-x86`, then:

```sh
make iso
qemu-system-i386 -m 12G -smp 3 -cdrom build/nova-lite.iso
```

The GitHub Actions workflow builds the ISO and boots it in QEMU with **3 vCPUs and 12 GiB RAM**. It uploads the ISO and serial boot log as artifacts.

NOVA-Lite is an experimental demo, not a general-purpose operating system. The current UI uses VGA text mode and PS/2 keyboard input.
