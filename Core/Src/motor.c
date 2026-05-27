/**
 * @author Roman Korobeinikov
 * @date   01.06.2025
 * @brief  Реализация управления двигателями
 */

#include "defines.h"
#include "motor.h"
#include "user_func.h"
#include "comm.h"

TIM_HandleTypeDef tim4;
TIM_HandleTypeDef tim3;

uint32_t USER_COUNT = 0;

uint8_t MOTOR1_RUN = 0;
uint8_t MOTOR2_RUN = 0;
uint8_t SET_MOTOR1_STOP = 0;
uint8_t SET_MOTOR2_STOP = 0;

int32_t MOTOR1_POS = 0;
int32_t MOTOR2_POS = 0;
int32_t SET_MOTOR1_POS = 0;
int32_t SET_MOTOR2_POS = 0;

uint8_t MOTOR1_CW = 0;
uint8_t MOTOR2_CW = 0;
uint8_t SET_MOTOR1_CW = 0;
uint8_t SET_MOTOR2_CW = 0;

uint16_t SET_MOTOR1_SPEED_DIV = MAX_SPEED_DIV;
uint16_t SET_MOTOR2_SPEED_DIV = MAX_SPEED_DIV;
uint16_t MOTOR1_SPEED_DIV = MAX_SPEED_DIV;
uint16_t MOTOR2_SPEED_DIV = MAX_SPEED_DIV;

uint8_t CALIBRATION = 0;
uint8_t CALIBRATED = 0;
uint8_t MOTOR1_CALIBRATED = 0;
uint8_t MOTOR2_CALIBRATED = 0;

uint8_t MOTOR_ENABLE = 0;
uint8_t MOTOR_SET_ENABLE = 0;

void motor_init(TIM_HandleTypeDef *htim3, TIM_HandleTypeDef *htim4){
	tim4 = *htim4;
	tim3 = *htim3;

	__HAL_TIM_SET_PRESCALER(&tim4, PRESCALER);
	__HAL_TIM_SET_AUTORELOAD(&tim4, MAX_SPEED_DIV);
	__HAL_TIM_SET_COMPARE(&tim4, TIM_CHANNEL_1, MIN_STEP_TIME);

	__HAL_TIM_SET_PRESCALER(&tim3, PRESCALER);
	__HAL_TIM_SET_AUTORELOAD(&tim3, MAX_SPEED_DIV);
	__HAL_TIM_SET_COMPARE(&tim3, TIM_CHANNEL_1, MIN_STEP_TIME);

	HAL_GPIO_WritePin(EN_PORT, EN_PIN, RESET);
	MOTOR_SET_ENABLE = 1;
	MOTOR_ENABLE = 1;
}

void motor_set_calibr(void){
	MOTOR_SET_ENABLE = 1;
	CALIBRATION = 1;
	CALIBRATED = 0;
	MOTOR1_CALIBRATED = 0;
	MOTOR2_CALIBRATED = 0;
}
uint8_t motor_get_calibr(void){
	return CALIBRATED;
}

void motor_stop(uint8_t motor){
	if(motor == 1 && MOTOR1_RUN) SET_MOTOR1_STOP = 1;
	if(motor == 2 && MOTOR2_RUN) SET_MOTOR2_STOP = 1;
}

uint8_t motor_get_state(uint8_t motor){
	if(motor == 1) return MOTOR1_RUN;
	return MOTOR2_RUN;
}

uint8_t motor_get_direction(uint8_t motor){
	if(motor == 1) return MOTOR1_CW;
	return MOTOR2_CW;
}

void motor_set_div(uint8_t motor, uint16_t div){
	if(motor == 1 && !CALIBRATION) SET_MOTOR1_SPEED_DIV = CLAMP(div * MIN_SPEED_DIV, MIN_SPEED_DIV, MAX_SPEED_DIV);
	if(motor == 2 && !CALIBRATION) SET_MOTOR2_SPEED_DIV = CLAMP(div * MIN_SPEED_DIV, MIN_SPEED_DIV, MAX_SPEED_DIV);
}

