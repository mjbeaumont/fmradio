#include "debug.h"
#include "uart.h"
#include "lcd.h"
#include "util.h"
#include "rda5807.h"
#include <8051.h>

#define S1 P3_0
#define S2 P3_1
#define S3 P3_6
#define S5 P3_7

#define CMD_VOLUME_UP 1
#define CMD_VOLUME_DOWN 0

void lcd_print_num(unsigned int num) {
  unsigned char buf[5];
  unsigned char pos = 0;

  do {
    buf[pos++] = '0' + (num % 10);
    num /= 10;
  } while (num > 0);

  while (pos > 0) {
    lcd_data(buf[--pos]);
  }
}

void update_vol(void) {
  unsigned char vol = rda5807_get_volume();
  lcd_set_cursor(1, 4);
  if (vol >= 10) {
    lcd_data('0' + (vol / 10));
    lcd_data('0' + (vol % 10));
  } else {
    lcd_data(' ');
    lcd_data('0' + vol);
  }
}

void update_freq(void) {
  unsigned int freq = rda5807_get_freq();
  lcd_set_cursor(1, 11);
  if (freq < 1000) {
    lcd_data(' ');
  }
  lcd_print_num(freq / 10);
  lcd_data('.');
  lcd_data('0' + freq % 10);
}

void init_lcd(void) {
  lcd_init();
  lcd_set_cursor(0,0);
  lcd_print("=== FM Radio ===");

  lcd_set_cursor(1, 0);
  lcd_print("Vol:");
  update_vol();
  lcd_set_cursor(1, 7);
  lcd_print("Fre:");
  update_freq();
}

void change_volume(unsigned char direction) {
  unsigned char current_volume = rda5807_get_volume();
  if (direction == CMD_VOLUME_UP && current_volume < 15) {
    rda5807_set_volume(current_volume + 1);
  } else if (direction == CMD_VOLUME_DOWN && current_volume > 1) {
    rda5807_set_volume(current_volume - 1);
  }
}



void main(void) {
  unsigned char prev_s1 = 1;
  unsigned char prev_s2 = 1;
  unsigned char prev_s3 = 1;
  unsigned char prev_s5 = 1;
  

  uart_init();
  rda5807_init();
  rda5807_set_volume(1);
  rda5807_set_freq(939);

  init_lcd();

  while(1) {
    if (S1 == 0 && prev_s1 == 1) {
      change_volume(CMD_VOLUME_DOWN);
      update_vol();
    }
    prev_s1 = S1;

    if (S2 == 0 && prev_s2 == 1) {
      change_volume(CMD_VOLUME_UP);
      update_vol();
    }
    prev_s2 = S2;


    if (S3 == 0 && prev_s3 == 1) {
      rda5807_seek_down();
      update_freq();
    }
    prev_s3 = S3;

    if (S5 == 0 && prev_s5 == 1) {
      rda5807_seek_up();
      update_freq();
    }
    prev_s5 = S5;
  }
}
