#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <Wire.h>

// --- 라이브러리 추가 ---
// I2Cdev와 MPU6050 라이브러리 (ElectronicCats/MPU6050)
#include "I2Cdev.h"
#include "MPU6050_6Axis_MotionApps20.h" 

// --- 사용자 설정 ---
const char* ssid = "capstone_test";
const char* password = "kim09309";
const char* udpAddress = "192.168.137.1"; // PC IP Address
const int udpPort = 4210;
const int device_id = 5;

// --- MPU 객체 생성 ---
// MPU-6500/9250의 기본 주소는 0x68입니다.
MPU6050 mpu(0x68);

// --- DMP 제어 변수 ---
bool dmpReady = false;  // DMP 초기화 성공 여부
uint8_t mpuIntStatus;   // 인터럽트 상태
uint8_t devStatus;      // 디바이스 상태 (0 = success, !0 = error)
uint16_t packetSize;    // DMP 패킷 크기 (보통 42 bytes)
uint16_t fifoCount;     // 현재 FIFO 버퍼에 있는 바이트 수
uint8_t fifoBuffer[64]; // FIFO 저장 버퍼

// 쿼터니언용 컨테이너
Quaternion q;           // [w, x, y, z]

// --- 데이터 구조체 정의 (변경됨) ---
// 쿼터니언은 소수점이 중요하므로 float(4바이트)로 전송합니다.
// 총 크기: 4 * 4 = 16 바이트
#pragma pack(push, 1)
struct SensorPacket {
    int id;
    float w;
    float x;
    float y;
    float z;
};
#pragma pack(pop)

// --- 전역 객체 ---
// WiFiUDP udp;
SensorPacket packet;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  Wire.setClock(400000); // 400kHz I2C 클럭 (DMP 동작 시 권장)

  // 1. WiFi 연결
  Serial.print("Connecting to WiFi");
  // WiFi.begin(ssid, password);
  // while (WiFi.status() != WL_CONNECTED) {
  //   delay(500);
  //   Serial.print(".");
  // }
  // Serial.println("\nConnected! IP: " + WiFi.localIP().toString());

  // 2. MPU-6500 (DMP) 초기화
  Serial.println("Initializing MPU...");
  mpu.initialize();

  // 연결 확인
  Serial.println(mpu.testConnection() ? "MPU6050 connection successful" : "MPU6050 connection failed");

  // DMP 초기화
  Serial.println("Initializing DMP...");
  devStatus = mpu.dmpInitialize();

  // 자이로 오프셋 설정 (필요시 보정값 입력, 여기선 기본값 0)
  mpu.setXGyroOffset(0);
  mpu.setYGyroOffset(0);
  mpu.setZGyroOffset(0);
  mpu.setZAccelOffset(1788); 

  if (devStatus == 0) {
    // 초기화 성공 시 DMP 활성화
    Serial.println("Enabling DMP...");
    mpu.setDMPEnabled(true);

    // 패킷 크기 가져오기
    packetSize = mpu.dmpGetFIFOPacketSize();
    dmpReady = true;
    Serial.println("DMP ready! Waiting for data...");
  } else {
    // 초기화 실패 (1 = 초기 메모리 로드 실패, 2 = DMP 설정 업데이트 실패)
    Serial.print("DMP Initialization failed (code ");
    Serial.print(devStatus);
    Serial.println(")");
  }
}

void loop() {
  // DMP가 준비되지 않았으면 아무것도 안 함
  if (!dmpReady) return;

  // FIFO에 데이터가 얼마나 찼는지 확인
  fifoCount = mpu.getFIFOCount();

  // 데이터가 너무 꽉 찼으면(오버플로우) 리셋
  if (fifoCount == 1024) {
    mpu.resetFIFO();
    // Serial.println("FIFO overflow!");
  }
  // 패킷 크기만큼 데이터가 모였는지 확인
  else if (fifoCount >= packetSize) {
    // 데이터 읽기
    mpu.getFIFOBytes(fifoBuffer, packetSize);
    
    // 남은 데이터 카운트 갱신 (다음에 읽기 위해)
    fifoCount -= packetSize;

    // --- 3. 쿼터니언 추출 ---
    mpu.dmpGetQuaternion(&q, fifoBuffer);

    // 구조체에 데이터 채우기
    packet.id = device_id;
    packet.w = q.w;
    packet.x = q.x;
    packet.y = q.y;
    packet.z = q.z;

    // --- 4. UDP 전송 (바이너리 모드) ---
    // udp.beginPacket(udpAddress, udpPort);
    // udp.write((uint8_t*)&packet, sizeof(packet));
    // udp.endPacket();

    // 디버깅 (전송되는 값 확인)
    Serial.printf("id: %d, Q: %.2f, %.2f, %.2f, %.2f\n",device_id, q.w, q.x, q.y, q.z); 
    // Serial.printf("Q: %.2f, %.2f, %.2f, %.2f\n",q.w, q.x, q.y, q.z);
  }
}   