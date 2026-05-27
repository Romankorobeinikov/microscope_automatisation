/**
 * @author Roman Korobeinikov
 * @date   01.06.2025
 * @brief  Реализация протокола обмена данными
 *  	   Команды перечислены в массиве COMMANDS
 */

#include "comm.h"
#include "motor.h"
#include "user_func.h"
#include "usbd_cdc_if.h"
#include <math.h>
extern uint8_t CALIBRATION;
extern uint8_t CALIBRATED;   //флаг обработки команды
uint8_t COMMAND_TO_SEND = 0; //номер принятой команды
int32_t COMMAND_ARG = 0;    //аргумент принятой команды
int8_t COMMAND_ARG_SIGN = 1; //знак принятой команды
uint8_t USB_SEND = 0;        //флаг готовности отправки по юсб
uint8_t USB_RECEIVED = 0;    //флаг принятия команды по юсб
uint8_t DATA_RECEIVE[256];   //массив принятых данных, первый байт - длинна
uint8_t DATA_SEND_LEN = 0;   //длина отправляемых данных
char DATA_SEND[256];         //отправляемые данные
#define COMMANDS_NUM 25
char    COMMANDS[COMMANDS_NUM][2][64] = { //список команд
//         Long Form             Short Form
		{"getErrorList",          "gel"    }, //1
		{"getSerial",             ""       }, //2
		{"getVersion",            ""       }, //3
		{"resetDevice",           "reset"  }, //4
		{"version",               "v"      }, //5
		{"calibrateMotors",       "cm"     }, //6
		{"getCalibrationState",   "gcs"    }, //7
		{"XMotorStop",            "xms"    }, //8
		{"getXMotorState",        "xgms"   }, //9
		{"getXMotorDirection",    "xgmdir" }, //10
		{"setXMotorDivider",      "xsmd"   }, //11
		{"getXMotorDivider",      "xgmd"   }, //12
		{"setXMotorPosition",     "xsmp"   }, //13
		{"setXMotorStep",         "xsms"   }, //14
		{"getXMotorPosition",     "xgmp"   }, //15
		{"YMotorStop",            "yms"    }, //16
		{"getYMotorState",        "ygms"   }, //17
		{"getYMotorDirection",    "ygmdir" }, //18
		{"setYMotorDivider",      "ysmd"   }, //19
		{"getYMotorDivider",      "ygmd"   }, //20
		{"setYMotorPosition",     "ysmp"   }, //21
		{"setYMotorStep",         "ysms"   }, //22
		{"getYMotorPosition",     "ygmp"   }, //23
		{"setMotorEnable",        "sme"    }, //24
		{"getMotorEnable",        "gme"    }  //25
};

void comm_send(void);
void comm_receive(void);

/**
 * @brief Выполняет команду и отпрвляет соответсвующий ответ
 */
