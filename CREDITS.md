# Credits & Attributions

NFUA OS is an independent open-source distribution built on top of decades of free software. Every first-party asset and third-party dependency keeps its own license and attribution below.

---

## First-Party Code & Artwork

| Component | Author | License | Notes |
| :--- | :--- | :--- | :--- |
| Original NFUA OS desktop shell (`nfua-shell-rs`), window manager (`nfua-wm`), display manager (`nfua-dm` + `nfua-greeter`), OS installer (`nfua-setup`), session supervisor (`nfua-sessiond`), Polkit helpers (`nfua-helperd`), `nfua-sched`, `nfua-cap`, `nfua-hud`, `nfua-remote`, benchmark, and ISO builder | NFUA OS / NoobFromUA | [The Unlicense](LICENSE) | Public domain dedication unless a package's own `copyright` file specifies otherwise |
| NFUA OS logo, wallpapers (`packages/nfua-backgrounds`), boot splash (`packages/nfua-boot-splash`), and cursors (`packages/nfua-cursors`) | NFUA OS / NoobFromUA | [CC0 1.0 Universal](https://creativecommons.org/publicdomain/zero/1.0/) | Original NFUA OS artwork |
| NFUA-IDX v3.0 tier badges &amp; hardware channel illustrations (`apps/nfua-bench-rs`) | NFUA OS / NoobFromUA | [CC0 1.0 Universal](https://creativecommons.org/publicdomain/zero/1.0/) | Original NFUA OS artwork |

---

## Bundled Third-Party Code in This Repository

| Path | Upstream Project | Author / Copyright | License |
| :--- | :--- | :--- | :--- |
| `packages/linux-gamecapture` | [obs-vkcapture](https://github.com/nowrep/obs-vkcapture) | David Rosca (2021), NFUA OS modifications (2026) | **GPL-2.0-or-later** (see [`packages/linux-gamecapture/COPYING`](packages/linux-gamecapture/COPYING)) |

---

## Upstream Distribution, Desktop & Runtime Stack

The official NFUA OS ISOs assemble unmodified upstream packages from their respective repositories alongside the NFUA OS custom `7.3.8-nfua4` Linux kernel. Each upstream project retains its own license and trademarks:

| Project | Role in NFUA OS | License |
| :--- | :--- | :--- |
| **[Ubuntu 26.04 LTS](https://ubuntu.com)** &amp; **[Debian](https://www.debian.org)** | Base Linux distribution, system libraries, Secure Boot fallback kernel (`7.0.0-48-generic`), APT package management | Mixed open-source (GPL, LGPL, MIT, BSD, etc.) + Ubuntu `restricted` / `multiverse` firmware (`linux-firmware`, `intel-microcode`, `amd64-microcode`) |
| **[Linux Kernel](https://www.kernel.org)** (`7.3.8-nfua4` + `sched_ext`) | Custom Clang 21 ThinLTO kernel with `nfua-sched` BPF scheduler support | GPL-2.0 |
| **[Rust](https://www.rust-lang.org)** (`tiny-skia`, `resvg`, `zbus`, `freetype`) | Native desktop environment, window manager, display manager, session supervisor, capability sandbox, and OS installer — zero Xfce, zero Qt/KF6, zero GTK, zero Electron, zero NFUA Python runtime | MIT / Apache-2.0 |
| **[Btrfs (`btrfs-progs`)](https://btrfs.readthedocs.io)** | Filesystem snapshots, boot environments, and atomic restore points | GPL-2.0 |
| **[PipeWire](https://pipewire.org)** | Low-latency audio routing | MIT |
| **[Mozilla Firefox](https://www.mozilla.org/firefox/)** | Default web browser (installed from official `packages.mozilla.org` APT repository) | MPL-2.0 |
| **[Flathub](https://flathub.org)** &amp; **Flatpak** | Optional sandboxed desktop app store backend | LGPL-2.1 (Flatpak); individual apps keep their upstream licenses |
| **Free System Fonts** | Liberation, Carlito, Caladea, Cascadia Code, DejaVu, Noto Core/CJK/Emoji | SIL OFL-1.1 / Apache-2.0 / Bitstream Vera |
| **System Icon &amp; Cursor Fallbacks** | Adwaita Icon Theme, Breeze Cursor Theme, Arc Theme | LGPL-3.0 / CC-BY-SA-3.0 / GPL-3.0 |
| **NVIDIA Graphics Driver** *(NVIDIA Edition ISO only)* | `nvidia-driver-595-open` open kernel modules + NVIDIA userspace libraries | Open kernel modules: dual MIT/GPL-2.0; userspace components: proprietary NVIDIA Driver License (full text in [`release/NVIDIA-LICENSE.txt`](release/NVIDIA-LICENSE.txt)) |

---

## Corresponding Source Offer

Complete corresponding source archives for third-party copyleft (GPL/LGPL) packages redistributed on NFUA OS ISOs are hosted alongside each release. See [`release/GPL-SOURCE-OFFER.txt`](release/GPL-SOURCE-OFFER.txt) for direct download links and written source-offer terms.

---

## Trademark Disclaimer

NFUA OS is an independent open-source project and is **not** affiliated with, endorsed by, or sponsored by Canonical Ltd., Debian, Valve Corporation, Epic Games, Inc., NVIDIA Corporation, or Mozilla Corporation. All product names, logos, and trademarks belong to their respective owners.
