# NOVA OS Architecture

**Product slogan:** Beyond Computing.

This document records the approved product architecture. It is a target design; the alpha implementation does not yet provide every listed capability.

## Foundation

- Debian Stable, initially pinned to Debian 13.8 "Trixie" for repeatable alpha builds.
- amd64 / x86_64.
- Debian-supported stable Linux kernel.
- systemd.
- Wayland.
- KWin as compositor and window manager.
- Custom Qt/QML NOVA Shell.
- Btrfs storage.
- ZRAM-only swap strategy initially.
- Intel, AMD and NVIDIA graphics targets.
- QEMU/KVM first, then VirtualBox, VMware, physical PCs and laptops.

## Firmware and boot

- UEFI and legacy BIOS boot support.
- Secure Boot enabled by default on supported UEFI installations.
- UEFI boot chain target: trusted shim, signed GRUB, signed kernel, systemd.
- The installed-system target uses GRUB for UEFI and legacy BIOS; legacy BIOS does not provide Secure Boot.
- The current live-preview alpha uses Syslinux/ISOLINUX for legacy-BIOS boot only. UEFI boot is not yet implemented or tested.
- Production signing, key enrollment, and third-party module handling must be completed and tested before Secure Boot can be advertised as production-ready.

## Encryption and installation

- Optional LUKS2 full-system encryption.
- Passphrase unlock.
- EFI System Partition remains unencrypted.
- NOVA-only installation; no dual-boot installer.
- 40 GB minimum target storage requirement.
- Custom Qt/QML installer with automatic and manual partitioning is planned.
- Installer backend must be privileged, narrowly scoped, and accept validated requests rather than arbitrary shell commands.

## Storage and recovery

Proposed Btrfs subvolumes:
- `@` for system root.
- `@home` for user data.
- `@var` for system state, subject to snapshot-policy validation.
- `@snapshots` for recovery snapshots.

Recovery target:
- Btrfs snapshots and rollback.
- Internal recovery environment.
- External recovery ISO.
- Snapshot restore must not be represented as a backup.

ZRAM is the only initial swap mechanism. Disk-backed swap and hibernation are not initial-release features.

## Desktop and applications

- Original NOVA branding, icons, wallpapers, startup animation, sounds and login experience.
- Custom bottom taskbar and fullscreen launcher.
- Notifications, quick settings, virtual desktops, lock screen and settings.
- NOVA Store, Explorer, Settings, Browser, Terminal, Welcome and Recovery applications.
- Chromium-based NOVA Browser, preinstalled.
- APT for core OS packages, Flatpak for applications, DEB for system integration, and a unified NOVA catalog.
- AI services are excluded from the initial release; future integration points may be reserved.
- Optional Wine/Proton and Waydroid compatibility, subject to hardware and application support.

## Updates and release channels

- Stable and Experimental channels.
- Manual, user-controlled updates.
- Signed repository metadata and package sources.
- System snapshot before applicable system updates.
- Channel switching must handle downgrades safely and offer recovery.

## Distribution

- Hybrid bootable ISO. The current alpha uses Syslinux/ISOLINUX for legacy BIOS; UEFI requires a later GRUB-EFI build and boot-test pass.
- QEMU/KVM QCOW2 preview image is a later output.
- VirtualBox and VMware images may be converted from QCOW2.
- External recovery ISO.

## Current alpha boundary

The initial alpha focuses on a BIOS-bootable Debian live image and a NOVA Qt/QML shell prototype. UEFI boot has not yet been validated. It is not a production installer. LUKS, production Secure Boot signing, the full login experience, the first-boot wizard, recovery management, Store, update channels and hardware certification remain future work.
