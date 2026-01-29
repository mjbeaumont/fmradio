#include "debug.h"
#include "uart.h"
#include <8051.h>

void main(void) {
  unsigned char hex_to_print = 38;
  int dec_to_print_1 = 236;
  int dec_to_print_2 = 0;
  int dec_to_print_3 = -1362;

  uart_init();
  uart_print("Hello from FM Radio\r\n");
  debug_print_hex(hex_to_print);
  uart_print("\r\n");
  debug_print_num(dec_to_print_1);
  uart_print("\r\n");
  debug_print_num(dec_to_print_2);
  uart_print("\r\n");
  debug_print_num(dec_to_print_3);
  uart_print("\r\n");

  while(1);
}
