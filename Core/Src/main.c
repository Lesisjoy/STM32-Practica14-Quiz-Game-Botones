/* USER CODE BEGIN Header PRACTICA BOTONES */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Buzzer Quiz Game - STM32F0 Discovery
  ******************************************************************************
  */
/* USER CODE END Header */

#include "main.h"

/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
/* USER CODE END Includes */

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
uint8_t bloqueo = 0;

const char* preguntas[] = {
    "P1: ?Cual es la capital de Francia?\r\n    a) Londres  b) Berlin  c) Paris  d) Roma\r\n",
    "P2: ?Cuanto es 8 x 7?\r\n    a) 54  b) 56  c) 63  d) 48\r\n",
    "P3: ?En que ano llego el hombre a la Luna?\r\n    a) 1965  b) 1972  c) 1969  d) 1971\r\n",
    "P4: ?Cual es el elemento mas abundante en la Tierra?\r\n    a) Hierro  b) Oxigeno  c) Silicio  d) Aluminio\r\n",
    "P5: ?Quien escribio Don Quijote de la Mancha?\r\n    a) Lope de Vega  b) Cervantes  c) Quevedo  d) Calderon\r\n"
};

const char* respuestas[] = {
    "Respuesta correcta: c) Paris\r\n",
    "Respuesta correcta: b) 56\r\n",
    "Respuesta correcta: c) 1969\r\n",
    "Respuesta correcta: b) Oxigeno\r\n",
    "Respuesta correcta: b) Cervantes\r\n"
};

uint8_t pregunta_actual = 0;
const uint8_t total_preguntas = 5;
/* USER CODE END PV */

void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);

/* USER CODE BEGIN PFP */
void mostrar_pregunta(void);
/* USER CODE END PFP */

/* USER CODE BEGIN 0 */
void mostrar_pregunta(void)
{
    printf("\r\n=============================\r\n");
    printf("  PREGUNTA %d de %d\r\n", pregunta_actual + 1, total_preguntas);
    printf("=============================\r\n");
    printf("%s", preguntas[pregunta_actual]);
    printf("-----------------------------\r\n");
    printf(">> Presiona tu boton!\r\n");
}
/* USER CODE END 0 */

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_USART1_UART_Init();

    /* USER CODE BEGIN 2 */
    HAL_Delay(500);
    HAL_UART_Transmit(&huart1, (uint8_t*)"UART OK\r\n", 9, 200);
    setvbuf(stdout, NULL, _IONBF, 0);

    printf("\r\n*****************************\r\n");
    printf("   BIENVENIDO AL QUIZ GAME   \r\n");
    printf("*****************************\r\n");
    printf("  Jugador 1 = Boton PA0\r\n");
    printf("  Jugador 2 = Boton PA1\r\n");
    printf("  Reset/Sig = Boton PA2\r\n");
    printf("*****************************\r\n");
    HAL_Delay(1000);

    mostrar_pregunta();
    /* USER CODE END 2 */

    while (1)
    {
        if (bloqueo == 0)
        {
            // Jugador 1 - PA0 (activo en HIGH)
            if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_SET)
            {
                HAL_Delay(50);
                if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_SET)
                {
                    bloqueo = 1;
                    HAL_GPIO_WritePin(GPIOC, LD4_Pin, GPIO_PIN_SET);
                    printf("\r\n>>> JUGADOR 1 fue el primero! <<<\r\n");
                    printf("%s", respuestas[pregunta_actual]);
                    printf("(Moderador: presiona PA2 para continuar)\r\n");
                    while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_SET);
                    HAL_Delay(100);
                }
            }
            // Jugador 2 - PA1 (activo en HIGH)
            else if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1) == GPIO_PIN_SET)
            {
                HAL_Delay(50);
                if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1) == GPIO_PIN_SET)
                {
                    bloqueo = 2;
                    HAL_GPIO_WritePin(GPIOC, LD3_Pin, GPIO_PIN_SET);
                    printf("\r\n>>> JUGADOR 2 fue el primero! <<<\r\n");
                    printf("%s", respuestas[pregunta_actual]);
                    printf("(Moderador: presiona PA2 para continuar)\r\n");
                    while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1) == GPIO_PIN_SET);
                    HAL_Delay(100);
                }
            }
        }

        // Reset moderador - PA2 (activo en HIGH)
        if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_PIN_SET)
        {
            HAL_Delay(50);
            if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_PIN_SET)
            {
                bloqueo = 0;
                HAL_GPIO_WritePin(GPIOC, LD3_Pin | LD4_Pin, GPIO_PIN_RESET);

                pregunta_actual++;

                if (pregunta_actual >= total_preguntas)
                {
                    printf("\r\n*****************************\r\n");
                    printf("        FIN DEL JUEGO!       \r\n");
                    printf("    Gracias por jugar! :)    \r\n");
                    printf("*****************************\r\n");
                    pregunta_actual = 0;
                    HAL_Delay(2000);
                }

                mostrar_pregunta();
                while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_PIN_SET);
                HAL_Delay(100);
            }
        }
    }
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
    RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL12;
    RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV1;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) Error_Handler();

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK) Error_Handler();

    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART1;
    PeriphClkInit.Usart1ClockSelection = RCC_USART1CLKSOURCE_PCLK1;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK) Error_Handler();
}

static void MX_USART1_UART_Init(void)
{
    huart1.Instance = USART1;
    huart1.Init.BaudRate = 115200;
    huart1.Init.WordLength = UART_WORDLENGTH_8B;
    huart1.Init.StopBits = UART_STOPBITS_1;
    huart1.Init.Parity = UART_PARITY_NONE;
    huart1.Init.Mode = UART_MODE_TX_RX;
    huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart1.Init.OverSampling = UART_OVERSAMPLING_16;
    huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
    huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
    if (HAL_UART_Init(&huart1) != HAL_OK) Error_Handler();

    /* USER CODE BEGIN USART1_Init 2 */
    setvbuf(stdout, NULL, _IONBF, 0);
    /* USER CODE END USART1_Init 2 */
}

static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();

    // LEDs apagados al inicio
    HAL_GPIO_WritePin(GPIOC, LD4_Pin | LD3_Pin, GPIO_PIN_RESET);

    // PA0, PA1, PA2 entradas con pull-down (igual que CubeMX)
    GPIO_InitStruct.Pin = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLDOWN; // <-- pull-down como en CubeMX
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // PC8 (LD4 Azul) y PC9 (LD3 Verde) salidas
    GPIO_InitStruct.Pin = LD4_Pin | LD3_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
}

/* USER CODE BEGIN 4 */
int __io_putchar(int ch)
{
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 100);
    return ch;
}
/* USER CODE END 4 */

void Error_Handler(void)
{
    __disable_irq();
    while (1) {}
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line) {}
#endif
