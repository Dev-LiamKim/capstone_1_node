// #include <Arduino.h> // PlatformIO에서는 이 줄이 필수입니다.
// #include <Wire.h>

// // I2C 주소 (GY-9265/MPU-6500도 기본은 0x68)
// const int MPU_ADDR = 0x68;

// // 레지스터 주소
// const int PWR_MGMT_1 = 0x6B;
// const int WHO_AM_I = 0x75;
// const int ACCEL_XOUT_H = 0x3B;

// // 변환 계수 (기본 설정: Accel +/- 2g, Gyro +/- 250dps)
// const float ACCEL_SCALE = 16384.0;
// const float GYRO_SCALE = 131.0;

// void setup() {
//   Serial.begin(115200);
//   Wire.begin();
//   delay(100);

//   Serial.println("=== Fake MPU-9250 (MPU-6500) Control ===");

//   // 1. 연결 확인 (ID 체크)
//   Wire.beginTransmission(MPU_ADDR);
//   Wire.write(WHO_AM_I);
//   Wire.endTransmission(false);
//   Wire.requestFrom(MPU_ADDR, 1, true);
  
//   byte deviceID = Wire.read();
//   Serial.print("Device ID: 0x");
//   Serial.println(deviceID, HEX);

//   if (deviceID == 0x70) {
//     Serial.println(">> Success! MPU-6500 detected.");
//   } else if (deviceID == 0x71) {
//     Serial.println(">> Wow! It was actually a real MPU-9250.");
//   } else {
//     Serial.println(">> Warning: Unknown ID. Trying to continue anyway...");
//   }

//   // 2. 센서 깨우기 (필수)
//   Wire.beginTransmission(MPU_ADDR);
//   Wire.write(PWR_MGMT_1);
//   Wire.write(0x00); // 0을 쓰면 Sleep 모드 해제
//   Wire.endTransmission(true);
  
//   delay(100);
// }

// void loop() {
//   // 3. 데이터 요청 (14바이트 버스트 리드)
//   // Accel(6) + Temp(2) + Gyro(6) = Total 14 Bytes
//   Wire.beginTransmission(MPU_ADDR);
//   Wire.write(ACCEL_XOUT_H);
//   Wire.endTransmission(false);
//   Wire.requestFrom(MPU_ADDR, 14, true);

//   if (Wire.available() == 14) {
//     // 비트 결합
//     int16_t ax = Wire.read() << 8 | Wire.read();
//     int16_t ay = Wire.read() << 8 | Wire.read();
//     int16_t az = Wire.read() << 8 | Wire.read();
    
//     int16_t tempRaw = Wire.read() << 8 | Wire.read();
    
//     int16_t gx = Wire.read() << 8 | Wire.read();
//     int16_t gy = Wire.read() << 8 | Wire.read();
//     int16_t gz = Wire.read() << 8 | Wire.read();

//     // 물리량 변환
//     float accelX = ax / ACCEL_SCALE;
//     float accelY = ay / ACCEL_SCALE;
//     float accelZ = az / ACCEL_SCALE;

//     float gyroX = gx / GYRO_SCALE;
//     float gyroY = gy / GYRO_SCALE;
//     float gyroZ = gz / GYRO_SCALE;

//     float temperature = (tempRaw / 333.87) + 21.0;

//     // 시리얼 플로터용 출력 포맷 (툴 -> 시리얼 플로터)
//     // "변수명:값" 형태로 출력하면 그래프가 그려집니다.
//     Serial.print("Ax:"); Serial.print(accelX); Serial.print(" ");
//     Serial.print("Ay:"); Serial.print(accelY); Serial.print(" ");
//     Serial.print("Az:"); Serial.print(accelZ); Serial.print(" ");
    
//     Serial.print("Gx:"); Serial.print(gyroX); Serial.print(" ");
//     Serial.print("Gy:"); Serial.print(gyroY); Serial.print(" ");
//     Serial.print("Gz:"); Serial.print(gyroZ);
//     Serial.println(); // 줄바꿈
//   }
  
//   delay(50); // 20Hz 출력
// }