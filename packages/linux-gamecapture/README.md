# linux-gamecapture

Native Linux Game Capture plugin and always-on implicit Vulkan layer.

## Architecture

- **Tier 1 (Vulkan / Proton / DXVK / VKD3D):** `libVkLayer_gamecapture.so` loads as an always-on Khronos implicit Vulkan layer (`DISABLE_GAME_CAPTURE=1` disables it). It stays idle at zero GPU cost and zero render-thread syscalls until OBS activates capture over a Unix domain socket. OBS listens on both `$XDG_RUNTIME_DIR/gamecapture.sock` (mode `0600`) and the abstract socket `@linux-gamecapture-<uid>`; the layer tries the file first, then the abstract socket. Sandboxed games (bubblewrap game runtimes, Flatpak, Snap) mount a private `$XDG_RUNTIME_DIR` and never see the file, but they share the host network namespace, so the abstract socket reaches OBS, even when OBS starts after the game (the layer's background IPC thread retries every 2 s while disconnected). Both listeners and the client check `SO_PEERCRED` (same uid only).
- **Tier 2 (OpenGL / Legacy X11 fallback):** When a matched fullscreen, selected, or hotkey-captured X11 window has no Vulkan client attached, the OBS source seamlessly falls back to an internal private `xcomposite_input` source with no process injection (`ptrace` / `LD_PRELOAD` are never used).

## Building

```sh
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
cmake --build build
```

For a 32-bit layer-only build:

```sh
cmake -B build32 -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr -DBUILD_PLUGIN=OFF -DCMAKE_C_FLAGS="-m32"
cmake --build build32
```

## Installing & Uninstalling

```sh
python3 install.py --install
python3 install.py --status
python3 install.py --undo
```

## Configuration & Environment

- `DISABLE_GAME_CAPTURE=1` — disable the implicit Vulkan layer for a process.
- `GAME_CAPTURE_DEBUG=1` — print layer diagnostics to `stderr` (silent by default).
- `GAME_CAPTURE_NAME=<exe>` — override the reported executable name.
- `GC_ABSTRACT_SOCKET=<name>` — override the abstract socket name (both ends must agree). Without it the name is `linux-gamecapture-<uid>` when `XDG_RUNTIME_DIR` is `/run/user/<uid>` (or unset), otherwise `linux-gamecapture-<uid>-<hash of XDG_RUNTIME_DIR>`, so test runs with a temporary runtime dir never collide with a live OBS.
- `GC_TEST_NO_ABSTRACT=1` — disable the abstract socket (filesystem socket only).
- `$XDG_CONFIG_HOME/gamecapture/denylist.txt` (default `~/.config/gamecapture/denylist.txt`) — optional newline-separated list of process names skipped by the implicit layer (`#` starts a comment).

## Testing

```sh
bash tests/all.sh
```

## License

Licensed under the [GNU General Public License v2.0 or later](COPYING) (`GPL-2.0-or-later`).
