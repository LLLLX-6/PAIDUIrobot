
#include "main.h"
#include "tim.h"
#include "gpio.h"
#include "Motor.h" 
#include <stdlib.h>

// 存储读取到的 PWM 脉宽 
volatile uint32_t val_CH1 = 1500; // 转向 
volatile uint32_t val_CH2 = 1500; // 油门

// 捕获辅助变量
uint32_t temp_CH1_Rising = 0;
uint32_t temp_CH2_Rising = 0;

// 电机
Motor motorL(&htim2, TIM_CHANNEL_1, TIM_CHANNEL_2);
Motor motorR(&htim2, TIM_CHANNEL_3, TIM_CHANNEL_4);


extern "C" void SystemClock_Config(void);
extern "C" void Error_Handler(void);

// 辅助函数: 把 1000~2000 的脉宽映射到 -1000~1000 的车速
int Map_PWM_To_Speed(int val) {
    if (val < 1000) val = 1000;
    if (val > 2000) val = 2000;
    // 1500是中点，(val - 1500) * 2 
    // 比如: 2000 -> 500 * 2 = 1000 (全速前进)
    // 比如: 1000 -> -500 * 2 = -1000 (全速后退)
    int speed = (val - 1500) * 2;
    
    // 死区处理 (防止静止时乱动)
    if (abs(speed) < 100) return 0; 
    return speed;
}

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_TIM2_Init(); 
  MX_TIM3_Init(); 

  /* 1. 启动硬件 */
  HAL_TIM_Base_Start(&htim2); 
  motorL.init();
  motorR.init();

  /* 2. 启动输入捕获中断 */
  HAL_TIM_IC_Start_IT(&htim3, TIM_CHANNEL_1); 
  HAL_TIM_IC_Start_IT(&htim3, TIM_CHANNEL_2); 

  while (1)
  {
      int throttle = Map_PWM_To_Speed(val_CH2); 
      int steering = Map_PWM_To_Speed(val_CH1); 

      // --- 降低转向灵敏度 ---
      steering = steering * 0.6; 

      // --- 坦克混控 ---
      int pwm_L = throttle + steering;
      int pwm_R = throttle - steering;

      motorL.setSpeed(pwm_L);
      motorR.setSpeed(pwm_R);

      HAL_Delay(10); 
  }
}

/* 底层配置代码 (CubeMX生成的) */
extern "C" void SystemClock_Config(void) {
  
      RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  HAL_RCC_OscConfig(&RCC_OscInitStruct);
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2);
}
extern "C" void Error_Handler(void) { __disable_irq(); while (1) {} }