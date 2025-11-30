 #include "stm32f10x.h"                  // Device header
 #include "Delay.h"
void timerini()
{
	TIM_TimeBaseInitTypeDef timer_ini;
	NVIC_InitTypeDef nvic_ini_a;
	
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	TIM_InternalClockConfig(TIM2);
	timer_ini.TIM_ClockDivision=TIM_CKD_DIV1;
	timer_ini.TIM_CounterMode=TIM_CounterMode_Up;
	timer_ini.TIM_Period=10000-1;
	timer_ini.TIM_Prescaler=1800-1;
	timer_ini.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM2,&timer_ini);
	
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	nvic_ini_a.NVIC_IRQChannel=TIM2_IRQn;
	nvic_ini_a.NVIC_IRQChannelCmd=ENABLE;
	nvic_ini_a.NVIC_IRQChannelPreemptionPriority=1;
	nvic_ini_a.NVIC_IRQChannelSubPriority=1;
	NVIC_Init(&nvic_ini_a);
	TIM_Cmd(TIM2,ENABLE);
}
/*
 *==============================================================================
 *函数名称：Drv_Ps2_Gpio_Init
 *函数功能：初始化PS2遥杆引脚
 *输入参数：
 *返回值：无
 *备  注：无
 *==============================================================================
 */
void Drv_Ps2_Gpio_Init (void)
{
	GPIO_InitTypeDef GPIO_InitStructure;   // 定义结构体
	// 开启时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	// X轴检测引脚
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;   // 模拟输入
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	// Y轴检测引脚
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;   // 模拟输入
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	// Z轴检测引脚
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   // 输入上拉
	GPIO_Init(GPIOA, &GPIO_InitStructure);
}
/*
 *==============================================================================
 *函数名称：ADC1_Init
 *函数功能：初始化ADCx
 *输入参数：无
 *返回值：无
 *备  注：无
 *==============================================================================
 */
void ADC1_Init(void)
{
	// 结构体定义
	Drv_Ps2_Gpio_Init ();
	ADC_InitTypeDef ADC_InitStructure;
	
	// 开启时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1,ENABLE);
	
	// 设置ADC分频因子6 72M/6=12,ADC最大时间不能超过14M
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);
	
	// 规则通道配置
	ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 0, ADC_SampleTime_239Cycles5);
	ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 0, ADC_SampleTime_239Cycles5);
	
	// ADC参数配置
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;   // 独立模式
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;   // 非扫描模式	
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;   // 关闭连续转换
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;   // 禁止触发检测，使用软件触发
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;   // 右对齐	
	ADC_InitStructure.ADC_NbrOfChannel = 1;   // 1个转换在规则序列中 也就是只转换规则序列1 
	ADC_Init(ADC1, &ADC_InitStructure);   // ADC初始化
	
	ADC_Cmd(ADC1, ENABLE);   // 开启AD转换器
	
	// ADC校准
	ADC_ResetCalibration(ADC1);   // 重置指定的ADC的校准寄存器
	while(ADC_GetResetCalibrationStatus(ADC1));   // 获取ADC重置校准寄存器的状态
	
	ADC_StartCalibration(ADC1);   // 开始指定ADC的校准状态
	while(ADC_GetCalibrationStatus(ADC1));   // 获取指定ADC的校准程序

	ADC_SoftwareStartConvCmd(ADC1, ENABLE);   // 使能或者失能指定的ADC的软件转换启动功能
}
/*
 *==============================================================================
 *函数名称：Get_ADC_Value
 *函数功能：读取某一规则通道AD值
 *输入参数：ch：规则通道ADC_Channel_x；times：读取次数
 *返回值：无
 *备  注：该函数配置好后，返回的结果是N次后的平均值
 *==============================================================================
 */
u16 Get_ADC_Value(u8 ch,u8 times)
{
	u32 temp_val = 0;
	u8 t;
	// 设置指定ADC的规则组通道，一个序列，采样时间
	// ADC1,ADC通道,239.5个周期,提高采样时间可以提高精确度
	ADC_RegularChannelConfig(ADC1, ch, 1, ADC_SampleTime_239Cycles5);			    
	
	for(t=0;t<times;t++)
	{
		ADC_SoftwareStartConvCmd(ADC1, ENABLE);   // 使能指定的ADC1的软件转换启动功能	
		while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC ));   // 等待转换结束
		temp_val+=ADC_GetConversionValue(ADC1);
		Delay_ms(5);
	}
	return temp_val/times;
} 
