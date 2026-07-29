#include "stm32f10x.h"
#include "lcd12864.h"

unsigned char snake_x[32];   // 蛇身各节列坐标，蛇头在[0]
unsigned char snake_y[32];   // 蛇身各节行坐标
unsigned char tmph=0;        //全局变量读函数的输出
unsigned char tmpl=0;
unsigned char snake_lon;           // 当前长度
unsigned char snake_dir;           // 当前方向：0=右, 1=上, 2=左, 3=下
unsigned char SnakeStyle[8][16];  //这个位置画什么
unsigned int seed;                  //"随机数"
unsigned char eat_food = 0;
unsigned char game_state = 0;        //游戏状态
unsigned char score = 0;
                	//用的时候第一个[]是第几行，第二个[]是第几列
const unsigned char SnakeType[][8]={	//每个8*8区域的显示的内容的取模数据
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,    //空，擦除用，0
	0x38,0x7C,0xFA,0xFF,0xFF,0xFA,0x7C,0x38,	//蛇头方向，右，1
	0x18,0x3C,0x5A,0xFF,0xFF,0xFF,0x7E,0x3C,	//蛇头方向，上，2
	0x1C,0x3E,0x5F,0xFF,0xFF,0x5F,0x3E,0x1C,	//蛇头方向，左，3
	0x3C,0x7E,0xFF,0xFF,0xFF,0x5A,0x3C,0x18,	//蛇头方向，下，4
	0x3C,0x7E,0x7F,0x67,0x67,0x7F,0x7E,0x00,	//蛇身连接，右上，5
	0x00,0x7E,0xFF,0xE7,0xE7,0xFF,0x7E,0x00,	//蛇身连接，右左，6
	0x00,0x7E,0x7F,0x67,0x67,0x7F,0x7E,0x3C,	//蛇身连接，右下，7
	0x3C,0x7E,0xFE,0xE6,0xE6,0xFE,0x7E,0x00,	//蛇身连接，上左，8
	0x3C,0x7E,0x7E,0x66,0x66,0x7E,0x7E,0x3C,	//蛇身连接，上下，9
	0x00,0x7E,0xFE,0xE6,0xE6,0xFE,0x7E,0x3C,	//蛇身连接，左下，10
	0x00,0x06,0x1F,0x7F,0x7F,0x1F,0x06,0x00,	//蛇尾方向，左，11
	0x3C,0x7E,0x7E,0x3C,0x3C,0x18,0x18,0x00,	//蛇尾方向，下，12
	0x00,0x60,0xF8,0xFE,0xFE,0xF8,0x60,0x00,	//蛇尾方向，右，13
	0x00,0x18,0x18,0x3C,0x3C,0x7E,0x7E,0x3C,	//蛇尾方向，上，14
	0x00,0x7E,0x42,0x5A,0x5A,0x42,0x7E,0x00,	//食物，15
	//字库
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,    //16：空格
	0x18,0x24,0x24,0x3C,0x24,0x24,0x24,0x00,    // 17: A
	0x3C,0x20,0x20,0x38,0x20,0x20,0x3C,0x00,    // 18: E
	0x1C,0x20,0x20,0x2C,0x22,0x22,0x1C,0x00,    // 19: G
	0x22,0x24,0x28,0x30,0x28,0x24,0x22,0x00,    // 20: K
	0x20,0x20,0x20,0x20,0x20,0x20,0x3C,0x00,    // 21: L
	0x42,0x66,0x5A,0x42,0x42,0x42,0x42,0x00,    // 22: M
	0x42,0x62,0x52,0x4A,0x46,0x42,0x42,0x00,    // 23: N
	0x1C,0x22,0x22,0x22,0x22,0x22,0x1C,0x00,    // 24: O
	0x3C,0x22,0x22,0x3C,0x20,0x20,0x20,0x00,    // 25: P
	0x3C,0x22,0x22,0x3C,0x28,0x24,0x22,0x00,    // 26: R
	0x1C,0x22,0x30,0x0C,0x06,0x22,0x1C,0x00,    // 27: S
	0x3E,0x08,0x08,0x08,0x08,0x08,0x08,0x00,    // 28: T
	0x22,0x22,0x22,0x22,0x22,0x22,0x1C,0x00,    // 29: U
	0x22,0x22,0x22,0x22,0x14,0x14,0x08,0x00,    // 30: V
	0x22,0x22,0x14,0x14,0x08,0x08,0x08,0x00,    // 31: Y
	//数字 32~41
	0x3C,0x42,0x42,0x42,0x42,0x42,0x3C,0x00,    // 32: 0
	0x08,0x18,0x08,0x08,0x08,0x08,0x1C,0x00,    // 33: 1
	0x3C,0x42,0x02,0x04,0x08,0x10,0x7E,0x00,    // 34: 2
	0x3C,0x42,0x02,0x1C,0x02,0x42,0x3C,0x00,    // 35: 3
	0x04,0x0C,0x14,0x24,0x7E,0x04,0x04,0x00,    // 36: 4
	0x7E,0x40,0x7C,0x02,0x02,0x42,0x3C,0x00,    // 37: 5
	0x1C,0x20,0x40,0x7C,0x42,0x42,0x3C,0x00,    // 38: 6
	0x7E,0x02,0x04,0x08,0x10,0x10,0x10,0x00,    // 39: 7
	0x3C,0x42,0x42,0x3C,0x42,0x42,0x3C,0x00,    // 40: 8
	0x3C,0x42,0x42,0x3C,0x02,0x04,0x38,0x00,    // 41: 9
};//取模方式：横向取模，高位在左

