#include "MPU6050.h"

MPU6050::MPU6050() {  //calling a constructor (the same name as the class to clear any garbadge values)
    ax = ay = az = 0;
    gx = gy = gz = 0;
} 

bool MPU6050::begin() {
    Wire.begin();  //activates I2C bus
    writeRegister(PWR_MGMT_1, 0x01); //set the clock to X-axis Gyro with PLL
    writeRegister(SMPRT_DIV, 0x01); //set sample rate to 500Hz
    writeRegister(CONFIG, 0x01); //Activates DLPF and gyro rate and bandwidth to 1kHz and 188Hz 
    writeRegister(GYRO_CONFIG, 0x18); //gyro set to 2000 degree/second
    writeRegister(ACCEL_CONFIG, 0x10); //accel set to 5g
    return true; 
}

void MPU6050::readSensors(){
    uint8_t buffer[14];//accel 6 bytes, temp 2 bytes and 6 gyro bytes

    readRegisters(ACCEL_XOUT_H, 14, buffer); //start to read at ACCEL_XOUT_H and read the rest of the 14 bytes
    
    int16_t raw_ax = (buffer[0] << 8) | buffer[1]; //bit shifting to combine high and low byte into a 16 bit integer
    int16_t raw_ay = (buffer[2] << 8) | buffer[3];
    int16_t raw_az = (buffer[4] << 8) | buffer[5];
    // buffer 6 and 7 contain temperature data which we do not need for our calculations
    int16_t raw_gx = (buffer[8] << 8) | buffer[9];
    int16_t raw_gy = (buffer[10] << 8) | buffer[11];
    int16_t raw_gz = (buffer[12] << 8) | buffer[13];

    //raw values converted to physical values for calculations
    ax = raw_ax /4096.0; //if 8g = 32,768 (for 16 bit) so for 1g = 4096.0
    ay = raw_ay /4096.0;
    az = raw_az /4096.0;

    gx = raw_gx /16.4; //if 2000 degree/second = 32,768 so for 1 degree/second = 16.4
    gy = raw_gy /16.4;
    gz = raw_gz /16.4;
}

//write a single byte to a specific register
void MPU6050::writeRegister(uint8_t reg, uint8_t data){
    Wire.beginTransmission(MPU6050_ADDRESS); //targets the MPU6050 address
    Wire.write(reg); //specifies the register address
    Wire.write(data); //write the data byte
    Wire.endTransmission(true); //send the transmission
}

//Read mutliple bytes from a specific register 
void MPU6050::readRegisters(uint8_t reg, uint8_t count, uint8_t* dest){
    Wire.beginTransmission(MPU6050_ADDRESS); //targets the MPU6050 address
    Wire.write(reg); //specifies the register address
    Wire.endTransmission(false); //send a repeated starting condition to block from connecting to others

    Wire.requestFrom(MPU6050_ADDRESS, count); //request the number of bytes from the register
    for (uint8_t i = 0; i < count; i++){
        if (Wire.available()){ //check if data is available in the buffer
            dest[i] = Wire.read(); //read the data byte
        }
    }
}
