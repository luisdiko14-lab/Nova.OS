# NOVA OS Roadmap

## Milestone 0 — Bootable live-preview alpha

- [x] Pin the first build to Debian 13 (Trixie).
- [x] Add a Qt/QML NOVA Shell prototype.
- [x] Add KWin Wayland session wiring.
- [x] Add Chromium, file manager and terminal launchers.
- [x] Add a GitHub Actions ISO build and noVNC/Cloudflare preview workflow.
- [x] Add a release workflow with SHA-256 checksum.
- [ ] Complete the first successful GitHub Actions ISO build.
- [ ] Boot-test the ISO in QEMU and on physical hardware.

## Milestone 1 — Desktop foundation

- [ ] Custom NOVA SDDM theme and non-autologin installed session.
- [ ] Taskbar, fullscreen launcher, application lifecycle and notifications.
- [ ] NOVA Settings foundations.
- [ ] Audio, networking, Bluetooth and display settings.
- [ ] Reduced-effects / low-memory mode.
- [ ] Accessibility and localization.

## Milestone 2 — Installer

- [ ] Qt/QML installer UI.
- [ ] Automatic and manual partitioning.
- [ ] LUKS2 passphrase encryption and recovery guidance.
- [ ] Btrfs subvolume creation.
- [ ] UEFI and legacy BIOS bootloader setup.
- [ ] Signed Secure Boot chain and key-enrollment process.
- [ ] Safe failure recovery and destructive-action confirmation.

## Milestone 3 — Recovery and updates

- [ ] Btrfs snapshot management and tested rollback.
- [ ] Internal recovery environment.
- [ ] External recovery ISO.
- [ ] Stable and Experimental repositories.
- [ ] Manual update center with pre-update snapshots.

## Milestone 4 — Applications

- [ ] NOVA Explorer.
- [ ] NOVA Store.
- [ ] NOVA Browser production hardening and update policy.
- [ ] NOVA Welcome first-boot wizard.
- [ ] NOVA Settings.
- [ ] Optional Wine/Proton and Waydroid integrations.

## Milestone 5 — Distribution quality

- [ ] Reproducible build pipeline.
- [ ] ISO and QCOW2 artifacts.
- [ ] Checksums and release notes.
- [ ] QEMU/KVM regression testing.
- [ ] VirtualBox and VMware testing.
- [ ] Intel, AMD and NVIDIA hardware matrix.
- [ ] Accessibility, localization and security review.
