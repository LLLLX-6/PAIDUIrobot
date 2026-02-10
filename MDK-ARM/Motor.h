/* Motor.h - 电机驱动库 */
#ifndef MOTOR_H
#define MOTOR_H

#include "tim.h" // 包含定时器定义

class Motor {
private:
    TIM_HandleTypeDef *_htim;
    uint32_t _channel_fwd; // 正转通道
    uint32_t _channel_rev; // 反转通道

public:
    // 构造函数
    Motor(TIM_HandleTypeDef *htim, uint32_t channel_fwd, uint32_t channel_rev) {
        _htim = htim;
        _channel_fwd = channel_fwd;
        _channel_rev = channel_rev;
    }

    // 初始化 PWM
    void init() {
        HAL_TIM_PWM_Start(_htim, _channel_fwd);
        HAL_TIM_PWM_Start(_htim, _channel_rev);
    }

    // 设置速度 (-1000 到 +1000)
    void setSpeed(int speed) {
        if (speed > 1000) speed = 1000;
        if (speed < -1000) speed = -1000;

        if (speed > 0) {
            // 正转
            __HAL_TIM_SET_COMPARE(_htim, _channel_fwd, speed);
            __HAL_TIM_SET_COMPARE(_htim, _channel_rev, 0);
        } else {
            // 反转 (speed 是负数，取反变成正数)
            __HAL_TIM_SET_COMPARE(_htim, _channel_fwd, 0);
            __HAL_TIM_SET_COMPARE(_htim, _channel_rev, -speed);
        }
    }
};

#endif
