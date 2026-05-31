// /*
//  * Project: ESP32 MPU9250 Quaternion Streamer (Final Backup)
//  * Protocol: UDP String ("w,x,y,z")
//  * Library: MPU9250 by Hideaki Tai
//  */
// #include <Arduino.h> // PlatformIO에서는 이 줄이 필수입니다.
// #include <Wire.h>
// #include <WiFi.h>
// #include <WiFiUdp.h>
// #include "MPU9250.h"

// // --- [User Configuration] ---------------------------
// const char* ssid = "capstone_test";        // 핫스팟 이름
// const char* password = "kim09309";         // 핫스팟 비번
// const char* pc_ip = "192.168.137.1";       // 노트북 IP (ipconfig 필수 확인)
// const int udp_port = 4210;                 // 포트 번호
// // ----------------------------------------------------

// MPU9250 mpu;
// WiFiUDP udp;

// unsigned long last_send_time = 0;
// const int send_interval = 10; // 10ms = 100Hz (안정적인 스트리밍 주기)

// void setup() {
//     Serial.begin(115200);
//     Wire.begin(); 
    
//     // 1. WiFi Connection
//     Serial.print("Connecting to WiFi");
//     WiFi.begin(ssid, password);
//     while (WiFi.status() != WL_CONNECTED) {
//         delay(500); Serial.print(".");
//     }
//     Serial.println("\nWiFi Connected!");

//     // 2. IMU Initialization
//     // [WARNING] 부팅 시 3초간 센서를 절대 건드리지 마시오 (Gyro Calib)
//     Serial.println("Initializing MPU... STAY STILL!");
//     delay(2000);    

//     if (!mpu.setup(0x68)) { 
//         while (1) {
//             Serial.println("MPU connection failed! Check wiring.");
//             delay(5000);
//         }
//     }
    
//     Serial.println("Setup Complete. Streaming Started.");
// }

// void loop() {
//     // 1. Update Sensor (Must be called frequently)
//     mpu.update();

//     // 2. Send Data via UDP (Fixed Rate)
//     unsigned long current_time = millis();
//     if (current_time - last_send_time >= send_interval) {
//         last_send_time = current_time;

//         // Get Quaternion
//         float w = mpu.getQuaternionW();
//         float x = mpu.getQuaternionX();
//         float y = mpu.getQuaternionY();
//         float z = mpu.getQuaternionZ();

//         // Format: "w,x,y,z"
//         String packet = String(w, 4) + "," + 
//                         String(x, 4) + "," + 
//                         String(y, 4) + "," + 
//                         String(z, 4);

//         // Send
//         udp.beginPacket(pc_ip, udp_port);
//         udp.print(packet);
//         udp.endPacket();
//     }
// }