/* Passerelle Linux embarque : lit le bus CAN via SocketCAN,
   decode VehicleStatus et DashboardAlert, journalise les defauts. */
#include <cstdio>
#include <cstring>
#include <unistd.h>
#include <net/if.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <ctime>

static void log_line(const char *level, const char *msg)
{
    std::time_t now = std::time(nullptr);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    std::printf("[%s] [%s] %s\n", buf, level, msg);
    std::fflush(stdout);
}

int main(int argc, char **argv)
{
    const char *iface = (argc > 1) ? argv[1] : "vcan0";
    int sock = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if (sock < 0) { std::perror("socket"); return 1; }
    struct ifreq ifr {};
    std::strncpy(ifr.ifr_name, iface, IFNAMSIZ - 1);
    if (ioctl(sock, SIOCGIFINDEX, &ifr) < 0) { std::perror("ioctl"); return 1; }
    struct sockaddr_can addr {};
    addr.can_family = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;
    if (bind(sock, reinterpret_cast<struct sockaddr *>(&addr), sizeof(addr)) < 0) {
        std::perror("bind"); return 1;
    }
    char msg[256];
    std::snprintf(msg, sizeof(msg), "Passerelle demarree sur %s", iface);
    log_line("INFO", msg);
    bool node_lost = false;
    while (true) {
        struct can_frame frame {};
        ssize_t n = read(sock, &frame, sizeof(frame));
        if (n < 0) { std::perror("read"); break; }
        if (frame.can_id == 0x100 && frame.can_dlc >= 6) {
            unsigned speed_raw = frame.data[0] | (frame.data[1] << 8);
            unsigned rpm = frame.data[2] | (frame.data[3] << 8);
            int temp = frame.data[4] - 40;
            unsigned counter = frame.data[5] & 0x0F;
            std::snprintf(msg, sizeof(msg),
                "VehicleStatus vitesse=%u.%02u km/h regime=%u temp=%d C compteur=%u",
                speed_raw / 100, speed_raw % 100, rpm, temp, counter);
            log_line("INFO", msg);
            if (node_lost) { log_line("INFO", "Noeud ECU_CAPTEURS de retour"); node_lost = false; }
            if (temp > 105) { log_line("DEFAUT", "Surchauffe moteur detectee"); }
            if (speed_raw > 13000) { log_line("DEFAUT", "Survitesse detectee"); }
        } else if (frame.can_id == 0x200 && frame.can_dlc >= 1) {
            unsigned alerts = frame.data[0];
            if (alerts & 1) { log_line("DEFAUT", "DashboardAlert surchauffe"); }
            if (alerts & 2) { log_line("DEFAUT", "DashboardAlert survitesse"); }
            if (alerts & 4) { log_line("DEFAUT", "DashboardAlert perte du noeud ECU_CAPTEURS"); node_lost = true; }
        }
    }
    close(sock);
    return 0;
}
