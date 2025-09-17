/**
  ******************************************************************************
  * @file    FW_Update.c 
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    9-Sep-2025
  * @brief   펌웨어 업데이트 함수
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  ******************************************************************************
  */
/************************************************ Include Start ***********************************************/
#include "main.h"
#include "project_def.h"
#include "FW_Update.h"
#include "CSIN_TYPE.h"
#include "Crc.h"
#include "APP_Usart.h"
#include "BSP_Gpio.h"
#include "BSP_Usart.h"
/************************************************ Include End ***********************************************/

uint8_t dx_fwu_1_mbuf[D_DX_FWU_1_MBUF_SIZE + 4];

uint8_t fwUpdate_ready(void)
{
	HAL_FLASH_Unlock();
	
	__HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_WRPERR);
	if (FLASH_WaitForLastOperation(1000U, FLASH_BANK_1) != HAL_OK) {
		HAL_FLASH_Lock();
		return 0;
	}
	
	fwUpdate_erase_sector(FLASH_SECTOR_2, FLASH_BANK_1, FLASH_VOLTAGE_RANGE_3);
	fwUpdate_erase_sector(FLASH_SECTOR_3, FLASH_BANK_1, FLASH_VOLTAGE_RANGE_3);
	
//	HAL_FLASH_Lock();

	return 1;
}



HAL_StatusTypeDef flash_unlock(void)
{
	if (READ_BIT(FLASH->CR1, FLASH_CR_LOCK) != 0U) {
		/* Authorize the FLASH Bank1 Registers access */
		WRITE_REG(FLASH->KEYR1, FLASH_KEY1);
		WRITE_REG(FLASH->KEYR1, FLASH_KEY2);
		
		/* Verify Flash Bank1 is unlocked */
		if (READ_BIT(FLASH->CR1, FLASH_CR_LOCK) != 0U) {
			return HAL_ERROR;
		}
	}

#if defined (DUAL_BANK)
	if (READ_BIT(FLASH->CR2, FLASH_CR_LOCK) != 0U) {
		/* Authorize the FLASH Bank2 Registers access */
		WRITE_REG(FLASH->KEYR2, FLASH_KEY1);
		WRITE_REG(FLASH->KEYR2, FLASH_KEY2);

		/* Verify Flash Bank2 is unlocked */
		if (READ_BIT(FLASH->CR2, FLASH_CR_LOCK) != 0U) {
			return HAL_ERROR;
		}
	}
#endif /* DUAL_BANK */

	return HAL_OK;
}

void fwUpdate_delay(uint32_t val)
{
	uint32_t i;
	uint32_t j;
	
	while (val != 0U)
	{
//		dx_fwu_1_wdog_tog();
		val--;
		for (i = 0U; i < 100000U; i++)
		{
			j++;
		}
	}
}



HAL_StatusTypeDef fwUpdate_wait_last_operation(uint32_t Timeout, uint32_t Bank)
{
	uint32_t bsyflag = FLASH_FLAG_QW_BANK1;
	uint32_t errorflag = 0;
	//uint32_t tickstart = HAL_GetTick();
	uint32_t tickstart = 1;

	assert_param(IS_FLASH_BANK_EXCLUSIVE(Bank));

#if defined (DUAL_BANK)
	if (Bank == FLASH_BANK_2) {
		/* Select bsyflag depending on Bank */
		bsyflag = FLASH_FLAG_QW_BANK2;
	}
#endif /* DUAL_BANK */

	while(__HAL_FLASH_GET_FLAG(bsyflag))
	{
		if (Timeout != HAL_MAX_DELAY) {
			//if(((HAL_GetTick() - tickstart) > Timeout) || (Timeout == 0U))
			if (((10 - tickstart) > Timeout) || (Timeout == 0U)) {
				return HAL_TIMEOUT;
			}
		}
	}

	/* Get Error Flags */
	if (Bank == FLASH_BANK_1) {
		errorflag = FLASH->SR1 & FLASH_FLAG_ALL_ERRORS_BANK1;
	}
#if defined (DUAL_BANK)
	else {
		errorflag = (FLASH->SR2 & FLASH_FLAG_ALL_ERRORS_BANK2) | 0x80000000U;
	}
#endif /* DUAL_BANK */

	/* In case of error reported in Flash SR1 or SR2 register */
	if ((errorflag & 0x7FFFFFFFU) != 0U) {
		/*Save the error code*/
		pFlash.ErrorCode |= errorflag;

		/* Clear error programming flags */
		__HAL_FLASH_CLEAR_FLAG(errorflag);

		return HAL_ERROR;
	}

	/* Check FLASH End of Operation flag  */
	if (Bank == FLASH_BANK_1) {
		if (__HAL_FLASH_GET_FLAG_BANK1(FLASH_FLAG_EOP_BANK1)) {
			/* Clear FLASH End of Operation pending bit */
			__HAL_FLASH_CLEAR_FLAG_BANK1(FLASH_FLAG_EOP_BANK1);
		}
	}
#if defined (DUAL_BANK)
	else {
		if (__HAL_FLASH_GET_FLAG_BANK2(FLASH_FLAG_EOP_BANK2)) {
			/* Clear FLASH End of Operation pending bit */
			__HAL_FLASH_CLEAR_FLAG_BANK2(FLASH_FLAG_EOP_BANK2);
		}
	}
#endif /* DUAL_BANK */

	return HAL_OK;
}



