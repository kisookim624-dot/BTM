/**
  ******************************************************************************
  * @file    CSIN_TYPE.h
  * @author  Kisoo, Kim
  * @email	 KSKIM@csin.kr
  * @version V0.1
  * @date    19-DEC-2022
  * @brief   CSIN TECH Global typedef and defines
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *		V0.2		typedef 
  *		V0.3		typedef
  *
  * <h2><center>&copy; COPYRIGHT 2013 CSIN TECH</center></h2>
  ******************************************************************************
  */ 

  
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __CSIN_TYPE_H
#define __CSIN_TYPE_H

/* ------------------------------- Includes ----------------------------------*/
#include "project_def.h"
#include <stdint.h>
#include <stdbool.h>
/* ------------------------------- Includes End ------------------------------*/


/* ------------------------------- Exported defines --------------------------*/
#define PRIVATE 	static
#define PUBLIC
#define CALLBACK

#define high		1U
#define low			0U

#define NULL_F		((void (*)(void)) 0U)


#ifndef __TRUE
 #define __TRUE         1
#endif
#ifndef __FALSE
 #define __FALSE        0
#endif

typedef unsigned int    BOOL;

typedef int bool_t;

/* ------------------------------- Exported defines End ----------------------*/


/* ------------------------------- Exported types ----------------------------*/
typedef							char		char_t;
typedef							float		float32_t;
typedef							double		float64_t;
typedef				long		double		float128_t;

typedef             unsigned    int         NBR32;		/* for number */
typedef             unsigned    int         CNT32;		/* for count */
typedef             unsigned    int         LENG32;		/* for length */
typedef             unsigned    int         SIZE32;		/* for size */
typedef             unsigned    int         TIME32;		/* for time */
typedef				unsigned	int			OFFSET32;	/* for offset */
typedef             unsigned    int         BIT32;		/* for bit */
typedef             unsigned    int         DATA32;		/* for data */
typedef             unsigned    int         MASK32;		/* for mask */
typedef							int			INTG32;		/* for integer */
typedef volatile    unsigned    int         IDX32;		/* for index */
typedef volatile    unsigned    int         REG32;		/* for register */
typedef volatile    unsigned    int         TIMER32;	/* for timer */

typedef             unsigned    short       NBR16;
typedef             unsigned    short       CNT16;
typedef             unsigned    short       LENG16;
typedef             unsigned    short       SIZE16;
typedef             unsigned    short       TIME16;
typedef             unsigned    short       OFFSET16;
typedef             unsigned    short       BIT16;
typedef             unsigned    short       DATA16;
typedef             unsigned    short       MASK16;
typedef							short		INTG16;
typedef	volatile	unsigned	short		IDX16;
typedef volatile    unsigned    short       REG16;
typedef volatile    unsigned    short       TIMER16;

typedef             unsigned    char        NBR08;
typedef             unsigned    char        CNT08;
typedef             unsigned    char        LENG08;
typedef             unsigned    char        SIZE08;
typedef             unsigned    char        TIME08;
typedef             unsigned    char        OFFSET08;
typedef             unsigned    char        BIT08;
typedef             unsigned    char        DATA08;
typedef             unsigned    char        MASK08;
typedef				unsigned	char		INTG08;
typedef volatile    unsigned    char        IDX08;
typedef volatile    unsigned    char        REG08;
typedef volatile    unsigned    char        TIMER08;

typedef				  signed	char		SCHAR08;	/* for signed byte */
typedef							char		CHAR08;		/* for character */
typedef							char*		ATOZ;		/* for string */

typedef 			unsigned 	short  		SMOK16;     /* for smoke */
typedef 			  signed 	char   		HEAT08;     /* for temperature */

/* for accumulated smoke */
typedef 			unsigned 	int    		SMOKS32;
/* for accumulated temperature */
typedef 			  signed 	int    		HEATS32;

typedef				unsigned	long	long	DATA64;
typedef							double			DOUBL64;

// jhkang_20190902
typedef volatile unsigned char vu8;
typedef volatile unsigned int vu32; 

typedef enum eFLG_tag
{
	False,
	Truth,
	NbrOfFLG
}eFLG;

typedef enum eONOFF_tag
{
    OFF,
    ON,
    NbrOfONOFF
}eONOFF;

typedef enum eHIGHLOW_tag
{
    LOW,
    HIGH,
    NbrOfHIGHLOW
}eHIGHLOW;

typedef enum ePROGRESS_tag
{
	NOT_YET,
	COMPLETE,
	NbrOfPROGRESS
}ePROGRESS;

typedef enum eRESULT_tag
{
	FAILED,
	SUCCEEDED,
	NbrOfRESULT
}eRESULT;

typedef enum ePOSITION_tag
{
	FIRST,
	LAST,
	NbrOfPOSITION
}ePOSITION;

typedef enum eTIMING_tag
{
	PREV,
	CURR,
	NEXT,
	NbrOfTIMING
}eTIMING;

typedef enum eSTATE_tag
{
	FAULT,
	GOOD,
	OPERATING,
	NbrOfSTATE
}eSTATE;

typedef enum eREPEAT_tag
{
	REPEAT_OFF,
	ONE_TIME,
	REPEAT,
	NbrOfREPEAT
}eREPEAT;

typedef enum eIP_CLASS_tag
{
	IP_Aclass,
	IP_Bclass,
	IP_Cclass,
	IP_Dclass,
}eIP_CLASS;

typedef unsigned short	PORT16;

enum E_IRQ_PRIORITY
{
   IRQ_Priority_SystemTIM = 0,
   IRQ_Priority_SPI       = 1,
   IRQ_Priority_CAN       = 2,
   IRQ_Priority_RS485     = 3,
   IRQ_Priority_I2C       = 4,
   IRQ_Priority_RS232     = 4
};

/* ------------------------------- Exported types End ------------------------*/


/* ------------------------------- Exported constants ------------------------*/
/* ------------------------------- Exported constants End --------------------*/


/* ------------------------------- Exported macro ----------------------------*/
#define us(x)       	(x)
#define ms(x)       	((x) * (1000U))
#define second(x)		((x) * (1000000U))
#define minute(x)		((x) * (60000000U))

#define _minute(x)      ((x) / (60000000U))
#define _second(x)      ((x) / (1000000U))
#define _ms(x)       	((x) / (1000U))
/* ------------------------------- Exported macro End ------------------------*/


/* ------------------------------- Exported variables ------------------------*/
/* ------------------------------- Exported variables End --------------------*/


/* ------------------------------- Exported functions ----------------------- */
/* ------------------------------- Exported functions End ------------------- */

#endif /* __CSIN_TYPE_H */

/******************* (C) COPYRIGHT 2013 CSIN TECH *****END OF FILE****/