//用索引代表每个字母
//0=空格  1=A  2=E  3=G  4=K  5=L  6=M  7=N
//8=O  9=P  10=R  11=S  12=T  13=U  14=V  15=Y

//"GLUTTONOUS SNAKE"
const unsigned char Text_GLUTTONOUS_SNAKE[] = {
    3,5,13,12,12,8,7,8,13,11, 0, 11,7,1,4,2
};

// "PRESS KEY"
const unsigned char Text_PRESS_KEY[] = {
    9,10,2,11,11, 0, 4,2,15
};

// "GAME OVER"
const unsigned char Text_GAME_OVER[] = {
    3,1,6,2, 0, 8,14,2,10
};

/*========================================
 * 数据端口方向切换（直接写 CRH/CRL，快速）
 *========================================*/
#define DATA_PIN_MASK  (GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7 | \
                        GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 | \
                        GPIO_Pin_11 | GPIO_Pin_12)

static void DATA_SetIn(void)
{
    /* 设为上拉输入 */
    GPIO_InitTypeDef gpio;
    GPIO_StructInit(&gpio);
    gpio.GPIO_Pin  = DATA_PIN_MASK;
    gpio.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(DATA_PORT, &gpio);
}

static void DATA_SetOut(void)
{
    /* 设为推挽输出 */
    GPIO_InitTypeDef gpio;
    GPIO_StructInit(&gpio);
    gpio.GPIO_Pin  = DATA_PIN_MASK;
    gpio.GPIO_Mode = GPIO_Mode_Out_PP;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DATA_PORT, &gpio);
}


static unsigned char Lcd_CheckBusy(void);

void Lcd_Init(void)
{
	/* ST7920 上电后等待 >40ms */
	Delay_ms(50);

	/* === 关键！连发 3 次 0x30，让 ST7920 稳定进入 8 位并行模式 === */
	Lcd_WriteCmd(0x30);          // 第1次：功能设定（8位、基本指令）
	Delay_ms(10);
	Lcd_WriteCmd(0x30);          // 第2次
	Delay_ms(2);
	Lcd_WriteCmd(0x30);          // 第3次
	Delay_ms(2);

	 /* 关显示 → 设置 → 清屏 → 开显示 */
    Lcd_WriteCmd(0x08);
    Lcd_WriteCmd(0x02);
    Lcd_WriteCmd(0x01);
    Delay_ms(5);
    Lcd_WriteCmd(0x0C);
    Lcd_WriteCmd(0x06);

    Delay_ms(5);
}

void Lcd_clean(void)
{
	unsigned char i,j;
	for(j=0;j<8;j++)
	{
		for(i=0;i<64;i++)
		{
			Lcd_WriteGDRAM(i,j,0x00,0x00);
		}
	}
}