HAL_StatusTypeDef flash_lock(void)
{
	/* Set the LOCK Bit to lock the FLASH Bank1 Control Register access */
	SET_BIT(FLASH->CR1, FLASH_CR_LOCK);

	/* Verify Flash Bank1 is locked */
	if (READ_BIT(FLASH->CR1, FLASH_CR_LOCK) == 0U) {
		return HAL_ERROR;
	}

#if defined (DUAL_BANK)
	/* Set the LOCK Bit to lock the FLASH Bank2 Control Register access */
	SET_BIT(FLASH->CR2, FLASH_CR_LOCK);

	/* Verify Flash Bank2 is locked */
	if (READ_BIT(FLASH->CR2, FLASH_CR_LOCK) == 0U) {
		return HAL_ERROR;
	}
#endif /* DUAL_BANK */

	return HAL_OK;
}



void fwUpdate_erase_sector(uint32_t Sector, uint32_t Banks, uint32_t VoltageRange)
{
	assert_param(IS_FLASH_SECTOR(Sector));
	assert_param(IS_FLASH_BANK_EXCLUSIVE(Banks));
#if defined (FLASH_CR_PSIZE)
	assert_param(IS_VOLTAGERANGE(VoltageRange));
#else
	UNUSED(VoltageRange);
#endif /* FLASH_CR_PSIZE */

	if ((Banks & FLASH_BANK_1) == FLASH_BANK_1) {
#if defined (FLASH_CR_PSIZE)
		/* Reset Program/erase VoltageRange and Sector Number for Bank1 */
		FLASH->CR1 &= ~(FLASH_CR_PSIZE | FLASH_CR_SNB);
		FLASH->CR1 |= (FLASH_CR_SER | VoltageRange | (Sector << FLASH_CR_SNB_Pos) | FLASH_CR_START);
#else
		/* Reset Sector Number for Bank1 */
		FLASH->CR1 &= ~(FLASH_CR_SNB);
		FLASH->CR1 |= (FLASH_CR_SER | (Sector << FLASH_CR_SNB_Pos) | FLASH_CR_START);
#endif /* FLASH_CR_PSIZE */
	}

#if defined (DUAL_BANK)
	if ((Banks & FLASH_BANK_2) == FLASH_BANK_2) {
#if defined (FLASH_CR_PSIZE)
		/* Reset Program/erase VoltageRange and Sector Number for Bank2 */
		FLASH->CR2 &= ~(FLASH_CR_PSIZE | FLASH_CR_SNB);
		FLASH->CR2 |= (FLASH_CR_SER | VoltageRange  | (Sector << FLASH_CR_SNB_Pos) | FLASH_CR_START);
#else
		/* Reset Sector Number for Bank2 */
		FLASH->CR2 &= ~(FLASH_CR_SNB);
		FLASH->CR2 |= (FLASH_CR_SER | (Sector << FLASH_CR_SNB_Pos) | FLASH_CR_START);
#endif /* FLASH_CR_PSIZE */
	}
#endif /* DUAL_BANK */
}



