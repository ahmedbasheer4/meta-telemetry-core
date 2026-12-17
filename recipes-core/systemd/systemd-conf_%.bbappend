FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI += "file://50-telemetry-ramcap.conf"

do_install:append() {
    install -d ${D}${systemd_unitdir}/journald.conf.d
    install -m 0644 ${WORKDIR}/50-telemetry-ramcap.conf \
        ${D}${systemd_unitdir}/journald.conf.d/50-telemetry-ramcap.conf
}

FILES:${PN} += "${systemd_unitdir}/journald.conf.d/50-telemetry-ramcap.conf"
