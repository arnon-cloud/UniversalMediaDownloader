#!/usr/bin/env bash
set -euo pipefail

VERSION="${1:-1.0.0}"
ROOT_DIR="$(cd "$(dirname "$0")/.." && pwd)"
BUILD_DIR="$ROOT_DIR/build"
DIST_DIR="$ROOT_DIR/dist"
PKG_NAME="universal-media-downloader"
APP_BIN="UniversalMediaDownloader"
PKG_ROOT="$DIST_DIR/deb_root"
OUT_DEB="$DIST_DIR/${APP_BIN}_${VERSION}_amd64.deb"

echo "==> 1. คอมไพล์ $APP_BIN เวอร์ชัน $VERSION"
mkdir -p "$BUILD_DIR"
cmake -S "$ROOT_DIR" -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release
cmake --build "$BUILD_DIR" -j"$(nproc)"

echo "==> 2. เตรียมโครงสร้างโฟลเดอร์ .deb"
rm -rf "$PKG_ROOT"
mkdir -p \
    "$PKG_ROOT/DEBIAN" \
    "$PKG_ROOT/opt/$APP_BIN" \
    "$PKG_ROOT/usr/bin" \
    "$PKG_ROOT/usr/share/applications" \
    "$PKG_ROOT/usr/share/icons/hicolor/256x256/apps"

cp "$BUILD_DIR/$APP_BIN" "$PKG_ROOT/opt/$APP_BIN/$APP_BIN"
chmod 0755 "$PKG_ROOT/opt/$APP_BIN/$APP_BIN"
ln -s "/opt/$APP_BIN/$APP_BIN" "$PKG_ROOT/usr/bin/$APP_BIN"

echo "==> 3. ดึงไฟล์ไบนารี yt-dlp ตัวล่าสุดฝังลงในแพ็กเกจ"
if ! curl -fsSL "https://github.com/yt-dlp/yt-dlp/releases/latest/download/yt-dlp" -o "$PKG_ROOT/opt/$APP_BIN/yt-dlp"; then
    if [ -x "/usr/local/bin/yt-dlp" ]; then
        cp "/usr/local/bin/yt-dlp" "$PKG_ROOT/opt/$APP_BIN/yt-dlp"
    else
        echo "ERROR: ไม่สามารถดาวน์โหลด yt-dlp และไม่พบในเครื่อง" >&2
        exit 1
    fi
fi
chmod 0755 "$PKG_ROOT/opt/$APP_BIN/yt-dlp"

echo "==> 4. เตรียมไอคอนและไฟล์ .desktop"
if command -v ffmpeg >/dev/null 2>&1; then
    ffmpeg -y -i "$ROOT_DIR/app_icon.png" \
        -vf "scale=256:256:force_original_aspect_ratio=decrease,pad=256:256:(ow-iw)/2:(oh-ih)/2:color=0x00000000" \
        "$PKG_ROOT/usr/share/icons/hicolor/256x256/apps/${APP_BIN}.png" >/dev/null 2>&1
else
    cp "$ROOT_DIR/app_icon.png" "$PKG_ROOT/usr/share/icons/hicolor/256x256/apps/${APP_BIN}.png"
fi

cat << DESK > "$PKG_ROOT/usr/share/applications/${APP_BIN}.desktop"
[Desktop Entry]
Type=Application
Name=Universal Media Downloader
Comment=Download and edit media files with Qt 6
Exec=/opt/${APP_BIN}/${APP_BIN}
Icon=${APP_BIN}
Terminal=false
Categories=AudioVideo;
StartupWMClass=${APP_BIN}
DESK

echo "==> 5. สร้างไฟล์ข้อมูล DEBIAN/control"
QT_DEPS="libqt6core6t64 | libqt6core6, libqt6gui6 | libqt6gui6t64, libqt6widgets6 | libqt6widgets6t64, libqt6network6 | libqt6network6t64"

INSTALLED_SIZE="$(du -ks "$PKG_ROOT" | awk '{print $1}')"

cat << CTRL > "$PKG_ROOT/DEBIAN/control"
Package: ${PKG_NAME}
Version: ${VERSION}
Section: video
Priority: optional
Architecture: amd64
Installed-Size: ${INSTALLED_SIZE}
Maintainer: Arnon <arnon@users.noreply.github.com>
Depends: ${QT_DEPS}, ffmpeg, curl, python3, libglib2.0-bin, pipewire-bin | pulseaudio-utils | alsa-utils
Description: Universal Media Downloader
 Cross-platform Qt 6 desktop application for downloading and editing
 video and audio files powered by yt-dlp and FFmpeg.
CTRL

cat << 'POSTINST' > "$PKG_ROOT/DEBIAN/postinst"
#!/bin/sh
set -e
update-desktop-database /usr/share/applications >/dev/null 2>&1 || true
gtk-update-icon-cache -q -t -f /usr/share/icons/hicolor >/dev/null 2>&1 || true
exit 0
POSTINST
chmod 0755 "$PKG_ROOT/DEBIAN/postinst"

cat << 'POSTRM' > "$PKG_ROOT/DEBIAN/postrm"
#!/bin/sh
set -e
update-desktop-database /usr/share/applications >/dev/null 2>&1 || true
gtk-update-icon-cache -q -t -f /usr/share/icons/hicolor >/dev/null 2>&1 || true
exit 0
POSTRM
chmod 0755 "$PKG_ROOT/DEBIAN/postrm"

echo "==> 6. แพ็กไฟล์ .deb"
mkdir -p "$DIST_DIR"
dpkg-deb --build --root-owner-group "$PKG_ROOT" "$OUT_DEB"
rm -rf "$PKG_ROOT"

echo "OK: สร้างไฟล์สำเร็จที่ $OUT_DEB"
ls -lh "$OUT_DEB"
