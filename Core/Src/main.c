#include "main.h"
#include "stm32f411xe.h"

void Led_Init()
{
  __HAL_RCC_GPIOD_CLK_ENABLE();
  GPIOD->MODER &= ~(GPIO_MODER_MODER12 | GPIO_MODER_MODER13 | GPIO_MODER_MODER14 | GPIO_MODER_MODER15);
  GPIOD->MODER |= (1 << GPIO_MODER_MODER12_Pos) |
                  (1 << GPIO_MODER_MODER13_Pos) |
                  (1 << GPIO_MODER_MODER14_Pos) |
                  (1 << GPIO_MODER_MODER15_Pos);
}

typedef enum
{
  LED_GREEN,
  LED_ORANGE,
  LED_RED,
  LED_BLUE
} led_t;

typedef enum
{
  OFF_LED,
  ON_LED
} led_state_t;

void Led_Control(led_t led, led_state_t state)
{
  if (state == ON_LED)
  {
    GPIOD->ODR |= (1 << (led + 12));
  }
  else
  {
    GPIOD->ODR &= ~(1 << (led + 12));
  }
}

void Button_Init()
{
  __HAL_RCC_GPIOA_CLK_ENABLE();
  GPIOA->MODER &= ~(0b11 << GPIO_MODER_MODE0);
}

char ButtonGetState()
{
  if (((GPIOA->IDR >> 0) & 0x01) == 0x01)
  {
    return 1;
  }
  else
    return 0;
}

int main()
{
  Led_Init();
  Button_Init();
  ButtonGetState();

  while (1)
  {
    if (ButtonGetState() == 1)
    {
      Led_Control(LED_GREEN, ON_LED);
      Led_Control(LED_BLUE, ON_LED);
      Led_Control(LED_ORANGE, ON_LED);
      Led_Control(LED_RED, ON_LED);
    }
    else
    {
      Led_Control(LED_GREEN, OFF_LED);
      Led_Control(LED_BLUE, OFF_LED);
      Led_Control(LED_ORANGE, OFF_LED);
      Led_Control(LED_RED, OFF_LED);
    }
  }
  return 0;
}

