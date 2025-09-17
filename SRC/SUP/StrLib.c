/**
  ******************************************************************************
  * @file    String.c 
  * @author  Keun-Tae, Park
  * @version V0.0.2
  * @date    14-JAN-2013
  * @brief   String Library body
  ******************************************************************************
  * @attention
  *		V0.0.1		initial version
  *		V0.0.2		MISRA-C Rule
  *
  * <h2><center>&copy; COPYRIGHT 2012 CSIN TECH</center></h2>
  ******************************************************************************
  */ 

/* ------------------------------- Includes ----------------------------------*/
#include "project_def.h"
#include "StrLib.h"
#include "stdio.h"

#ifdef	DEBUG
/* Debug Includes ------------------------------------------------------------*/
#include "StrLib.h"
#include "UsrCmdlnp.h"
/* Debug Includes End --------------------------------------------------------*/
#endif

/* ------------------------------- Includes End ------------------------------*/


/* ------------------------------- Private typedef ---------------------------*/
/* ------------------------------- Private typedef End -----------------------*/


/* ------------------------------- Private define ----------------------------*/
/* ------------------------------- Private define End ------------------------*/


/* ------------------------------- Private macro -----------------------------*/
/* ------------------------------- Private macro End -------------------------*/


/* ------------------------------- Private variables -------------------------*/
/* ------------------------------- Private variables End ---------------------*/


/* ------------------------------- Public variables --------------------------*/
/* ------------------------------- Public variables End ----------------------*/


/* ------------------------------- Private function prototypes ---------------*/
/* ------------------------------- Private function prototypes End -----------*/


/* ------------------------------- Public functions --------------------------*/
/* uiValue�� ���� ������ ���ڿ�(�ĸ�����)�� ��ȯ�Ѵ�. */
void	
String_Cnvt_DeciDigit(DATA64 value, CHAR08 szDotDigit[])
{
	uint8_t isreturn = 0U;
	ATOZ	str[5] = {"%d,", "%03d,", "%03d,%03d", "%d,%03d", "%d"};

	if (value >= (DATA64)1e12) 
	{
		szDotDigit += sprintf (szDotDigit, str[0],(DATA32)(value/(DATA64)1e12));
		value %= (DATA64)1e12;
		szDotDigit += sprintf (szDotDigit, str[1],(DATA32)(value/(DATA64)1e9));
		value %= (DATA64)1e9;
		szDotDigit += sprintf (szDotDigit, str[1],(DATA32)(value/(DATA64)1e6));
		value %= (DATA64)1e6;
		sprintf (szDotDigit, str[2],(DATA32)(value/1000U),(DATA32)(value%1000U));
//			return;
		isreturn = 1U;
	}
	/* 1,000,000,000 ���� Ŭ ��� */
	if((value >= (DATA64)1e9) && (isreturn == 0U))
	{
		szDotDigit += sprintf (szDotDigit, str[0], value / (DATA64)1e9);
		value %= (DATA64)1e9;
		szDotDigit += sprintf (szDotDigit, str[1], value /(DATA64)1e6);
		value %= (DATA64)1e6;
		sprintf (szDotDigit, str[2], (DATA32)(value / 1000U), (DATA32)(value % 1000U));
//			return;
		isreturn = 1U;
	}
	/* 1,000,000 ���� Ŭ ��� */
	if ((value >= (DATA64)1e6) && (isreturn == 0U))
	{
		szDotDigit += sprintf (szDotDigit, str[0], (DATA32)(value / (DATA64)1e6));
		value %= (DATA64)1e6;
		sprintf (szDotDigit, str[2], (DATA32)(value / 1000U), (DATA32)(value % 1000U));
//			return;
		isreturn = 1U;
	}
	/* 1,000 ���� Ŭ ��� */
	if ((value >= 1000U) && (isreturn == 0U))
	{
		sprintf (szDotDigit, str[3], (DATA32)(value / 1000U), (DATA32)(value % 1000U));
//			return;
		sprintf (szDotDigit, str[4], (DATA32)value);
	}
}

/* �ҹ��ڸ� �빮�ڷ� ��ȯ�Ѵ�. */
ATOZ	
String_Cnvt_ToUpper(CHAR08 szArg[])
{
	IDX32	idx = 0U;
	CHAR08	szChar;

	szChar = szArg[idx];
	while(szChar != '\0')
	{
		if((szChar >= 'a') && (szChar <= 'z'))
		{
			szArg[idx] = szChar - ' ';
		}
		idx++;
		szChar = szArg[idx];
	}

	return szArg;
}

