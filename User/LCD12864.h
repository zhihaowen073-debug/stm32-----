#ifndef __LCD12864_H
#define __LCD12864_H
#include<stm32f10x.h>

// === GPIO_Pin 定义（stm32f10x.h 不包含标准外设库时补充）===
#ifndef GPIO_Pin_0
#define GPIO_Pin_0    ((uint16_t)0x0001)
#define GPIO_Pin_1    ((uint16_t)0x0002)
#define GPIO_Pin_2    ((uint16_t)0x0004)
#define GPIO_Pin_3    ((uint16_t)0x0008)
#define GPIO_Pin_4    ((uint16_t)0x0010)
#define GPIO_Pin_5    ((uint16_t)0x0020)
#define GPIO_Pin_6    ((uint16_t)0x0040)
#define GPIO_Pin_7    ((uint16_t)0x0080)
#define GPIO_Pin_8    ((uint16_t)0x0100)
#define GPIO_Pin_9    ((uint16_t)0x0200)
#define GPIO_Pin_10   ((uint16_t)0x0400)
#define GPIO_Pin_11   ((uint16_t)0x0800)
#define GPIO_Pin_12   ((uint16_t)0x1000)
#define GPIO_Pin_13   ((uint16_t)0x2000)
#define GPIO_Pin_14   ((uint16_t)0x4000)
#define GPIO_Pin_15   ((uint16_t)0x8000)
#endif

// === 控制引脚 ===
#define EN    GPIO_Pin_2
#define EN_PORT   GPIOA
#define RS    GPIO_Pin_0
#define RS_PORT   GPIOA
#define RW    GPIO_Pin_1
#define RW_PORT   GPIOA
#define PSB   GPIO_Pin_3
#define PSB_PORT  GPIOA
#define RST   GPIO_Pin_4
#define RST_PORT  GPIOA

// === 数据端口 ===
#define DATA_PORT  GPIOB
#define DATA_OFFSET  5

#define DATA_OUT(d)  (DATA_PORT->ODR = \
    (DATA_PORT->ODR & ~(0xFF << DATA_OFFSET)) | \
    (((d) & 0xFF) << DATA_OFFSET))

// === 方向按键（PA5=右, PA6=上, PA7=左, PA8=下）===
#define KEY_R  5
#define KEY_U  6
#define KEY_L  7
#define KEY_D  8
#define KEY_MASK  ((1<<KEY_R)|(1<<KEY_U)|(1<<KEY_L)|(1<<KEY_D))

//---声明--//
extern const unsigned char SnakeType[][8];
extern const unsigned char Text_GLUTTONOUS_SNAKE[];
extern const unsigned char Text_PRESS_KEY[];
extern const unsigned char Text_GAME_OVER[];
extern unsigned char SnakeStyle[8][16];
extern unsigned char snake_x[32];
extern unsigned char snake_y[32];
extern unsigned char snake_lon;
extern unsigned char snake_dir; 
extern unsigned int seed;
extern unsigned char eat_food;
extern unsigned char game_state;
extern unsigned char score;

void Lcd_clean(void);
void Lcd_Init(void);
void Lcd_WriteCmd(unsigned char cmd);
void Lcd_WriteData(unsigned char dat);
unsigned char lcd_Read_data(void);
void Lcd_WriteGDRAM(unsigned char row, unsigned char col,
                     unsigned char high_byte, unsigned char low_byte);
void Lcd_ReadGDRAM(unsigned char row, unsigned char col);
void Lcd_DrawPoint(unsigned char x,unsigned char y);
void Lcd_drawSPiece(unsigned char s_row,unsigned char s_col,unsigned char st);
void Snake_Init(void);
unsigned char dir_key(void);
unsigned char random_byte(void);
void GenerateFood(void);
void Snake_move(void);
void ShowText(unsigned char start_row, unsigned char start_col,
              const unsigned char *text, unsigned char len);
#endif