HAL_StatusTypeDef fwUpdate_program(uint32_t TypeProgram, uint32_t FlashAddress, uint32_t DataAddress)
{
	HAL_StatusTypeDef status;
	__IO uint32_t *dest_addr = (__IO uint32_t *)FlashAddress;
	__IO uint32_t *src_addr = (__IO uint32_t *)DataAddress;
	uint32_t bank;
	uint8_t row_index = FLASH_NB_32BITWORD_IN_FLASHWORD;

	/* Check the parameters */
	assert_param(IS_FLASH_TYPEPROGRAM(TypeProgram));
	assert_param(IS_FLASH_PROGRAM_ADDRESS(FlashAddress));

	/* Process Locked */
	__HAL_LOCK(&pFlash);

#if defined (FLASH_OPTCR_PG_OTP)
	if((IS_FLASH_PROGRAM_ADDRESS_BANK1(FlashAddress)) || (IS_FLASH_PROGRAM_ADDRESS_OTP(FlashAddress)))
#else
	if(IS_FLASH_PROGRAM_ADDRESS_BANK1(FlashAddress))
#endif /* FLASH_OPTCR_PG_OTP */
	{
		bank = FLASH_BANK_1;
	}
#if defined (DUAL_BANK)
	else if(IS_FLASH_PROGRAM_ADDRESS_BANK2(FlashAddress)) {
		bank = FLASH_BANK_2;
	}
#endif /* DUAL_BANK */
	else {
		return HAL_ERROR;
	}

	/* Reset error code */
	pFlash.ErrorCode = HAL_FLASH_ERROR_NONE;

	/* Wait for last operation to be completed */
	status = fwUpdate_wait_last_operation((uint32_t)50000U, bank);

	if (status == HAL_OK) {
#if defined (DUAL_BANK)
		if(bank == FLASH_BANK_1) {
#if defined (FLASH_OPTCR_PG_OTP)
			if (TypeProgram == FLASH_TYPEPROGRAM_OTPWORD) {
				/* Set OTP_PG bit */
				SET_BIT(FLASH->OPTCR, FLASH_OPTCR_PG_OTP);
			}
			else
#endif /* FLASH_OPTCR_PG_OTP */
			{
				/* Set PG bit */
				SET_BIT(FLASH->CR1, FLASH_CR_PG);
			}
		}
		else {
			/* Set PG bit */
			SET_BIT(FLASH->CR2, FLASH_CR_PG);
		}
#else /* Single Bank */
#if defined (FLASH_OPTCR_PG_OTP)
		if (TypeProgram == FLASH_TYPEPROGRAM_OTPWORD) {
			/* Set OTP_PG bit */
			SET_BIT(FLASH->OPTCR, FLASH_OPTCR_PG_OTP);
		}
		else
#endif /* FLASH_OPTCR_PG_OTP */
		{
			/* Set PG bit */
			SET_BIT(FLASH->CR1, FLASH_CR_PG);
		}
#endif /* DUAL_BANK */

    	__ISB();
    	__DSB();

#if defined (FLASH_OPTCR_PG_OTP)
		if (TypeProgram == FLASH_TYPEPROGRAM_OTPWORD) {
			/* Program an OTP word (16 bits) */
			*(__IO uint16_t *)FlashAddress = *(__IO uint16_t*)DataAddress;
		}
		else
#endif /* FLASH_OPTCR_PG_OTP */
		{
			/* Program the flash word */
			do
			{
				*dest_addr = *src_addr;
				dest_addr++;
				src_addr++;
				row_index--;
			} while (row_index != 0U);
		}

		__ISB();
		__DSB();

		/* Wait for last operation to be completed */
		status = fwUpdate_wait_last_operation((uint32_t)50000U, bank);

#if defined (DUAL_BANK)
#if defined (FLASH_OPTCR_PG_OTP)
		if (TypeProgram == FLASH_TYPEPROGRAM_OTPWORD) {
			/* If the program operation is completed, disable the OTP_PG */
			CLEAR_BIT(FLASH->OPTCR, FLASH_OPTCR_PG_OTP);
		}
		else
#endif /* FLASH_OPTCR_PG_OTP */
		{
			if(bank == FLASH_BANK_1) {
				/* If the program operation is completed, disable the PG */
				CLEAR_BIT(FLASH->CR1, FLASH_CR_PG);
			}
			else {
				/* If the program operation is completed, disable the PG */
				CLEAR_BIT(FLASH->CR2, FLASH_CR_PG);
			}
		}
#else /* Single Bank */
#if defined (FLASH_OPTCR_PG_OTP)
		if (TypeProgram == FLASH_TYPEPROGRAM_OTPWORD) {
			/* If the program operation is completed, disable the OTP_PG */
			CLEAR_BIT(FLASH->OPTCR, FLASH_OPTCR_PG_OTP);
		}
		else
#endif /* FLASH_OPTCR_PG_OTP */
		{
			/* If the program operation is completed, disable the PG */
			CLEAR_BIT(FLASH->CR1, FLASH_CR_PG);
		}
#endif /* DUAL_BANK */
	}

	/* Process Unlocked */
	__HAL_UNLOCK(&pFlash);

	return status;
}


