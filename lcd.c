#include "util.h"
#include <8051.h>

#define LCD_RS P1_0
#define LCD_RW P1_1
#define LCD_E  P1_2
#define LCD_D4 P0_4
#define LCD_D5 P0_5
#define LCD_D6 P0_6
#define LCD_D7 P0_7


void pulse_e(void) {
  LCD_E = 1;
  short_delay();
  LCD_E = 0;
  short_delay();
}

void send_nibble(unsigned char nibble) {
  // only setting high pins on P0
  P0 = (0X0F & P0) | (nibble << 4);
  pulse_e();
}

void send_command(unsigned char cmd) {
  // send high nibble
  send_nibble(cmd >> 4);
  // send low nibble
  send_nibble(cmd & 0x0F);
}

void lcd_command(unsigned char cmd) {
  LCD_RS = 0;
  LCD_RW = 0;
  send_command(cmd);
}

void lcd_data(unsigned char cmd) {
  LCD_RS = 1;
  LCD_RW = 0;
  send_command(cmd);
}

// initialize LCD in 4-bit mode
void lcd_init(void) {
  // need at least 40ms delay after boot
  for(int i=0;i<10;i++) long_delay();
  LCD_RS = 0;
  LCD_RW = 0;
  // initialization sequence
  send_nibble(0x3);
  long_delay();
  send_nibble(0x3);
  short_delay();
  send_nibble(0x3);
  send_nibble(0x2);

  lcd_command(0x28); // 4-bit mode, 2-line, 5x8
  lcd_command(0x08); // display off
  lcd_command(0x01); // clear display
  long_delay(); 
  lcd_command(0x06); // entry mode: increment cursor
  lcd_command(0x0C); // display on
};

void lcd_print(char* message) {
  while(*message) {
    lcd_data(*message);
    message++;
  }
}

void lcd_set_cursor(unsigned char row, unsigned char col) {
  if (row == 0) {
    lcd_command(0x80 + col);
  } else {
    lcd_command(0xC0 + col);
  }
}
