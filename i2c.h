#ifndef I2C_H
#define I2C_H

void i2c_start(void);
void i2c_stop(void);
unsigned char i2c_write_byte(unsigned char byte);
unsigned char i2c_read_byte(unsigned char send_ack);

#endif
