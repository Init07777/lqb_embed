#ifndef KEY
#define KEY
uint8_t B1_KEY();
uint8_t B2_KEY();
uint8_t B3_KEY();
#endif

#ifndef ADC
#define ADC
double VOL_GET();
#endif

#ifndef LCD
#define LCD
void lcd_show();
#endif

#ifndef e2prom
#define e2prom
void e2prom_write(uint8_t address, uint8_t data);
uint8_t e2prom_read(uint8_t address);
#endif
