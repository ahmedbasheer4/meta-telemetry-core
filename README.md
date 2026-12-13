# meta-telemetry-core — Custom Yocto (Scarthgap) Embedded Telemetry Layer

A production-oriented **Yocto Project (`Poky 5.0.22 / Scarthgap`)** metadata layer providing lightweight C++17 system observability tooling for `aarch64` embedded Linux targets.

## Architecture & Layer Layout

    meta-telemetry-core/
    ├── conf/
    │   └── layer.conf                                      # Layer priority & scarthgap compatibility
    ├── recipes-sys-telemetry-cli/
    │   └── sys-telemetry-cli/
    │       ├── sys-telemetry-cli.bb                        # CMake cross-compilation recipe
    │       └── files/
    │           ├── CMakeLists.txt                          # C++17 build configuration
    │           └── src/main.cpp                            # /proc/uptime & /proc/meminfo collector
    └── README.md

## Verified Target Benchmarks (`qemuarm64`)

Built on native Linux `ext4` (`Poky 5.0.22`, `GCC 13.5.0`, `aarch64-poky-linux`) and verified under QEMU (`4x Cortex-A57`, `256 MiB RAM`):

| Metric | Measured Value | Notes |
| :--- | :--- | :--- |
| **Kernel Version** | `6.6.162-yocto-standard` | `#1 SMP PREEMPT aarch64` |
| **RootFS Mount (`ext4`)** | `3.16s` | `/dev/vda` mounted read-write |
| **Init Handoff (`/sbin/init`)** | `3.32s` | `systemd 255.22` starts at `4.13s` |
| **Userspace RAM Footprint** | `43.1 MiB` (`44,152 KiB`) | Full `systemd` + `dbus` + `journald` + `udev` |
| **Available RAM** | `164.2 MiB` (`168,140 KiB`) | Out of `228,244 KiB` post-kernel memory |

## Quickstart: Build & Run on `qemuarm64`

1. Initialize Yocto (`scarthgap`) environment & register layer:

       source sources/poky/oe-init-build-env build-qemuarm64
       bitbake-layers add-layer ../sources/meta-telemetry-core

2. Include `sys-telemetry-cli` in `conf/local.conf` and build:

       echo 'MACHINE = "qemuarm64"' >> conf/local.conf
       echo 'IMAGE_INSTALL:append = " sys-telemetry-cli"' >> conf/local.conf
       bitbake core-image-minimal

3. Boot target in QEMU (`nographic` serial console):

       runqemu qemuarm64 nographic slirp

4. Verify telemetry CLI on target (`login: root`):

       root@qemuarm64:~# sys-telemetry-cli
       Uptime: 155.02s | Available RAM: 168396 kB

       root@qemuarm64:~# sys-telemetry-cli --json
       {"uptime_sec":174,"mem_total_kb":232852,"mem_available_kb":168348}

## Production Engineering Notes

- **Disk Hygiene:** Use `INHERIT += "rm_work"` with `RM_WORK_EXCLUDE += "core-image-minimal sys-telemetry-cli"` in `conf/local.conf` to keep WSL2/CI storage lean without losing active build trees.
- **FHS Compliance:** Override `ROOT_HOME = "/root"` in custom distro configs when targeting `systemd` sandboxing (`ProtectHome=yes`).
