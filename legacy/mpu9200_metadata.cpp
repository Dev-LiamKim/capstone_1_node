// #include <Arduino.h> // PlatformIO에서는 이 줄이 필수입니다.
// #include <Wire.h>

// // I2C 주소
// const int MPU_ADDR = 0x68;
// const int MAG_ADDR = 0x0C;

// // 레지스터 주소
// const int REG_PWR_MGMT_1 = 0x6B;
// const int REG_INT_PIN_CFG = 0x37;
// const int REG_WHO_AM_I_MPU = 0x75;

// const int REG_WHO_AM_I_MAG = 0x00;
// const int REG_MAG_CNTL1 = 0x0A;
// const int REG_MAG_ASAX = 0x10;


// // I2C 쓰기 함수
// void writeRegister(int deviceAddr, int regAddr, int data) {
//   Wire.beginTransmission(deviceAddr);
//   Wire.write(regAddr);
//   Wire.write(data);
//   Wire.endTransmission();
// }

// // I2C 읽기 함수
// uint8_t readRegister(int deviceAddr, int regAddr) {
//   Wire.beginTransmission(deviceAddr);
//   Wire.write(regAddr);
//   Wire.endTransmission(false);
//   Wire.requestFrom(deviceAddr, 1);
//   return Wire.read();
// }

// void setup() {
//   Serial.begin(115200);
//   Wire.begin();
//   delay(100);

//   Serial.println("=== GY-9250 Continuous Metadata Reader ===");

//   // 1. 초기 설정 (한 번만 수행하면 되는 것들)
  
//   // MPU-9250 깨우기
//   writeRegister(MPU_ADDR, REG_PWR_MGMT_1, 0x00);
//   delay(10);

//   // Bypass Mode 활성화 (지자기 센서 통로 열기)
//   writeRegister(MPU_ADDR, REG_INT_PIN_CFG, 0x02);
//   delay(10);
// }

// void loop() {
//   Serial.println("\n--------------------------------");
//   Serial.print("Time: "); Serial.print(millis() / 1000.0); Serial.println("s");

//   // --- 1. MPU-9250 ID 확인 ---
//   uint8_t mpuID = readRegister(MPU_ADDR, REG_WHO_AM_I_MPU);
//   Serial.print("[MPU-9250] WHO_AM_I: 0x");
//   Serial.print(mpuID, HEX);
//   if (mpuID == 0x71) Serial.println(" (OK)");
//   else Serial.println(" (Error/Unknown)");

//   // --- 2. AK8963 ID 확인 ---
//   uint8_t magID = readRegister(MAG_ADDR, REG_WHO_AM_I_MAG);
//   Serial.print("[AK8963]   WHO_AM_I: 0x");
//   Serial.print(magID, HEX);
//   if (magID == 0x48) Serial.println(" (OK)");
//   else Serial.println(" (Error - Check Wiring)");

//   // --- 3. AK8963 Fuse ROM (보정값) 읽기 ---
//   // 중요: 데이터를 읽기 위해 매번 모드를 변경해야 함
  
//   // 3-1. Fuse ROM 접근 모드로 변경 (0x1F)
//   writeRegister(MAG_ADDR, REG_MAG_CNTL1, 0x1F);
//   delay(20); // 모드 변경 대기

//   // 3-2. 데이터 요청 및 수신
//   Wire.beginTransmission(MAG_ADDR);
//   Wire.write(REG_MAG_ASAX);
//   Wire.endTransmission(false);
//   Wire.requestFrom(MAG_ADDR, 3);

//   if (Wire.available() == 3) {
//     uint8_t rawAsaX = Wire.read();
//     uint8_t rawAsaY = Wire.read();
//     uint8_t rawAsaZ = Wire.read();

//     // 보정값 계산 공식 적용
//     float asaX = (rawAsaX - 128) * 0.5 / 128.0 + 1.0;
//     float asaY = (rawAsaY - 128) * 0.5 / 128.0 + 1.0;
//     float asaZ = (rawAsaZ - 128) * 0.5 / 128.0 + 1.0;

//     Serial.print("[ASA Values] X: "); Serial.print(asaX, 2);
//     Serial.print(" | Y: "); Serial.print(asaY, 2);
//     Serial.print(" | Z: "); Serial.println(asaZ, 2);
//   } else {
//     Serial.println("[Error] Failed to read ASA values");
//   }

//   // 3-3. 파워다운 모드로 복귀 (0x00)
//   // AK8963은 모드를 변경한 후에는 반드시 다시 Power Down으로 갔다가 다른 모드로 가야 안정적임
//   writeRegister(MAG_ADDR, REG_MAG_CNTL1, 0x00);

//   // --- 0.5초 대기 ---
//   delay(500);
// }
