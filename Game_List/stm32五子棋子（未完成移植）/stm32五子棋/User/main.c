#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "timerclock.h"
//oled驱动代码来自江协科技
//oled接b6b7b8b9（b7为高电平）
//一个两轴摇杆，x接a0，y接a1，z接a2
//此五子棋小游戏是练习用的，没有考虑太多，如有bug请勿怪！
int x,y,xx,yy,xxx,yyy,xi,yi;
u8 key,keyvalue;
u8 qaq,get;
u8 map[8][9];
u8 p1get=0,p2get=0,p2set,p1set;
u8 win;
void mapini()
{
	u8 a,b;
	for (a=0;a<8;a++)
	for (b=0;b<9;b++)
	{
		map[a][b]=3;
	}
}
void getad()
{
	if (Get_ADC_Value(0,1)>=xi+100||Get_ADC_Value(0,1)<=xi-100||Get_ADC_Value(1,1)>=xi+100||Get_ADC_Value(1,1)<=xi-100)
		{
      x=Get_ADC_Value(0,1);
		  y=Get_ADC_Value(1,1);
			xxx=x/100-xi/100;
			yyy=y/100-xi/100;
			if (xx+xxx/4>0&&xx+xxx/4<128)	xx=xx+xxx/4;
			if (yy+yyy/4>0&&yy+yyy/4<64) yy=yy+yyy/4;
		}
			if (key>1)
		{
		if (GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_2)==0)
					{
							keyvalue=1;
							key=0;
					}
		}
}
void pageini()
{
	u8 p;
	for (p=0;p<11;p++)
	{
		OLED_DrawLine(5+p*7, 0, 5+p*7, 64);
	}
	for (p=0;p<10;p++)
	{
		OLED_DrawLine(5, p*7, 75, p*7);
	}
}
void setapoint()
{
	if (keyvalue==1)
	{
		if (xx>5&&xx<73)
		{
			if (yy>4&&yy<10) {if(map[0][(xx-7)/7]==3){map[0][(xx-7)/7]=1;p1get=1;}}
			else if (yy>10&&yy<18) {if(map[1][(xx-7)/7]==3){map[1][(xx-7)/7]=1;p1get=1;}}
			else if (yy>18&&yy<25) {if(map[2][(xx-7)/7]==3){map[2][(xx-7)/7]=1;p1get=1;}}
			else if (yy>25&&yy<32){if(map[3][(xx-7)/7]==3){map[3][(xx-7)/7]=1;p1get=1;}}
			else if (yy>32&&yy<38) {if(map[4][(xx-7)/7]==3){map[4][(xx-7)/7]=1;p1get=1;}}
			else if (yy>38&&yy<45){if(map[5][(xx-7)/7]==3){ map[5][(xx-7)/7]=1;p1get=1;}}
			else if (yy>45&&yy<52){ if(map[6][(xx-7)/7]==3){map[6][(xx-7)/7]=1;p1get=1;}}
			else if (yy>52&&yy<59) {if(map[7][(xx-7)/7]==3){map[7][(xx-7)/7]=1;p1get=1;}}
		}
	}
}
void getadd(u8 num)
{
	u8 ee,rr;
		for (rr=0;rr<8;rr++)
	{
		for (ee=0;ee<9;ee++)
			{
				if (map[rr][ee]==3) {map[rr][ee]=num;get=1;break;}
			}
			if (get==1) {get=0;break;}
	}
}
void judge()
{
	u8 v,vv;
	for(v=0;v<8;v++)
	for (vv=0;vv<9;vv++)
	{
		          if ((map[v][vv]==2)&&(map[v][vv+1]==2)&&(map[v][vv+2]==2)&&(map[v][vv+3]==2)&&(map[v][vv+4]==2)) {win=2;break;}
				    	if ((map[v][vv]==2)&&(map[v+1][vv]==2)&&(map[v+2][vv]==2)&&(map[v+3][vv]==2)&&(map[v+4][vv]==2)) {win=2;break;}
							if ((map[v][vv]==2)&&(map[v+1][vv+1]==2)&&(map[v+2][vv+2]==2)&&(map[v+3][vv+3]==2)&&(map[v+4][vv+4]==2)) {win=2;break;}
							if ((map[v][vv]==2)&&(map[v+1][vv-1]==2)&&(map[v+2][vv-2]==2)&&(map[v+3][vv-3]==2)&&(map[v+4][vv-4]==2)) {win=2;break;}
		          if ((map[v][vv]==1)&&(map[v][vv+1]==1)&&(map[v][vv+2]==1)&&(map[v][vv+3]==1)&&(map[v][vv+4]==1)) {win=1;break;}
			       	if ((map[v][vv]==1)&&(map[v+1][vv]==1)&&(map[v+2][vv]==1)&&(map[v+3][vv]==1)&&(map[v+4][vv]==1)) {win=1;break;}
							if ((map[v][vv]==1)&&(map[v+1][vv+1]==1)&&(map[v+2][vv+2]==1)&&(map[v+3][vv+3]==1)&&(map[v+4][vv+4]==1)) {win=1;break;}
							if ((map[v][vv]==1)&&(map[v+1][vv-1]==1)&&(map[v+2][vv-2]==1)&&(map[v+3][vv-3]==1)&&(map[v+4][vv-4]==1)) {win=1;break;}
													
  }
}
void repoint()
{
	u8 r,e,ee;
	for(r=0;r<8;r++)
{
	for (e=0;e<9;e++)
	{
				if ((map[r][e]==1)&&(map[r+1][e]==1)&&(map[r+2][e]==1)&&(map[r+3][e]==1))
				{
					if (map[r-1][e]==3) {map[r-1][e]=2;p2get=1;break;}else if(map[r+4][e]==3){map[r+4][e]=2;p2get=1;break;} 
				}
					if ((map[r][e]==1)&&(map[r][e+1]==1)&&(map[r][e+2]==1)&&(map[r][e+3]==1))
					{
						if (map[r][e-1]==3) {map[r][e-1]=2;p2get=1;break;}else if(map[r][e+4]==3){map[r][e+4]=2;p2get=1;break;} 
					}
					if ((map[r][e]==1)&&(map[r+1][e+1]==1)&&(map[r+2][e+2]==1)&&(map[r+3][e+3]==1))
			{
				if (map[r-1][e-1]==3){map[r-1][e-1]=2;p2get=1;break;}else if (map[r+4][e+4]==3){map[r+4][e+4]=2;p2get=1;break;}
			}
			if ((map[r][e]==1)&&(map[r-1][e+1]==1)&&(map[r-2][e+2]==1)&&(map[r-3][e+3]==1))
			{
				if (map[r-4][e+4]==3){map[r-4][e+4]=2;p2get=1;break;}else if (map[r+1][e-1]==3){map[r+1][e-1]=2;p2get=1;break;}//优先三个棋子无缺口
			}
	
			if ((map[r][e]==1)&&(map[r+3][e]==1)&&(map[r-1][e]==3)&&(map[r+4][e]==3))    //其次三个棋子有缺口
				{
					if (map[r+1][e]==1) { if(map[r+2][e]==3){map[r+2][e]=2;p2get=1;break;}}
					if (map[r+2][e]==1) { if(map[r+1][e]==3){map[r+1][e]=2;p2get=1;break;}} 
				}
					if ((map[r][e]==1)&&(map[r][e+3]==1)&&(map[r][e-1]==3)&&(map[r][e+4]==3))
					{
							if (map[r][e+1]==1) { if(map[r][e+2]==3){map[r][e+2]=2;p2get=1;break;}}
					    if (map[r][e+2]==1) { if(map[r][e+1]==3){map[r][e+1]=2;p2get=1;break;}} 
					}
					if ((map[r][e]==1)&&(map[r+3][e+3]==1)&&(map[r-1][e-1]==3)&&(map[r+4][e+4]==3))
			{
				if (map[r+1][e+1]==1){if (map[r+2][e+2]==3){map[r+2][e+2]=2;p2get=1;break;}}else if (map[r+2][e+2]==1){if (map[r+1][e+1]==3){map[r+1][e+1]=2;p2get=1;break;}}
			}
			if ((map[r][e]==1)&&(map[r-3][e+3]==1)&&(map[r+1][e-1]==3)&&(map[r-4][e+4]==3))
			{
				if (map[r-1][e+1]==1){if (map[r-2][e+2]==3) {map[r-2][e+2]=2;p2get=1;break;}}else if (map[r-2][e+2]==1){if (map[r-1][e+1]==3) {map[r-1][e+1]=2;p2get=1;break;}}
			}

						if ((map[r][e]==1)&&(map[r+3][e]==1))         //再次三个棋子有缺口，但堵住一头
				{
					if (map[r+1][e]==1) { if(map[r+2][e]==3){map[r+2][e]=2;p2get=1;break;}}
					if (map[r+2][e]==1) { if(map[r+1][e]==3){map[r+1][e]=2;p2get=1;break;}} 
				}
					if ((map[r][e]==1)&&(map[r][e+3]==1))
					{
							if (map[r][e+1]==1) { if(map[r][e+2]==3){map[r][e+2]=2;p2get=1;break;}}
					    if (map[r][e+2]==1) { if(map[r][e+1]==3){map[r][e+1]=2;p2get=1;break;}} 
					}
					if ((map[r][e]==1)&&(map[r+3][e+3]==1))
			{
				if (map[r+1][e+1]==1){if (map[r+2][e+2]==3){map[r+2][e+2]=2;p2get=1;break;}}else if (map[r+2][e+2]==1){if (map[r+1][e+1]==3){map[r+1][e+1]=2;p2get=1;break;}}
			}
			if ((map[r][e]==1)&&(map[r-3][e+3]==1))
			{
				if (map[r-1][e+1]==1){if (map[r-2][e+2]==3) {map[r-2][e+2]=2;p2get=1;break;}}else if (map[r-2][e+2]==1){if (map[r-1][e+1]==3) {map[r-1][e+1]=2;p2get=1;break;}}
			}
			
				if ((map[r][e]==1)&&(map[r+1][e]==1)&&(map[r+2][e]==1)&&(map[r-1][e]==3)&&(map[r+3][e]==3))     //再再次三个棋子无缺口，但堵住一头
				{
					if (map[r-1][e]==3) {map[r-1][e]=2;p2get=1;break;}else if(map[r+3][e]==3){map[r+3][e]=2;p2get=1;break;} 
				}
			if ((map[r][e]==1)&&(map[r][e+1]==1)&&(map[r][e+2]==1)&&(map[r][e-1]==3)&&(map[r][e+3]==3))
					{
						if (map[r][e-1]==3) {map[r][e-1]=2;p2get=1;break;}else if(map[r][e+3]==3){map[r][e+3]=2;p2get=1;break;} 
					}

			if ((map[r][e]==1)&&(map[r+1][e+1]==1)&&(map[r+2][e+2]==1)&&(map[r-1][e-1]==3)&&(map[r+3][e+3]==3))
			{
				if (map[r-1][e-1]==3){map[r-1][e-1]=2;p2get=1;break;}else if (map[r+3][e+3]==3){map[r+3][e+3]=2;p2get=1;break;}
			}
			if ((map[r][e]==1)&&(map[r-1][e+1]==1)&&(map[r-2][e+2]==1)&&(map[r-3][e+3]==3)&&(map[r+1][e-1]==3))
			{
				if (map[r-3][e+3]==3){map[r-3][e+3]=2;p2get=1;break;}else if (map[r+1][e-1]==3){map[r+1][e-1]=2;p2get=1;break;}
			}

	}
	if (p2get==1) {p2get=0;p2set=1;break;}
	if (r==7&&e==8&&p2get==0) {p2set=0;break;}
}
	p1get=0;
	if (p2set==0)
	{
		for(r=0;r<8;r++)
		{
  	for (e=0;e<9;e++)
		{
			if (map[r][e]==1) {
			ee=0;if (qaq==0) {for (ee=0;ee<9;ee++) {if (map[r][e+ee]==3) {map[r][e+ee]=2;break;}if (e+ee==8) {qaq=1;break;}}}
			if (qaq==1)  {for (ee=0;ee<8;ee++){if (map[r+ee][e]==3){map[r+ee][e]=2;break;}if (r+ee==7) {qaq=2;break;}}}
			if (qaq==2) {for (ee=0;ee<8;ee++){if (map[r+ee][r+ee]==3){map[r+ee][r+ee]=2;break;}if (r+ee==7||e+ee==8){qaq=3;break;}}}
			if (qaq==3) getadd(2);
			p2set=1;break;
			}
		}
			if (p2set==1) {break;}
		}
	}
	p2set=0;
}
void drawmap()
{
	u8 j,k;
	for (j=0;j<8;j++)
	for (k=0;k<9;k++)
	{
		if (map[j][k]==1) OLED_DrawCircle(5+k*7+7, j*7+7,2,OLED_UNFILLED );
		else if (map[j][k]==2) OLED_DrawCircle(5+k*7+7, j*7+7,2,OLED_FILLED );
		
	}
}
int main(void)
{
	OLED_Init();
	timerini();
  ADC1_Init();
	xi=Get_ADC_Value(0,1);
	yi=Get_ADC_Value(1,1);
	pageini();
	OLED_ReverseArea(0, 0, 128, 64);
	mapini();
	while (1)
	{
		if (win==0)
		{
	OLED_ClearArea(0, 0, 128, 64);
		getad();
		pageini();
		setapoint();
		 judge();
		 if (p1get==1)	repoint();
		drawmap();
		OLED_DrawLine(xx-2, yy-2, xx+2,yy+2);
		OLED_DrawLine(xx+2, yy-2, xx-2, yy+2);
		OLED_ReverseArea(0, 0, 128, 64);
	/*	OLED_ShowNum(75, 30,wina,2, OLED_8X16);
		OLED_ShowNum(95, 30,winb,2, OLED_8X16);
		*/
		OLED_Update();
		keyvalue=0;
		}
	else if (win==1)
	{
		OLED_ShowString(60,30,"YOU WIN!", OLED_8X16);OLED_Update();
	}
	else if (win==2)
	{
		OLED_ShowString(60,30,"YOU LOST!", OLED_8X16);OLED_Update();
	}
	}
}

void TIM2_IRQHandler(void)
{
	if (TIM_GetFlagStatus(TIM2,TIM_FLAG_Update)==SET)
	{
				key++;if (key>10) key=5;
		   qaq++;
		   if (qaq>=3) qaq=0;
	}
	  TIM_ClearFlag(TIM2,TIM_FLAG_Update);
}
