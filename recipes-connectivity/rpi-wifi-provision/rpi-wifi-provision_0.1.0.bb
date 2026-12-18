SUMMARY = "Headless Ethernet and Wi-Fi provisioning via systemd-networkd"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://20-wired.network \
           file://25-wlan.network \
           file://rpi-wifi-provision.sh \
           file://rpi-wifi-wlan0.service \
          "

S = "${WORKDIR}"

inherit systemd

RDEPENDS:${PN} = "wpa-supplicant"

SYSTEMD_PACKAGES = "${PN}"
SYSTEMD_SERVICE:${PN} = "rpi-wifi-wlan0.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_install() {
    install -d ${D}${sysconfdir}/systemd/network
    install -m 0644 ${WORKDIR}/20-wired.network ${D}${sysconfdir}/systemd/network/20-wired.network
    install -m 0644 ${WORKDIR}/25-wlan.network ${D}${sysconfdir}/systemd/network/25-wlan.network

    install -d ${D}${sbindir}
    install -m 0755 ${WORKDIR}/rpi-wifi-provision.sh ${D}${sbindir}/rpi-wifi-provision.sh

    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${WORKDIR}/rpi-wifi-wlan0.service ${D}${systemd_system_unitdir}/rpi-wifi-wlan0.service
    sed -i "s|@SBINDIR@|${sbindir}|g" ${D}${systemd_system_unitdir}/rpi-wifi-wlan0.service
}

FILES:${PN} += "${sysconfdir}/systemd/network/20-wired.network \
                ${sysconfdir}/systemd/network/25-wlan.network \
                ${sbindir}/rpi-wifi-provision.sh \
                ${systemd_system_unitdir}/rpi-wifi-wlan0.service \
               "
