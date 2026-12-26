SUMMARY = "Passerelle CAN du mini reseau de calculateurs"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"
SRC_URI = "file://main.cpp file://passerelle.service file://passerelle-init"
S = "${WORKDIR}"
inherit systemd update-rc.d
SYSTEMD_SERVICE:${PN} = "passerelle.service"
INITSCRIPT_NAME = "passerelle"
INITSCRIPT_PARAMS = "defaults 90"
do_compile() {
    ${CXX} ${CXXFLAGS} ${LDFLAGS} -std=c++17 -o passerelle main.cpp
}
do_install() {
    install -d ${D}${bindir}
    install -m 0755 passerelle ${D}${bindir}/passerelle
    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${WORKDIR}/passerelle.service ${D}${systemd_system_unitdir}/passerelle.service
    install -d ${D}${sysconfdir}/init.d
    install -m 0755 ${WORKDIR}/passerelle-init ${D}${sysconfdir}/init.d/passerelle
}
