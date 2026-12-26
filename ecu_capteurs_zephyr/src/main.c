/* ECU capteurs Zephyr, native_sim, envoie VehicleStatus 0x100 sur vcan0. */
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/can.h>
#include <zephyr/logging/log.h>
#include <math.h>
LOG_MODULE_REGISTER(ecu_capteurs, LOG_LEVEL_INF);

static const struct device *can_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_canbus));

int main(void)
{
    if (!device_is_ready(can_dev)) { LOG_ERR("CAN non pret"); return 0; }
    can_set_mode(can_dev, CAN_MODE_NORMAL);
    if (can_start(can_dev) != 0) { LOG_ERR("can_start a echoue"); return 0; }
    uint8_t counter = 0;
    int i = 0;
    while (1) {
        double t = i * 0.1;
        uint16_t speed_raw = (uint16_t)((60.0 + 40.0 * sin(t)) / 0.01);
        uint16_t rpm = (uint16_t)(2500 + 1200 * sin(t * 2));
        uint8_t temp_raw = (uint8_t)(85 + 10 * sin(t / 3) + 40);
        struct can_frame frame = { .id = 0x100, .dlc = 8, .flags = 0 };
        frame.data[0] = speed_raw & 0xFF; frame.data[1] = speed_raw >> 8;
        frame.data[2] = rpm & 0xFF;       frame.data[3] = rpm >> 8;
        frame.data[4] = temp_raw;
        frame.data[5] = counter & 0x0F;
        frame.data[6] = 0; frame.data[7] = 0;
        int ret = can_send(can_dev, &frame, K_MSEC(100), NULL, NULL);
        LOG_INF("TX VehicleStatus vitesse=%u.%02u km/h compteur=%u ret=%d",
                speed_raw / 100, speed_raw % 100, counter, ret);
        counter = (counter + 1) % 16;
        i++;
        k_msleep(100);
    }
    return 0;
}
