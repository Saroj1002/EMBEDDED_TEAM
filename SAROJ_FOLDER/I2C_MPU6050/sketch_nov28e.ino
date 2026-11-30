#include <Wire.h>

void setup() {
  Serial.begin(9600);
  Wire.begin();

  // Wake up sensor
  Wire.beginTransmission(0x68);//SELECTING THE SLAVE
  Wire.write(0x6B);//SELECTING THE MEMORY ADDRESS IN SLAVE WHICH IS THE POWER MANAGEMENT REG
  //IN REG MAP > 107 REG ADDR > POWER MANAGEMENT REG
  Wire.write(0);//ENABLING THE SLAVE MEANS WAKING UP THE SENSOR BY MAKING THE 6TH BIT AS ZERO 
  //(NOTE HERE ALL BITS ARE MADE ZERO AND IT DOESNT EFFECT THE NORMAL FUNCTION)
  Wire.endTransmission();//COMPLETING THE TRANSMISSION
}

void loop() {
  Wire.beginTransmission(0x68);
  Wire.write(0x3B);  // ACCEL_XOUT_H// WRITING THE ADDRESS FROM WHERE NEED TO READ THE DATA 
  Wire.endTransmission(false);//REPEATED START MEANS IT WILL NOT STOP AND ASK TO START AGAIN FOR READING

  Wire.requestFrom(0x68, 6);//REQUEST TO READ 6 BYTES STARTING 0X3B

  if (Wire.available() >= 6) {//WAITING TO RECIEVE 6 BYTES IN THE I2C BUFFER
    int16_t ax = Wire.read() << 8 | Wire.read();
    int16_t ay = Wire.read() << 8 | Wire.read();
    int16_t az = Wire.read() << 8 | Wire.read();
//so wire.read() will take one byte one byte  from the i2c buffer
    Serial.print("AX=");
  
  }

  delay(500);
}