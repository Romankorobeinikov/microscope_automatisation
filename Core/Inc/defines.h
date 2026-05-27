/**
 * @author Roman Korobeinikov
 * @date   01.06.2025
 * @brief  Железячные переменные
 */

#ifndef INC_DEFINES_H_
#define INC_DEFINES_H_

//Drivers
#define DRV1_STEP      GPIO_PIN_4
#define DRV1_STEP_PORT GPIOB
#define DRV1_DIR       GPIO_PIN_5
#define DRV1_DIR_PORT  GPIOB
#define DRV2_STEP      GPIO_PIN_6
#define DRV2_STEP_PORT GPIOB
#define DRV2_DIR       GPIO_PIN_7
#define DRV2_DIR_PORT  GPIOB
#define EN_PIN         GPIO_PIN_3
#define EN_PORT        GPIOB

//Timing
#define PRESCALER	   2
#define MIN_STEP_TIME  100
#define MIN_SPEED_DIV  8000 //8 micro step resolution and 5 rpm
#define MAX_SPEED_DIV  0xFFFF
#define CALIB_SPEED_DIV  MAX_SPEED_DIV

//Geometry
#define MAX_POS		   10000

//UART
#define UART_TX        GPIO_PIN_9
#define UART_TX_PORT   GPIOA

//Limit switches
#define BUTTON1        GPIO_PIN_12
#define BUTTON1_PORT   GPIOB
#define BUTTON2        GPIO_PIN_13
#define BUTTON2_PORT   GPIOB



#endif /* INC_DEFINES_H_ */
