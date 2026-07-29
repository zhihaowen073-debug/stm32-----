#include "stm32f10x.h"
#include "lcd12864.h"
#include "Timer2.h"
#include "GPIO_Init.h"
#include <stdio.h>
#include <stdarg.h>


unsigned char key;
int main(void)
{
	
	unsigned char Ti = 0;
	unsigned char key_processed = 0;   // 按键已处理标志，防止长按重复触发

	GPIO_INIT();
	Serial_Init();
	Lcd_Init();
	Lcd_clean();

	GPIO_SetBits(GPIOC,GPIO_Pin_13);
	Delay_ms(1000);
	GPIO_ResetBits(GPIOC,GPIO_Pin_13);

	while(1)
	{
		if(game_state == 0)        // 初始化
		{
			ShowText(2,0,Text_GLUTTONOUS_SNAKE,16);	
			ShowText(4,3,Text_PRESS_KEY,9);
			while((GPIOA->IDR & KEY_MASK) == KEY_MASK);  // 等按下，防止反复ShowText

			if((GPIOA->IDR & KEY_MASK) != KEY_MASK)   // 有按键
			{
				Delay_ms(15);                    // 消抖
				Lcd_clean();
				game_state = 1;
				Snake_Init();
				while((GPIOA->IDR & KEY_MASK) != KEY_MASK);  // 等松手，防止误设方向
			}
		}

		if(game_state == 1)         // 游戏进行
		{
			if(Ti == 0)
			{
				Ti = 1;
				Timer2_Init();       // 只初始化一次
			}
			
			if(!key_processed)    // 按键还未处理才进入
			{
				if((GPIOA->IDR & KEY_MASK) != KEY_MASK)       // 有按键
				{											
						Delay_ms(20);
						key = dir_key();
						if(!((snake_dir == 0 && key == 2) ||  
							(snake_dir == 2 && key == 0) ||
							(snake_dir == 1 && key == 3) ||
							(snake_dir == 3 && key == 1)))
						{
							 printf("[KEY] key=%d, snake_dir(旧)=%d", key, snake_dir);  // ← 打印原始key
							if(key <=3)    //过滤4
								snake_dir = key;
								printf(" → snake_dir(新)=%d\r\n", snake_dir);           // ← 确认方向改变
						}
						key_processed = 1;                     // 标记已处理
				}
				
			}
			if((GPIOA->IDR & KEY_MASK) == KEY_MASK)
			{
				key_processed = 0;                         // 松手后重置
			}

			if(timer_flag == 1)
			{
				Snake_move();
				timer_flag = 0;
			}
		}

		if(game_state == 2)          // 游戏结束
		{
			TIM2->CR1 &= ~TIM_CR1_CEN;      // 关闭定时器
			Lcd_clean();
			ShowText(3,3,Text_GAME_OVER,9);
			while((GPIOA->IDR & KEY_MASK) == KEY_MASK);  // 等按下
			Lcd_clean();
			game_state = 0;
			Ti = 0;
		}
	}
}