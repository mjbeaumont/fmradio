#include "debug.h"
#include "uart.h"
#include <8051.h>



unsigned char convert_char_to_hex(unsigned char val) {
  if (val < 10) {
    return '0' + val;
  } else {
    return 'A' + (val - 10);
  }
}

void debug_print_num(int val) {
  char values[5];
  unsigned char pos = 0;

  if (val == 0) {
    values[0] = 0;
    pos++;
  } else {
    if (val < 0) {
      uart_send('-');
      val = -val;
    }

    while (val > 0) {
      values[pos] = val % 10;
      val /= 10;
      pos++;
    }
  }


  for(int i=pos - 1;i>=0;i--) {
    uart_send('0' + values[i]);
  }
}

void debug_print_hex(unsigned char val) {
  unsigned char high_nibble = val >> 4;
  unsigned char low_nibble = val & 0X0F;

  uart_print("0x");
  uart_send(convert_char_to_hex(high_nibble));
  uart_send(convert_char_to_hex(low_nibble));
  
}

