/**
 * @author Roman Korobeinikov
 * @date   01.06.2025
 * @brief  Дополнительные функции
 */

#ifndef INC_USER_FUNC_H_
#define INC_USER_FUNC_H_
#include <stdint.h>

void reset(void);
#define CLAMP(x, low, high) (((x) > (high)) ? (high) : (((x) < (low)) ? (low) : (x)))

#endif /* INC_USER_FUNC_H_ */
