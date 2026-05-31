#include "Sensor.h"
#include "Config.h"

SensorManager::SensorManager() : mpu(0x68), dmpReady(false) {}

void SensorManager::init() {
     Wire.begin(I2C_SDA, I2C_SCL);
    Wire.setClock(400000); // 400kHz I2C clock

    Serial.println("Initializing MPU...");
    mpu.initialize();
    Serial.println(mpu.testConnection() ? "MPU6050 connected" : "MPU6050 connection failed");

    Serial.println("Initializing DMP...");
    uint8_t devStatus = mpu.dmpInitialize();

    // 오프셋 설정 (필요시 보정)
    mpu.setXGyroOffset(0);
    mpu.setYGyroOffset(0);
    mpu.setZGyroOffset(0);
    mpu.setZAccelOffset(1788);

    if (devStatus == 0) {
        Serial.println("Enabling DMP...");
        mpu.setDMPEnabled(true);
        packetSize = mpu.dmpGetFIFOPacketSize();
        dmpReady = true;
        Serial.println("DMP ready!");
    } else {
        Serial.print("DMP Init failed code: ");
        Serial.println(devStatus);
    }
}

bool SensorManager::readQuaternion(float &w, float &x, float &y, float &z) {
    if (!dmpReady) return false;

    // FIFO 체크
    fifoCount = mpu.getFIFOCount();

    if (fifoCount == 1024) {
        mpu.resetFIFO();
        // Serial.println("FIFO Overflow!");
        return false;
    }

    if (fifoCount >= packetSize) {
        mpu.getFIFOBytes(fifoBuffer, packetSize);
        
        // DMP 쿼터니언 변환
        mpu.dmpGetQuaternion(&q, fifoBuffer);
        
        w = q.w;
        x = q.x;
        y = q.y;
        z = q.z;
        return true;
    }
    
    return false;
}