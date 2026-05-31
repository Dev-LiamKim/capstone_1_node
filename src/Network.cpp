#include "Network.h"
#include "Config.h"

void NetworkManager::init() {
    Serial.print("Connecting to WiFi");
    WiFi.begin(WIFI_SSID, WIFI_PW);
    
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nConnected! IP: " + WiFi.localIP().toString());
}

void NetworkManager::sendData(const SensorPacket& packet) {
    // UDP 연결 시작 및 전송
    udp.beginPacket(UDP_ADDR, UDP_PORT);
    udp.write((uint8_t*)&packet, sizeof(packet));
    udp.endPacket();
}