# Security Policy

## Reporting a Vulnerability

Please **do not** report security vulnerabilities in public GitHub issues, pull requests, or Discord channels.

Instead, report them privately through GitHub's encrypted vulnerability reporting channel:

1. **GitHub Private Security Advisories (required):**
   [Report a vulnerability privately](https://github.com/nfuaos/nfua-os/security/advisories/new)

### What to include
- Affected component or package (e.g. a Polkit/D-Bus helper, shell app, `nfua-cap`, `nfua-setup`, or `nfuaos.org` / `dl.nfuaos.org`)
- NFUA OS version and ISO edition (Standard or NVIDIA)
- Exact reproduction steps or proof-of-concept
- Potential impact and any suggested remediation

We will acknowledge reports promptly, keep you updated while a fix is prepared, and credit you in the release notes if you would like to be named.

---

## Security Scope

### In scope (NFUA OS maintained)
- All 103 Rust workspace crates under [`apps/`](apps/) (93 apps) and [`crates/`](crates/) (10 shared libraries, including `nfua-cap`) and first-party distro packages under [`packages/`](packages/)
- Privileged D-Bus / Polkit helpers (`nfua-helperd`, `io.github.nfuaos.*`) and their PolicyKit policy files
- ISO build pipeline, live environment, display manager (`nfua-dm`), and native OS installer (`nfua-setup`)
- Official APT repository signing and distribution (`https://dl.nfuaos.org/apt-rust`)
- `nfuaos.org` website, Community Themes Hub (`nfuaos.org/themes`), and NFUA-IDX leaderboard backend

### Out of scope (upstream components)
- Unmodified upstream packages from **Ubuntu 26.04 LTS**, **Debian**, **Mozilla Firefox**, **Flathub**, **Steam/Proton**, or **NVIDIA** driver components. Please report vulnerabilities in unmodified upstream software directly to the respective upstream security teams (you are still welcome to notify us if NFUA OS's default configuration exposes or amplifies an upstream issue).

---

## Release Signing & Integrity

All official NFUA OS ISOs and APT repository metadata are signed using a dedicated release signing subkey backed by an offline primary GPG key:

- **Primary Key Fingerprint:** `DEF0 17D6 768B 0C7F 5D27 7037 815B 6BD8 8CD3 15D2`
- **Public Key:** [`release/NFUA-RELEASE-KEY.asc`](release/NFUA-RELEASE-KEY.asc)
- **APT Origin Pinning:** Installed systems verify packages against the NFUA OS release keyring (`nfua-keyring`) with explicit APT origin pinning.

---

## Built-In Security Model (Hardened through Beta 11.0)

NFUA OS 26.04 Beta 11.0 ships with defense-in-depth hardening across all **103 Rust crates**, zero personal build-path leaks in release binaries, and an automated offline security baseline (`scripts/security-gate.sh` + `nfua-syscheck --security-baseline --json`):

- **Capability confinement (`nfua-cap`):** Native Linux Landlock (ABI v1–v11), seccomp-bpf syscall filters, capability dropping, `SO_PEERPIDFD` peer verification, and fail-closed manifests.
- **Native kernel `nftables` firewall enabled by default:** Fresh installs boot with a direct kernel `nftables` firewall managed by `nfua-helperd` using a **default-deny incoming** policy and explicit allow rules — no `ufw` or Python firewall layer.
- **Per-service ambient capability splitting (`nfua-helperd`):** Root D-Bus helpers drop ambient capabilities down to the minimum set required per service before bus registration, stream SHA-256 verification in 64 KiB chunks, and enforce dumpable/core limits with zeroized secrets (`SecretString`).
- **Hardened SSH defaults (`10-nfua-hardening.conf`) &amp; LLMNR off:** Key-only authentication on WAN interfaces (LAN password fallback) when SSH is enabled, and Link-Local Multicast Name Resolution disabled in `systemd-resolved`.
- **Full-disk encryption &amp; atomic Btrfs rollback:** `nfua-setup` provisions **LUKS2** encryption with a separate unencrypted `/boot` partition and **Argon2id** key derivation, paired with atomic `RENAME_EXCHANGE` Btrfs snapshot rollback in `nfua-restore`.
- **Polkit, Lockscreen, Network &amp; PhoneLink hardening:** Administrative apps run unprivileged and authenticate root actions via PolicyKit with input-grab and arming guards; `nfua-lockscreen` verifies D-Bus caller credentials and fails closed; `nfua-network-agent` validates NetworkManager D-Bus sender/UID and blocks ungrabbed secret typing; `nfua-phonelink` enforces per-IP/idle/TLS/payload caps and fail-closed certificate pinning.
- **Safe desktop execution &amp; portal boundaries:** Untrusted `.desktop` launchers require explicit confirmation; `OpenURI` enforces FD-only/exec-confirm checks; `nfua-terminal` and `nfua-commander` enforce escape-sequence and URI guards; `nfua-archive` extracts inside a sandboxed `nfua-arcworker` process.
- **Zero telemetry &amp; manual updates:** NFUA OS collects no background diagnostics, analytics, or hardware fingerprints; benchmark and Latency Probe submissions are strictly opt-in, and system updates are always manual and user-initiated.
