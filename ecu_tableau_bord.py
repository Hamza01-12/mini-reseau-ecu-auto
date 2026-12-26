"""ECU tableau de bord simule : recoit VehicleStatus, detecte surchauffe et timeout."""
import argparse, time
import can, cantools

def main():
    p = argparse.ArgumentParser()
    p.add_argument("--interface", default="virtual")
    p.add_argument("--channel", default="vcan0")
    args = p.parse_args()
    db = cantools.database.load_file("vehicle.dbc")
    bus = can.interface.Bus(interface=args.interface, channel=args.channel, receive_own_messages=False)
    last_seen = time.time()
    print("En attente de trames VehicleStatus... (Ctrl+C pour arreter)")
    try:
        while True:
            frame = bus.recv(timeout=0.5)
            if frame is None:
                if time.time() - last_seen > 1.0:
                    print("ALERTE : perte du noeud ECU_CAPTEURS (timeout)")
                    last_seen = time.time()
                continue
            try:
                decoded = db.decode_message(frame.arbitration_id, frame.data)
            except Exception:
                continue
            last_seen = time.time()
            print(f"RX {decoded}")
            if decoded.get("CoolantTemp", 0) > 105:
                print("ALERTE : surchauffe moteur")
            if decoded.get("VehicleSpeed", 0) > 130:
                print("ALERTE : survitesse")
    except KeyboardInterrupt:
        pass
    finally:
        bus.shutdown()

if __name__ == "__main__":
    main()