/* 忙检测：RS=0 读 DB7，返回 0=空闲 1=忙碌 */
static unsigned char Lcd_CheckBusy(void)
{
    unsigned char busy;
    DATA_SetIn();
    RS_PORT->BSRR = RS << 16;       // RS = 0
    RW_PORT->BSRR = RW;             // RW = 1
    EN_PORT->BSRR = EN;             // EN = 1
    Delay_us(1);
    busy = (DATA_PORT->IDR >> DATA_OFFSET) & 0x80;
    EN_PORT->BSRR = EN << 16;       // EN = 0
    return busy;
}

void Lcd_WriteCmd(unsigned char cmd)
{
	while(Lcd_CheckBusy());
	DATA_SetOut();                   // 切为输出
	RS_PORT->BSRR = RS << 16;       // RS = 0
	RW_PORT->BSRR = RW << 16;       // RW = 0
	DATA_OUT(cmd);
	EN_PORT->BSRR = EN;             // EN = 1
	Delay_us(3);                    // E 高电平 ≥ 450ns
	EN_PORT->BSRR = EN << 16;       // EN = 0
	DATA_SetIn();                    // 切回输入
}

void Lcd_WriteData(unsigned char dat)
{
	while(Lcd_CheckBusy());
	DATA_SetOut();                   // 切为输出
	RS_PORT->BSRR = RS;             // RS = 1
	RW_PORT->BSRR = RW << 16;       // RW = 0
	DATA_OUT(dat);
	EN_PORT->BSRR = EN;             // EN = 1
	Delay_us(3);                    // E 高电平 ≥ 450ns
	EN_PORT->BSRR = EN << 16;       // EN = 0
    DATA_SetIn();
}

unsigned char lcd_Read_data(void)
{
    unsigned char dat;

	while(Lcd_CheckBusy());
	DATA_SetIn();                    // 切输入
    RS_PORT->BSRR = RS;             // RS = 1
    RW_PORT->BSRR = RW;             // RW = 1
    EN_PORT->BSRR = EN;             // EN = 1
    Delay_us(3);                    // 等待 LCD 输出数据
    dat = (DATA_PORT->IDR >> DATA_OFFSET) & 0xFF;
    EN_PORT->BSRR = EN << 16;       // EN = 0

    return dat;
}

void Lcd_WriteGDRAM(unsigned char row, unsigned char col,//row 0~63,col 0~7
                     unsigned char high_byte, unsigned char low_byte)

{
	Lcd_WriteCmd(0x34);

	if(row>31){
		Lcd_WriteCmd(0x80+(row-32));
		Lcd_WriteCmd(0x88+col);
	}
	else{
		Lcd_WriteCmd(0x80+row);
		Lcd_WriteCmd(0x80+col);
	}

	Lcd_WriteData(high_byte);
	Lcd_WriteData(low_byte);
	Lcd_WriteCmd(0x36);
}

void Lcd_ReadGDRAM(unsigned char row, unsigned char col) //row 0~63,col 0~7
{
	Lcd_WriteCmd(0x34);

	if(row>31){
		Lcd_WriteCmd(0x80+(row-32));
		Lcd_WriteCmd(0x88+col);
	}
	else{
		Lcd_WriteCmd(0x80+row);
		Lcd_WriteCmd(0x80+col);
	}
	Delay_us(100);

	lcd_Read_data();                 // 空读（触发地址加载）
	Delay_us(5);
	tmph = lcd_Read_data();          // 高字节
	Delay_us(5);
	tmpl = lcd_Read_data();          // 低字节
}

void Lcd_DrawPoint(unsigned char x,unsigned char y)
{
	unsigned char x_byte, x_bit;

	x &= 0x7F;
	y &= 0x3F;

	x_byte = x/16;
	x_bit = x%16;

	Lcd_ReadGDRAM(y,x_byte);

	if (x_bit < 8)
		Lcd_WriteGDRAM(y, x_byte,tmph|0x01 << (7 - x_bit), tmpl); //修改高8位一个点（或），低8位不变
	else
		Lcd_WriteGDRAM(y, x_byte,tmph,tmpl|0x01 << (15- x_bit) );
}

