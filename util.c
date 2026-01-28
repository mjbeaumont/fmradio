#include <8051.h>

void short_delay(void) {
  for(int i=0;i<50;i++);
}

void long_delay(void) {
  for(int i=0;i<50;i++)
    for(int j=0;i<500;i++);
}
