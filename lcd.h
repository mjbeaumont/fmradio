#ifndef LCD_H
#define LCD_H

void lcd_init(void);
void lcd_command(unsigned char cmd);
void lcd_data(unsigned char ch);
void lcd_print(char* message);
void lcd_set_cursor(unsigned char row, unsigned char col);

#endif
