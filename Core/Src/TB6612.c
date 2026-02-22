/**
 * @file TB6612.c
 * @brief TB6612双H桥电机驱动器控制实现
 */

#include <TB6612.h>
#include "tim.h"

#define PWM_A_CH TIM_CHANNEL_3
#define PWM_A_TIM &htim2
#define PWM_B_CH TIM_CHANNEL_4
#define PWM_B_TIM &htim2

/** @brief 最大速度值 */
#define MAX_SPEED 150

/** @brief 当前衰减模式 */
static DecayMode currentDecayMode = SLOW_DECAY;

/**
 * @brief 设置PWMA引脚的PWM占空比
 * @param duty 占空比值
 */
static inline void __SetPWMA(uint8_t duty)
{
    __HAL_TIM_SET_COMPARE(PWM_A_TIM, PWM_A_CH, duty);
}
static inline void __SetPWMB(uint8_t duty)
{
    __HAL_TIM_SET_COMPARE(PWM_B_TIM, PWM_B_CH, duty);
}

/**
 * @brief 初始化TB6612
 */
void TB6612_Init(void)
{
    HAL_TIM_PWM_Start(PWM_A_TIM, PWM_A_CH);
    HAL_TIM_PWM_Start(PWM_B_TIM, PWM_B_CH);
}

/**
 * @brief 设置衰减模式
 * @param mode 衰减模式
 */
void TB6612_SetDecayMode(DecayMode mode)
{
    currentDecayMode = mode;
}

/**
 * @brief 控制电机前进
 * @param speed 速度值（0-100）
 */
void TB6612_Forward(uint8_t speed)
{
    if (speed > MAX_SPEED)
        speed = MAX_SPEED;
    
    HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_RESET);
    __SetPWMB(speed);
    __SetPWMA(speed);
}

/**
 * @brief 控制电机后退
 * @param speed 速度值（0-100）
 */
void TB6612_Backward(uint8_t speed)
{
    if (speed > MAX_SPEED)
        speed = MAX_SPEED;
    
    HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_SET);
    __SetPWMB(speed);
    __SetPWMA(speed);
}

/**
 * @brief 电机刹车
 */
void TB6612_Brake(void)
{
    __SetPWMA(MAX_SPEED);//注意检查这里是0还是100
    __SetPWMB(MAX_SPEED);
    HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_SET);
}

/**
 * @brief 电机滑行
 */
void TB6612_Coast(void)
{
    __SetPWMA(0);
    __SetPWMB(0);
    HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_RESET);
}

void TB6612_TurnLeft(void)
{
	HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_RESET);
    __SetPWMB(140);
    __SetPWMA(50);
}

void TB6612_TurnRight(void)
{
	HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_RESET);
    __SetPWMB(50);
    __SetPWMA(140);
}
