// #include <Arduino.h> // PlatformIO에서는 이 줄이 필수입니다.
// #include <WiFi.h>
// #include <WiFiUdp.h>
// #include <Wire.h>

// // --- 사용자 설정 ---
// const char* ssid = "capstone_test";
// const char* password = "kim09309";
// const char* udpAddress = "192.168.0.16"; // PC IP Address
// const int udpPort = 4210;

// // --- MPU 설정 ---
// const int MPU_ADDR = 0x68;
// const int PWR_MGMT_1 = 0x6B;
// const int ACCEL_XOUT_H = 0x3B;

// // --- 데이터 구조체 정의 (1바이트 정렬) ---
// // 패딩(빈 공간) 없이 딱 데이터만 채우기 위해 pack(1) 사용
// #pragma pack(push, 1)
// struct SensorPacket {
//   int16_t ax;
//   int16_t ay;
//   int16_t az;
//   int16_t gx;
//   int16_t gy;
//   int16_t gz;
// };
// #pragma pack(pop)

// // --- 전역 객체 ---
// WiFiUDP udp;
// SensorPacket packet; // 보낼 데이터 패킷

// void setup() {
//   Serial.begin(115200);
//   Wire.begin(); // I2C 시작 (SDA, SCL 기본 핀)

//   // 1. WiFi 연결
//   Serial.print("Connecting to WiFi");
//   WiFi.begin(ssid, password);
//   while (WiFi.status() != WL_CONNECTED) {
//     delay(500);
//     Serial.print(".");
//   }
//   Serial.println();
//   Serial.print("Connected! IP: ");
//   Serial.println(WiFi.localIP());

//   // 2. MPU-6500(Fake 9250) 초기화
//   Wire.beginTransmission(MPU_ADDR);
//   Wire.write(PWR_MGMT_1);
//   Wire.write(0); // 슬립 모드 해제
//   Wire.endTransmission(true);
//   delay(100);
// }

// void loop() {
//   // 3. 센서 데이터 읽기 (14바이트 요청: Accel(6) + Temp(2) + Gyro(6))
//   Wire.beginTransmission(MPU_ADDR);
//   Wire.write(ACCEL_XOUT_H);
//   Wire.endTransmission(false);
//   Wire.requestFrom(MPU_ADDR, 14, true);

//   if (Wire.available() == 14) {
//     // 구조체에 데이터 채워넣기 (비트 연산)
//     packet.ax = Wire.read() << 8 | Wire.read();
//     packet.ay = Wire.read() << 8 | Wire.read();
//     packet.az = Wire.read() << 8 | Wire.read();
    
//     int16_t temp = Wire.read() << 8 | Wire.read(); // 온도는 읽고 버림(전송 안함)
    
//     packet.gx = Wire.read() << 8 | Wire.read();
//     packet.gy = Wire.read() << 8 | Wire.read();
//     packet.gz = Wire.read() << 8 | Wire.read();

//     // 4. UDP 전송 (바이너리 모드)
//     udp.beginPacket(udpAddress, udpPort);
//     // 구조체의 메모리 주소를 포인터로 넘겨서 바이트 단위로 전송
//     udp.write((uint8_t*)&packet, sizeof(packet));
//     udp.endPacket();

//     // 디버깅용 (필요 없으면 주석 처리)
//     // Serial.print("Sent 12 bytes. Ax: "); Serial.println(packet.ax);
//   }

//   // 전송 주기 (예: 10ms = 100Hz)
//   // 너무 빠르면 네트워크가 막힐 수 있으니 적절히 조절
//   delay(10); 
// }