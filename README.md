# Practica14_Botones — Quiz Game con Botones y UART

Proyecto STM32CubeIDE para STM32F0 Discovery. Implementa un juego de preguntas y respuestas (quiz) para 2 jugadores usando botones físicos y comunicación UART.

## Hardware

| Componente | Pin |
|------------|-----|
| Jugador 1 (buzzer) | PA0 |
| Jugador 2 (buzzer) | PA1 |
| Reset / Siguiente pregunta | PA2 |
| UART (TX) | USART1 |

## Funcionamiento

1. El STM32 muestra la pregunta actual por UART (`printf` → terminal serie).
2. El primer jugador que presione su botón "responde" (sistema de bloqueo anti-rebote).
3. El moderador presiona PA2 para avanzar a la siguiente pregunta.
4. El juego incluye 5 preguntas con respuestas correctas mostradas por UART.

## Preguntas incluidas

| # | Pregunta |
|---|---------|
| 1 | ¿Capital de Francia? |
| 2 | ¿8 × 7? |
| 3 | ¿Año del alunizaje? |
| 4 | ¿Elemento más abundante en la Tierra? |
| 5 | ¿Autor de Don Quijote? |

## Herramientas

- STM32CubeIDE
- HAL Library (STM32F0xx) — GPIO, USART
- Microcontrolador: STM32F051 (Discovery board)
