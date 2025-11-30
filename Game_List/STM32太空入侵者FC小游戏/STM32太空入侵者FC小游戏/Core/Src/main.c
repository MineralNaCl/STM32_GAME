/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
	基于STM32的太空入侵者FC小游戏
	效果演示视频链接：https://www.bilibili.com/video/BV1cyvkeqEXj

	游戏效果可以 关注 微信公众号、B站、抖音和快手等平台（账号名称：JL单片机），有录制的视频的效果。
	也分享了其他好玩有趣的代码，都可以去微信公众号下载。感兴趣的可以看下。


	材料：
	STM32F103C8T6最小系统板
	SSD1306 OLED128*64显示屏
	6个按键

	IO接线说明：
	向下按键：PA4
	向右按键：PA5
	向上按键：PB11
	向左按键：PB10
	开始/射击按键：PA6


	OLED SCK：PA11
	OLED SDA：PA12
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdlib.h>
#include <math.h>
#include "OLED.h"
#include "game_data.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define MAXLEVELSHIELDED 3
#define SHOOTS 2
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t Live = 0;
uint8_t ShieldRemoved = 0;
uint8_t MONSTERrest = 0;
uint8_t LEVELS = 0;
uint8_t SpeedShootMonster = 0;
uint8_t ShipDead = 0;
uint8_t ShipPos = 56;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void LoadMonstersLevels(int8_t Levels, SPACE *space);
void SnD(int8_t Sp_, uint8_t SN);
void SpeedControle(SPACE *space);
void GRIDMonsterFloorY(SPACE *space);
uint8_t LivePrint(uint8_t x, uint8_t y);
void Tiny_Flip(uint8_t render0_picture1, SPACE *space);
uint8_t UFOWrite(uint8_t x, uint8_t y, SPACE *space);
void UFOUpdate(SPACE *space);
void ShipDestroyByMonster(SPACE *space);
void MonsterShootupdate(SPACE *space);
void MonsterShootGenerate(SPACE *space);
uint8_t MonsterShoot(uint8_t x, uint8_t y, SPACE *space);
uint8_t ShieldDestroy(uint8_t Origine, uint8_t VarX, uint8_t VarY, SPACE *space);
void ShieldDestroyWrite(uint8_t BOOLWRITE, uint8_t line, SPACE *space, uint8_t Origine);
uint8_t MyShield(uint8_t x, uint8_t y, SPACE *space);
uint8_t ShieldBlitz(uint8_t Part, uint8_t LineSH);
uint8_t BOOLREAD(uint8_t SHnum, uint8_t LineSH, SPACE *space);
void RemoveExplodOnMonsterGrid(SPACE *space);
uint8_t background(uint8_t x, uint8_t y, SPACE *space);
uint8_t Vesso(uint8_t x, uint8_t y, SPACE *space);
void UFO_Attack_Check(uint8_t x, SPACE *space);
uint8_t MyShoot(uint8_t x, uint8_t y, SPACE *space);
void Monster_Attack_Check(SPACE *space);
int8_t OuDansLaGrilleMonster(uint8_t x, uint8_t y, SPACE *space);
uint8_t SplitSpriteDecalageY(uint8_t Input, uint8_t UPorDOWN, SPACE *space);
uint8_t Murge_Split_UP_DOWN(uint8_t x, SPACE *space);
uint8_t WriteMonster14(uint8_t x);
uint8_t Monster(uint8_t x, uint8_t y, SPACE *space);
uint8_t MonsterRefreshMove(SPACE *space);
void Sound(uint8_t freq, uint8_t dur);
void VarResetNewLevel(SPACE *space);

int get_left_key_status()
{
  if (HAL_GPIO_ReadPin(left_key_GPIO_Port, left_key_Pin) == 0)
    return 1;
  return 0;
}
int get_right_key_status()
{
  if (HAL_GPIO_ReadPin(right_key_GPIO_Port, right_key_Pin) == 0)
    return 1;
  return 0;
}

