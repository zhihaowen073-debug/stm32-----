#ifndef _TIMER_H
#define _TIMER_H

void Timer2_Init(void);
extern volatile unsigned char timer_flag; //volatile：此变量会被中断改变

#endif