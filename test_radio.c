#include "uart.h"
#include "rda5807.h"
#include "util.h"
#include <8051.h>

void main(void) {
  uart_init();
  uart_print("Initializing radio\r\n");

  rda5807_init();
  rda5807_set_freq(939);

  for(int i=0;i<100;i++) long_delay();
  long_delay();
  uart_print("Setting Volume to 15");
  rda5807_set_volume(15);
  for(int j=0;j<100;j++) long_delay();
  uart_print("Setting volume to 1");
  rda5807_set_volume(1);


  while(1);
}
