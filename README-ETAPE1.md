# Étape 1, bus CAN virtuel et DBC

Première étape du mini réseau de calculateurs automobile simulé : deux calculateurs Python échangent des trames sur un bus CAN virtuel Linux vcan0, décrit par un fichier DBC.

## Contenu

- vehicle.dbc : VehicleStatus 0x100 toutes les 100 ms, vitesse, régime moteur, température liquide de refroidissement, compteur de vie ; DashboardAlert 0x200, surchauffe, survitesse, perte de noeud.
- ecu_capteurs.py : ECU capteurs, envoie VehicleStatus.
- ecu_tableau_bord.py : ECU tableau de bord, décode, surveille le timeout et le compteur de vie, émet les alertes.
- tests/test_vehicle_dbc.py : tests pytest du DBC.

## Lancer

sudo ip link add dev vcan0 type vcan
sudo ip link set up vcan0
python3 ecu_tableau_bord.py
python3 ecu_capteurs.py

## Résultat validé

Trames VehicleStatus reçues et décodées, timeout détecté à l'arrêt de l'ECU capteurs, compteur de vie cyclique, pytest 2 passed.
