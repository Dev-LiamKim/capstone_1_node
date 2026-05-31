#include <Arduino.h> // PlatformIO 필수
#include "Config.h"
#include "Network.h"
#include "Sensor.h"

// // 객체 생성
NetworkManager network;
SensorManager sensor;
SensorPacket packet;

void setup() {
    Serial.begin(115200);

    // 1. 네트워크 초기화
    network.init();

    // 2. 센서 초기화
    sensor.init();

    // 3. ID 설정
    packet.id = DEVICE_ID;
}

void loop() {
    // 1. 센서 값 읽기 시도
    if (sensor.readQuaternion(packet.w, packet.x, packet.y, packet.z)) {
        // 2. 읽기 성공 시 UDP 전송
        network.sendData(packet);
        
        // 디버깅 (필요 시 주석 해제)
        Serial.printf("ID:%d Q:%.2f, %.2f, %.2f, %.2f\n", packet.id, packet.w, packet.x, packet.y, packet.z);
    }
}