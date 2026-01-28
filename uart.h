#ifndef UART_H
#define UART_H

void uart_init(void);
void uart_send(char c);
void uart_print(char *c);
char uart_read(void);
unsigned char uart_available(void);

#endif
