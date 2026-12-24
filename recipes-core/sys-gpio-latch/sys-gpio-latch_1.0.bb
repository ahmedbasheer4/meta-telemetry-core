SUMMARY = "GPIO Output Latch Failsafe Service (libgpiod v2 + C++20 RAII)"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

DEPENDS = "libgpiod"
RDEPENDS:${PN} = "libgpiod-tools"

SRC_URI = " \
    file://CMakeLists.txt \
    file://sys-gpio-latch.service \
    file://include/gpio_latch_guard.hpp \
    file://include/gpio_button_input.hpp \
    file://include/state_machine.hpp \
    file://src/gpio_latch_guard.cpp \
    file://src/gpio_button_input.cpp \
    file://src/state_machine.cpp \
    file://src/main.cpp \
    file://tests/test_state_machine.cpp \
"

S = "${WORKDIR}"

inherit cmake pkgconfig systemd

SYSTEMD_PACKAGES = "${PN}"
SYSTEMD_SERVICE:${PN} = "sys-gpio-latch.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_install:append() {
    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${WORKDIR}/sys-gpio-latch.service ${D}${systemd_system_unitdir}/
}