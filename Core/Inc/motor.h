/**
 * @author Roman Korobeinikov
 * @date   01.06.2025
 * @brief  Реализация управления двигателями
 */

#ifndef INC_MOTOR_H_
#define INC_MOTOR_H_

#include <stdint.h>
#include <stdlib.h>
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_tim.h"

void motor_init(TIM_HandleTypeDef *htim3, TIM_HandleTypeDef *htim4);
void motor_routine(void);

void motor_set_calibr(void);
uint8_t motor_get_calibr(void);
void motor_stop(uint8_t motor);
uint8_t motor_get_state(uint8_t motor);
uint8_t motor_get_direction(uint8_t motor);
void motor_set_div(uint8_t motor, uint16_t div);
uint16_t motor_get_div(uint8_t motor);
void motor_set_pos(uint8_t motor, uint32_t pos);
void motor_set_step(uint8_t motor, int32_t step);
int32_t motor_get_pos(uint8_t motor);
void motor_set_enable(uint8_t set);
uint8_t motor_get_enable(void);



#endif /* INC_MOTOR_H_ */
