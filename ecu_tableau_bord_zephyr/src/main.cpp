/* ECU tableau de bord Zephyr C++, native_sim.
   Recoit VehicleStatus 0x100, decode selon le DBC, detecte surchauffe,
   survitesse et perte de noeud, envoie DashboardAlert 0x200. */
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/can.h>
#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(ecu_tableau_bord, LOG_LEVEL_INF);

static const struct device *can_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_canbus));
static K_MSGQ_DEFINE(rx_queue, sizeof(struct can_frame), 20, 4);

static void rx_callback(const struct device *dev, struct can_frame *frame, void *user_data)
{
    ARG_UNUSED(dev); ARG_UNUSED(user_data);
    k_msgq_put(&rx_queue, frame, K_NO_WAIT);
}

static void send_alert(bool overheat, bool overspeed, bool timeout)
{
    struct can_frame frame = { .id = 0x200, .dlc = 8, .flags = 0 };
    frame.data[0] = (overheat ? 1 : 0) | (overspeed ? 2 : 0) | (timeout ? 4 : 0);
    can_send(can_dev, &frame, K_MSEC(100), nullptr, nullptr);
}

int main(void)
{
    if (!device_is_ready(can_dev)) { LOG_ERR("CAN non pret"); return 0; }
    can_set_mode(can_dev, CAN_MODE_NORMAL);
    const struct can_filter filter = { .id = 0x100, .mask = CAN_STD_ID_MASK, .flags = 0 };
    int filter_id = can_add_rx_filter(can_dev, rx_callback, nullptr, &filter);
    if (filter_id < 0) { LOG_ERR("filtre RX refuse %d", filter_id); return 0; }
    if (can_start(can_dev) != 0) { LOG_ERR("can_start a echoue"); return 0; }
    LOG_INF("ECU tableau de bord demarre, en attente de VehicleStatus");
    int64_t last_seen = k_uptime_get();
    bool timeout_active = false;
    while (true) {
        struct can_frame frame;
        int ret = k_msgq_get(&rx_queue, &frame, K_MSEC(200));
        if (ret == 0) {
            uint16_t speed_raw = frame.data[0] | (frame.data[1] << 8);
            uint16_t rpm = frame.data[2] | (frame.data[3] << 8);
            int temp = frame.data[4] - 40;
            uint8_t counter = frame.data[5] & 0x0F;
            last_seen = k_uptime_get();
            timeout_active = false;
            LOG_INF("RX vitesse=%u.%02u km/h regime=%u temp=%d C compteur=%u",
                    speed_raw / 100, speed_raw % 100, rpm, temp, counter);
            bool overheat = temp > 105;
            bool overspeed = speed_raw > 13000;
            if (overheat) { LOG_WRN("ALERTE surchauffe moteur"); }
            if (overspeed) { LOG_WRN("ALERTE survitesse"); }
            if (overheat || overspeed) { send_alert(overheat, overspeed, false); }
        } else if (k_uptime_get() - last_seen > 1000 && !timeout_active) {
            LOG_WRN("ALERTE perte du noeud ECU_CAPTEURS (timeout)");
            send_alert(false, false, true);
            timeout_active = true;
        }
    }
    return 0;
}
