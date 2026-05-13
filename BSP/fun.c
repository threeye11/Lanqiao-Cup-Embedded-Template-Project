#include "fun.h"

// LED映射
static const uint16_t led_map[4] = {
    GPIO_PIN_8,   // LD1
    GPIO_PIN_9,   // LD2
    GPIO_PIN_10,  // LD3
    GPIO_PIN_11,  // LD4
};
// 存放每个 LED 的目标状态（1=点亮，0=熄灭）
static uint8_t led_state[8] = {0,0,0,0,0,0,0,0};

//key
uint8_t B1cur_state =0;
uint8_t B1last_state =0;
uint8_t B2cur_state =0;
uint8_t B2last_state =0;
uint8_t B3cur_state =0;
uint8_t B3last_state =0;
uint8_t B4cur_state =0;
uint8_t B4last_state =0;

//lcd
char text[50];
uint8_t lcd_mode;

// ==================== LED控制 ====================
void led_show(uint8_t led_id, uint8_t led_mode)
{
    if (led_id > 7) return;
    led_state[led_id] = led_mode ? 1 : 0;
}

void led_update(void)
{

    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
    
    for (uint8_t i = 0; i < 4; i++) {   // 只控制 LD1~LD4，LD5~LD8 强制熄灭
        uint8_t mode = led_state[i];
        HAL_GPIO_WritePin(GPIOC, led_map[i], mode ? GPIO_PIN_RESET : GPIO_PIN_SET);
    }
    // LD5~LD8 强制熄灭（如果 PC12~PC15 被连接到 LED，则全部置高电平熄灭）
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_SET);

    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
}

// ==================== LCD显示 ====================
void lcd_show(void)
{
	uint16_t temp = GPIOC ->ODR;//防止lcd点亮时，led也被点亮
	if (lcd_mode >2) return ;
	if (lcd_mode ==0){
	sprintf(text,"     DATA   ");
	LCD_DisplayStringLine(Line1,(uint8_t *)text);
	
	sprintf(text,"     DATA   ");
	LCD_DisplayStringLine(Line2,(uint8_t *)text);
	
	sprintf(text,"     DATA   ");
	LCD_DisplayStringLine(Line3,(uint8_t *)text);
	}
	
	if (lcd_mode ==1){
	sprintf(text,"     DATA   ");
	LCD_DisplayStringLine(Line1,(uint8_t *)text);
	
	sprintf(text,"     666   ");
	LCD_DisplayStringLine(Line2,(uint8_t *)text);
	
	sprintf(text,"     DATA   ");
	LCD_DisplayStringLine(Line3,(uint8_t *)text);
	}
	
	if (lcd_mode ==2){
	sprintf(text,"     DATA   ");
	LCD_DisplayStringLine(Line1,(uint8_t *)text);
	
	sprintf(text,"     777   ");
	LCD_DisplayStringLine(Line2,(uint8_t *)text);
	
	sprintf(text,"     DATA   ");
	LCD_DisplayStringLine(Line3,(uint8_t *)text);
	}
	GPIOC ->ODR =temp;
}

// ==================== 按键控制 ====================
void key_scan(void)
{
	B1cur_state =HAL_GPIO_ReadPin(GPIOB , GPIO_PIN_0);
	B2cur_state =HAL_GPIO_ReadPin(GPIOB , GPIO_PIN_1);
	B3cur_state =HAL_GPIO_ReadPin(GPIOB , GPIO_PIN_2);
	B4cur_state =HAL_GPIO_ReadPin(GPIOA , GPIO_PIN_0);
	
	if (B1cur_state ==0 && B1last_state == 1)
	{
		static uint8_t led_swit;
		led_swit =!led_swit;
		lcd_mode =(lcd_mode+1 )%3;
		lcd_show();
		led_state[0] =led_swit;
	}
	if (B2cur_state ==0 && B2last_state == 1)
	{
		led_state[1]=0;
	}
	if (B3cur_state ==0 && B3last_state == 1)
	{
		led_state[1]=1;
	}
	if (B4cur_state ==0 && B4last_state == 1)
	{
		
	}
	B1last_state =B1cur_state;
	B2last_state =B2cur_state;
	B3last_state =B3cur_state;
	B4last_state =B4cur_state;
}

