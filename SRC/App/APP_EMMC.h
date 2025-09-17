/**
  ******************************************************************************
  * @file    APP_EMMC.h
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    9-Sep-2025
  * @brief   EMMC Memory APP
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
#define TOTAL_LOG_EVT			    0x0001U

#define EMMC_SECTOR_SIZE			512U

#define EMMC_LOG_TABLE_ADDR			(0x00000000U)
#define EMMC_BLOCK_END_ADDR			(0x03B48000U)


#define EMMC_MAX_EVT_CNT			300000U		// 최대 30만.(300000)


#define RTN_ERROR 		2


/************************************************ Define End ***********************************************/

/************************************************ Struct Start ***********************************************/
typedef struct __packed {
	uint8_t		year;
	uint8_t		month;
	uint8_t		date;
	uint8_t		hour;
	uint8_t		minutes;
	uint8_t		seconds;
	uint8_t		evt_code; /* 0x01 : 발리스 수신, 0x02 : 수신 레벨, 0x04 : 송신 레벨, 0x08 : 상태 에러 */
	uint8_t		telegram_data[104];
	uint8_t		spare[10];
	uint32_t	crc32;
} LOG_ENTRY; /* 125Bytes */
/************************************************ Struct End ***********************************************/


/************************************************ External Variable Start ***********************************************/
extern osEventFlagsId_t log_evtHandle;
/************************************************ External Variable End ***********************************************/

/************************************************ External Functions Start ***********************************************/
extern void LOG_MANAGE_TASK(void *arg);
extern int32_t Erase_log(uint32_t ulStartSector, uint32_t ulEndSector);
extern void UsrCmd_EMMC(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
/************************************************ External Functions End ***********************************************/

