SUMMARY = "Minimal ARM64 Linux image with RainMachine"
DESCRIPTION = "Embedded Linux demonstration image for the RainMachine application"

require recipes-core/images/core-image-minimal.bb

IMAGE_INSTALL:append = " rainmachine"

IMAGE_FEATURES += "debug-tweaks"

