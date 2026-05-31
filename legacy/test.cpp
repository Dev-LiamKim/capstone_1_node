// #include <Arduino.h> // PlatformIO에서는 이 줄이 필수입니다.

// // LED가 연결된 핀 번호 정의 (ESP32-C3 SuperMini 내장 LED는 보통 8번)
// #define LED_PIN 8

// void setup() {
//     // 8번 핀을 출력 모드로 설정
//     pinMode(LED_PIN, OUTPUT);
// }

// void loop() {
//     digitalWrite(LED_PIN, LOW);  // LED 켜기 (보드에 따라 LOW가 켜짐일 수 있음)
//     delay(500);                  // 0.5초 대기

//     digitalWrite(LED_PIN, HIGH); // LED 끄기 (보드에 따라 HIGH가 꺼짐일 수 있음)
//     delay(500);                  // 0.5초 대기
// }