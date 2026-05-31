// #include <Arduino.h> // PlatformIO에서는 이 줄이 필수입니다.
// #include "WiFi.h"

// void setup() {
//     Serial.begin(115200);
    
//     // WiFi를 스테이션 모드로 설정 (연결은 안 함)
//     WiFi.mode(WIFI_STA);
//     WiFi.disconnect();
//     delay(100);

//     Serial.println("Setup done. Scanning for WiFi...");
// }

// void loop() {
//     Serial.println("Starting scan...");

//     // 주변 WiFi 검색
//     int n = WiFi.scanNetworks();
    
//     if (n == 0) {
//         Serial.println("no networks found");
//     } else {
//         Serial.print(n);
//         Serial.println(" networks found");
//         Serial.println("Index | SSID                             | RSSI | Channel");
//         Serial.println("------+----------------------------------+------+--------");
        
//         // 검색된 네트워크 목록 출력
//         for (int i = 0; i < n; ++i) {
//             Serial.print(i + 1);
//             Serial.print("     | ");
            
//             // 이름 출력 (길이 맞춤)
//             String ssid = WiFi.SSID(i);
//             Serial.print(ssid);
//             for(int s=0; s < (32 - ssid.length()); s++) Serial.print(" "); // 공백 채우기
            
//             Serial.print(" | ");
//             Serial.print(WiFi.RSSI(i)); // 신호 강도
            
//             Serial.print("  | ");
//             Serial.println(WiFi.channel(i)); // 채널 번호 (이것이 중요합니다!)
            
//             delay(10);
//         }
//     }
//     Serial.println("");

//     // 5초 후 다시 스캔
//     delay(5000);
// }