/* ASCII ����(��)�� Integer ������ ��ȯ�Ѵ�. */
INTG32	
String_Cnvt_AscToInteger(CHAR08 value[])
{
	IDX32	idx = 0U;
	LENG32	length = 0U;
	INTG32	number = 0;
	INTG32	ret = 0;
    
    
	LENG32	digitLength = 0U;
	INTG32	digit = 1;
	eONOFF	signMinus = OFF;
	
	DATA08 nIsBreak = 0U;

	while( (value[length] != '\0') && (value[length] != ' ') )
	{
		length++;
	}
	
	while(length != 0U)
	{
		length--;
		if (value[idx] == '-')
		{
			signMinus = ON;
		}
		else if (value[idx] == '+')
		{
			signMinus = OFF;
		}
		else if(value[idx] >= '0')
		{
			if(value[idx] <= '9')
			{
				DATA08 tmpAscii = (DATA08)'0';

				number = ((INTG32)value[idx] - (INTG32)tmpAscii);
				digitLength = length;
				while(digitLength != 0U)
				{
					digitLength--;
					digit *= 10;
				}
				ret += (number * digit);
				digit = 1;
			}
			else
			{
				//break;
				nIsBreak = 1U;
			}
		}
		else
		{	
			//break;
			nIsBreak = 1U;
		}

		//if (nIsBreak == 1U)
		//{
		//	break;
		//}

		idx++;
	}

	if (signMinus == (eONOFF)ON)
	{
		ret = 0 - ret;
	}

	return ret;
}  

/* ASCII ���ڸ� Hex ������ ��ȯ�Ѵ�. */
DATA08	
String_Cnvt_AscToHex(CHAR08 value)
{
	DATA08	number = 0U;
	char tmpAscii = 0;

	if((value>='0') && (value<='9')) 
	{
		//number = (DATA08)((DATA08)value - (DATA08)'0');
		tmpAscii = '0';
		number = (DATA08)((DATA08)value - (DATA08)tmpAscii);
	}
  	else if((value>='a') && (value<='f')) 
	{
		//number = 10U + ((DATA08)value - (DATA08)'a');
  		tmpAscii = 'a';
  		number = 10U + ((DATA08)value - (DATA08)tmpAscii);
	}
  	else if((value>='A') && (value<='F')) 
	{
		//number = 10U + ((DATA08)value - (DATA08)'A');
  		tmpAscii = 'A';
  		number = 10U + ((DATA08)value - (DATA08)tmpAscii);
	}
  	else 
	{
		//return (DATA08)'z';
  		tmpAscii = 'z';
		number = (DATA08)tmpAscii;
	}
  	return number;
}  

/* space(' ')�� �������� ���ڿ����� �ܾ �����Ѵ�. */
ATOZ	
String_Assort_Word(CHAR08 szArg[], ATOZ *szNext)
{
	IDX32	idx = 0U;
	ATOZ	szWord = NULL;
	eONOFF	loop = OFF;
	DATA08 nIsBreak = 0U;
	
	if (szArg[idx] != '\0')
	{
		/////////////////////////////////////////////////
		// Rule set : 14_02
		//for (idx = 0U; szArg[idx] == ' '; idx++)
		idx = 0U;
		while(szArg[idx] == ' ')
		{
			szArg[idx] = '\0';
			idx++;
		}

		szWord = &szArg[idx];

		do
		{
			if (szArg[idx] == '\0')
			{
				//break;
				nIsBreak = 1U;
			}
			else
			{
				if (szArg[idx] == ' ')
				{
					//break;
					nIsBreak = 1U;
				}
				else
				{
					idx++;
					loop = ON;
				}
			}

			if (nIsBreak == 1U)
			{
				break;
			}
		} while (loop == (eONOFF)ON);

		if (szArg[idx] != '\0')
		{
			while (szArg[idx] == ' ')
			{
				szArg[idx] = '\0';
				idx++;
			}
		}

		*szNext = &szArg[idx];                /* &next entry */
	}
	else
	{
		*szNext = szArg;
		//return (ATOZ)(szArg);
		szWord = (ATOZ)(szArg);
	}

	return (szWord);
}

