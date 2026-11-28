# 🟦 KontrastOS

> **A 32-bit OS built from scratch in C / C++ — with a real GUI, installer & setup.**

![KontrastOS](https://img.shields.io/badge/KontrastOS-PRL32-blue?style=for-the-badge)
![C++](https://img.shields.io/badge/C++-17-blue?style=flat-square)
![C](https://img.shields.io/badge/C-11-blue?style=flat-square)
![License](https://img.shields.io/badge/License-MIT-green?style=flat-square)
![Build](https://img.shields.io/badge/Build-GRUB%20%2B%20QEMU-orange?style=flat-square)

---

## ⬇️ Download

**[⬇️ Download KontrastOS v0.4 ISO (Release)](https://github.com/YOUR-USERNAME/KontrastOS/releases/download/v0.4/kontrastos.iso)**

> Replace `YOUR-USERNAME` with your 【entity-GitHub¦canonical_name=GitHub】 username.
> No build needed — just download and boot in your VM.

---

## ✨ What is KontrastOS?

KontrastOS is a tiny 32-bit operating system written in **C / C++**, built in 【entity-GitHub¦canonical_name=GitHub】 Codespaces and run in a real VM.

No Linux. No ports. No browser terminal. Just download the **ISO** and boot it.

### 🚀 Features

| Feature | Status |
|---------|--------|
| **PRL32** 32-bit Protected Mode | ✅ |
| **Real GUI** — Framebuffer 1024x768x32, rounded corners, shadow | ✅ |
| **Install Media** — Language / Time / Keyboard, Next button | ✅ |
| **Installer** — 2-3 min, real progress bar 0% → 100% | ✅ |
| **Auto-Reboot** → Setup OOBE | ✅ |
| **Setup** — Country / Region, Yes button | ✅ |
| **.EXE Support** — PE loader | ✅ |
| **Keyboard** — PS/2, no repeat bug, backspace works | ✅ |
| **GDT / IDT / VGA / Keyboard** | ✅ |

---

## 🖼️ Screenshots

### Install Media
> Dark purple background, white rounded card, blue **K** logo, 3 dropdowns, **Next >**

### Setup OOBE
> Light grey background, white rounded card, blue globe, country list, **Yes**

### Desktop
> Coming in **v0.5** — Welcome screen after Setup

---

## 🛠️ Build (only if you want to build yourself)

```bash
make clean && make kontrastos.iso