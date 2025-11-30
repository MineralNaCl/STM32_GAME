/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  * 基于51单片机的星球大战小游戏
  * 移植自：https://www.youtube.com/watch?v=lOz_GuME63E
  * 适用于为STM32单片机，本代码在STM32F103C8T6单片机上测试通过，在其他STM32单片机只要修改少量代码也可以使用。
  * 游戏效果可以 关注 微信公众号、B站、抖音和快手等平台（账号名称：JL单片机），有录制的视频的效果。
  * 也分享了其他好玩有趣的代码，感兴趣的可以看下。
  * 材料：
  * STM32F103C8T6最小系统板
  * SSD1306 OLED128*64显示屏
  * 3个按键

  * IO连接说明：
  * 向上按键---PA4
  * 向下按键---PC14
  * 启动按键/射击按键---PA2

  * OLED SCK---PB12
  * OLED SDA---PA15

  * 效果演示视频链接：https://www.bilibili.com/video/BV1Tz421Y7cH/
	* Powered by JL单片机
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "OLED.h"
#include <stdlib.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
const unsigned char dioda16[32] =
{
0x40,0x40,0xC2,0x6A,0xFF,0xE5,0x0F,0x7A,0xEA,0xF2,0x62,0x20,0xE0,0x20,0x40,0x80,
0x02,0x02,0x43,0x56,0xFF,0xA7,0xF0,0x5E,0x57,0x4F,0x46,0x04,0x07,0x04,0x02,0x01,
};

int metx = 0;
int mety = 0;
int postoji = 0;
int nep = 8;
int smjer = 0;
int go = 0;
int rx = 95;
int ry = 0;
int rx2 = 95;
int ry2 = 0;
int rx3 = 95;
int ry3 = 0;
int bodovi = 0;

int brzina = 3;
int bkugle = 1;
int najmanja = 600;
int najveca = 1200;
int promjer = 10;

int rx4 = 95;
int ry4 = 0;
int zivoti = 5;
int poc = 0;
int ispaljeno = 0;
int nivo = 1;
int centar = 95;
unsigned char key_num = 0;
unsigned long pocetno = 0;
unsigned long odabrano = 0;
unsigned long trenutno = 0;
unsigned long nivovrije = 0;
int poz = 30;	

void tone(int a1, int a2, int a3)
{

}
void ponovo()
{
  metx = 0;
  mety = 0;
  postoji = 0;
  nep = 8;
  smjer = 0;
  go = 0;
  rx = 95;
  ry = 0;
  rx2 = 95;
  ry2 = 0;
  rx3 = 95;
  ry3 = 0;
  bodovi = 0;

  brzina = 3;
  bkugle = 1;
  najmanja = 600;
  najveca = 1200;
  promjer = 12;

  rx4 = 95;
  ry4 = 0;
  zivoti = 5;
  poc = 0;
  ispaljeno = 0;
  nivo = 1;
  pocetno = 0;
  odabrano = 0;
  trenutno = 0;
  nivovrije = 0;
}

