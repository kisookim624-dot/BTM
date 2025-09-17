/**
  ******************************************************************************
  * @file    main.c 
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    9-Sep-2025
  * @brief   Main 함수
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  ******************************************************************************
  */
/************************************************ Include Start ***********************************************/
#include "main.h"
#include "BSP_Init.h"
#include "BSP_Gpio.h"
#include "APP_Rtx.h"
#include "APP_Usart.h"
#include "UsrCmdlnp.h"
#include "Crc.h"
/************************************************ Variable Start ***********************************************/
uint8_t g_board_master_id = 0;
uint8_t g_board_board_id0 = 0;
uint8_t g_board_board_id1 = 0;

#define ROM_START 0x08000000

/************************************************ Main Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : main
|  BRIEF      : main function
|  PARAMETERS : None
|  RETURNS    : int value
+----------------------------------------------------------------------------*/
int main(void)
{
	/* BSP Init */
	BSP_User_Initialize();
	mprintf_Init();
	board_id_read();
	BootLogDisp();
	/* CRC32 생성 */
    set_crc32_init_value(0xFFFFFFFF);
    InitCRC32(0xFFFFFFFF);
	
	   /*crc generate*/
	CRC_Generate_Table32();

	calc_crc = *(DATA32*)(ROM_START+(1024*255 + 1020));
//	mprintf("CRC : 0x%08x\r\n\r\n", (uint32_t)calc_crc);
    
	osKernelInitialize();
	/* RTX5 Task Create */
	RTX5_Init_Proc();
	osKernelStart();

	for (;;)
	{
		osDelay(RTX_DELAY(10U));
	}
	
	return 0;
}




