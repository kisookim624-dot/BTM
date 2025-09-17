/**
  ******************************************************************************
  * @file    StrLib.h
  * @author  Keun-Tae, Park
  * @version V0.0.2
  * @date    14-JAN-2013
  * @brief   String Library Header 
  ******************************************************************************
  * @attention
  *		V0.0.1		initial version
  *		V0.0.2		MISRA-C Rule
  *
  * <h2><center>&copy; COPYRIGHT 2012 CSIN TECH</center></h2>
  ******************************************************************************  
  */ 

/**
  @Note
        String 라이브러리

  - 개념:

  - 동작:

  - 고장:

  - 모니터링:
    없음.

  - String는 String을 사용한다.

        사용법
  - 
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __STRLIB_H__ 
#define __STRLIB_H__ 

/* ------------------------------- Includes ----------------------------------*/
#include "CSIN_TYPE.h"
/* ------------------------------- Includes End ------------------------------*/


/* ------------------------------- Exported defines --------------------------*/
/* ------------------------------- Exported defines End ----------------------*/


/* ------------------------------- Exported types ----------------------------*/
/* ------------------------------- Exported types End ------------------------*/


/* ------------------------------- Exported constants ------------------------*/
enum E_SAME_DIFF
{
	SAME = 0U,
	DIFF = 1U,
};
/* ------------------------------- Exported constants End --------------------*/


/* ------------------------------- Exported macro ----------------------------*/
/* ------------------------------- Exported macro End ------------------------*/


/* ------------------------------- Exported variables ------------------------*/
/* ------------------------------- Exported variables End --------------------*/


/* ------------------------------- Exported functions ----------------------- */
extern void	
String_Cnvt_DeciDigit(DATA64 value, CHAR08 szDotDigit[]);

extern ATOZ	
String_Cnvt_ToUpper(CHAR08 szArg[]);

extern INTG32	
String_Cnvt_AscToInteger(CHAR08 value[]);

extern DATA08	
String_Cnvt_AscToHex(CHAR08 value);

extern ATOZ	
String_Assort_Word(CHAR08 szArg[], ATOZ *szNext);

extern void	
inString_Replace_Char(CHAR08 szArg[], SIZE32 string_lenth, CHAR08 replace_char, CHAR08 target_char);

extern void	
String_Cnvt_ItoA(DATA08 value, CHAR08 szDotDigit[]);

extern ATOZ	
String_Assort_IPdigit(CHAR08 szArg[], ATOZ *szNext);

extern INTG32	
String_Cmpr(const CHAR08 szDst[], const CHAR08 szSrc[]);

/* 두개의 문자열을 대소문자 구별없이 비교한다. */
extern INTG32	
String_Cmpr_CaseInsens(const CHAR08 szDst[], const CHAR08 szSrc[]);

extern void	
String_Copy(CHAR08 szDst[], const CHAR08 szSrc[]);

extern void	
String_Set(CHAR08 dst[], CHAR08 value, SIZE32 size);

extern DATA32	
String_Get_Length(const CHAR08 szDst[]);

extern ATOZ	
String_Find_InStr(CHAR08 s1[], CHAR08 s2[]);

/* ------------------------------- Exported functions End ------------------- */


#ifdef DEBUG
/* Debug functions ---------------------------------------------------------- */
/* Debug functions End ------------------------------------------------------ */
#endif


#endif  //__STRLIB_H__

/******************* (C) COPYRIGHT 2013 CSIN TECH *****END OF FILE****/



