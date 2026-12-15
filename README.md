# Universal Media Downloader

Cross-platform desktop application built with **C++ & Qt 6**, powered by **yt-dlp** and **FFmpeg** for single downloads, batch queue downloads, and built-in media trimming/editing.

## Features
- Single video/audio download (MP4 / MP3) with resolution selector and browser cookie support
- Batch queue downloader with smooth progress tracking, subtitle embedding, and SponsorBlock
- Built-in Media Studio for previewing and trimming video/audio
- One-click `yt-dlp` engine update directly from Settings (no `sudo` required on Linux)

## Download & Installation
Go to the **[Releases](../../releases)** page and download the installer for your system:

### Windows
- Download `UniversalMediaDownloader_Setup_1.0.0.exe` and run the installer.

### Ubuntu / Debian (`.deb`)
```bash
sudo apt install ./UniversalMediaDownloader_1.0.0_amd64.deb
```
All required libraries (`Qt 6`, `FFmpeg`, `curl`, `python3`) are installed automatically.

### Linux Universal (`.AppImage`)
```bash
chmod +x UniversalMediaDownloader_1.0.0_x86_64.AppImage
./UniversalMediaDownloader_1.0.0_x86_64.AppImage
```
*(If Ubuntu 24.04+ asks for FUSE, run `sudo apt install libfuse2t64` or launch with `--appimage-extract-and-run`.)*
