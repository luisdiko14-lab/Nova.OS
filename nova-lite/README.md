# NOVA-Lite

A tiny, independent x86 PC operating-system demo built from scratch in freestanding C and x86 assembly. It does **not** use Debian, Linux, or the main NOVA desktop.

## Features
- Custom GRUB boot menu with NOVA-Lite branding
- Animated startup sequence and branded GRUB boot menu
- Guided NOVA-Lite setup preview: language, region, keyboard, network, disk and local account screens
- Touch-friendly pointer navigation: taps in noVNC are handled as mouse clicks through the PS/2 mouse interface
- Minimal desktop
- Built-in Notepad (type, Enter, Backspace; RAM-only notes)\n- Interactive NOVA Terminal with `help`, `about`, `clear`, `desktop`, `notepad`, and `reboot` commands
- Quick menu (Escape): Notepad, Desktop, Restart
- Keyboard and pointer-driven interface

> The setup wizard is a preview only. This freestanding demo does not yet contain storage, network, or touchscreen hardware drivers, and it does not partition or install to a real disk. Touch input in the browser preview is translated by noVNC into pointer clicks.
- QEMU boot test and downloadable ISO

## Controls
- **N** — open Notepad\n- **T** — open NOVA Terminal\n- **Terminal commands:** `help`, `about`, `clear`, `desktop`, `notepad`, `reboot`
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
