import socket, struct
s = socket.socket(socket.PF_CAN, socket.SOCK_RAW, socket.CAN_RAW)
s.bind(('vcan0',)); s.settimeout(2)
def req(data):
    frame = bytes([len(data)]) + data
    s.send(struct.pack('=IB3x8s', 0x7E0, 8, frame.ljust(8, b'\x00')))
    while True:
        f = s.recv(16); can_id, dlc = struct.unpack('=IB3x', f[:8])
        if can_id == 0x7E8:
            return f[9:9+f[8]]
def test_lire_temperature():
    assert req(bytes([0x22,0xF4,0x05])) == bytes([0x62,0xF4,0x05,90])
def test_effacer_puis_lire_dtc():
    assert req(bytes([0x14,0xFF,0xFF,0xFF])) == bytes([0x54])
    assert req(bytes([0x19,0x02])) == bytes([0x59,0x02])
