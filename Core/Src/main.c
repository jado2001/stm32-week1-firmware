/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "gpio_custom.h"
#include "usart_custom.h"
#include <stdbool.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

// The button is active-low. B1 has a pull-up, so IDR reads 1 when released and 0 when pressed.
typedef enum {
	ButtonPressedStatus_Pressed = 0x0,
	ButtonPressedStatus_Released = 0x1,
} ButtonPressedStatus;

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define RUN_CLOCK_EXPERIMENT 0
// 1 = wait ECHO_SLOWDOWN_MS after each echoed byte, so a pasted text arrives faster than the
// main loop reads it and the ring buffer overflows (Docs/uart_ring_buffer.md).
#define RUN_OVERFLOW_EXPERIMENT 0
#define ECHO_SLOWDOWN_MS 20u
// Board pins (UM1724, NUCLEO-F446RE user manual):
// - green user LED LD2 on PA5 ("LEDs" section)
// - user button B1 on PC13 ("Push-buttons" section)
// These are pin numbers for the gpio_custom API, not HAL masks like GPIO_PIN_5.
#define LED_GPIO_Port GPIOA_port
#define LED_Pin 5u
#define BUTTON_GPIO_Port GPIOC_port
#define BUTTON_Pin 13u
// Timing. HAL_GetTick() and HAL_Delay() count in milliseconds.
// - Time between two LED toggles while blinking (on 500 ms, off 500 ms).
#define BLINK_TOGGLE_INTERVAL_MS 500u
// - Time between two readings of the button.
// - It has to be longer than the bounce but shorter than a real press.
// - Short enough that a press feels instant (a press
//   lasts 50 ms or more), long enough to step over contact bounce (a few ms).
#define BUTTON_PERIOD_MS 10u
// Serial link to the PC: USART2, 8N1, through the ST-LINK virtual COM port.
#define UART_BAUD 115200u

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
	
	#if RUN_CLOCK_EXPERIMENT
		try_without_enabling_clock(LED_Pin);
	#else
		GPIOA_enable_clock();
	  GPIOC_enable_clock();
	#endif
	
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  /* USER CODE BEGIN 2 */

	bool blink = false;
	uint32_t previous_button_level = ButtonPressedStatus_Released;
	uint32_t current_button_level = ButtonPressedStatus_Released;
	uint32_t last_toggle_ms = 0u;	// HAL_GetTick() value at the last LED toggle
	uint32_t last_button_ms = 0u;	// HAL_GetTick() value at the last button reading
	uint8_t rx_byte = 0u;	// last byte taken from the ring buffer

	// Set pin mode of PA5 for the green LED LD2 and of PC13 for the user button B1.
	if (set_pin_mode(LED_GPIO_Port, LED_Pin, Mode_Output) == OpStatus_Failure)
		Error_Handler();
	if (set_pin_mode(BUTTON_GPIO_Port, BUTTON_Pin, Mode_Input) == OpStatus_Failure)
		Error_Handler();

	// Start with the LED off, so its state is known.
	if (set_pin_low_wBSRR(LED_GPIO_Port, LED_Pin) == OpStatus_Failure)
		Error_Handler();

	// Last step: from here on, the receive interrupt can fire. MX_GPIO_Init() has already
	// connected PA2 and PA3 to USART2 (alternate function AF7).
	if (USART2_init(HAL_RCC_GetPCLK1Freq(), UART_BAUD) == OpStatus_Failure)
		Error_Handler();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		// The loop never waits for time to pass. At 115200 baud, 10 ms is about 115 bytes,
		// more than the ring buffer holds, so a HAL_Delay(10) here would lose data.

		// 1. Echo: at most one byte per pass, so a long paste can't hold up the button and
		//    the LED below.
		if (USART2_read_byte(&rx_byte) == RingBufferStatus_Ok)
		{
			USART2_write_byte(rx_byte);
			#if RUN_OVERFLOW_EXPERIMENT
				HAL_Delay(ECHO_SLOWDOWN_MS);
			#endif
		}

		// 2. Button: B1 switches blinking on and off. Read it once per BUTTON_PERIOD_MS.
		//    "now - last" (unsigned) stays correct when HAL_GetTick() wraps back to 0.
		if ((HAL_GetTick() - last_button_ms) >= BUTTON_PERIOD_MS)
		{
			last_button_ms = HAL_GetTick();

			if (read_pin_level(BUTTON_GPIO_Port, BUTTON_Pin, &current_button_level) == OpStatus_Failure)
				Error_Handler();

			// React only to a NEW press (released at the last reading, pressed now), so
			// holding the button or releasing it does nothing.
			if ((previous_button_level == ButtonPressedStatus_Released) &&
			    (current_button_level == ButtonPressedStatus_Pressed))
			{
				blink = !blink;

				if (blink)
				{
					// Starting: LED on straight away, next toggle one interval from now.
					if (set_pin_high_wBSRR(LED_GPIO_Port, LED_Pin) == OpStatus_Failure)
						Error_Handler();
					last_toggle_ms = HAL_GetTick();
				}
				else
				{
					// Stopping: leave the LED off, not in whatever state it was in.
					if (set_pin_low_wBSRR(LED_GPIO_Port, LED_Pin) == OpStatus_Failure)
						Error_Handler();
				}
			}
			// Remember EVERY reading, so the next one can spot the change.
			previous_button_level = current_button_level;
		}

		// 3. Blink: toggle once the interval has passed. This checks the clock instead of
		//    waiting, like the button above.
		if (blink && ((HAL_GetTick() - last_toggle_ms) >= BLINK_TOGGLE_INTERVAL_MS))
		{
			if (toggle_pin_level_wBSRR(LED_GPIO_Port, LED_Pin) == OpStatus_Failure)
				Error_Handler();
			last_toggle_ms = HAL_GetTick();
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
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
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pins : USART_TX_Pin USART_RX_Pin */
  GPIO_InitStruct.Pin = USART_TX_Pin|USART_RX_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF7_USART2;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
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
