# NOVA OS

**Beyond Computing.**

NOVA OS is an original Debian-based desktop operating system project. Its foundation is Debian Stable (currently Debian 13.8 "Trixie"), with a custom Qt/QML desktop shell running on KWin and Wayland.

> **Current state: early live-preview alpha.** The first ISO is a bootable live preview, not yet a complete installable operating system. The custom disk installer, LUKS installation flow, production Secure Boot signing, recovery tooling, NOVA Store, and full first-boot wizard are planned but not implemented.

## Current first milestone

- Debian 13 Trixie amd64 live image with current stable, updates and the correct Trixie security suite.
- Custom NOVA Qt/QML desktop prototype.
- KWin Wayland session.
- Chromium browser, Thunar file manager, and terminal launcher.
- SDDM live-session auto-login for preview purposes only.
- BIOS-bootable hybrid ISO using Syslinux/ISOLINUX. UEFI boot remains a target and is not yet claimed as supported.
- QEMU/noVNC/Cloudflare browser preview workflow.
- Release workflow that publishes the ISO and a SHA-256 checksum file.

## Build locally

On a Debian/Ubuntu build host, install the build dependencies:

```bash
sudo apt-get update
sudo apt-get install -y live-build debootstrap xorriso squashfs-tools \
  isolinux syslinux-common syslinux-utils cpio \
  grub-pc-bin grub-efi-amd64-bin cmake ninja-build g++ python3 \
  qt6-base-dev qt6-declarative-dev
```

Then run:

```bash
./scripts/build-iso.sh
```

The output is written to `dist/NOVA-OS-<version>-amd64.iso`.

## GitHub Actions

### Build and live VM preview

Open **Actions → NOVA OS · Build & Cloud VM Preview → Run workflow**. Choose guest RAM, vCPU count, virtual disk size and session duration. A normal push to `main` builds the ISO artifact; manually dispatching the workflow also starts the browser-accessible VM.

The preview workflow:
- Builds the live ISO.
- Installs/caches QEMU, noVNC, websockify and Cloudflare Tunnel.
- Starts the ISO in a QEMU VM, using KVM when available and TCG otherwise.
- Publishes the noVNC page through a Cloudflare Quick Tunnel.
- Keeps the job alive for the selected session and uploads diagnostics.

**Preview security:** before running the VM preview, add an Actions repository secret named `NOVA_PREVIEW_PASSWORD` (at least 16 characters). The browser gateway asks for username `nova` and that secret as its password. The password is never printed in the workflow log. The URL is temporary; stop the workflow to shut down the VM.

GitHub-hosted runners have finite CPU, RAM, disk and job-duration limits. A selected guest-memory setting is checked against the actual runner's available RAM; settings that do not fit are rejected.

### ISO release

Every successful `main` ISO build automatically produces a **Nightly prerelease** using the exact ISO artifact from that run. It includes the ISO, `SHA256SUMS`, and release notes. For a named version, create a tag such as `v0.1.0-alpha1`, or manually run **NOVA OS · Build ISO & Publish Release** and supply a release tag. That versioned workflow builds and validates the ISO, generates `SHA256SUMS`, and publishes both files to a GitHub prerelease.

## Architecture

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) and [docs/ROADMAP.md](docs/ROADMAP.md).

## Important limitations

- The live image is a development preview and currently auto-logs into the live account.
- The custom NOVA installer is not implemented; do not treat this ISO as a supported disk installer.
- The current alpha uses a legacy-BIOS Syslinux boot path. UEFI boot and production Secure Boot signing/key enrollment remain unimplemented.
- LUKS2 passphrase encryption is an architecture decision, not yet an installer feature.
- The preview desktop is an early shell prototype. Some panels and applications are placeholders.
- QEMU acceleration depends on runner support; TCG fallback is slower.
- The live preview uses temporary session auto-login and should not be installed to a personal computer.
- The preview VM is disposable and does not persist its disk between workflow runs.

## License

The project has not yet selected a final license. Third-party assets and packages retain their own licenses.