void Lcd_drawSPiece(unsigned char s_row,unsigned char s_col,unsigned char st) //s_row:8,s_col:16
{
	unsigned char i;
	unsigned char row=s_row*8;   //s_row是一个8*8格子的起始行
	unsigned char col=s_col/2;   //把8分成16
	unsigned char x_HorL=s_col%2;

	if(x_HorL==0)           //高位还是低位
	{
		for(i=0;i<8;i++)
		{
			Lcd_ReadGDRAM(row+i,col);//读改写，读到的高八位tmph和低八位tmpl直接存在全局变量里
			Lcd_WriteGDRAM(row+i,col,SnakeType[st][i],tmpl);  //一行一行画下去
		}                                            //点在高位，低位tmpl不变
	}
	else
	{
		for(i=0;i<8;i++)
		{
			Lcd_ReadGDRAM(row+i,col);       //每次循环读函数，tmph和tmpl自动更新
			Lcd_WriteGDRAM(row+i,col,tmph,SnakeType[st][i]);//点在低位，高位不变
		}
	}
}

void Snake_Init(void)
{
	unsigned char i,j;
	snake_lon = 2;			//长度2
	snake_dir = 0;          // 朝右
	score = 0;

	// 清空 SnakeStyle 所有格子，避免随机数据干扰
	for(i = 0; i < 8; i++)
		for(j = 0; j < 16; j++)
			SnakeStyle[i][j] = 0;

	snake_y[0] = 3;
	snake_x[0] = 3;  // 蛇头

	snake_y[1] = 3;
	snake_x[1] = 2;  // 蛇尾

	// 更新 SnakeStyle
	SnakeStyle[snake_y[0]][snake_x[0]] = 1;   // 蛇头右
	SnakeStyle[snake_y[1]][snake_x[1]] = 11;  // 蛇尾左

	Lcd_drawSPiece(snake_y[0],snake_x[0],SnakeStyle[snake_y[0]][snake_x[0]]);
	Lcd_drawSPiece(snake_y[1],snake_x[1],SnakeStyle[snake_y[1]][snake_x[1]]);
	Lcd_drawSPiece(0,15,32);
	random_byte();          //生成随机值
	GenerateFood();         //生成食物
}

unsigned char dir_key(void)
{
	if((GPIOA->IDR & KEY_MASK) == KEY_MASK)          //无按键
		return 4;

	Delay_ms(20);
	if((GPIOA->IDR & KEY_MASK) != KEY_MASK)
	{
		if(!(GPIOA->IDR & (1<<KEY_R))) return 2;   // PA5 左
		if(!(GPIOA->IDR & (1<<KEY_U))) return 0;   // PA6 右
		if(!(GPIOA->IDR & (1<<KEY_L))) return 1;   // PA7 上
		if(!(GPIOA->IDR & (1<<KEY_D))) return 3;   // PA8 下
	}
	return 4;
}