int get_fn_key_status()
{
  if (HAL_GPIO_ReadPin(f1_key_GPIO_Port, f1_key_Pin) == 0)
    return 1;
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
  uint8_t Decompte = 0;
  uint8_t VarPot;
  uint8_t MyShootReady = SHOOTS;
  uint8_t restart_flag = 0;
  SPACE space;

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

  while (1)
  {
    restart_flag = 0;
    Live = 3;
    LEVELS = 0;
    Tiny_Flip(1, &space);
    while (get_fn_key_status() == 0);
    while (1)
    {
      if (restart_flag == 1)
        break;
      VarResetNewLevel(&space);
      SpeedControle(&space);
      VarPot = 54;
      ShipPos = 56;
      space.ScrBackV = (ShipPos / 14) + 52;

      ShipDead = 0;
      Decompte = 0;
      Tiny_Flip(0, &space);
      HAL_Delay(1000);
      while (1)
      {
        if (MONSTERrest == 0)
        {
          if (LEVELS < 9)
          {
            LEVELS++;
          }
          break;
        }
        if ((((space.MonsterGroupeYpos) + (space.MonsterFloorMax + 1)) == 7) && (Decompte == 0))
        {
          ShipDead = 1;
        }
        if (SpeedShootMonster <= ((9 - LEVELS)))
        {
          SpeedShootMonster++;
        }
        else
        {
          SpeedShootMonster = 0;
          MonsterShootGenerate(&space);
        }
        space.ScrBackV = (ShipPos / 14) + 52;
        Tiny_Flip(0, &space);
        space.oneFrame = !space.oneFrame;
        RemoveExplodOnMonsterGrid(&space);
        MonsterShootupdate(&space);
        UFOUpdate(&space);
        if (((space.MonsterGroupeXpos >= 26) && (space.MonsterGroupeXpos <= 28)) && (space.MonsterGroupeYpos == 2) && (space.DecalageY8 == 4))
        {
          space.UFOxPos = 127;
        }
        if (VarPot > (ShipPos + 2))
        {
          ShipPos = ShipPos + ((VarPot - ShipPos) / 3);
        }
        if (VarPot < (ShipPos - 2))
        {
          ShipPos = ShipPos - ((ShipPos - VarPot) / 3);
        }
        if (ShipDead != 1)
        {
          if (space.frame < space.frameMax)
          {
            space.frame++;
          }
          else
          {
            GRIDMonsterFloorY(&space);
            space.anim = !space.anim;
            if (space.anim == 0)
            {
              SnD(space.UFOxPos, 200);
            }
            else
            {
              SnD(space.UFOxPos, 100);
            }
            MonsterRefreshMove(&space);
            space.frame = 0;
          }
          if (get_left_key_status() == 1)
          {
            if (VarPot > 5)
            {
              VarPot = VarPot - 6;
            }
          }
          if (get_right_key_status() == 1)
          {
            if (VarPot < 108)
            {
              VarPot = VarPot + 6;
            }
          }
          if ((get_fn_key_status() == 1) && (MyShootReady == SHOOTS))
          {
            Sound(200, 4);
            MyShootReady = 0;
            space.MyShootBall = 6;
            space.MyShootBallxpos = ShipPos + 6;
          }
        }
        else
        {
          Sound(80, 1);
          Sound(100, 1);
          Decompte++;
          if (Decompte >= 30)
          {
            HAL_Delay(600);
            if (((space.MonsterGroupeYpos) + (space.MonsterFloorMax + 1)) == 7)
            {
              restart_flag = 1;
              break;
            }
            else
            {
              break;
            }
          }
        }
        if (space.MyShootBall == -1)
        {
          if (MyShootReady < SHOOTS)
          {
            MyShootReady++;
          }
        }
				HAL_Delay(30);
      }
			if (Live > 1) {
				Live --;
			}
			else break;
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
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
 * @brief GPIO Initialization Function
 * @param None
 * @retval None
 */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */
  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, scl_Pin | sda_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : down_key_Pin right_key_Pin f1_key_Pin f2_key_Pin */
  GPIO_InitStruct.Pin = down_key_Pin | right_key_Pin | f1_key_Pin | f2_key_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : left_key_Pin up_key_Pin */
  GPIO_InitStruct.Pin = left_key_Pin | up_key_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : scl_Pin sda_Pin */
  GPIO_InitStruct.Pin = scl_Pin | sda_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */
  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void LoadMonstersLevels(int8_t Levels, SPACE *space)
{
  uint8_t x, y;
  for (y = 0; y < 5; y++)
  {
    for (x = 0; x < 6; x++)
    {
      if (y != 4)
      {
        space->MonsterGrid[y][x] = MonstersLevels[(Levels * 24) + ((y) * 6) + (x)];
      }
      else
      {
        space->MonsterGrid[y][x] = -1;
      }
    }
  }
}

void SnD(int8_t Sp_, uint8_t SN)
{
  if (Sp_ != -120)
  {
    Sound(220, 8);
    Sound(200, 4);
  }
  else
  {
    Sound(SN, 1);
  }
}

void SpeedControle(SPACE *space)
{
  uint8_t xx = 00, yy = 0;
  MONSTERrest = 0;
  for (yy = 0; yy < 4; yy++)
  {
    for (xx = 0; xx < 6; xx++)
    {
      if ((space->MonsterGrid[yy][xx] != -1) && ((space->MonsterGrid[yy][xx] <= 5)))
      {
        MONSTERrest++;
      }
    }
  }
  space->frameMax = (MONSTERrest / 8);
}

/*Thanks to Sven Bruns for informing me of an error in this function!*/
void GRIDMonsterFloorY(SPACE *space)
{
  uint8_t y, x;
  space->MonsterFloorMax = 3;
  for (y = 0; y < 4; y++)
  {
    for (x = 0; x < 6; x++)
    {
      if (space->MonsterGrid[3 - y][x] != -1)
      {
        goto FIN;
      }
    }
    space->MonsterFloorMax = space->MonsterFloorMax - 1;
  }
FIN:;
}

uint8_t LivePrint(uint8_t x, uint8_t y)
{
#define XLIVEWIDE ((5 * Live) - 1)
  if (((0 >= (x - XLIVEWIDE))) && (y == 7))
  {
    return LIVE[(x)];
  }
  return 0x00;
}

void Tiny_Flip(uint8_t render0_picture1, SPACE *space)
{
  uint8_t y, x;
  uint8_t MYSHIELD = 0x00;
  for (y = 0; y < 8; y++)
  {
    OLED_SetCursor(y, 0);
    for (x = 0; x < 128; x++)
    {
      if (render0_picture1 == 0)
      {
        if (ShieldRemoved == 0)
        {
          MYSHIELD = MyShield(x, y, space);
        }
        else
        {
          MYSHIELD = 0x00;
        }
        OLED_Send(background(x, y, space) | LivePrint(x, y) | Vesso(x, y, space) | UFOWrite(x, y, space) | Monster(x, y, space) | MyShoot(x, y, space) | MonsterShoot(x, y, space) | MYSHIELD);
      }
      else
      {
        OLED_Send(intro[x + (y * 128)]);
      }
    }
    if (render0_picture1 == 0)
    {
      if (ShieldRemoved == 0)
      {
        ShieldDestroy(0, space->MyShootBallxpos, space->MyShootBall, space);
      }
      //      TinyOLED_End();
    }
  }
  if (render0_picture1 == 0)
  {
    if ((space->MonsterGroupeYpos < (2 + (4 - (space->MonsterFloorMax + 1)))) /*&&(LEVELS<=MAXLEVELSHIELDED)*/)
    {
    }
    else
    {
      if (ShieldRemoved != 1)
      {
        space->Shield[0] = 0x00;
        space->Shield[1] = 0x00;
        space->Shield[2] = 0x00;
        space->Shield[3] = 0x00;
        space->Shield[4] = 0x00;
        space->Shield[5] = 0x00;
        ShieldRemoved = 1;
      }
    }
  }
}

uint8_t UFOWrite(uint8_t x, uint8_t y, SPACE *space)
{
  if ((space->UFOxPos != -120) && (y == 0) && ((space->UFOxPos <= (x)) && (space->UFOxPos >= (x - 14))))
  {
    return Monsters[(x - space->UFOxPos) + (6 * 14) + (space->oneFrame * 14)];
  }
  return 0x00;
}

void UFOUpdate(SPACE *space)
{
  if (space->UFOxPos != -120)
  {
    space->UFOxPos = space->UFOxPos - 2;
    SnD(space->UFOxPos, 0);
    if (space->UFOxPos <= -20)
    {
      space->UFOxPos = -120;
    }
  }
}

void ShipDestroyByMonster(SPACE *space)
{
  if ((space->MonsterShoot[1] >= 14) && (space->MonsterShoot[1] <= 15) && (space->MonsterShoot[0] >= ShipPos) && (space->MonsterShoot[0] <= ShipPos + 14))
  {
    ShipDead = 1;
  }
}

void MonsterShootupdate(SPACE *space)
{
  if (space->MonsterShoot[1] != 16)
  {
    ShipDestroyByMonster(space);
    if (ShieldDestroy(1, space->MonsterShoot[0], space->MonsterShoot[1] / 2, space))
    {
      space->MonsterShoot[1] = 16;
    }
    else
    {
      space->MonsterShoot[1] = space->MonsterShoot[1] + 1;
    }
  }
}

void MonsterShootGenerate(SPACE *space)
{
  uint8_t a = rand() % 3;
  uint8_t b = rand() % 6;
  if (b >= 5)
  {
    b = 5;
  }
  if (space->MonsterShoot[1] == 16)
  {
    if (space->MonsterGrid[a][b] != -1)
    {
      space->MonsterShoot[0] = (space->MonsterGroupeXpos + 7) + (b * 14);
      space->MonsterShoot[1] = (((space->MonsterGroupeYpos) + a) * 2) + 1;
    }
  }
}

uint8_t MonsterShoot(uint8_t x, uint8_t y, SPACE *space)
{
  if ((((space->MonsterShoot[1]) / 2) == y) && (space->MonsterShoot[0] == x))
  {
    if (((space->MonsterShoot[1]) % 2) == 0)
    {
      return 0b00001111;
    }
    else
    {
      return 0b11110000;
    }
  }
  return 0x00;
}

uint8_t ShieldDestroy(uint8_t Origine, uint8_t VarX, uint8_t VarY, SPACE *space)
{
#define OFFSETXSHIELD -1
  if (VarY == 6)
  {
    if (((VarX >= (20 + OFFSETXSHIELD)) && (VarX <= (27 + OFFSETXSHIELD))))
    {
      if ((BOOLREAD(0, (VarX - (20 + OFFSETXSHIELD)), space)))
      {
        ShieldDestroyWrite(0, (VarX - (20 + OFFSETXSHIELD)), space, Origine);
        return 1;
      }
    }
    if (((VarX >= (28 + OFFSETXSHIELD)) && (VarX <= (35 + OFFSETXSHIELD))))
    {
      if ((BOOLREAD(1, (VarX - (28 + OFFSETXSHIELD)), space)))
      {
        ShieldDestroyWrite(1, (VarX - (28 + OFFSETXSHIELD)), space, Origine);
        return 1;
      }
    }
    if (((VarX >= (55 + OFFSETXSHIELD)) && (VarX <= (62 + OFFSETXSHIELD))))
    {
      if ((BOOLREAD(2, (VarX - (55 + OFFSETXSHIELD)), space)))
      {
        ShieldDestroyWrite(2, (VarX - (55 + OFFSETXSHIELD)), space, Origine);
        return 1;
      }
    }
    if (((VarX >= (63 + OFFSETXSHIELD)) && (VarX <= (70 + OFFSETXSHIELD))))
    {
      if ((BOOLREAD(3, (VarX - (63 + OFFSETXSHIELD)), space)))
      {
        ShieldDestroyWrite(3, (VarX - (63 + OFFSETXSHIELD)), space, Origine);
        return 1;
      }
    }
    if (((VarX >= (90 + OFFSETXSHIELD)) && (VarX <= (97 + OFFSETXSHIELD))))
    {
      if ((BOOLREAD(4, (VarX - (90 + OFFSETXSHIELD)), space)))
      {
        ShieldDestroyWrite(4, (VarX - (90 + OFFSETXSHIELD)), space, Origine);
        return 1;
      }
    }
    if (((VarX >= (98 + OFFSETXSHIELD)) && (VarX <= (105 + OFFSETXSHIELD))))
    {
      if ((BOOLREAD(5, (VarX - (98 + OFFSETXSHIELD)), space)))
      {
        ShieldDestroyWrite(5, (VarX - (98 + OFFSETXSHIELD)), space, Origine);
        return 1;
      }
    }
  }
  return 0;
}

void ShieldDestroyWrite(uint8_t BOOLWRITE, uint8_t line, SPACE *space, uint8_t Origine)
{
  switch (line)
  {
  case 0:
    space->Shield[BOOLWRITE] = space->Shield[BOOLWRITE] - 128;
    if (Origine == 0)
    {
      space->MyShootBall = -1;
    }
    break;
  case 1:
    space->Shield[BOOLWRITE] = space->Shield[BOOLWRITE] - 64;
    if (Origine == 0)
    {
      space->MyShootBall = -1;
    }
    break;
  case 2:
    space->Shield[BOOLWRITE] = space->Shield[BOOLWRITE] - 32;
    if (Origine == 0)
    {
      space->MyShootBall = -1;
    }
    break;
  case 3:
    space->Shield[BOOLWRITE] = space->Shield[BOOLWRITE] - 16;
    if (Origine == 0)
    {
      space->MyShootBall = -1;
    }
    break;
  case 4:
    space->Shield[BOOLWRITE] = space->Shield[BOOLWRITE] - 8;
    if (Origine == 0)
    {
      space->MyShootBall = -1;
    }
    break;
  case 5:
    space->Shield[BOOLWRITE] = space->Shield[BOOLWRITE] - 4;
    if (Origine == 0)
    {
      space->MyShootBall = -1;
    }
    break;
  case 6:
    space->Shield[BOOLWRITE] = space->Shield[BOOLWRITE] - 2;
    if (Origine == 0)
    {
      space->MyShootBall = -1;
    }
    break;
  case 7:
    space->Shield[BOOLWRITE] = space->Shield[BOOLWRITE] - 1;
    if (Origine == 0)
    {
      space->MyShootBall = -1;
    }
    break;
  default:
    break;
  }
}

uint8_t MyShield(uint8_t x, uint8_t y, SPACE *space)
{
#define OFFSETXSHIELD -1
  if (((x >= (20 + OFFSETXSHIELD)) && (x <= (27 + OFFSETXSHIELD))) && (y == 6))
  {
    if ((BOOLREAD(0, (x - (20 + OFFSETXSHIELD)), space)))
    {
      return ShieldBlitz(0, (x - (20 + OFFSETXSHIELD)));
    }
    else
    {
      return 0x00;
    }
  }
  if (((x >= (28 + OFFSETXSHIELD)) && (x <= (35 + OFFSETXSHIELD))) && (y == 6))
  {
    if ((BOOLREAD(1, (x - (28 + OFFSETXSHIELD)), space)))
    {
      return ShieldBlitz(1, (x - (28 + OFFSETXSHIELD)));
    }
    else
    {
      return 0x00;
    }
  }
  if (((x >= (55 + OFFSETXSHIELD)) && (x <= (62 + OFFSETXSHIELD))) && (y == 6))
  {
    if ((BOOLREAD(2, (x - (55 + OFFSETXSHIELD)), space)))
    {
      return ShieldBlitz(0, (x - (55 + OFFSETXSHIELD)));
    }
    else
    {
      return 0x00;
    }
  }
  if (((x >= (63 + OFFSETXSHIELD)) && (x <= (70 + OFFSETXSHIELD))) && (y == 6))
  {
    if ((BOOLREAD(3, (x - (63 + OFFSETXSHIELD)), space)))
    {
      return ShieldBlitz(1, (x - (63 + OFFSETXSHIELD)));
    }
    else
    {
      return 0x00;
    }
  }
  if (((x >= (90 + OFFSETXSHIELD)) && (x <= (97 + OFFSETXSHIELD))) && (y == 6))
  {
    if ((BOOLREAD(4, (x - (90 + OFFSETXSHIELD)), space)))
    {
      return ShieldBlitz(0, (x - (90 + OFFSETXSHIELD)));
    }
    else
    {
      return 0x00;
    }
  }
  if (((x >= (98 + OFFSETXSHIELD)) && (x <= (105 + OFFSETXSHIELD))) && (y == 6))
  {
    if ((BOOLREAD(5, (x - (98 + OFFSETXSHIELD)), space)))
    {
      return ShieldBlitz(1, (x - (98 + OFFSETXSHIELD)));
    }
    else
    {
      return 0x00;
    }
  }
  return 0x00;
}

uint8_t ShieldBlitz(uint8_t Part, uint8_t LineSH)
{
  uint8_t Var0 = 0;
  switch (LineSH)
  {
  case 0:
    if (Part == 0)
    {
      Var0 = 0b11110000;
    }
    else
    {
      Var0 = 0b00001111;
    }
    break;
  case 1:
    if (Part == 0)
    {
      Var0 = 0b11111100;
    }
    else
    {
      Var0 = 0b00001111;
    }
    break;
  case 2:
  case 3:
  case 4:
  case 5:
    Var0 = 0b00001111;
    break;
  case 6:
    if (Part == 1)
    {
      Var0 = 0b11111100;
    }
    else
    {
      Var0 = 0b00001111;
    }
    break;
  case 7:
    if (Part == 1)
    {
      Var0 = 0b11110000;
    }
    else
    {
      Var0 = 0b00001111;
    }
    break;
  default:
    Var0 = 0b00000000;
    break;
  }
  return Var0;
}

uint8_t BOOLREAD(uint8_t SHnum, uint8_t LineSH, SPACE *space)
{
  uint8_t Var0 = (0b10000000 >> LineSH);
  if ((space->Shield[SHnum] & Var0) != 0)
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

void RemoveExplodOnMonsterGrid(SPACE *space)
{
  uint8_t x = 0, y = 0;
  for (y = 0; y <= 3; y++)
  {
    for (x = 0; x <= 5; x++)
    {
      if (space->MonsterGrid[y][x] >= 11)
      {
        space->MonsterGrid[y][x] = -1;
      }
      if (space->MonsterGrid[y][x] >= 8)
      {
        space->MonsterGrid[y][x] = space->MonsterGrid[y][x] + 1;
      }
    }
  }
}

uint8_t background(uint8_t x, uint8_t y, SPACE *space)
{
  uint8_t scr = (space->ScrBackV + x);
  if ((scr) > 127)
  {
    scr = (space->ScrBackV + x) - 128;
  }
  return 0xff - back[((y) * 128) + ((scr))];
}

uint8_t Vesso(uint8_t x, uint8_t y, SPACE *space)
{
  if (((x - ShipPos) >= 0) && ((x - ShipPos) < 13) && (y == 7))
  {
    if (ShipDead == 0)
    {
      return vesso[(x - ShipPos)];
    }
    else
    {
      return vesso[(x - ShipPos) + (12 * space->oneFrame)];
    }
  }
  return 0;
}

void UFO_Attack_Check(uint8_t x, SPACE *space)
{
  if (space->MyShootBall == 0)
  {
    if ((space->MyShootBallxpos >= space->UFOxPos) && (space->MyShootBallxpos <= (space->UFOxPos + 14)))
    {
      for (x = 1; x < 100; x++)
      {
        Sound(x, 1);
      }
      if (Live < 3)
        Live++;
      space->UFOxPos = -120;
    }
  }
}

uint8_t MyShoot(uint8_t x, uint8_t y, SPACE *space)
{
  if ((space->MyShootBallxpos == x) && (y == ((space->MyShootBall))))
  {
    if (space->MyShootBall > -1)
    {
      space->MyShootBallFrame = !space->MyShootBallFrame;
    }
    else
    {
      return 0x00;
    }
    if (space->MyShootBallFrame == 1)
    {
      space->MyShootBall--;
    }
    Monster_Attack_Check(space);
    UFO_Attack_Check(x, space);
    return SHOOT[(space->MyShootBallFrame)];
  }
  return 0x00;
}

void Monster_Attack_Check(SPACE *space)
{
  int8_t Varx = 0, Vary = 0;
#define Xmouin (space->MonsterGroupeXpos)
#define Ymouin ((space->MonsterGroupeYpos) * 8) //-space->DecalageY8
#define XPlus (Xmouin + 84)
#define YPlus (Ymouin + (4 * 8))
#define MYSHOOTX (space->MyShootBallxpos)
#define MYSHOOTY ((space->MyShootBall * 8) + (((space->MyShootBallFrame) + 1) * 4))
  if ((MYSHOOTX >= Xmouin) && (MYSHOOTX <= XPlus) && (MYSHOOTY >= (Ymouin)) && (MYSHOOTY <= YPlus))
  {
    // enter in the monster zone
    Vary = (round((MYSHOOTY - Ymouin) / 8));
    Varx = (round((MYSHOOTX - Xmouin) / 14));
    if (Varx < 0)
    {
      Varx = 0;
    }
    if (Vary < 0)
    {
      Vary = 0;
    }
    if (Varx > 5)
    {
      goto End;
    }
    if (Vary > 3)
    {
      goto End;
    }
    if ((space->MonsterGrid[Vary][Varx] > -1) && (space->MonsterGrid[Vary][Varx] < 6))
    {
      Sound(50, 10);
      space->MonsterGrid[Vary][Varx] = 8;
      space->MyShootBall = -1;
      SpeedControle(space);
    }
    // fin monster zone
  }
End:;
}

int8_t OuDansLaGrilleMonster(uint8_t x, uint8_t y, SPACE *space)
{
  if (x < space->MonsterGroupeXpos)
  {
    return -1;
  }
  if (y < space->MonsterGroupeYpos)
  {
    return -1;
  }
  space->PositionDansGrilleMonsterX = (x - space->MonsterGroupeXpos) / 14;
  space->PositionDansGrilleMonsterY = (y - space->MonsterGroupeYpos);
  if ((space->PositionDansGrilleMonsterX) > 5)
  {
    return -1;
  }
  if ((space->PositionDansGrilleMonsterY) > 4)
  {
    return -1;
  }
  return 0;
}

uint8_t SplitSpriteDecalageY(uint8_t Input, uint8_t UPorDOWN, SPACE *space)
{
  if (UPorDOWN)
  {
    return Input << space->DecalageY8;
  }
  else
  {
    return Input >> (8 - space->DecalageY8);
  }
}

uint8_t Murge_Split_UP_DOWN(uint8_t x, SPACE *space)
{
  int8_t SpriteType = -1;
  int8_t ANIMs = -1;
  uint8_t Murge1 = 0;
  uint8_t Murge2 = 0;
  if (space->DecalageY8 == 0)
  {
    SpriteType = space->MonsterGrid[space->PositionDansGrilleMonsterY][space->PositionDansGrilleMonsterX];
    if (SpriteType < 8)
    {
      ANIMs = (space->anim * 14);
    }
    else
    {
      ANIMs = 0;
    }
    if (SpriteType == -1)
    {
      return 0x00;
    }
    return Monsters[(WriteMonster14(x - space->MonsterGroupeXpos) + SpriteType * 14) + ANIMs];
  }
  else
  { // debut
    if (space->PositionDansGrilleMonsterY == 0)
    {
      SpriteType = space->MonsterGrid[space->PositionDansGrilleMonsterY][space->PositionDansGrilleMonsterX];
      if (SpriteType < 8)
      {
        ANIMs = (space->anim * 14);
      }
      else
      {
        ANIMs = 0;
      }
      if (SpriteType != -1)
      {
        Murge2 = SplitSpriteDecalageY(Monsters[(WriteMonster14(x - space->MonsterGroupeXpos) + SpriteType * 14) + ANIMs], 1, space);
      }
      else
      {
        Murge2 = 0x00;
      }
      return Murge2;
    }
    else
    {
      SpriteType = space->MonsterGrid[space->PositionDansGrilleMonsterY - 1][space->PositionDansGrilleMonsterX];
      if (SpriteType < 8)
      {
        ANIMs = (space->anim * 14);
      }
      else
      {
        ANIMs = 0;
      }
      if (SpriteType != -1)
      {
        Murge1 = SplitSpriteDecalageY(Monsters[(WriteMonster14(x - space->MonsterGroupeXpos) + SpriteType * 14) + ANIMs], 0, space);
      }
      else
      {
        Murge1 = 0x00;
      }
      SpriteType = space->MonsterGrid[space->PositionDansGrilleMonsterY][space->PositionDansGrilleMonsterX];
      if (SpriteType < 8)
      {
        ANIMs = (space->anim * 14);
      }
      else
      {
        ANIMs = 0;
      }
      if (SpriteType != -1)
      {
        Murge2 = SplitSpriteDecalageY(Monsters[(WriteMonster14(x - space->MonsterGroupeXpos) + SpriteType * 14) + ANIMs], 1, space);
      }
      else
      {
        Murge2 = 0x00;
      }
      return Murge1 | Murge2;
    }
  } // fin
}

uint8_t WriteMonster14(uint8_t x)
{
  while (1)
  {
    if ((x - 14) >= 0)
    {
      x = x - 14;
    }
    else
    {
      break;
    }
  }
  return x;
}

uint8_t Monster(uint8_t x, uint8_t y, SPACE *space)
{
  if (OuDansLaGrilleMonster(x, y, space) != -1)
  {
  }
  else
  {
    return 0x00;
  } // quiter la fonction si pas dans la grille
  return Murge_Split_UP_DOWN(x, space);
  return 0x00;
} // end Monster();

uint8_t MonsterRefreshMove(SPACE *space)
{
  if (space->Direction == 1)
  {
    if ((space->MonsterGroupeXpos < space->MonsterOffsetDroite))
    {
      space->MonsterGroupeXpos = space->MonsterGroupeXpos + 2;
      return 0;
    }
    else
    {
      if (space->DecalageY8 < 7)
      {
        space->DecalageY8 = space->DecalageY8 + 4;
        if (space->DecalageY8 > 7)
        {
          space->DecalageY8 = 7;
        }
      }
      else
      {
        space->MonsterGroupeYpos++;
        space->DecalageY8 = 0;
      }
      space->Direction = 0;
      return 0;
    }
  }
  else
  {
    if ((space->MonsterGroupeXpos > space->MonsterOffsetGauche))
    {
      space->MonsterGroupeXpos = space->MonsterGroupeXpos - 2;
      return 0;
    }
    else
    {
      if (space->DecalageY8 < 7)
      {
        space->DecalageY8 = space->DecalageY8 + 4;
        if (space->DecalageY8 > 7)
        {
          space->DecalageY8 = 7;
        }
      }
      else
      {
        space->MonsterGroupeYpos++;
        space->DecalageY8 = 0;
      }
      space->Direction = 1;
      return 0;
    }
  }
}

void Sound(uint8_t freq, uint8_t dur)
{
}

void VarResetNewLevel(SPACE *space)
{
  ShieldRemoved = 0;
  SpeedShootMonster = 0;
  MONSTERrest = 24;
  LoadMonstersLevels(LEVELS, space);
  space->Shield[0] = 255;
  space->Shield[1] = 255;
  space->Shield[2] = 255;
  space->Shield[3] = 255;
  space->Shield[4] = 255;
  space->Shield[5] = 255;
  space->MonsterShoot[0] = 16;
  space->MonsterShoot[1] = 16;
  space->UFOxPos = -120;

  space->MyShootBall = -1;
  space->MyShootBallxpos = 0;
  space->MyShootBallFrame = 0;
  space->anim = 0;
  space->frame = 0;
  space->PositionDansGrilleMonsterX = 0;
  space->PositionDansGrilleMonsterY = 0;
  space->MonsterFloorMax = 3;
  space->MonsterOffsetGauche = 0;
  space->MonsterOffsetDroite = 44;
  space->MonsterGroupeXpos = 20;
  if (LEVELS > 3)
  {
    space->MonsterGroupeYpos = 1;
  }
  else
  {
    space->MonsterGroupeYpos = 0;
  }
  space->DecalageY8 = 0;
  space->frameMax = 8;
  space->Direction = 1; // 1 right 0 gauche
  space->oneFrame = 0;
}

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

#ifdef USE_FULL_ASSERT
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
