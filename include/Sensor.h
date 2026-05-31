#ifndef SENSOR_H
#define SENSOR_H

#include "I2Cdev.h"
#include "MPU6050_6Axis_MotionApps20.h"
#include <Wire.h>

class SensorManager {
public:
    SensorManager();
    void init();
    bool readQuaternion(float &w, float &x, float &y, float &z);

private:
    MPU6050 mpu;
    bool dmpReady;
    uint16_t packetSize;
    uint16_t fifoCount;
    uint8_t fifoBuffer[64];
    Quaternion q;
};

#endif