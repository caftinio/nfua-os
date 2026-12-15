<div align="center">

<a href="https://nfuaos.org">
  <img src="docs/assets/hero-banner.png" alt="NFUA OS — Fast, Familiar Gaming Linux Desktop" width="100%">
</a>

### A fast, familiar gaming desktop built from scratch in Rust. Zero-compositor fullscreen with direct GPU scanout, live `G²` corners, `0.4 GB` in-use idle RAM, disposable Btrfs sandboxes, and 1-click signed updates.

**[Website &amp; Downloads](https://nfuaos.org)** · **[Desktop Source](https://github.com/nfuaos/nfua-shell-rs)** · **[All Apps](https://nfuaos.org/inside)** · **[Beta 11.0 Patch Notes](https://nfuaos.org/patches#beta-11.0)** · **[Latency Probe](https://nfuaos.org/probe)** · **[Community Themes](https://nfuaos.org/themes)** · **[Bench Leaderboard](https://nfuaos.org/leaderboard)** · **[Discord](https://nfuaos.org/discord)** · **[Support](https://nfuaos.org/support)**

[![Release](https://img.shields.io/badge/release-26.04%20Beta%2011.0-1f6feb?style=flat-square)](https://github.com/nfuaos/nfua-os/releases/tag/v26.04-beta11.0)
[![Patch Notes](https://img.shields.io/badge/patch%20notes-Beta%2011.0-0ea5e9?style=flat-square)](https://nfuaos.org/patches#beta-11.0)
[![Downloads](https://img.shields.io/github/downloads/nfuaos/nfua-os/total?label=downloads&style=flat-square&color=2ea043)](https://github.com/nfuaos/nfua-os/releases)
[![Last Commit](https://img.shields.io/github/last-commit/nfuaos/nfua-os?style=flat-square&color=0ea5e9)](https://github.com/nfuaos/nfua-os/commits/main)
[![Velocity](https://img.shields.io/badge/velocity-1%2C691%20commits%20%2F%2015%20days-38bdf8?style=flat-square)](#engineering-velocity)
[![Codebase](https://img.shields.io/badge/codebase-1.95M%20LOC%20%C2%B7%20103%20crates-f97316?style=flat-square)](#engineering-velocity)
[![Tests](https://img.shields.io/badge/tests-7%2C385%20automated-10b981?style=flat-square)](#engineering-velocity)
[![License](https://img.shields.io/badge/license-Unlicense%20%2F%20GPL--2.0-2ea043?style=flat-square)](LICENSE)
[![Discord](https://img.shields.io/badge/community-Discord-5865F2?style=flat-square)](https://nfuaos.org/discord)

<br>

<a href="https://youtu.be/ZPqpgnPlBuI">
  <img src="docs/assets/launch-video.webp" alt="Watch the NFUA OS launch video on YouTube" width="92%">
</a>

</div>

> [!IMPORTANT]
> **NFUA OS 26.04 Beta 11.0** (`v26.04-beta11.0`) polishes first-run setup, graphics driver management, safe testing, and day-to-day responsiveness across all 93 apps ([read the Beta 11.0 Patch Notes](https://nfuaos.org/patches#beta-11.0)):
> - **Uncomposited G² Liquid Glass:** Frosted window titlebars and all 7 taskbar/network flyouts on Modern G² Glass with **NFUA Obsidian** as the default look — `0` idle wakeups, `0.00 ns` game tax, and zero compositor.
> - **Redesigned First-Run Welcome ("Look &amp; Style"):** Balanced `16:10` theme &amp; appearance cards, live-rendered artwork for all 5 signature wallpapers (Crimson Chevron, Aurora Borealis, Twilight Comets, Midnight Rain, Sakura Night), and clean open-source font antialiasing enabled by default on fresh installs.
> - **1-Click Graphics Drivers Switcher:** Clean single-card branch picker in **Settings → System → Graphics Drivers** for Open-Kernel NVIDIA, Pre-1600 Proprietary NVIDIA, Secure Boot 595 fallback, and Mesa/AMD/Intel — plus 1-click rollback.
> - **1-Click Disposable Btrfs Sandbox Boot:** Test risky updates or tweaks inside a disposable Btrfs snapshot from **NFUA Restore** — reboot back clean or promote your changes in 1 click.
> - **Live Window Corner Roundness Slider:** Smooth `G²` corner roundness control (`0–24 px`) in Settings, updating open windows live.
> - **Game Mode Background Freezer &amp; Task Manager Process Tree:** Optional opt-in `cgroup v2` background freezer during games (zero background CPU jitter) plus collapsible parent/child process tree folding in Task Manager.
> - **System-Wide Optical &amp; Scrollbar Polish (Waves 1–4):** Optical glyph centering, genuinely draggable interactive scrollbars across 30+ built-in apps, narrow-window overflow fixes, and full `100%–200%` HiDPI scaling fixes.
> - **1-click upgrade on any existing install:** Open **Settings → Updates** or run `sudo apt update && sudo apt full-upgrade`.
>
> Found a bug or hardware quirk? [Open an issue](https://github.com/nfuaos/nfua-os/issues/new/choose) or stop by [Discord](https://nfuaos.org/discord).

<table>
  <tr>
    <td width="50%" valign="top">
      <img src="docs/assets/beta11-glass-titlebar.webp" alt="NFUA OS Beta 11.0 Uncomposited G2 Liquid Glass frosted window titlebars and NFUA Obsidian default at 4K 200% HiDPI" width="100%">
      <br>
      <sub><strong>Uncomposited G² Liquid Glass Titlebars (Beta 11.0)</strong> — Frosted window titlebars, NFUA Obsidian default, <code>0</code> idle wakeups, and <code>0.00 ns</code> game tax with zero compositor.</sub>
    </td>
    <td width="50%" valign="top">
      <img src="docs/assets/beta11-glass-flyout.webp" alt="NFUA OS Beta 11.0 Uncomposited G2 Liquid Glass network flyout at 200% HiDPI" width="100%">
      <br>
      <sub><strong>G² Liquid Glass Taskbar &amp; Network Flyouts (Beta 11.0)</strong> — All 7 taskbar and network flyouts unified on Modern G² Glass with zero compositor overhead.</sub>
    </td>
  </tr>
</table>

<table>
  <tr>
    <td width="50%" valign="top">
      <img src="docs/assets/beta11-welcome-look.webp" alt="NFUA OS Beta 11.0 Welcome Look and Style screen with 16:10 cards and live wallpaper artwork at 4K 200% HiDPI" width="100%">
      <br>
      <sub><strong>Redesigned Welcome ("Look &amp; Style") (Beta 11.0)</strong> — Balanced 16:10 appearance cards, live-rendered signature wallpaper artwork, and open-source font antialiasing on fresh installs.</sub>
    </td>
    <td width="50%" valign="top">
      <img src="docs/assets/beta11-gpu-drivers.webp" alt="NFUA OS Beta 11.0 Settings System Graphics Drivers single-card branch switcher at 200% HiDPI" width="100%">
      <br>
      <sub><strong>1-Click Graphics Drivers Switcher (Beta 11.0)</strong> — Switch Open-Kernel NVIDIA, Pre-1600 Proprietary NVIDIA, Secure Boot 595 fallback, or Mesa/AMD/Intel in one place with 1-click rollback.</sub>
    </td>
  </tr>
</table>

<table>
  <tr>
    <td width="50%" valign="top">
      <img src="docs/assets/beta10-glass-startmenu.webp" alt="NFUA OS Modern Soft Native Glass Start Menu and Translucent Taskbar over 4K wallpaper" width="100%">
      <br>
      <sub><strong>Native Glass Start Menu &amp; Translucent Taskbar</strong> — Real-time uncomposited blurred backdrop glass, continuous <code>G²</code> corners, and crisp 4K 200% icons with zero compositor lag.</sub>
    </td>
    <td width="50%" valign="top">
      <img src="docs/assets/beta10-photoviewer-annotate.webp" alt="NFUA Photo Viewer Highlight and Sketch Annotation Toolbar with live strokes at 4K 200% HiDPI" width="100%">
      <br>
      <sub><strong>PhotoViewer Highlight &amp; Sketch Toolbar</strong> — Highlighter, Pen, Arrow, Box, Eraser, color swatches, per-slide persistence, and atomic save overwrite.</sub>
    </td>
  </tr>
</table>

<a id="engineering-velocity"></a>

## Engineering Velocity — 1,691 Commits &amp; 1.95M LOC in 15 Days

Public releases are mirrored as clean sanitized snapshots alongside live workspace telemetry:

<p align="center">
  <img src="docs/assets/dev-velocity.svg" alt="NFUA OS Engineering Velocity: 1,691 commits in 15 days, 1.95M lines of code, 7,385 automated tests, 22 public releases" width="100%">
</p>

---

## Real-Hardware Benchmarks (Up to 10× Faster, 2.5×–44× Less RAM)

The window manager, display manager, desktop shell, OS installer, and built-in apps are native Rust binaries rendered directly into shared-memory buffers (`0.00` idle wakeups/s) — no GNOME, KDE, Xfce, Qt, GTK, or Electron.

<p align="center">
  <img src="docs/assets/beta20-ram-before-after.webp" alt="Real 4 GB laptop running 16 apps open simultaneously: Beta 1.3 Python 1.6 GB (44%) vs native shell 0.8 GB (22%)" width="100%">
  <br>
  <sub><strong>Same 2012 4 GB laptop, exact same 16 open apps + Task Manager:</strong> Beta 1.3 (Python/Qt) used <code>1.6 / 3.7 GB (44%)</code> vs. the native shell using <code>0.8 / 3.7 GB (22%)</code> with <code>0 B</code> swap — <strong>157.9 MB True PSS for all 38 desktop processes combined (~4.9 MB/app)</strong>.</sub>
</p>

| Machine | Metric | Beta 1.3 (Python/Qt) | Beta 2.0–11.0 (Native) | Improvement |
| :--- | :--- | ---: | ---: | ---: |
| **4 GB RAM Laptop (1366×768)** | Idle OS RAM (in-use / `free -m`) | `1,703 MB` (`44.8%`) | **`416 MB` in-use · `~610 MB` `free -m`** | **−1,093 MB (`2.79×` less)** |
| | Idle Shell Only (23 daemons) | — | **`79.5 MB` True PSS** (`0` Python) | **`desktop` 7.1 MB · `taskbar` 6.5 MB · `startmenu` 4.8 MB** |
| | **16 Apps Open + Task Manager** | `1.6 / 3.7 GB` (`44%`) · Committed `4.1 GB` | **`0.8 / 3.7 GB` (`22%`)** · Committed `1.9 GB` | **`2×` less RAM, `0 B` swap** |
| **16 GB Thin-and-Light Laptop** | Idle total OS RAM (`free -m`) | `2,922 MB` | **`1,408 MB`** | **−1,514 MB (`2.08×` less)** |
| | Shell Sum RSS | `1,632.4 MB` (`23` Python procs) | **`403.0 MB`** (`0` NFUA Python) | **`4.05×` less RSS (`105.5 MB` True PSS)** |
| | Hidden Start Menu / Clipboard | `110.2 MB` / `101.6 MB` RSS | **`5.3 MB` / `2.3 MB` PSS** | **`20.8×` / `44×` smaller** |
| **16 GB Desktop Box (1080p)** | Shell Only True PSS | `661.3 MB` | **`114.3 MB`** (`0` NFUA Python) | **`5.8×` less True PSS** |
| **App Startup Latency** | Cold-open shell applets &amp; tools | ~250–600 ms (Python/Qt import) | **~15–60 ms (native ELF)** | **Up to `10×` faster** |

---

## Desktop Showcase (200% Pixel-Perfect Lossless Captures)

<table>
  <tr>
    <td width="50%" valign="top">
      <img src="docs/assets/beta90-hud-style.webp" alt="NFUA HUD v4.1 Layout and Style showing Classic Multi theme, Smooth/Sharp 4K HUD text toggle, and live ECG frametime graph" width="100%">
      <br>
      <sub><strong>NFUA HUD v4.1 &amp; Vulkan Capture</strong> — Live 1:1 preview, 0-anchored flatline ECG frametime graph, 6 themes, and built-in <code>Alt+Z</code> GPU Instant Replay.</sub>
    </td>
    <td width="50%" valign="top">
      <img src="docs/assets/nfua-install.webp" alt="NFUA App Installer with 1-click Steam and Epic Games Store Fortnite Linux Beta" width="100%">
      <br>
      <sub><strong>App Installer (Day 1 Fortnite Ready)</strong> — 1-click official native Linux <strong>Epic Games Store (Fortnite Linux Beta)</strong>, Steam, GE-Proton, OBS Studio, Lutris, Heroic &amp; Flathub.</sub>
    </td>
  </tr>
  <tr>
    <td width="50%" valign="top">
      <img src="docs/assets/nfua-settings.webp" alt="NFUA Settings Performance page with CPU Mitigations and ZRAM controls" width="100%">
      <br>
      <sub><strong>Settings &amp; Hardware Control</strong> — GPU/CPU power tuning, 4K display modes with <code>No DSC</code> indicator, 15-control visual performance options, font smoothing, and ZRAM controls.</sub>
    </td>
    <td width="50%" valign="top">
      <img src="docs/assets/beta90-taskmgr-memory.webp" alt="Native Task Manager Performance Memory tab with inline Free RAM and Trim Idle Apps buttons" width="100%">
      <br>
      <sub><strong>Native Task Manager</strong> — Instant-open CPU, Memory, GPU &amp; Disk graphs, inline <code>Free RAM</code> &amp; <code>Trim Idle Apps...</code> controls, and double-click Summary view.</sub>
    </td>
  </tr>
  <tr>
    <td width="50%" valign="top">
      <img src="docs/assets/nfua-bench.webp" alt="NFUA-IDX v3.0 Hardware Benchmark and ELO rating card" width="100%">
      <br>
      <sub><strong>NFUA-IDX v3.0 Benchmark</strong> — Offline 6-channel hardware benchmark with Flex Card export and an opt-in <a href="https://nfuaos.org/leaderboard">community leaderboard</a>.</sub>
    </td>
    <td width="50%" valign="top">
      <img src="docs/assets/shot-desktop-full.webp" alt="Full NFUA OS dark-mode desktop running Steam and built-in tools" width="100%">
      <br>
      <sub><strong>Full NFUA OS Desktop</strong> — Zero-compositor desktop running Steam + Dota 2 alongside File Explorer, Task Manager, Device Manager, Start Menu, and Registry Editor.</sub>
    </td>
  </tr>
</table>

---

## Why NFUA OS?

- **Real zero-compositor fullscreen:** Games page-flip straight to the GPU with minimal input latency, proper borderless stacking, direct scanout, and raw `8,000–10,000 Hz+` mouse polling — while Native Glass suspends automatically in fullscreen.
- **Native Glass &amp; Dual-DPI:** Opt-in uncomposited blurred glass with continuous `G²` corners, live per-monitor Dual-DPI across 30+ apps, sharp Classic or Modern Soft layouts, and [nfuaos.org/themes](https://nfuaos.org/themes).
- **~30-second built-in installer:** A `1.37 MB` native installer launches in ~50 ms and handles Btrfs (with atomic rollback), Ext4, LUKS2 + Argon2id, UEFI + Secure Boot + Legacy BIOS, and live HiDPI scaling — no Calamares or Qt6.
- **4K 160 Hz+ Live Wallpapers (`0%` CPU in games):** Procedural Northern Lights, Midnight Rain, Sakura Night, Twilight Comets, Morphing Polyhedra, and `.mp4` loops with 8 color palettes, 360° hue shift, and automatic pause while gaming.
- **111 languages everywhere:** Built-in GUI apps ship with live locale switching across 111 languages and offline language packs.
- **Built for real laptops too:** Audited on an LG Gram 14 and a 4 GB HP Pavilion 15 — battery charge-limit persistence across 5 hardware backends, RTD3 dGPU idle, vendor fan profiles, Intel/AMD RAPL power unlock, fractional HiDPI, and working Fn keys.
- **Hardened defaults, zero nagging:** Native kernel `nftables` firewall ON by default, `nfua-cap` Landlock + seccomp confinement, hardened SSH, LLMNR off, zero telemetry, zero forced reboots, and manual 1-click signed updates with Btrfs restore points.

---

## Two Signed ISO Editions (Beta 11.0 + 1-Click Signed OTA)

Both ISOs are hosted on **`dl.nfuaos.org/beta11.0`** and **[nfuaos.org](https://nfuaos.org/#download)** with matching GPG signatures &amp; checksums on **[GitHub Releases (`v26.04-beta11.0`)](https://github.com/nfuaos/nfua-os/releases/tag/v26.04-beta11.0)**. Existing installs upgrade in 1 click via **Settings → Updates** or `sudo apt update && sudo apt full-upgrade` (`dl.nfuaos.org/apt-rust`):

| Edition | Filename &amp; Download | Size | SHA-256 | Best For |
| :--- | :--- | :---: | :--- | :--- |
| **NVIDIA Edition** | `nfua-os-nvidia-26.04-beta11.0-amd64.iso`<br>[Direct Download (R2 CDN)](https://dl.nfuaos.org/beta11.0/nfua-os-nvidia-26.04-beta11.0-amd64.iso) · [SHA256 &amp; GPG](https://github.com/nfuaos/nfua-os/releases/tag/v26.04-beta11.0) | `2.04 GB (1.90 GiB)` | `8c5aab3399d28778900c8f05b0c4b0cb0b77728792bea8bb3cb00968c3767cc8` | NVIDIA GTX 16 / RTX 20–50 — `7.3.8-nfua4` kernel + prebuilt MOK-signed `nvidia-595-open` modules + Canonical-signed `7.0.0-48-generic` Secure Boot auto-fallback, 1-click Graphics Drivers switcher, disposable Btrfs sandbox boot, live `G²` corner roundness, and `NFUA HUD v4.1 & Capture` |
| **AMD &amp; Intel Edition** | `nfua-os-26.04-beta11.0-amd64.iso`<br>[Direct Download (R2 CDN)](https://dl.nfuaos.org/beta11.0/nfua-os-26.04-beta11.0-amd64.iso) · [SHA256 &amp; GPG](https://github.com/nfuaos/nfua-os/releases/tag/v26.04-beta11.0) | `1.69 GB (1.57 GiB)` | `4cb0e26a61976ca9d28c91a5db0041afb9b0c4f44eb6fc2132c171b334f94480` | AMD Radeon, Intel Iris Xe / Arc, GTX 10 &amp; older GPUs, laptops, and VMs — `7.3.8-nfua4` + Secure Boot auto-fallback, open-source Mesa / Vulkan, redesigned Welcome, disposable Btrfs sandbox boot, live `G²` corner roundness, and `NFUA HUD v4.1 & Capture` |

---

## Game &amp; Anti-Cheat Compatibility

| Category | Status | Notes |
| :--- | :---: | :--- |
| **Epic Games Store &amp; Fortnite Linux Beta (EAC Linux v2)** | ✅ | 1-click install inside **App Installer → Gaming** (official native Linux `.deb` from Epic Games). Enable **UEFI Secure Boot** in BIOS — Canonical-signed Ubuntu 26.04 kernels, `shim-signed`, and signed NVIDIA open modules are included out of the box. |
| **EAC &amp; BattlEye Proton Titles** | ✅ | Titles with Linux/Proton anti-cheat enabled (Elden Ring, DayZ, Arma, Halo MCC, etc.) run cleanly via Steam + Proton / GE-Proton. |
| **Native Linux &amp; Valve Games** | ✅ | Dota 2, Counter-Strike 2, Team Fortress 2, and native Vulkan titles work out of the box. |
| **Steam + Proton &amp; Non-Steam Launchers** | ✅ | Overwatch, Cyberpunk 2077, Baldur's Gate 3, Lutris, Heroic, Prism Launcher, and thousands of PC games. |
| **Streaming &amp; Capture** | ✅ | OBS Studio + pre-installed `linux-gamecapture` for direct zero-copy Vulkan/OpenGL capture across Steam Pressure Vessel / Proton containers, plus built-in `nfua-capture-d` Instant Replay. |
| **Proprietary Kernel Anti-Cheat Games** | ❌ | Games whose publishers ship kernel-only anti-cheat drivers that explicitly block Linux. |

Tested a game, anti-cheat title, or GPU setup? Share it in [Issues](https://github.com/nfuaos/nfua-os/issues/new/choose) or [Discord](https://nfuaos.org/discord).

---

## How NFUA OS Compares

Checked December 2026. If anything below goes out of date, [open an issue](https://github.com/nfuaos/nfua-os/issues) and we'll update it.

| | **NFUA OS (Beta 11.0)** | **CachyOS** | **Bazzite** | **Linux Mint** |
| :--- | :--- | :--- | :--- | :--- |
| **Base** | Ubuntu 26.04 LTS | Arch (rolling) | Fedora Atomic (immutable) | Ubuntu LTS |
| **Display Stack** | Custom zero-compositor native display stack + Native Glass &amp; Dual-DPI | KDE / GNOME | KDE / GNOME | Cinnamon / Xfce / MATE |
| **Idle RAM (4 GB Laptop)** | **`0.4 GB` in-use** (`~462 MB` on 2 GB VM, `0.8 GB` w/ 16 apps) | ~1.2–1.6 GB | ~1.5–2.0 GB | ~0.9–1.2 GB |
| **Desktop &amp; Apps** | ~30s native installer, 93 app crates (incl. Latency Probe v1.1, HUD v4.1 &amp; Capture, NFUA Remote, PhotoViewer Annotations), 111 languages, 2,000 FPS live wallpapers | Upstream DE + gaming tweaks | Steam Deck / console-first | Classic Linux desktop |
| **Gaming &amp; Anti-Cheat** | Custom `7.3.8-nfua4` kernel (Clang 21 ThinLTO + Secure Boot auto-fallback), Silicon Link `nfua-sched`, built-in `NFUA HUD v4.1 & Capture`, 10,000 Hz+ pipeline, 1-click Steam &amp; Epic/Fortnite Beta | Custom kernels &amp; schedulers | Gamescope session, pre-tuned Steam | General purpose (manual setup) |
| **Security &amp; Sandboxing** | `nfua-cap` Landlock + seccomp, native kernel `nftables` ON by default, capability-split `nfua-helperd` | Standard Arch defaults | Immutable root + SELinux | UFW opt-in |
| **Built-in Benchmarks** | **NFUA-IDX v3.0** + **NFUA Latency Probe v1.1** ([nfuaos.org/probe](https://nfuaos.org/probe)) | None built-in | None built-in | None built-in |

---

## Architecture &amp; What's Inside (103 Workspace Crates)

The full desktop workspace lives in `apps/` (93 app crates) and `crates/` (10 shared libraries), synced cleanly with our dedicated desktop repository [`nfuaos/nfua-shell-rs`](https://github.com/nfuaos/nfua-shell-rs) (zero Xfce, zero LightDM, zero UFW, zero Qt6/GTK3, zero Electron, zero NFUA Python files on the ISO).

| Component | Binary / Path | Role |
| :--- | :--- | :--- |
| **Window Manager** | `nfua-wm` (`1.9 MB`) | Zero-compositor direct-scanout window manager with continuous `G²` Modern corners, snapping, and automatic fullscreen glass suspend |
| **Display Manager** | `nfua-dm` + `nfua-greeter` | Native display manager and login greeter (replaces LightDM) |
| **Session Supervisor** | `nfua-sessiond` (`1.0 MB`) | Single-loop desktop session supervisor, XSETTINGS manager &amp; fullscreen-proof global hotkeys |
| **Root Privilege Daemon** | `nfua-helperd` (`2.6 MB`) | Per-service capability-split Polkit D-Bus helper + direct kernel `nftables` firewall |
| **Capability Sandbox** | `crates/nfua-cap` | Native Linux Landlock (ABI v1–v11), seccomp-bpf, capability dropping &amp; `SO_PEERPIDFD` confinement |
| **Gaming Scheduler** | `nfua-sched` + `crates/nfua-bpf` | Silicon Link v1 `sched_ext` scheduler with strict VIP game threads, bounded lock immunity &amp; GPU IRQ CCD0 pinning |
| **OS Installer** | `nfua-setup` (`1.37 MB`) | Native 6-step HiDPI installer (Btrfs, Ext4, LUKS2, Secure Boot, ~30s install) |
| **Desktop &amp; 89 Shell Apps** | `/usr/lib/nfua-os/nfua-shell-bin` + `/usr/bin/nfua-remote` | Single LTO multi-call binary powering the desktop shell and built-in apps, paired with native NFUA Remote LAN &amp; Phone QR streaming |
| **Distro Packages** | `packages/` | `linux-gamecapture`, `nfua-backgrounds`, `nfua-boot-splash`, `nfua-cursors`, `nfua-live`, `nfua-release`, `nfua-keyring`, `nfua-os-desktop`, `nfua-os-nvidia`, `nfua-setup` |

---

## System Requirements

| | Minimum | Recommended |
| :--- | :--- | :--- |
| **CPU** | 64-bit Intel or AMD (x86_64) | Modern 6+ core Intel Core or AMD Ryzen |
| **RAM** | 4 GB *(idles at 0.4 GB in-use / ~0.6 GB `free -m`, 0.8 GB w/ 16 apps)* | 16 GB+ |
| **Storage** | 25 GB free disk space | 64 GB+ NVMe / SATA SSD |
| **GPU** | OpenGL 3.3 / Vulkan-capable GPU | NVIDIA GTX 16 / RTX 20–50 (NVIDIA ISO) or AMD Radeon / Intel Arc (Standard ISO) |
| **Firmware** | UEFI or Legacy BIOS | **UEFI + Secure Boot ON** *(supported out of the box on both editions — required for Fortnite EAC Linux v2)* |

---

## Download, Verify &amp; Flash USB

### 1. Download &amp; Verify GPG + SHA-256

Download `SHA256SUMS`, `SHA256SUMS.asc`, and `NFUA-RELEASE-KEY.asc` from [`release/`](release/), the [GitHub Release `v26.04-beta11.0`](https://github.com/nfuaos/nfua-os/releases/tag/v26.04-beta11.0), or `https://dl.nfuaos.org/beta11.0/`:

```bash
curl -LO https://dl.nfuaos.org/beta11.0/NFUA-RELEASE-KEY.asc
curl -LO https://dl.nfuaos.org/beta11.0/SHA256SUMS
curl -LO https://dl.nfuaos.org/beta11.0/SHA256SUMS.asc
gpg --import NFUA-RELEASE-KEY.asc
# Expected offline primary key fingerprint:
# DEF0 17D6 768B 0C7F 5D27 7037 815B 6BD8 8CD3 15D2
gpg --verify SHA256SUMS.asc SHA256SUMS
sha256sum -c --ignore-missing SHA256SUMS
```

### 2. Write to a USB Drive (4 GB+ stick)

- **Ventoy** (recommended — just drop the `.iso` file onto your Ventoy USB)
- **Rufus** or **balenaEtcher** on another PC
- **Linux CLI** (replace `/dev/sdX` with your USB device):
  ```bash
  sudo dd if=nfua-os-nvidia-26.04-beta11.0-amd64.iso of=/dev/sdX bs=4M status=progress oflag=sync
  ```

Updates are always **manual** — NFUA OS never silently reboots or forces background upgrades while you play.

---

## Contributing, Security &amp; Licensing

- **Desktop Shell Source:** [`nfuaos/nfua-shell-rs`](https://github.com/nfuaos/nfua-shell-rs)
- **Bugs &amp; Hardware Reports:** [Open an issue](https://github.com/nfuaos/nfua-os/issues/new/choose)
- **Community &amp; Support:** [Join the NFUA OS Discord](https://nfuaos.org/discord)
- **Security Vulnerabilities:** Please **do not** open a public issue — see [`SECURITY.md`](SECURITY.md) for private disclosure via [GitHub Security Advisories](https://github.com/nfuaos/nfua-os/security/advisories/new)
- **Licensing:** All original NFUA OS code is dedicated to the public domain under **The Unlicense** ([`LICENSE`](LICENSE)); original artwork is **CC0 1.0**; `linux-gamecapture` is **GPL-2.0-or-later**; matching third-party GPL/LGPL source offers are archived in [`release/GPL-SOURCE-OFFER.txt`](release/GPL-SOURCE-OFFER.txt).

---

<sub><strong>Disclaimer:</strong> NFUA OS is an independent open-source project built on Ubuntu 26.04 LTS and is not affiliated with, endorsed by, or sponsored by Canonical Ltd., Valve Corporation, Epic Games, Inc., NVIDIA Corporation, or Mozilla Corporation. Ubuntu, Steam, Proton, Epic Games, Fortnite, NVIDIA, GeForce, Firefox, and all other product names and trademarks are the property of their respective owners.</sub>
