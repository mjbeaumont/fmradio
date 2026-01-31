#include "rda5807.h"
#include "i2c.h"
#include <8051.h>

#define RDA5807_REG_W 0x20
#define RDA5807_REG_R 0x21
#define STATUS_SEEK_TUNE_COMPLETE 0x4000
#define CMD_SEEK_UP 0x0300
#define CMD_SEEK_DOWN 0x0100
#define CMD_CLEAR_SEEK 0xFCFF 

static unsigned int register_state[6];

void rda5807_send_data(unsigned char mode) {
  i2c_start();
  i2c_write_byte(mode); // enable write mode
  for(int reg=0;reg<6;reg++) {
    i2c_write_byte(register_state[reg] >> 8); // send high byte
    i2c_write_byte(register_state[reg] & 0x00FF);  // send low byte
  }
  i2c_stop();
}

void rda5807_init(void) {
  register_state[0] = 0xD005; // turn on, enable a few performance boosts
  register_state[1] = 0x0000; 
  register_state[2] = 0x0000;
  register_state[3] = 0x0887;  // LNA_PORT_SEL = 2, SEEKTH = 8, VOLUME = 7
  register_state[4] = 0x0000;
  register_state[5] = 0x0000;

  rda5807_send_data(RDA5807_REG_W);
}

unsigned int rda5807_read_status(void) {
  unsigned int status;
  i2c_start();
  i2c_write_byte(RDA5807_REG_R);
  status = i2c_read_byte(1) << 8;
  status |= i2c_read_byte(0);
  i2c_stop();

  return status;
}

void rda5807_wait_tune_complete(void) {
  while(!(rda5807_read_status() & STATUS_SEEK_TUNE_COMPLETE));
}

void rda5807_set_freq(unsigned int freq) {
  // calculate channel from frequency
  unsigned int channel = freq - 870;  

  // set correct registers
  register_state[1] = (channel << 6) | 0x10; // shift channel into top 10 bits, set TUNE bit

  rda5807_send_data(RDA5807_REG_W);

  rda5807_wait_tune_complete();

  register_state[1] = 0;

  rda5807_send_data(RDA5807_REG_W);
}

void rda5807_seek_up(void) {
  register_state[0] |= CMD_SEEK_UP;

  rda5807_send_data(RDA5807_REG_W);

  rda5807_wait_tune_complete();

  register_state[0] &= CMD_CLEAR_SEEK; // clear seek bit 8

  rda5807_send_data(RDA5807_REG_W);
}

void rda5807_seek_down(void) {
  register_state[0] |= CMD_SEEK_DOWN;

  rda5807_send_data(RDA5807_REG_W);

  rda5807_wait_tune_complete();

  register_state[0] &= CMD_CLEAR_SEEK; // clear seek bit 8

  rda5807_send_data(RDA5807_REG_W);
}

unsigned char rda5807_get_volume(void) {
  return register_state[3] & 0x000F;
}

void rda5807_set_volume(unsigned char vol) {
  register_state[3] &= ~0x000F; 
  register_state[3] |= (vol & 0x0F); 

  rda5807_send_data(RDA5807_REG_W);
}

unsigned int rda5807_get_freq(void) {
  unsigned int status = rda5807_read_status();
  unsigned int channel = status & 0x3FF; 
  return channel + 870;
}
