SUMMARY = "Lightweight C++17 system telemetry CLI and daemon for Embedded Linux targets"
DESCRIPTION = "Zero-dependency C++17 utility reporting kernel uptime and /proc/meminfo metrics in one-shot or continuous systemd daemon mode."
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://CMakeLists.txt \
           file://src/main.cpp \
           file://sys-telemetry.service \
          "

S = "${WORKDIR}"

inherit cmake systemd

SYSTEMD_PACKAGES = "${PN}"
SYSTEMD_SERVICE:${PN} = "sys-telemetry.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_install:append() {
    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${WORKDIR}/sys-telemetry.service ${D}${systemd_system_unitdir}/
}

FILES:${PN} += "${systemd_system_unitdir}/sys-telemetry.service"
