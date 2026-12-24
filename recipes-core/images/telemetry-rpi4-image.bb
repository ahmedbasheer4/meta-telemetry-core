SUMMARY = "Custom Raspberry Pi 4 Telemetry Image"
DESCRIPTION = "Extends core-image-base with the sys-gpio-latch RAII failsafe service."
LICENSE = "MIT"

require recipes-core/images/core-image-base.bb

# Production / target packages
IMAGE_INSTALL:append = " \
    sys-gpio-latch \
"

# Optional: keep libgpiod CLI tools explicitly available on the image
# (Already pulled via RDEPENDS:${PN} in sys-gpio-latch_1.0.bb)
# IMAGE_INSTALL:append = " libgpiod-tools"

# Ensure the final deploy artifacts carry the custom image name cleanly
export IMAGE_BASENAME = "telemetry-rpi4-image"
