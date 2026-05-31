// #include <Arduino.h> // PlatformIO에서는 이 줄이 필수입니다.
// #include <WiFi.h>
// #include <WiFiUdp.h>

// // --- Configuration ---
// const char* ssid = "capstone_test";
// const char* password = "kim09309";
// const char* udpAddress = "192.168.0.16"; // PC IP Address
// const int udpPort = 4210;

// WiFiUDP udp;
// const int ledPin = 7; // Built-in LED on SuperMini (usually 8 is SDA, so use 7 or 10)

// void setup() {
//     Serial.begin(115200);
//     pinMode(ledPin, OUTPUT);
//     digitalWrite(ledPin, LOW);

//     // 1. Connect to WiFi
//     Serial.println();
//     Serial.print("Connecting to SSID: ");
//     Serial.println(ssid);

//     WiFi.begin(ssid, password);

//     // Wait for connection
//     while (WiFi.status() != WL_CONNECTED) {
//         delay(500);
//         Serial.print(".");
//         digitalWrite(ledPin, !digitalRead(ledPin)); // Blink LED while connecting
//     }

//     // Connected
//     digitalWrite(ledPin, HIGH); // LED ON
//     Serial.println("\n--- WiFi Connected! ---");
//     Serial.print("ESP32 IP Address: ");
//     Serial.println(WiFi.localIP());
//     Serial.print("Target PC IP: ");
//     Serial.println(udpAddress);
// }

// void loop() {
//     // Send a test packet every 1 second
//     static unsigned long lastTime = 0;
//     if (millis() - lastTime > 1000) {
//         lastTime = millis();

//         const char* msg = "Hello from ESP32!";
        
//         udp.beginPacket(udpAddress, udpPort);
//         udp.print(msg);
//         udp.endPacket();

//         Serial.println("UDP Packet Sent: Hello from ESP32!");
//     }
// }