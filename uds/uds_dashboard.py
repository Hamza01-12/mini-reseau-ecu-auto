import socket, struct
# Serveur UDS simplifie sur vcan0, requetes 0x7E0, reponses 0x7E8
# Services: 0x19 lire DTC, 0x14 effacer DTC, 0x22 lire donnee, 0x11 reset
dtcs = [0x9001, 0x9002]
s = socket.socket(socket.PF_CAN, socket.SOCK_RAW, socket.CAN_RAW)
s.bind(('vcan0',))
print('Serveur UDS demarre, requetes 0x7E0')
while True:
    frame = s.recv(16)
    can_id, dlc = struct.unpack('=IB3x', frame[:8])
    data = frame[8:8+dlc]
    if can_id != 0x7E0 or dlc < 2:
        continue
    length, sid = data[0], data[1]
    if sid == 0x19:
        payload = bytes([0x59, 0x02]) + b''.join(d.to_bytes(2,'big') for d in dtcs)
    elif sid == 0x14:
        dtcs.clear(); payload = bytes([0x54])
    elif sid == 0x22 and dlc >= 4:
        did = (data[2]<<8)|data[3]
        payload = bytes([0x62, data[2], data[3], 90]) if did == 0xF405 else bytes([0x7F,0x22,0x31])
    elif sid == 0x11:
        payload = bytes([0x51, 0x01])
    else:
        payload = bytes([0x7F, sid, 0x11])
    resp = bytes([len(payload)]) + payload
    resp = resp.ljust(8, b'\x00')
    s.send(struct.pack('=IB3x8s', 0x7E8, 8, resp))
    print('UDS', hex(sid), '->', payload.hex())
