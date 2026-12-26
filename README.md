# Mini réseau de calculateurs automobile simulé

Projet personnel 100 % simulé : un mini réseau de calculateurs automobile, du bus CAN virtuel au Linux embarqué construit avec Yocto et démarré sous QEMU.

## Architecture

- Bus CAN virtuel vcan0 et fichier DBC vehicle.dbc : VehicleStatus 0x100, DashboardAlert 0x200.
- ECU capteurs en C sous Zephyr native_sim : tâches, priorités, file de messages, watchdog logiciel.
- ECU tableau de bord en C++ sous Zephyr : filtre CAN, décodage, alertes surchauffe, survitesse et perte de noeud.
- Passerelle Linux en C++ SocketCAN, intégrée par un layer Yocto meta-ecu-auto, recette et démarrage automatique au boot.
- Image Yocto core-image-minimal qemux86-64, module vcan ajouté par fragment noyau, démarrage QEMU validé.
- Diagnostic UDS simplifié sur CAN : lire et effacer les DTC, lire une donnée, reset.
- Tests pytest, script CI local run_tests.sh, analyse statique cppcheck sans erreur.

## Résultats validés

- Trames CAN échangées entre ECU Zephyr sur vcan0, watchdog déclenché sur blocage volontaire.
- Image Yocto construite, QEMU démarré, vcan0 créé, passerelle lancée seule au boot et trame VehicleStatus décodée.
- UDS : lire DTC, lire température, effacer DTC, relecture vide. Pytest : 2 passed.

## Lancer les tests UDS

sudo ip link add dev vcan0 type vcan
sudo ip link set up vcan0
./run_tests.sh
