# Yocto Part 1 & BitBake Variables — Interview Notes & Traps

## Part 1 Traps Fixed
- Release: Use `scarthgap` 5.0 LTS (4-year support until April 2028), not EOL `zeus`.
- Override syntax (Honister 3.4+): Always use `:` (`IMAGE_INSTALL:append = " usbutils"` with leading space).
- Flashing: Never pass `.wic.xz` directly to `dd`; decompress first or pipe via `xzcat`.
- Naming: Recipe separator is `_` (`dhcp_4.4.1.bb`); ARM32 kernel is typically `zImage`.
- RPi 3 vs RPi 4: Pi 3 uses `bootcode.bin` on SD; Pi 4 uses SPI EEPROM (`rpi-eeprom-config`) + matched `start4.elf`/`fixup4.dat` + `uart_2ndstage=1`.

## Key Interview Questions (11)
### Part 1
1. Yocto vs OpenEmbedded vs Poky & why `meta-yocto-bsp` is evaluation-only.
2. `BB_NUMBER_THREADS` vs `PARALLEL_MAKE` + `rm_work` / `RM_WORK_EXCLUDE`.
3. `devtool modify` vs editing `tmp/work` directly.
4. BBB 3-stage boot (128 KB SRAM limit) vs RPi 3/4 (GPU-first boot).
5. Who parses `config.txt` (VideoCore firmware) vs `cmdline.txt` (passed to Linux kernel).
6. `LAYERSERIES_COMPAT` in `conf/layer.conf` when migrating layers.

### Part 2 Section 1 (BitBake Variables & Overrides)
7. `?=` beats `??=`; `:=` expands at parse-time, `=` expands lazily.
8. `+=`/`=+` (parse-time, adds space) vs `:append`/`:prepend` (expansion-time, NO auto space).
9. `:remove` trap: evaluation order is always `:append` -> `:prepend` -> `:remove`.
10. Why `:` replaced `_` in Honister 3.4 + debugging via `bitbake-getvar -r <recipe> <VAR>`.
11. Non-override suffixes keep `_` (`BBFILE_PATTERN_<layer>`, `SRCREV_<name>`, `PREFERRED_VERSION_<pkg>`).