uint16_t motor_get_div(uint8_t motor){
	if(motor == 1) return MOTOR1_SPEED_DIV/MIN_SPEED_DIV;
	return MOTOR2_SPEED_DIV/MIN_SPEED_DIV;
}

void motor_set_pos(uint8_t motor, uint32_t pos){
	if(motor == 1 && !CALIBRATION && CALIBRATED) SET_MOTOR1_POS = CLAMP(pos, 0, MAX_POS+5000);
	if(motor == 2 && !CALIBRATION && CALIBRATED) SET_MOTOR2_POS = CLAMP(pos, 0, MAX_POS);
}

void motor_set_step(uint8_t motor, int32_t step){
	if(motor == 1 && !CALIBRATION && CALIBRATED) SET_MOTOR1_POS = CLAMP(SET_MOTOR1_POS + step, 0, MAX_POS+5000);
	if(motor == 2 && !CALIBRATION && CALIBRATED) SET_MOTOR2_POS = CLAMP(SET_MOTOR2_POS + step, 0, MAX_POS);
}

int32_t motor_get_pos(uint8_t motor){
	if(motor == 1) return MOTOR1_POS;
	return MOTOR2_POS;
}

void motor_set_enable(uint8_t set){
	MOTOR_SET_ENABLE = CLAMP(set, 0, 1);
}

uint8_t motor_get_enable(void){
	return MOTOR_ENABLE;
}

/**
 * @brief Контроль состояний и исполнение команд
 */
void motor_state_executor(void){
	if(MOTOR_SET_ENABLE != MOTOR_ENABLE){
		if(MOTOR_SET_ENABLE){
			HAL_GPIO_WritePin(EN_PORT, EN_PIN, RESET);
			MOTOR_ENABLE = 1;
		} else {
			SET_MOTOR1_STOP = 1;
			SET_MOTOR2_STOP = 1;
			HAL_GPIO_WritePin(EN_PORT, EN_PIN, SET);
			CALIBRATION = 0;
			CALIBRATED = 0;
			MOTOR1_CALIBRATED = 0;
			MOTOR2_CALIBRATED = 0;
			MOTOR_ENABLE = 0;

		}
	}

	if(SET_MOTOR1_POS > MOTOR1_POS) SET_MOTOR1_CW = 1;
	else SET_MOTOR1_CW = 0;

	if(SET_MOTOR2_POS > MOTOR2_POS) SET_MOTOR2_CW = 1;
	else SET_MOTOR2_CW = 0;

	if(!MOTOR1_RUN){
		if(MOTOR1_CW != SET_MOTOR1_CW){
			MOTOR1_CW = SET_MOTOR1_CW;
			if(MOTOR1_CW) HAL_GPIO_WritePin(DRV1_DIR_PORT, DRV1_DIR, SET);
			else HAL_GPIO_WritePin(DRV1_DIR_PORT, DRV1_DIR, RESET);
		}
	}

	if(!MOTOR2_RUN){
		if(MOTOR2_CW != SET_MOTOR2_CW){
			MOTOR2_CW = SET_MOTOR2_CW;
			if(MOTOR2_CW) HAL_GPIO_WritePin(DRV2_DIR_PORT, DRV2_DIR, SET);
			else HAL_GPIO_WritePin(DRV2_DIR_PORT, DRV2_DIR, RESET);
		}
	}

	if(MOTOR1_SPEED_DIV != SET_MOTOR1_SPEED_DIV){
		MOTOR1_SPEED_DIV = SET_MOTOR1_SPEED_DIV;
		__HAL_TIM_SET_AUTORELOAD(&tim3, MOTOR1_SPEED_DIV);
	}

	if(MOTOR2_SPEED_DIV != SET_MOTOR2_SPEED_DIV){
		MOTOR2_SPEED_DIV = SET_MOTOR2_SPEED_DIV;
		__HAL_TIM_SET_AUTORELOAD(&tim4, MOTOR2_SPEED_DIV);
	}

	if(MOTOR1_POS != SET_MOTOR1_POS && !MOTOR1_RUN){
		HAL_TIM_PWM_Start_IT(&tim3, TIM_CHANNEL_1);
		MOTOR1_RUN = 1;
	}

	if(MOTOR2_POS != SET_MOTOR2_POS && !MOTOR2_RUN){
		HAL_TIM_PWM_Start_IT(&tim4, TIM_CHANNEL_1);
		MOTOR2_RUN = 1;
	}
}

