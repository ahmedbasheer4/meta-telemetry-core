SUMMARY = "Embedded boot & thermal health evaluator written in Rust"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://Cargo.toml \
           file://Cargo.lock \
           file://src/lib.rs \
           file://src/main.rs \
           file://boot-watchdog-check.service \
          "

S = "${WORKDIR}"

inherit cargo systemd

SYSTEMD_PACKAGES = "${PN}"
SYSTEMD_SERVICE:${PN} = "boot-watchdog-check.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_install:append() {
    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${WORKDIR}/boot-watchdog-check.service ${D}${systemd_system_unitdir}/
}

FILES:${PN} += "${systemd_system_unitdir}/boot-watchdog-check.service"