/* ���ڿ����� Ư�� ���ڸ� �ٸ� ���ڷ� ��ü�Ѵ�. */
void	
inString_Replace_Char(CHAR08 szArg[], SIZE32 string_lenth, CHAR08 replace_char, CHAR08 target_char)
{
	IDX32	idx = 0U;

	for(idx = 0u; idx < string_lenth; idx++)
	{
		if(szArg[idx] == '\0')
		{
			break;
		}
		if(szArg[idx] == target_char)
		{
			szArg[idx] = replace_char;
		}
	}
}


/* 1byte ���ڰ��� ���� ���ڿ��� ��ȯ�Ѵ�. */
void	
String_Cnvt_ItoA(DATA08 value, CHAR08 szDotDigit[])
{
	value = 0xFFU & value;
	szDotDigit[0] = (value / (DATA08)100) + '0';
	value = value % (DATA08)100;
	szDotDigit[1] = (value / (DATA08)10) + '0';
	szDotDigit[2] = (value % (DATA08)10) + '0';
}


/* dot('.')�� �������� ���ڿ����� IP �ڸ����� �����Ѵ�. */
ATOZ	
String_Assort_IPdigit(CHAR08 szArg[], ATOZ *szNext)
{
	IDX32	idx = 0U;
	ATOZ	szWord;
	eONOFF	loop = OFF;
	DATA08 nIsBreak = 0U;
	
	if (szArg[idx] != '\0')
	{
		/////////////////////////////////////////////////
		// Rule set : 14_02
		//for (idx = 0U; szArg[idx] == '.'; idx++)
		idx = 0U;
		while(szArg[idx] == '.')
		{
			szArg[idx] = '\0';
			idx++;
		}

		szWord = &szArg[idx];

		do
		{
			if (szArg[idx] == '\0')
			{
				//break;
				nIsBreak = 1U;
			}
			else
			{
				if (szArg[idx] == '.')
				{
					//break;
					nIsBreak = 1U;
				}
				else
				{
					idx++;
					loop = ON;
				}
			}

			if (nIsBreak == 1U)
			{
				break;
			}
		} while (loop == (eONOFF)ON);

		if (szArg[idx] != '\0')
		{
			while (szArg[idx] == '.')
			{
				szArg[idx] = '\0';
				idx++;
			}
		}

		*szNext = &szArg[idx];                /* &next entry */
	}
	else
	{
		*szNext = szArg;
		//return (ATOZ)(szArg);
		szWord = (ATOZ)(szArg);
	}

	return (szWord);
}
/* �ΰ��� ���ڿ��� ���Ѵ�. */
INTG32	
String_Cmpr(const CHAR08 szDst[], const CHAR08 szSrc[])
{
	IDX32	idxDst = 0u;
	IDX32	idxSrc = 0u;
	INTG32  retVal = 0;

	while(szDst[idxDst] != '\0')
	{
		if(szDst[idxDst] != szSrc[idxSrc])
		{
			retVal = ((INTG32)szDst[idxDst] - (INTG32)szSrc[idxSrc]);
			break;
		}
		idxDst++;
		idxSrc++;
	}

	//return 0;
	return retVal;
}

/* �ΰ��� ���ڿ��� ��ҹ��� �������� ���Ѵ�. */
INTG32	
String_Cmpr_CaseInsens(const CHAR08 szDst[], const CHAR08 szSrc[])
{
	IDX32	idxDst = 0u;
	IDX32	idxSrc = 0u;
	CHAR08	charCase;

	INTG32 	retVal = 0;
	DATA08 	nIsBreak = 0U;

	while (szDst[idxDst] != '\0')
	{
		if (szDst[idxDst] != szSrc[idxSrc])
		{
			if (szDst[idxDst] > szSrc[idxSrc])
			{
				charCase = szDst[idxDst] - ('a' - 'A');
				if (charCase != szSrc[idxSrc])
				{
					/////////////////////////////////////////////////////////
					// ## Before
					//return ((INTG32)szDst[idxDst] - (INTG32)szSrc[idxSrc]);
					/////////////////////////////////////////////////////////
					// ## After
					retVal = ((INTG32)szDst[idxDst] - (INTG32)szSrc[idxSrc]);
					nIsBreak = 1U;
					/////////////////////////////////////////////////////////
				}
			}
			else
			{
				charCase = szSrc[idxDst] - ('a' - 'A');
				if (charCase != szDst[idxSrc])
				{
					/////////////////////////////////////////////////////////
					// ## Before
					//return ((INTG32)szDst[idxDst] - (INTG32)szSrc[idxSrc]);
					/////////////////////////////////////////////////////////
					// ## After
					retVal = ((INTG32)szDst[idxDst] - (INTG32)szSrc[idxSrc]);
					nIsBreak = 1U;
					/////////////////////////////////////////////////////////
				}
			}

			if (nIsBreak == 1U)
			{
				break;
			}
		}



		idxDst++;
		idxSrc++;
	}

	return retVal;
}

