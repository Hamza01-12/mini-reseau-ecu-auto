# Etape 3 : passerelle Linux embarque Yocto

Objectif : un service C++ qui lit le bus CAN via SocketCAN, decode VehicleStatus et DashboardAlert, et journalise les defauts. D'abord teste sur la machine hote, puis integre dans une image Yocto lancee dans QEMU, avec couche et recette propres, service au demarrage.

## 1. Tester le service sur l'hote
```bash
g++ -std=c++17 -O2 -o passerelle passerelle/src/main.cpp
./passerelle vcan0
```
Avec les deux ECU Zephyr qui tournent, la passerelle doit journaliser les VehicleStatus, et un DEFAUT quand le tableau de bord envoie DashboardAlert.

## 2. Construire l'image Yocto
Prerequis Yocto sur Ubuntu : voir les paquets de la documentation Yocto, puis :
```bash
git clone -b scarthgap https://git.yoctoproject.org/poky ~/poky
cd ~/poky
source oe-init-build-env build
bitbake-layers add-layer ~/projet_perso/mini-reseau-ecu-auto-etape2/mini-reseau-ecu-auto/meta-ecu-auto
```
Dans conf/local.conf, ajouter :
```
MACHINE = "qemux86-64"
IMAGE_INSTALL:append = " passerelle can-utils iproute2"
```
Puis :
```bash
bitbake core-image-minimal
runqemu qemux86-64 nographic
```
Dans QEMU, creer le bus virtuel et lancer le service :
```bash
modprobe vcan
ip link add dev vcan0 type vcan
ip link set up vcan0
systemctl start passerelle
journalctl -u passerelle -f
```
Note : le noyau de l'image doit avoir le support CAN et vcan. Si modprobe vcan echoue dans QEMU, il faudra ajouter un fragment de configuration noyau dans la couche, c'est la brique suivante.

La premiere construction Yocto est longue, souvent une heure ou plus selon la machine. C'est normal, les suivantes sont rapides grace au cache.
