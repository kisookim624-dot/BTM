/**
  ******************************************************************************
  * @file    APP_I2C.h
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    16-Sep-2025
  * @brief   I2C Ελ½Ε APP
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  ******************************************************************************
  */

/************************************************ Include Start ***********************************************/
#include "CSIN_TYPE.H"
/************************************************ Include End ***********************************************/

/************************************************ Define Start ***********************************************/
#define BIT_SHIFT(n)					(1U << (n))
#define BIT_SHIFT_SET(r, n)			(r |=  (BIT_SHIFT(n)))
#define BIT_SHIFT_CLR(r, n)			(r &= ~(BIT_SHIFT(n)))

#define I2C_LED_ON_SET(r, n)		(r &= ~(BIT_SHIFT(n)))
#define I2C_LED_ON_CLR(r, n)		(r |=  (BIT_SHIFT(n)))

/* I2C Define */
#define I2C_TOTAL_LOC 		2
#define I2C_LOC_TOTAL_LED	8
#define I2C_LOC1	  		0
#define I2C_LOC2	  		1
#define I2C_LED_ON	  		1
#define I2C_LED_OFF	  		0
/************************************************ Define Stop ***********************************************/

/************************************************ Struct Start ***********************************************/
/* I2C 1/1 */
enum {
	I2C_3V3_N_UV = 0,
	I2C_3V3_N_OV,
	I2C_5V0_N_UV,
	I2C_RESERVE1,
	I2C_SPARE1,
	I2C_SPARE2,
	I2C_BD0,
	I2C_BD1,
};
/* I2C 2/1 */
enum {
	I2C_CANFD1_TX = 0,
	I2C_CANFD1_RX,
	I2C_CANFD2_TX,
	I2C_CANFD2_RX,
	I2C_INPUT1,
	I2C_OUTPUT1,
	I2C_SPI2_TX,
	I2C_SPI2_RX,
};
/* I2C 2/2 */
enum {
	I2C_SPARE = 0,
	I2C_SPI4_RX,
	I2C_INPUT2,
	I2C_OUTPUT2,
	I2C_RS422_TX1,
	I2C_RS422_RX1,
	I2C_INPUT3,
	I2C_OUTPUT3,
};
/************************************************ Struct End ***********************************************/

/************************************************ External Variable Start ***********************************************/
extern uint8_t led_timer[I2C_TOTAL_LOC][I2C_LOC_TOTAL_LED];
/************************************************ External Variable Stop ***********************************************/

/************************************************ External Functions Start ***********************************************/
extern void I2C_Led_Toggle_Proc(uint8_t i2c_loc, uint8_t i2c_ctl_buf);
extern void I2C_Led_OnOff_Proc(uint8_t i2c_loc, uint8_t i2c_ctl_buf, uint8_t onoff);
extern void I2C_Cmd_Test(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
extern void I2C_LED_ON_OFF_Timer(uint8_t i2c_loc, uint8_t i2c_ctl_buf, uint8_t time);
extern void I2C_TASK(void *arg);
/************************************************ External Functions Stop ***********************************************/



