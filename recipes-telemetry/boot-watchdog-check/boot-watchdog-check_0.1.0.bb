SUMMARY = "Embedded boot & thermal health evaluator written in Rust"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://Cargo.toml \
           file://Cargo.lock \
           file://src/lib.rs \
           file://src/main.rs \
          "

S = "${WORKDIR}"

inherit cargo
