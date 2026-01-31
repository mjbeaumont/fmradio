#ifndef RDA5807_H
#define RDA5807_H

void rda5807_init(void);
void rda5807_set_freq(unsigned int freq);
unsigned int rda5807_get_freq(void);
void rda5807_seek_up(void);
void rda5807_seek_down(void);
void rda5807_set_volume(unsigned char vol);
unsigned char rda5807_get_volume(void);
unsigned int rda5807_read_status(void);

#endif