void motor_calibration_executor(void){
	if(CALIBRATION){
		if(!MOTOR1_CALIBRATED && HAL_GPIO_ReadPin(BUTTON1_PORT,BUTTON1) == GPIO_PIN_SET){
			HAL_TIM_PWM_Stop(&tim3, TIM_CHANNEL_1);
			MOTOR1_RUN = 0;
			MOTOR1_CALIBRATED = 1;
			MOTOR1_POS = 0;
			SET_MOTOR1_POS = MOTOR1_POS;
		}

		if(!MOTOR2_CALIBRATED && HAL_GPIO_ReadPin(BUTTON2_PORT,BUTTON2) == GPIO_PIN_SET){
			HAL_TIM_PWM_Stop(&tim4, TIM_CHANNEL_1);
			MOTOR2_RUN = 0;
			MOTOR2_CALIBRATED = 1;
			MOTOR2_POS = 0;
			SET_MOTOR2_POS = MOTOR2_POS;
		}

		if(MOTOR1_CALIBRATED && MOTOR2_CALIBRATED) {
			CALIBRATION = 0;
			CALIBRATED = 1;
		}

		if(!MOTOR1_CALIBRATED){
			SET_MOTOR1_POS = 0x80000000;
			SET_MOTOR1_SPEED_DIV = CALIB_SPEED_DIV;
		}

		if(!MOTOR2_CALIBRATED){
			SET_MOTOR2_POS = 0x80000000;
			SET_MOTOR2_SPEED_DIV = CALIB_SPEED_DIV;
		}
	}
}

/**
 * @brief Основной цикл работы мотора
 */
void motor_routine(void){
	motor_calibration_executor();
	motor_state_executor();
}

void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM3)
	{
		if(MOTOR1_CW) MOTOR1_POS += 1;
		else MOTOR1_POS += -1;
		if(MOTOR1_CW != SET_MOTOR1_CW){
			MOTOR1_CW = SET_MOTOR1_CW;
			if(MOTOR1_CW) HAL_GPIO_WritePin(DRV1_DIR_PORT, DRV1_DIR, SET);
			else HAL_GPIO_WritePin(DRV1_DIR_PORT, DRV1_DIR, RESET);
		}
		if(MOTOR1_POS == SET_MOTOR1_POS) SET_MOTOR1_STOP = 1;
		if(SET_MOTOR1_STOP){
			MOTOR1_RUN = 0;
			SET_MOTOR1_STOP = 0;
			HAL_TIM_PWM_Stop(&tim3, TIM_CHANNEL_1);
			SET_MOTOR1_POS = MOTOR1_POS;
		}
	}

	if(htim->Instance == TIM4)
	{
		if(MOTOR2_CW) MOTOR2_POS += 1;
		else MOTOR2_POS += -1;
		if(MOTOR2_CW != SET_MOTOR2_CW){
			MOTOR2_CW = SET_MOTOR2_CW;
			if(MOTOR2_CW) HAL_GPIO_WritePin(DRV2_DIR_PORT, DRV2_DIR, SET);
			else HAL_GPIO_WritePin(DRV2_DIR_PORT, DRV2_DIR, RESET);
		}
		if(MOTOR2_POS == SET_MOTOR2_POS) SET_MOTOR2_STOP = 1;
		if(SET_MOTOR2_STOP){
			MOTOR2_RUN = 0;
			SET_MOTOR2_STOP = 0;
			HAL_TIM_PWM_Stop(&tim4, TIM_CHANNEL_1);
			SET_MOTOR2_POS = MOTOR2_POS;
		}
	}
}