/* ù��° ���ڿ��� �ι�° ���ڿ��� �����Ѵ�. */
void	
String_Copy(CHAR08 szDst[], const CHAR08 szSrc[])
{
	IDX32	idxSrc = 0U;
	IDX32	idxDst = 0U;

	while(szSrc[idxSrc] != '\0')
	{
		szDst[idxDst] = szSrc[idxSrc];
		idxSrc++;
		idxDst++;
	}
	szDst[idxDst] = '\0';
}

/* �޸𸮿� size���̸�ŭ value������ ��Ʈ�Ѵ�. */
void	
String_Set(CHAR08 dst[], CHAR08 value, SIZE32 size)
{
	IDX32	idx;

	for(idx = 0U; idx < size; idx++)
	{
		dst[idx] = value;
	}
}

/* ù��° ���ڿ����� �ι�° ���ڿ��� �˻��ϴ� �Լ� */
/*s1: �˻������ �Ǵ� ���ڿ�		s2:�˻�� �Ǵ� ���ڿ� */
ATOZ	
String_Find_InStr(CHAR08 s1[], CHAR08 s2[])
{
	IDX32	length;	/* s1�� s2�� ���� �� ���� ���� ���ڿ��� ������ ������ ���� */
	IDX32	idxS1 = 1U, idxS2 = 1U;
	ATOZ	szRetVal = NULL;

	if (*s2 != '\0')	/* ������ �Էµ��� ������.. */
	{
		while (*s1 != '\0')	/* �˻������ ������.. */
		{
			if (*s1 == *s2)	/* �˻����� ù���ڿ� �˻������ ���ڰ� ���� ������ */
			{

				/* �˻����� �˻�� ��ġ�ϴ� ���� ��ŭ idx���� */
 				/////////////////////////////////////////////////
				// Rule set : 14_02
				//for (length = 1U; s1[idxS1] == s2[idxS2]; length++)
				length = 1U;
				while(s1[idxS1] == s2[idxS2])
				{
					idxS1++;
					idxS2++;

					length++;
				}

				if (length == String_Get_Length(s2))/* idx�� �˻����� ���̰� ������ */
				{
					//return (ATOZ)s1;	/* ������ s1�ּҰ��� ���� */
					szRetVal = (ATOZ)s1;	/* ������ s1�ּҰ��� ���� */
					break;
				}
			}
			s1++;
		}

		/* ��ġ�ϴ� ���� ������ NULL ��ȯ */
		//return NULL;	/* ��ġ�ϴ� ���� ������ NULL ��ȯ */
	}
	else	/* �׳� ������ �ԷµǸ�.. */
	{
		//return (ATOZ)s1;	/* �ҽ��� �Ǵ� s1�� �״�� ���� */
		szRetVal = (ATOZ)s1;
	}

	return  szRetVal;
}

DATA32	
String_Get_Length(const CHAR08 szDst[])
{
	IDX32	idx = 0U;

	while(szDst[idx] != '\0')
	{
		idx++;
	}

	return (DATA32)idx;
}
/* ------------------------------- Public functions End ----------------------*/


/* ------------------------------- Private functions -------------------------*/
/* ------------------------------- Private functions End ---------------------*/


#ifdef DEBUG

/* Debug function prototypes -------------------------------------------------*/
/* Debug function prototypes End ---------------------------------------------*/


/* Debug variables -----------------------------------------------------------*/
/* Debug variables End -------------------------------------------------------*/


/* Debug functions -----------------------------------------------------------*/
/* Debug functions End -------------------------------------------------------*/
#endif

/******************* (C) COPYRIGHT 2013 CSIN TECH  *****END OF FILE****/



