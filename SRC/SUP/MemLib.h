/**
  ******************************************************************************
  * @file    MemLib.h
  * @author  Keun-Tae, Park
  * @email	 pgt@csin.kr
  * @version V0.1
  * @date    23-OCT-2013
  * @brief   Memory Library Header
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  * <h2><center>&copy; COPYRIGHT 2013 CSIN TECH</center></h2>
  ******************************************************************************
  */ 
/**
  @Note
        Memory 라이브러리

  - 개념:

  - 동작:

  - 고장:

  - 모니터링:
    없음.

  - Memory는 MEM을 사용한다.

        사용법
  - 
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MEMLIB_H
#define __MEMLIB_H

/* ------------------------------- Includes ----------------------------------*/
#include "CSIN_TYPE.h"
#include "APP_Usart.h"
/* ------------------------------- Includes End ------------------------------*/


/* ------------------------------- Exported defines --------------------------*/
// Byte swapping.
#define SWAP8(A)		(A)
#define SWAP16(A)		((((A << 8 ) & 0xFF00)) | ((A >> 8)& 0x00FF))
#define SWAP32(A)		((((A<<24)&0xFF000000)) | (((A<<8)&0x00FF0000)) | (((A>>8)&0x0000FF00)) | (((A>>24)&0x000000FF)))

#define HEX_CH_TO_DEC(hex_ch)	\
	('0' <= (hex_ch) && (hex_ch) <= '9')? ((hex_ch) - '0'):	\
	('a' <= (hex_ch) && (hex_ch) <= 'f')? ((hex_ch) - 'a' + 10):	\
	('A' <= (hex_ch) && (hex_ch) <= 'F')? ((hex_ch) - 'A' + 10):(0)
/* ------------------------------- Exported defines End ----------------------*/


/* ------------------------------- Exported types ----------------------------*/
/* ------------------------------- Exported types End ------------------------*/


/* ------------------------------- Exported constants ------------------------*/
/* ------------------------------- Exported constants End --------------------*/


/* ------------------------------- Exported macro ----------------------------*/
/* ------------------------------- Exported macro End ------------------------*/


/* ------------------------------- Exported variables ------------------------*/

/* ------------------------------- Exported variables End --------------------*/


/* ------------------------------- Exported functions ----------------------- */
extern void	Memory08_Copy(DATA08 dst[], DATA08 src[], SIZE32 size);
extern DATA32 Memory08_Copy_TillZero(DATA08 szDst[], DATA08 szSrc[]);
extern void	Memory08_Set(DATA08 dst[], INTG32 value, SIZE32 size);
extern INTG32 Memory08_Cmpr(DATA08 dst[], DATA08 src[], SIZE32 size);
extern DATA32 BIT_Reverse32(DATA32 data);

extern void BUF_InitParam(sRingBufParm *SetBuf,DATA08 *buf,CNT32 len);
extern void BUF_InitCount(sRingBufParm *SetBuf);
extern DATA08 BUF_CalTimeOut(sRingBufParm *SetBuf);
extern DATA32 BUF_GetData(sRingBufParm *GetBuf,uint8_t *one_byte);
extern DATA32 BUF_SetData(sRingBufParm *SetBuf,DATA08 one_byte,DATA08 tout_ms);
extern DATA32 BIT_Reverse32(DATA32 data);
extern DATA16 BYTE_Reverse16(DATA16 data);
extern void HEXA_View_new(uint8_t name[], uint8_t* buf, uint16_t size, uint16_t lineFeed);
/* ------------------------------- Exported functions End ------------------- */

#ifdef DEBUG
/* Debug functions ---------------------------------------------------------- */
/* Debug functions End ------------------------------------------------------ */
#endif


#endif /* __MEMLIB_H */

/******************* (C) COPYRIGHT 2013 CSIN TECH *****END OF FILE****/



