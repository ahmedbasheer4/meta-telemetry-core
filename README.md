# meta-telemetry-core

Custom **Yocto Project 5.0 LTS (`scarthgap`)** layer demonstrating side-by-side **Modern C++** and **Rust** userspace system telemetry and boot-health tooling, cross-compiled and verified on `aarch64` (`qemuarm64` / Cortex-A57).

---

## Layer Layout

```text
meta-telemetry-core/
├── conf/
│   └── layer.conf
└── recipes-telemetry/
    ├── sys-telemetry-cli/          # C++ lightweight /proc telemetry reporter
    │   └── files/
    └── boot-watchdog-check/        # Rust boot-margin & thermal health evaluator
        ├── boot-watchdog-check_0.1.0.bb
        └── files/
            ├── Cargo.toml          # edition = "2021", rust-version = "1.75"
            ├── Cargo.lock          # lockfile format v3 for offline --frozen builds
            └── src/
                ├── lib.rs          # Core evaluation logic + unit tests
                └── main.rs         # Target CLI entrypoint
```

---

## Packaged Components & Target Footprint

Measurements below were captured on `qemuarm64` (`Linux 6.6.162-yocto-standard`, Poky `5.0.22`, `GCC 13.5.0`, `rustc 1.75.0`) using default release build settings; actual binary sizes vary depending on optimization, LTO, and symbol-stripping flags.

| Package (Recipe) | Target Binary | Language / Class | ELF Size (`aarch64`) | Linking Profile | Role |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `sys-telemetry-cli` | `/usr/bin/sys-telemetry-cli` | C++ | `66.1 KB` | Dynamic (`libstdc++.so.6`, `libc.so.6`) | Reads `/proc/uptime` & `/proc/meminfo` with `--json` output |
| `boot-watchdog-check` | `/usr/bin/boot_watchdog_check` | Rust (`inherit cargo`) | `386.1 KB` | Static Rust `libstd` + dynamic `libc` / `libgcc_s` | Evaluates boot-time margin & thermal thresholds (`OK`, `SLOW_BOOT`, `THERMAL_WARN`, `TEMP_CRITICAL`) |

---

## Yocto + Rust Integration Notes (`scarthgap`)

1. **Toolchain & MSRV Alignment (`Cargo 1.75.0`):**
   Recent host `rustup` toolchains default to `edition = "2024"` and `Cargo.lock` v4, while Poky `scarthgap` ships `rustc` / `cargo-native` `1.75.0` and compiles offline via `cargo build --frozen`. To keep host workflows (`cargo test`, `cargo clippy --all-targets -- -D warnings`) compatible with BitBake:
   - Pin `edition = "2021"` and `rust-version = "1.75"` in `Cargo.toml`.
   - Maintain `Cargo.lock` at `version = 3`.
   - When adding external `crates.io` dependencies, run `bitbake -c update_crates boot-watchdog-check` so BitBake fetches and checksum-verifies `crate://` archives during `do_fetch` rather than accessing the network during `do_compile`.

2. **Flash Footprint Tuning for Rust on Embedded Linux:**
   Because `rustc` statically links `libstd` (including unwinding and formatting routines) by default, standalone Rust ELFs typically occupy more disk space than dynamically linked C++ equivalents. For flash-constrained root filesystems, add size-oriented release flags in `Cargo.toml`:
   ```toml
   [profile.release]
   opt-level = "z"
   lto = true
   codegen-units = 1
   panic = "abort"
   ```

3. **Workstation Disk Management:**
   Building `rust-llvm-native`, `rust-native`, and `libstd-rs` from source requires substantial temporary disk space in `tmp/work`. Enabling `INHERIT += "rm_work"` in `conf/local.conf` reclaims intermediate build directories once artifacts are populated into `sstate-cache`.

---

## Quick Start (`qemuarm64`)

### 1. Register the Layer
```bash
source buildtools/environment-setup-*
source sources/poky/oe-init-build-env build-qemuarm64
bitbake-layers add-layer ../sources/meta-telemetry-core
```

### 2. Configure `conf/local.conf`
```bitbake
MACHINE = "qemuarm64"
INHERIT += "rm_work"
IMAGE_INSTALL:append = " sys-telemetry-cli boot-watchdog-check"
```

### 3. Build & Boot
```bash
bitbake core-image-minimal
runqemu qemuarm64 nographic
```

### 4. Verify on Target
```text
root@qemuarm64:~# uname -m
aarch64
root@qemuarm64:~# /usr/bin/boot_watchdog_check
Target boot: 3450 ms (limit: 5000 ms) | Temp: 61.2 C -> Status code: 0
root@qemuarm64:~# /usr/bin/sys-telemetry-cli --json
{"uptime_sec":37.76,"mem_total_kb":232852,"mem_available_kb":168116}
```

---

## Roadmap
- [x] Minimal `aarch64` (`qemuarm64`) baseline image (`systemd` + `core-image-minimal`)
- [x] C++ userspace telemetry CLI (`sys-telemetry-cli`)
- [x] Rust boot & thermal health evaluator (`boot-watchdog-check` via `inherit cargo`)
- [x] Native `systemd` service integration (`inherit systemd`) & `.bbappend` configuration for automated boot-time checks
- [ ] Rust `[profile.release]` binary size reduction benchmarks on `aarch64`
