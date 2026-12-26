# Etape 2 : ECU Zephyr sur native_sim

Objectif : remplacer l'ECU capteurs Python par du firmware C sous Zephyr RTOS, qui envoie exactement la meme trame VehicleStatus 0x100 sur le meme bus vcan0. Le tableau de bord Python de l'etape 1 doit recevoir sans aucun changement. C'est la preuve que le firmware parle le meme langage, le DBC.

## Prerequis
Zephyr installe, west, SDK, hello_world native_sim teste.

## Compiler et lancer l'ECU capteurs Zephyr
Depuis le dossier du projet, avec le venv Zephyr active :
```bash
west build -p always -b native_sim ecu_capteurs_zephyr
west build -t run
```
Dans un autre terminal, lance le tableau de bord Python de l'etape 1 :
```bash
source .venv/bin/activate
python ecu_tableau_bord.py --interface socketcan --channel vcan0
```
Tu dois voir les memes RX qu'a l'etape 1. Arrete le firmware Zephyr avec Ctrl+C : le tableau de bord doit repasser en alerte timeout.

Note native_sim et SocketCAN : selon la version de Zephyr, le driver CAN natif peut demander l'option de ligne de commande du programme simule pour choisir l'interface hote, par exemple `./build/zephyr/zephyr.exe --can-if=vcan0` ou l'equivalent affiche par `--help`. Verifie avec :
```bash
./build/zephyr/zephyr.exe --help
```

## Ce que contient le code
- Une tache principale qui simule vitesse, regime et temperature.
- Encodage manuel selon le DBC : vitesse divisee par 0.01, temperature plus 40, compteur de vie 0 a 15.
- Envoi CAN toutes les 100 ms avec can_send, journalisation avec LOG_INF.

## Suite de l'etape 2
1. Separer en deux taches Zephyr avec priorites differentes : acquisition capteurs et envoi CAN, reliees par une file de messages k_msgq.
2. Ajouter un watchdog qui redemarre si la tache d'envoi se bloque.
3. Ecrire l'ECU tableau de bord en C++ sous Zephyr, reception par filtre CAN, alertes et timeout.