uint8_t fwUpdate_stack(uint8_t *mbuf, uint32_t size, uint32_t base)
{
	__IO uint32_t data;
	__IO uint32_t i;
	__IO uint32_t j;
	uint8_t r = 1;
	
	HAL_FLASH_Unlock();
	
	for (i = 0; i < size; i += 32)
	{
		for (j = 0; j < 32; j++)
		{
			dx_fwu_1_mbuf[j] = mbuf[i + j];
		}
		
		if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_FLASHWORD, (D_DX_FWU_FLASH_SEC_2 + base + i), (uint32_t)dx_fwu_1_mbuf) != HAL_OK) {
			HAL_FLASH_Lock();
			return 0;
		}
	}
	
	HAL_FLASH_Lock();
	
	for (i = 0; i < size; i += 4)
	{
		data  = (uint32_t)mbuf[i];
		data |= (uint32_t)mbuf[i + 1] << 8;
		data |= (uint32_t)mbuf[i + 2] << 16;
		data |= (uint32_t)mbuf[i + 3] << 24;
		
		if (data != *(volatile uint32_t *)(D_DX_FWU_FLASH_SEC_2 + base + i)) {
			r = 0;
		}
	}
	
	return r;
}



uint8_t fw_Update(uint32_t size)
{
	uint32_t rd;
	uint32_t wr;
	__IO uint32_t i;
	__IO uint32_t j;


/*-- -- 플래시 잠금 해제 -- -- */
	flash_unlock();
	fwUpdate_delay(1U);
/* -- -- -- -- -- -- -- */

/*--------------플래시 플래그 클리어---------------*/
	__HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_WRPERR);
/*-------------------------------------------*/
	

/*-----------플래시 플래그 클리어가 되었는지 1000ms 대기--------------------*/
/*-------------1000ms 안에 클리어 안됬으면 플래시 잠금---------------------*/
	if (fwUpdate_wait_last_operation(1000U, FLASH_BANK_1) != HAL_OK) {
		flash_lock();
		return 0;
	}
/**/
	for (i = 0; i < 2; i++)
	{
		fwUpdate_erase_sector(dx_fwu_1_sec_tbl[i], FLASH_BANK_1, FLASH_VOLTAGE_RANGE_3);
		if (fwUpdate_wait_last_operation(1000U, FLASH_BANK_1) != HAL_OK)
		{
			flash_lock();
			return 0;
		}
	}

	
	for (i = 0; i < size; i += 32)
	{
		flash_unlock();
		
		for (j = 0; j < 32; j += 4)
		{
			wr = *(volatile uint32_t *)(D_DX_FWU_FLASH_SEC_2 + i + j);
			dx_fwu_1_mbuf[j] = wr & 0xff;
			dx_fwu_1_mbuf[j + 1] = (wr >> 8) & 0xff;
			dx_fwu_1_mbuf[j + 2] = (wr >> 16) & 0xff;
			dx_fwu_1_mbuf[j + 3] = (wr >> 24) & 0xff;
		}
		
		if (fwUpdate_program(FLASH_TYPEPROGRAM_FLASHWORD, (D_DX_FWU_FLASH_SEC_0 + i), (uint32_t)dx_fwu_1_mbuf) != HAL_OK) {
			while (1)
			{
				fwUpdate_delay(1U);
			}
		}

		for (j = 0; j < 32; j += 4)
		{
			wr  = (uint32_t)dx_fwu_1_mbuf[j];
			wr |= (uint32_t)dx_fwu_1_mbuf[j + 1] << 8;
			wr |= (uint32_t)dx_fwu_1_mbuf[j + 2] << 16;
			wr |= (uint32_t)dx_fwu_1_mbuf[j + 3] << 24;
			rd = *(volatile uint32_t *)((D_DX_FWU_FLASH_SEC_0 + i) + j);
			if (wr != rd) {
				while (1)
				{
					fwUpdate_delay(1U);
  
					fwUpdate_delay(1U);
				}
			}
		}
	}
	
	flash_lock();
	for (i = 0; i < 5; i++)
	{
		fwUpdate_delay(10U);
	}


	/*-------------------------PURPOSE: WATCHDOG HOLD----------------------------*/
	// WATCHDOG HOLD PIN을 0으로 설정
	// DO NOT RETURN!
	//GPIOB->BSRR = (uint32_t)GPIO_PIN_2 << 16;
	/*---------------------------------------------------------------------------*/


	/*------------------------------PURPOSE: MCU RESET---------------------------*/
	NVIC_SystemReset();
