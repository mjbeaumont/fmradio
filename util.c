#include "util.h"

// 1-2ms
void short_delay(void) {
  for(int i=0;i<1000;i++);
}

// 5-10ms
void long_delay(void) {
  for(int i=0;i<5;i++) {
    short_delay();
  }
}