void Snake_move(void)
{
	unsigned char i;
	unsigned char tail_Type,head_Type;
	unsigned char new_head_x = snake_x[0];
	unsigned char new_head_y = snake_y[0];
	unsigned char old_tail_x = snake_x[snake_lon - 1];
	unsigned char old_tail_y = snake_y[snake_lon - 1];

	eat_food = 0;

	//这里不能直接snake_x[0]++，因为会导致数组移位nake_x[1] = snake_x[0]出错多加;
	if(snake_dir == 0){new_head_x++; head_Type = 1;}
	else if(snake_dir == 1){new_head_y--; head_Type = 2;}
	else if(snake_dir == 2){new_head_x--; head_Type = 3;}
	else if(snake_dir == 3){new_head_y++; head_Type = 4;}

	//吃食物检测
	if(SnakeStyle[new_head_y][new_head_x] == 15)
	{
		eat_food = 1;
		score++;
		if(score<10)
			Lcd_drawSPiece(0,15,score+32);
		else
		{
			Lcd_drawSPiece(0,14,score/10+32);
			Lcd_drawSPiece(0,15,score%10+32);
		}
	}

	//墙壁碰撞检测
	if(new_head_y > 7 || new_head_x >15)
	{
		TIM2->CR1 &= ~TIM_CR1_CEN;      //替代 TR0 = 0，关闭定时器
		game_state = 2;
		return;
	}

	// 自身碰撞检测
	if(eat_food == 0)
	{
		if(SnakeStyle[new_head_y][new_head_x] != 0)
		{
			// 排除旧蛇尾
		    if( !(new_head_y == old_tail_y && new_head_x == old_tail_x) )
		    {
			    TIM2->CR1 &= ~TIM_CR1_CEN;      //替代 TR0 = 0，关闭定时器
			   game_state = 2;
			   return;
		    }
		}
	}

	if(eat_food == 0)
	{
		SnakeStyle[old_tail_y][old_tail_x] = 0;        //擦尾
	}

	for(i=snake_lon-1;i>0;i--)
	{
		snake_y[i] = snake_y[i-1];                //平移
		snake_x[i] = snake_x[i-1];
	}
	snake_x[0] = new_head_x;         //更新0数组
	snake_y[0] = new_head_y;

	if(eat_food == 1)
	{
	    // 旧蛇尾变成新增的最后一节（因为没被擦除，所以保留）
		snake_lon++;
		snake_x[snake_lon - 1] = old_tail_x;
		snake_y[snake_lon - 1] = old_tail_y;
		GenerateFood();
	}

	for(i = 1; i < snake_lon - 1; i++)    //蛇身图案，掐头去尾
	{
		if(snake_y[i-1] == snake_y[i+1])
			SnakeStyle[snake_y[i]][snake_x[i]] = 6;   // 水平
		else if(snake_x[i-1] == snake_x[i+1])
			SnakeStyle[snake_y[i]][snake_x[i]] = 9;   // 垂直
		else if((snake_x[i-1] > snake_x[i] && snake_y[i+1] < snake_y[i]) ||
				(snake_y[i-1] < snake_y[i] && snake_x[i+1] > snake_x[i]))
			SnakeStyle[snake_y[i]][snake_x[i]] = 5;   // 右上
		else if((snake_x[i-1] > snake_x[i] && snake_y[i+1] > snake_y[i]) ||
				(snake_y[i-1] > snake_y[i] && snake_x[i+1] > snake_x[i]))
			SnakeStyle[snake_y[i]][snake_x[i]] = 7;   // 右下
		else if((snake_y[i-1] < snake_y[i] && snake_x[i+1] < snake_x[i]) ||
				(snake_x[i-1] < snake_x[i] && snake_y[i+1] < snake_y[i]))
			SnakeStyle[snake_y[i]][snake_x[i]] = 8;   // 上左
		else
			SnakeStyle[snake_y[i]][snake_x[i]] = 10;  // 左下
	}

	// 尾巴方向
    if(snake_x[snake_lon - 2] > snake_x[snake_lon - 1])
        tail_Type = 11;
    else if(snake_x[snake_lon - 2] < snake_x[snake_lon - 1])
        tail_Type = 13;
    else if(snake_y[snake_lon - 2] < snake_y[snake_lon - 1])
        tail_Type = 12;
    else
        tail_Type = 14;

	SnakeStyle[snake_y[snake_lon - 1]][snake_x[snake_lon - 1]] = tail_Type;
	SnakeStyle[new_head_y][new_head_x] = head_Type;  //新头

	for(i = 1; i < snake_lon - 1; i++)
	    Lcd_drawSPiece(snake_y[i],snake_x[i],SnakeStyle[snake_y[i]][snake_x[i]]);
	Lcd_drawSPiece(old_tail_y,old_tail_x,SnakeStyle[old_tail_y][old_tail_x]);
	Lcd_drawSPiece(snake_y[snake_lon - 1], snake_x[snake_lon - 1], 
		SnakeStyle[snake_y[snake_lon - 1]][snake_x[snake_lon - 1]]);
	Lcd_drawSPiece(new_head_y,new_head_x,SnakeStyle[new_head_y][new_head_x]);
}

unsigned char random_byte(void)
{
    seed = seed * 13 + 7;
    return (unsigned char)(seed & 0xFF);
}

void GenerateFood(void)
{
    unsigned char fx, fy;

    do
    {
        fx = random_byte() % 16;
        fy = random_byte() % 8;
    }
    while(SnakeStyle[fy][fx] != 0);   // 不是空白就重试

    SnakeStyle[fy][fx] = 15;   // 放食物
    Lcd_drawSPiece(fy, fx, 15);
}

// 从网格 (start_row, start_col) 开始显示一串文字
// start_row: 0~7, start_col: 0~15
void ShowText(unsigned char start_row, unsigned char start_col,
              const unsigned char *text, unsigned char len)
{
    unsigned char i;
    for(i = 0; i < len ; i++)
    {
        // 直接取 text[i] 作为索引
        Lcd_drawSPiece(start_row, start_col + i, text[i]+16);
    }
}
