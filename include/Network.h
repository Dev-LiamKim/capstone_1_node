#ifndef NETWORK_H
#define NETWORK_H

#include <WiFi.h>
#include <WiFiUdp.h>
#include "Config.h"

class NetworkManager {
public:
    void init();
    void sendData(const SensorPacket& packet);

private:
    WiFiUDP udp;
};

#endif