//	__DSB();
//	SCB->AIRCR = ((0x5FAUL << SCB_AIRCR_VECTKEY_Pos) | SCB_AIRCR_SYSRESETREQ_Msk);
//	__DSB();
	/*---------------------------------------------------------------------------*/

//	IWDG->KR = 0xCCCC;  // 활성화
//	IWDG->KR = 0xAAAA;  // 리로드
//	IWDG->KR = 0x5555;  // 설정 접근 허용
//	IWDG->PR = 0;       // 프리스케일
//	IWDG->RLR = 50;     // 약간 짧은 timeout
//	
	while(1);
	
//	return 1;
}


eRESULT General_Data_Verify(tUpdate_RxData_General *pRxdata)
{
	uint32_t	cal_crc32 = 0U, rcv_crc32 = 0U;
	uint16_t	length = 0U;
	eRESULT		result = FAILED;

	/* 수신받은 데이터의 사이즈를 확인한고... */
	length = ((uint16_t)pRxdata->head.length_H) << 8U;
	length |= (uint16_t)pRxdata->head.length_L;

	if (4U <= length)
	{
		rcv_crc32 =
				((uint32_t) pRxdata->crc32[3] << 24U) | ((uint32_t) pRxdata->crc32[2] << 16U) |
				((uint32_t) pRxdata->crc32[1] <<  8U) | ((uint32_t) pRxdata->crc32[0] & 0xFFU);

		cal_crc32 = CRC_Get_CRC32(0xFFFFFFFFU, (uint8_t *)pRxdata, ((uint32_t) length) - 4U); /* Calculate CRC */

		if (rcv_crc32 == cal_crc32) {
			result = SUCCEEDED;
		}
	}
	return result;
}


/*---------------------------------------------------------------------------
|  FUNCTIONS	: Download_Data_Verify
|  BRIEF		: 다운로드 데이터의 CRC를 검사한다.
|
|  PARAMETERS	: RS232 수신 데이터
|  RETURNS 		: 성공, 실패
|  ETC. 		: -
+----------------------------------------------------------------------------*/
eRESULT Download_Data_Verify(tUpdate_RxData_Download *pRxdata)
{
	uint32_t	cal_crc32 = 0U, rcv_crc32 = 0U;
	uint16_t	length = 0U;
	eRESULT		result = FAILED;

	// 수신받은 데이터의 사이즈를 확인한고...
	length = ((uint16_t)pRxdata->head.length_H) << 8U;
	length |= (uint16_t)pRxdata->head.length_L;

	
		if (4U <= length)
		{
			rcv_crc32 =
					((uint32_t) pRxdata->crc32[3] << 24U) | ((uint32_t) pRxdata->crc32[2] << 16U) |
					((uint32_t) pRxdata->crc32[1] <<  8U) | ((uint32_t) pRxdata->crc32[0] & 0xFFU);

			cal_crc32 = CRC_Get_CRC32(0xFFFFFFFFU, (uint8_t *)pRxdata, ((uint32_t) length) - 4U); /* Calculate CRC */

			if (rcv_crc32 == cal_crc32) {
				result = SUCCEEDED;
			}
		}
	
	
	return result;
}



