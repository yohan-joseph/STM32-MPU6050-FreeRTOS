#ifndef MPU6050_H
#define MPU6050_H

#include <Arduino.h>
#include <Wire.h>

class MPU6050 {
public:
    MPU6050(); //Constructor
    bool begin();
    void readSensors();
    float ax, ay, az; //holds the final sensor data
    float gx, gy, gz; 

private:
    const uint8_t MPU6050_ADDRESS = 0x68;
    const uint8_t SMPRT_DIV = 0x19;
    const uint8_t CONFIG = 0x1A;
    const uint8_t GYRO_CONFIG = 0x1B;
    const uint8_t ACCEL_CONFIG = 0x1C;
    const uint8_t PWR_MGMT_1 = 0x6B;
    const uint8_t ACCEL_XOUT_H = 0x3B;

    void writeRegister(uint8_t reg, uint8_t data);
    void readRegisters(uint8_t reg, uint8_t count, uint8_t* dest);
};

#endif


