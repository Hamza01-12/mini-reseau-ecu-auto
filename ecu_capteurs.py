"""ECU capteurs simule : envoie VehicleStatus sur le bus CAN."""
import argparse, math, time
import can, cantools

def main():
    p = argparse.ArgumentParser()
    p.add_argument("--interface", default="virtual", help="virtual (test) ou socketcan (vcan0)")
    p.add_argument("--channel", default="vcan0")
    p.add_argument("--count", type=int, default=0, help="0 = infini")
    args = p.parse_args()
    db = cantools.database.load_file("vehicle.dbc")
    msg = db.get_message_by_name("VehicleStatus")
    bus = can.interface.Bus(interface=args.interface, channel=args.channel, receive_own_messages=True)
    counter, i = 0, 0
    try:
        while args.count == 0 or i < args.count:
            t = i * 0.1
            data = msg.encode({
                "VehicleSpeed": 60 + 40 * math.sin(t),
                "EngineRpm": 2500 + 1200 * math.sin(t * 2),
                "CoolantTemp": 85 + 10 * math.sin(t / 3),
                "AliveCounter": counter,
            })
            bus.send(can.Message(arbitration_id=msg.frame_id, data=data, is_extended_id=False))
            print(f"TX VehicleStatus vitesse={60+40*math.sin(t):.1f} km/h compteur={counter}")
            counter = (counter + 1) % 16
            i += 1
            time.sleep(0.1)
    except KeyboardInterrupt:
        pass
    finally:
        bus.shutdown()

if __name__ == "__main__":
    main()
