#include "uart.h"
#include <8051.h>


void uart_init(void) {
  // set timer 1 to auto, leave timer 0 alone
  TMOD |= 0x20;
  // set baud rate to 9600
  TH1 = 0xFD;
  // start timer 1
  TR1 = 1;
  // set serial mode
  SCON = 0x50;
}

void uart_send(char c) {
  SBUF = c;
  while (!TI);
  TI = 0;
}

void uart_print(char *c) {
  while(*c) {
    uart_send(*c);
    c++;
  }
}

char uart_read(void) {
  char c = SBUF;

  // reset receive flag
  RI = 0;
  return c;
}

unsigned char uart_available(void) {
  return RI;
}
