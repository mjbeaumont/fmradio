#include "lcd.h"
#include <8051.h>

void main(void) {
  lcd_init();
  lcd_print("FM Radio");
  lcd_set_cursor(1, 0);
  lcd_print("I love Megan :)");
  while(1);
}
