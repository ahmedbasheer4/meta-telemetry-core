SUMMARY = "Lightweight C++17 system telemetry CLI for Embedded Linux targets"
DESCRIPTION = "Zero-dependency C++17 utility reporting kernel uptime and /proc/meminfo metrics in human-readable or JSON formats."
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://CMakeLists.txt \
           file://src/main.cpp"

S = "${WORKDIR}"

inherit cmake
