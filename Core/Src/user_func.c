/**
 * @author Roman Korobeinikov
 * @date   01.06.2025
 * @brief  Дополнительные функции
 */

#include "user_func.h"
#include "stm32f4xx_hal.h"

void reset(void){
	SCB->AIRCR = 0x05FA0004;
}
