
// #include <Arduino.h> // PlatformIO에서는 이 줄이 필수입니다.
// #include <Wire.h>

// // MPU-9250 I2C 주소 (AD0 핀이 Low일 때 0x68, High일 때 0x69)
// const int MPU_ADDR = 0x68;

// // 주요 레지스터 주소
// const int PWR_MGMT_1 = 0x6B;  // 전원 관리 레지스터
// const int ACCEL_XOUT_H = 0x3B; // 데이터 읽기 시작 주소 (가속도 X 상위 비트)

// // 변환 계수 (기본 설정: Accel +/- 2g, Gyro +/- 250dps 기준)
// // 설정을 변경하면 이 값들도 데이터시트에 맞춰 수정해야 함
// const float ACCEL_SCALE = 16384.0; // LSB/g
// const float GYRO_SCALE = 131.0;    // LSB/(deg/s)

// void setup() {
//   Serial.begin(115200);
//   Wire.begin();

//   // 1. 센서 깨우기 (Wake Up)
//   // MPU-9250은 기본적으로 슬립 모드로 시작하므로 깨워야 함
//   Wire.beginTransmission(MPU_ADDR);
//   Wire.write(PWR_MGMT_1);
//   Wire.write(0); // 0을 쓰면 슬립 모드 해제
//   Wire.endTransmission(true);
  
//   delay(100);
//   Serial.println("MPU-9250 Initialized without library!");
// }

// void loop() {
//   // 2. 데이터 요청
//   // 0x3B부터 순서대로 14바이트를 읽음 (Accel XYZ(6) + Temp(2) + Gyro XYZ(6))
//   Wire.beginTransmission(MPU_ADDR);
//   Wire.write(ACCEL_XOUT_H);
//   Wire.endTransmission(false); // 연결을 유지한 채로 요청(Restart condition)
//   Wire.requestFrom(MPU_ADDR, 14, true);

//   if (Wire.available() == 14) {
//     // 3. 비트 결합 (High Byte << 8 | Low Byte)
//     int16_t ax = (Wire.read() << 8 | Wire.read());
//     int16_t ay = (Wire.read() << 8 | Wire.read());
//     int16_t az = (Wire.read() << 8 | Wire.read());
    
//     int16_t tempRaw = (Wire.read() << 8 | Wire.read());
    
//     int16_t gx = (Wire.read() << 8 | Wire.read());
//     int16_t gy = (Wire.read() << 8 | Wire.read());
//     int16_t gz = (Wire.read() << 8 | Wire.read());

//     // 4. 물리량으로 변환 (실수형)
//     float accelX = ax / ACCEL_SCALE;
//     float accelY = ay / ACCEL_SCALE;
//     float accelZ = az / ACCEL_SCALE;

//     float gyroX = gx / GYRO_SCALE;
//     float gyroY = gy / GYRO_SCALE;
//     float gyroZ = gz / GYRO_SCALE;
    
//     // 온도 변환 공식 (데이터시트 기준)
//     float temperature = (tempRaw / 333.87) + 21.0;

//     // 5. 출력
//     Serial.print("A [g]: "); 
//     Serial.print(accelX); Serial.print(", ");
//     Serial.print(accelY); Serial.print(", ");
//     Serial.print(accelZ);
    
//     Serial.print(" | G [dps]: "); 
//     Serial.print(gyroX); Serial.print(", ");
//     Serial.print(gyroY); Serial.print(", ");
//     Serial.print(gyroZ);

//     Serial.print(" | T [C]: ");
//     Serial.println(temperature);
//   }
  
//   delay(100); // 10Hz 샘플링
// }