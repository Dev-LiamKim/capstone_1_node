    // /*
    // * ESP32-C3 + MPU9250_WE Library
    // * Protocol: UDP String ("w,x,y,z")
    // */
    // #include <Arduino.h>
    // #include <Wire.h>
    // #include <WiFi.h>
    // #include <WiFiUdp.h>
    // #include <MPU9250_WE.h> // 이 라이브러리를 사용하세요!

    // const char* ssid = "capstone_test";
    // const char* password = "kim09309";
    // const char* pc_ip = "192.168.137.1";
    // const int udp_port = 4210;

    // #define MPU9250_ADDR 0x68

    // MPU9250_WE mpu = MPU9250_WE(MPU9250_ADDR);
    // WiFiUDP udp;

    // void setup() {
    //     Serial.begin(115200);
    //     //USBSerial.begin(115200);
    //     Wire.begin();
        
    //     //WiFi.begin(ssid, password);
    //     //while (WiFi.status() != WL_CONNECTED) delay(100);
        
    //     // MPU Init
    //     if (!mpu.init()) {
    //         Serial.println("MPU Init Failed");
    //         while (1) delay(1000);
    //     }
    //     Serial.println("MPU Connected!");

    //     // 필수 설정 (Auto Calibration)
    //     Serial.println("Calibrating... DO NOT MOVE!");
    //     delay(1000);
    //     mpu.autoOffsets(); 
    //     Serial.println("Done.");
    // }

    // void loop() {
    //     // 쿼터니언 대신 Euler Angle을 먼저 테스트해보거나,
    //     // MPU9250_WE는 쿼터니언 계산 기능이 내장되어 있지 않을 수 있으니
    //     // 일단 가속도/자이로 값이라도 잘 나오는지 확인해 보세요.
        
    //     xyzFloat gValue = mpu.getGyrValues();
        
    //     // 데이터 전송 (테스트용: 자이로 값)
    //     String packet = String(gValue.x) + "," + String(gValue.y) + "," + String(gValue.z);
        
    //     // udp.beginPacket(pc_ip, udp_port);
    //     // udp.print(packet);
    //     // udp.endPacket();
    //     Serial.println(packet);
    //     delay(20);
    // }