#define FN_KEY 1
#define UP_KEY 2
#define DOWN_KEY 3
int get_key_status() 
{
	if(HAL_GPIO_ReadPin(fn_key_GPIO_Port, fn_key_Pin)==0) return FN_KEY;
	if(HAL_GPIO_ReadPin(up_key_GPIO_Port, up_key_Pin)==0) return UP_KEY;
	if(HAL_GPIO_ReadPin(down_key_GPIO_Port, down_key_Pin)==0) return DOWN_KEY;
	return 0;
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  /* USER CODE BEGIN 2 */
  OLED_Init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  int pozicija=0;
	unsigned long start_tt = 0;
	unsigned long dt = 0;

	OLED_Init();

	while(get_key_status() == 0);
	start_tt = HAL_GetTick();
  while (1)
  {
		unsigned long st = HAL_GetTick();
		if (go == 0)
		{
			OLED_Clear();

			OLED_DrawPoint(50, 30);
			OLED_DrawPoint(30, 17);
			OLED_DrawPoint(60, 18);
			OLED_DrawPoint(55, 16);
			OLED_DrawPoint(25, 43);
			OLED_DrawPoint(100, 43);
			OLED_DrawPoint(117, 52);
			OLED_DrawPoint(14, 49);
			OLED_DrawPoint(24, 24);
			OLED_DrawPoint(78, 36);
			OLED_DrawPoint(80, 57);
			OLED_DrawPoint(107, 11);
			OLED_DrawPoint(150, 11);
			OLED_DrawPoint(5, 5);
			OLED_DrawPoint(8, 7);
			OLED_DrawPoint(70, 12);
			OLED_DrawPoint(10, 56);
			OLED_DrawPoint(70, 25);

			if (poc == 0)
			{
				pocetno = HAL_GetTick() - start_tt;
				odabrano = rand()%800 + 400;
				poc = 1;
			}
			trenutno = HAL_GetTick() - start_tt;

			if ((trenutno - nivovrije) > 50000)
			{
				nivovrije = trenutno;
				nivo = nivo + 1;

				brzina = brzina + 1;
				if (nivo % 2 == 0)
				{
					bkugle = bkugle + 1;
					promjer = promjer - 1; 
				}
				najmanja = najmanja - 50;
				najveca = najveca - 50;
			}

			if ((odabrano + pocetno) < trenutno)
			{
				poc = 0;
				ispaljeno = ispaljeno + 1;
				if (ispaljeno == 1)
				{
					rx = 95;
					ry = nep;
				}
				if (ispaljeno == 2)
				{
					rx2 = 95;
					ry2 = nep;
				}
				if (ispaljeno == 3)
				{
					rx3 = 95;
					ry3 = nep;
				}

				if (ispaljeno == 4)
				{
					rx4 = 95;
					ry4 = nep;
				}
			}

			if (ispaljeno > 0)
			{
				OLED_DrawCircle(rx, ry, 2, 0);
				rx = rx - brzina;
			}

			if (ispaljeno > 1)
			{
				OLED_DrawCircle(rx2, ry2, 1, 0);
				rx2 = rx2 - brzina;
			}

			if (ispaljeno > 2)
			{
				OLED_DrawCircle(rx3, ry3, 4, 0);
				rx3 = rx3 - brzina;
			}

			if (ispaljeno > 3)
			{
				OLED_DrawCircle(rx4, ry4, 2, 0);
				rx4 = rx4 - brzina;
			}
			
			if (get_key_status() == UP_KEY && poz >= 2)
			{
				poz = poz - 2;
			}

			if (get_key_status() == DOWN_KEY && poz <= 46)
			{
				poz = poz + 2;
			}

			if (get_key_status() == FN_KEY && postoji == 0)
			{
				postoji = 1;
				metx = 6;
				mety = poz + 8;
				tone(9, 1200, 20);
			}
			if (postoji == 1)
			{
				metx = metx + 8;

				OLED_DrawLine(metx, mety, metx + 4, mety);
			}

			OLED_ShowImage(4, poz,  16, 16, dioda16); //  Plane
			OLED_DrawCircle(centar, nep, promjer, 0);
			OLED_DrawCircle(centar + 2, nep + 3, promjer / 3, 1);

			OLED_ShowString(33, 57, "score:", OLED_6X8);
			OLED_ShowNum(68, 57, bodovi, 3, OLED_6X8);

			OLED_ShowString(33, 0, "lives:", OLED_6X8);
			OLED_ShowNum(68, 0, zivoti, 1, OLED_6X8);
			

			OLED_ShowString(110, 0, "L:", OLED_6X8);
			OLED_ShowNum(122, 0, nivo, 1, OLED_6X8);
			OLED_ShowNum(108, 57, trenutno / 1000, 3, OLED_6X8);
			
			OLED_Update();

			if (metx > 128)
				postoji = 0;

			if (smjer == 0)
			{
				nep = nep + bkugle;
			}
			else
			{
				nep = nep - bkugle;
			}

			if (nep >= (64 - promjer))
				smjer = 1; 
			if (nep <= promjer)
				smjer = 0;

			if (mety >= nep - promjer && mety <= nep + promjer)
				if (metx > (centar - promjer) && metx < (centar + promjer))
				{
					metx = -20;
					tone(9, 500, 20);
					bodovi = bodovi + 1;
					postoji = 0;
				}

			pozicija = poz + 8;
			if (ry >= pozicija - 8 && ry <= pozicija + 8)
				if (rx < 12 && rx > 4)
				{
					rx = 95;
					ry = -50;
					tone(9, 100, 100);
					zivoti = zivoti - 1;
				}

			if (ry2 >= pozicija - 8 && ry2 <= pozicija + 8)
				if (rx2 < 12 && rx2 > 4)
				{
					rx2 = -50;
					ry2 = -50;
					tone(9, 100, 100);
					zivoti = zivoti - 1;
				}

			if (ry3 >= pozicija - 8 && ry3 <= pozicija + 8)
				if (rx3 < 12 && rx3 > 4)
				{
					rx3 = -50;
					ry3 = -50;
					tone(9, 100, 100);
					zivoti = zivoti - 1;
				}

			if (ry4 >= pozicija - 8 && ry4 <= pozicija + 8)
				if (rx4 < 12 && rx4 > 4)
				{
					rx4 = 200;
					ry4 = -50;
					ispaljeno = 0;
					tone(9, 100, 100);
					zivoti = zivoti - 1;
				}

			if (rx4 < 1)
			{
				ispaljeno = 0;
				rx4 = 200;
			}
			
			if (zivoti == 0)
				go = 1;
			
			dt = HAL_GetTick() - st;
			if (dt < 30) 
			{
				HAL_Delay(30-dt);
			}
		}

		if (go == 1)
		{

			OLED_Clear();
			
			OLED_ShowString(7, 10, "Game Over!", OLED_8X16);
			
			OLED_ShowString(7, 30, "score:", OLED_6X8);
			OLED_ShowNum(44, 30, bodovi, 3, OLED_6X8);
			
			OLED_ShowString(7, 40, "level:", OLED_6X8);
			OLED_ShowNum(44, 40, nivo, 1, OLED_6X8);
			OLED_ShowString(7, 50, "time(s):", OLED_6X8);
			OLED_ShowNum(60, 50, trenutno / 1000, 3, OLED_6X8);
			
			OLED_Update();
			if (zivoti == 0)
			{
				zivoti = 5;
				HAL_Delay(1000);
			}

			 if(get_key_status() == FN_KEY)
			{
				start_tt = HAL_GetTick();
				ponovo();
			}
		}
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
