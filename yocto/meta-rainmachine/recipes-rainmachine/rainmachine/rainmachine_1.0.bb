SUMMARY = "RainMachine command-line application"
DESCRIPTION = "Calibration document decoder and geographical coordinate processor"
HOMEPAGE = "https://github.com/agasattila/RainMachine"

LICENSE = "CLOSED"

SRC_URI = "git://github.com/agasattila/RainMachine.git;protocol=https;branch=feature/yocto"

SRCREV = "${AUTOREV}"

PV = "1.0+git"

S = "${WORKDIR}/git"

inherit cmake

EXTRA_OECMAKE = "-DBUILD_TESTING=OFF"

FILES:${PN} += "${datadir}/RainMachine"
