#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
VERSION="${NOVA_VERSION:-0.1.0-alpha1}"
OUTPUT_DIR="${NOVA_OUTPUT_DIR:-$ROOT_DIR/dist}"
OUTPUT_FILE="$OUTPUT_DIR/NOVA-OS-$VERSION-amd64.iso"
BUILD_DIR="${NOVA_BUILD_DIR:-$ROOT_DIR/build/nova-shell}"

for tool in cmake ninja lb xorriso isohybrid; do
  command -v "$tool" >/dev/null 2>&1 || {
    echo "::error::Required build tool is missing: $tool"
    exit 1
  }
done

mkdir -p "$OUTPUT_DIR" "$BUILD_DIR"

echo "Building NOVA Shell..."
cmake -S "$ROOT_DIR" -B "$BUILD_DIR" -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build "$BUILD_DIR" --parallel "${BUILD_JOBS:-2}"

echo "Staging the NOVA shell in the live filesystem..."
install -D -m 0755 "$BUILD_DIR/nova-shell" "$ROOT_DIR/config/includes.chroot/usr/local/bin/nova-shell"

SUDO=()
if [[ "$(id -u)" -ne 0 ]]; then
  SUDO=(sudo)
fi

cd "$ROOT_DIR"

echo "Preparing Debian Syslinux bootloader overlays..."
BOOTLOADER_TEMPLATES="/usr/share/live/build/bootloaders/isolinux"
BOOTLOADER_DIR="$ROOT_DIR/config/bootloaders/isolinux"
[[ -d "$BOOTLOADER_TEMPLATES" ]] || {
  echo "::error::Missing live-build ISOLINUX templates: $BOOTLOADER_TEMPLATES"
  exit 1
}
[[ -s /usr/lib/ISOLINUX/isolinux.bin ]] || {
  echo "::error::Missing /usr/lib/ISOLINUX/isolinux.bin (install the isolinux package)"
  exit 1
}
[[ -s /usr/lib/syslinux/modules/bios/vesamenu.c32 ]] || {
  echo "::error::Missing Syslinux BIOS vesamenu module (install syslinux-common)"
  exit 1
}
mkdir -p "$BOOTLOADER_DIR"
# Keep NOVA's tracked menu files, and fill in unmodified stock files from live-build.
cp -an "$BOOTLOADER_TEMPLATES/." "$BOOTLOADER_DIR/"
# Store real files in the live-build overlay. Symlinks are not safe here:
# live-build copies this directory into /root/isolinux and later expects
# regular bootloader binaries at those exact paths.
rm -f "$BOOTLOADER_DIR/isolinux.bin" "$BOOTLOADER_DIR/vesamenu.c32"
install -m 0644 /usr/lib/ISOLINUX/isolinux.bin "$BOOTLOADER_DIR/isolinux.bin"
install -m 0644 /usr/lib/syslinux/modules/bios/vesamenu.c32 "$BOOTLOADER_DIR/vesamenu.c32"
test -s "$BOOTLOADER_DIR/isolinux.bin"
test -s "$BOOTLOADER_DIR/vesamenu.c32"
test -s "$BOOTLOADER_DIR/bootlogo" || {
  echo "::error::Missing empty Debian-mode Syslinux bootlogo archive."
  exit 1
}

echo "Configuring Debian 13 (Trixie) amd64 BIOS hybrid live media..."
"${SUDO[@]}" lb config \
  --ignore-system-defaults \
  --mode debian \
  --initsystem systemd \
  --distribution trixie \
  --architectures amd64 \
  --mirror-bootstrap "https://deb.debian.org/debian/" \
  --mirror-chroot "https://deb.debian.org/debian/" \
  --mirror-binary "https://deb.debian.org/debian/" \
  --binary-images iso-hybrid \
  --archive-areas "main contrib non-free non-free-firmware" \
  --security false \
  --linux-packages linux-image \
  --linux-flavours amd64 \
  --apt-recommends true \
  --firmware-binary true \
  --firmware-chroot true \
  --iso-application "NOVA OS" \
  --iso-publisher "NOVA OS Project" \
  --iso-volume "NOVA_OS_ALPHA" \
  --bootappend-live "boot=live components username=nova hostname=nova-os"

echo "Building the live ISO..."
"${SUDO[@]}" lb build 2>&1 | tee "$OUTPUT_DIR/live-build.log"

BUILT_ISO="$ROOT_DIR/live-image-amd64.hybrid.iso"
if [[ ! -s "$BUILT_ISO" ]]; then
  echo "::error::live-build completed without producing $BUILT_ISO"
  find "$ROOT_DIR" -maxdepth 2 -type f -name '*.iso' -ls || true
  exit 1
fi

install -m 0644 "$BUILT_ISO" "$OUTPUT_FILE"
FILE_UID="$(stat -c '%u' "$OUTPUT_FILE")"
if [[ "$FILE_UID" != "$(id -u)" ]]; then
  "${SUDO[@]}" chown "$(id -u):$(id -g)" "$OUTPUT_FILE"
fi

SIZE="$(stat -c%s "$OUTPUT_FILE")"
(( SIZE > 100000000 )) || {
  echo "::error::ISO is unexpectedly small ($SIZE bytes)"
  exit 1
}

file "$OUTPUT_FILE" | grep -Eiq 'ISO 9660|bootable' || {
  echo "::error::Output is not recognized as an ISO image"
  file "$OUTPUT_FILE"
  exit 1
}

xorriso -indev "$OUTPUT_FILE" -report_el_torito plain >/dev/null
sha256sum "$OUTPUT_FILE"
echo "NOVA ISO ready: $OUTPUT_FILE ($((SIZE / 1024 / 1024)) MiB)"