void comm_send(void){
	switch(COMMAND_TO_SEND){
		case 1:
			DATA_SEND_LEN = sprintf(DATA_SEND,"none\r\n");
			break;
		case 2:
			DATA_SEND_LEN = sprintf(DATA_SEND,"%s\r\n",SERIAL_NUMBER);
			break;
		case 3:
			DATA_SEND_LEN = sprintf(DATA_SEND,"%s\r\n",FIRMWARE_VERSION);
			break;
		case 4:
			DATA_SEND_LEN = sprintf(DATA_SEND,"ok\r\n");
			CDC_Transmit_FS((uint8_t*)DATA_SEND,DATA_SEND_LEN);
			HAL_Delay(300);
			reset();
			break;
		case 5:
			DATA_SEND_LEN = sprintf(DATA_SEND,"%s v%s\r\n",DESCRIPTION,FIRMWARE_VERSION);
			break;
		case 6:
			motor_set_calibr();
			DATA_SEND_LEN = sprintf(DATA_SEND,"ok\r\n");
			break;
		case 7:
			if(motor_get_calibr()) DATA_SEND_LEN = sprintf(DATA_SEND,"calibrated\r\n");
			else DATA_SEND_LEN = sprintf(DATA_SEND,"not calibrated\r\n");
			break;
		case 8:
			motor_stop(1);
			DATA_SEND_LEN = sprintf(DATA_SEND,"ok\r\n");
			break;
		case 9:
			if(motor_get_state(1)) DATA_SEND_LEN = sprintf(DATA_SEND,"running\r\n");
			else DATA_SEND_LEN = sprintf(DATA_SEND,"stopped\r\n");
			break;
		case 10:
			if(motor_get_direction(1)) DATA_SEND_LEN = sprintf(DATA_SEND,"cw\r\n");
			else DATA_SEND_LEN = sprintf(DATA_SEND,"ccw\r\n");
			break;
		case 11:
			DATA_SEND_LEN = sprintf(DATA_SEND,"ok\r\n"); motor_set_div(1,COMMAND_ARG);
			break;
		case 12:
			int div12 = motor_get_div(1);
			DATA_SEND_LEN = sprintf(DATA_SEND,"%d\r\n",div12);
			break;
		case 13:
			if(CALIBRATION || !CALIBRATED) DATA_SEND_LEN = sprintf(DATA_SEND,"err\r\n");
			else {DATA_SEND_LEN = sprintf(DATA_SEND,"ok\r\n"); motor_set_pos(1,COMMAND_ARG);}
			break;
		case 14:
			if(CALIBRATION || !CALIBRATED) DATA_SEND_LEN = sprintf(DATA_SEND,"err\r\n");
			else {DATA_SEND_LEN = sprintf(DATA_SEND,"ok\r\n"); motor_set_step(1,COMMAND_ARG);}
			break;
		case 15:
			int pos15 = motor_get_pos(1);
			DATA_SEND_LEN = sprintf(DATA_SEND,"%d\r\n",pos15);
			break;
		case 16:
			motor_stop(2);
			DATA_SEND_LEN = sprintf(DATA_SEND,"ok\r\n");
			break;
		case 17:
			if(motor_get_state(2)) DATA_SEND_LEN = sprintf(DATA_SEND,"running\r\n");
			else DATA_SEND_LEN = sprintf(DATA_SEND,"stopped\r\n");
			break;
		case 18:
			if(motor_get_direction(2)) DATA_SEND_LEN = sprintf(DATA_SEND,"cw\r\n");
			else DATA_SEND_LEN = sprintf(DATA_SEND,"ccw\r\n");
			break;
		case 19:
			DATA_SEND_LEN = sprintf(DATA_SEND,"ok\r\n"); motor_set_div(2,COMMAND_ARG);
			break;
		case 20:
			int div20 = motor_get_div(2);
			DATA_SEND_LEN = sprintf(DATA_SEND,"%d\r\n",div20);
			break;
		case 21:
			if(CALIBRATION || !CALIBRATED) DATA_SEND_LEN = sprintf(DATA_SEND,"err\r\n");
			else {DATA_SEND_LEN = sprintf(DATA_SEND,"ok\r\n"); motor_set_pos(2,COMMAND_ARG);}
			break;
		case 22:
			if(CALIBRATION || !CALIBRATED) DATA_SEND_LEN = sprintf(DATA_SEND,"err\r\n");
			else {DATA_SEND_LEN = sprintf(DATA_SEND,"ok\r\n"); motor_set_step(2,COMMAND_ARG);}
			break;
		case 23:
			int pos23 = motor_get_pos(2);
			DATA_SEND_LEN = sprintf(DATA_SEND,"%d\r\n",pos23);
			break;
		case 24:
			DATA_SEND_LEN = sprintf(DATA_SEND,"ok\r\n"); motor_set_enable(COMMAND_ARG);
			break;
		case 25:
			if(motor_get_enable()) DATA_SEND_LEN = sprintf(DATA_SEND,"enabled\r\n");
			else DATA_SEND_LEN = sprintf(DATA_SEND,"disabled\r\n");
			break;
		default:
			DATA_SEND_LEN = sprintf(DATA_SEND,"unrecognized\r\n");
			break;
	}
	CDC_Transmit_FS((uint8_t*)DATA_SEND,DATA_SEND_LEN);
	DATA_SEND_LEN = 0;
}

/**
 * @brief Алализирует принятый буфер и находит в нем команду и аргумент
 */
void comm_receive(void){
	USB_SEND = 1;
	COMMAND_TO_SEND = 0;
	COMMAND_ARG = 0;
	int data_len = DATA_RECEIVE[0] - 1; //длинна принятого массива
	for(int command = 0; command < COMMANDS_NUM && COMMAND_TO_SEND == 0; command++){
		int types = 0;
		if(*COMMANDS[command][1] != *"") types = 1;//наличие краткой записи
		for(int comm_type = types; comm_type >= 0 && COMMAND_TO_SEND == 0; comm_type--){
			int comm_len = strlen(COMMANDS[command][comm_type]);
			int comm_char = 0;
			for(; comm_char < comm_len; comm_char++){
				if(COMMANDS[command][comm_type][comm_char] != DATA_RECEIVE[comm_char + 1]){//сравнение байтов команды в памяти и принятой
					COMMAND_TO_SEND = 0;
					break;
				} else COMMAND_TO_SEND = command + 1;
			}
			if(COMMAND_TO_SEND && comm_char < data_len){//закончилась ли байты в принятой команде
				if(DATA_RECEIVE[comm_char + 1] == 45){
					COMMAND_ARG_SIGN = -1;
					comm_char++;
				}
				else COMMAND_ARG_SIGN = 1;
				for(int arg_char = 1; arg_char < data_len - comm_char + 1; arg_char++){
					if(DATA_RECEIVE[comm_char + 1] < 58 && DATA_RECEIVE[comm_char + 1] > 47){//если нет и они цифры, то это аргумент
						COMMAND_ARG += COMMAND_ARG_SIGN * (DATA_RECEIVE[comm_char + arg_char] - 48) * pow(10,(data_len - comm_char - arg_char));
					} else {
						COMMAND_TO_SEND = 0;//если не цифры, то команда не правильная
						break;
					}
				}
			}
		}
	}
}

/**
 * @brief Основной цикл отправки и принятия данных
 */
void comm_routine(void){
	if(USB_RECEIVED){
	  comm_receive();
	  USB_RECEIVED = 0;
	}

	if(USB_SEND){
	  comm_send();
	  USB_SEND = 0;
	}
}
