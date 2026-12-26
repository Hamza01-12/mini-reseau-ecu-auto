import cantools

db = cantools.database.load_file("vehicle.dbc")

def test_vehicle_status_roundtrip():
    msg = db.get_message_by_name("VehicleStatus")
    data = msg.encode({"VehicleSpeed": 90.5, "EngineRpm": 3000, "CoolantTemp": 92, "AliveCounter": 7})
    decoded = msg.decode(data)
    assert abs(decoded["VehicleSpeed"] - 90.5) < 0.01
    assert decoded["EngineRpm"] == 3000
    assert decoded["CoolantTemp"] == 92
    assert decoded["AliveCounter"] == 7

def test_dashboard_alert_exists():
    msg = db.get_message_by_name("DashboardAlert")
    assert msg.frame_id == 512
