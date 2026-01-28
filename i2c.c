#include "i2c.h"
#include <8051.h>

#define SDA P2_6  
#define SCL P2_7
#define ACK 0
#define NACK 1

void i2c_delay(void) {
  for (int i=0;i<10;i++);
}

void i2c_start(void) {
  // release SCL, SDA
  SCL = 1;
  SDA = 1;
  i2c_delay();
  // pull SDA low
  SDA = 0;
  i2c_delay();
  //  SDA falls to signal beginning
  SCL = 0;
}

void i2c_stop(void) {
  // ensure SDA is low
  SDA = 0;
  i2c_delay();
  // release clock
  SCL = 1;
  i2c_delay();
  // SDA rises to signal end
  SDA = 1;
}

unsigned char i2c_write_byte(unsigned char byte) {
  unsigned char i, ack;

  for (i=0;i<8;i++) {
    SDA = (byte & 0x80) ? 1 : 0;
    i2c_delay();
    SCL = 1;
    i2c_delay();
    SCL = 0;
    byte <<= 1;
  }

  // release SDA so slave can respond
  SDA = 1;
  i2c_delay();
  SCL = 1;
  i2c_delay();
  ack = SDA;
  SCL = 0;

  return ack;
}

unsigned char i2c_read_byte(unsigned char send_ack) {
  unsigned char i, byte = 0;
  // release SDA
  SDA = 1;

  for(i=0;i<8;i++) {
    SCL = 1;
    i2c_delay();
    byte <<= 1;

    if (SDA) {
      byte |= 1;
    }

    SCL = 0;
    i2c_delay();
  }

  SDA = (send_ack) ? ACK : NACK;
  i2c_delay();
  SCL = 1;
  i2c_delay();
  SCL = 0;

  return byte;
}
