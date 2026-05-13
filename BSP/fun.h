#ifndef __FUN_H__
#define __FUN_H__

//bsp
#include "main.h"
#include "gpio.h"
#include "lcd.h"

//c
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void led_show(uint8_t led_id , uint8_t led_mode);
void led_update(void);
void key_scan(void);
void lcd_show(void);


#endif


