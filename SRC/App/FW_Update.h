#include "APP_Usart.h"

uint8_t fwUpdate_ready(void);
HAL_StatusTypeDef flash_unlock(void);
void fwUpdate_delay(uint32_t val);
HAL_StatusTypeDef fwUpdate_wait_last_operation(uint32_t Timeout, uint32_t Bank);
HAL_StatusTypeDef flash_lock(void);
void fwUpdate_erase_sector(uint32_t Sector, uint32_t Banks, uint32_t VoltageRange);
HAL_StatusTypeDef fwUpdate_program(uint32_t TypeProgram, uint32_t FlashAddress, uint32_t DataAddress);
uint8_t fwUpdate_stack(uint8_t *mbuf, uint32_t size, uint32_t base);
uint8_t fw_Update(uint32_t size);
eRESULT General_Data_Verify(tUpdate_RxData_General *pRxdata);
eRESULT Download_Data_Verify(tUpdate_RxData_Download *pRxdata);


/* Main : Flash memory organization on STM32H723/733 and STM32H725/735 devices */
/* Bank1: Flash memory organization on STM32H742xI/743xI/753xI devices */
#define D_DX_FWU_FLASH_SEC_0	((uint32_t)0x08000000) /* Base @ of Sector 0, 128 Kbytes */
#define D_DX_FWU_FLASH_SEC_1	((uint32_t)0x08020000) /* Base @ of Sector 1, 128 Kbytes */
#define D_DX_FWU_FLASH_SEC_2	((uint32_t)0x08040000) /* Base @ of Sector 2, 128 Kbytes */
#define D_DX_FWU_FLASH_SEC_3	((uint32_t)0x08060000) /* Base @ of Sector 3, 128 Kbytes */
#define D_DX_FWU_FLASH_SEC_4	((uint32_t)0x08080000) /* Base @ of Sector 4, 128 Kbytes */
#define D_DX_FWU_FLASH_SEC_5	((uint32_t)0x080A0000) /* Base @ of Sector 5, 128 Kbytes */
#define D_DX_FWU_FLASH_SEC_6	((uint32_t)0x080C0000) /* Base @ of Sector 6, 128 Kbytes */
#define D_DX_FWU_FLASH_SEC_7	((uint32_t)0x080E0000) /* Base @ of Sector 7, 128 Kbytes */



static uint32_t dx_fwu_1_sec_tbl[5] = {
	FLASH_SECTOR_0,
	FLASH_SECTOR_1,
	FLASH_SECTOR_2,
	FLASH_SECTOR_3,
	FLASH_SECTOR_4,
};

enum {
	E_FLASH_BUSY = 1U,
	E_FLASH_ERROR_PGS,
	E_FLASH_ERROR_PGP,
	E_FLASH_ERROR_PGA,
	E_FLASH_ERROR_WRP,
	E_FLASH_ERROR_PROGRAM,
	E_FLASH_ERROR_OPERATION,
	E_FLASH_COMPLETE
};
	

#define D_DX_FWU_1_MBUF_SIZE		(64)
extern uint8_t dx_fwu_1_mbuf[D_DX_FWU_1_MBUF_SIZE + 4];





