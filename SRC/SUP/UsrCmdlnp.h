/**
  ******************************************************************************
  * @file    UsrCmdInp.h
  * @author  Keun-Tae, Park
  * @version V0.0.2
  * @date    15-JAN-2013
  * @brief   User Command Input program Header
  ******************************************************************************
  * @attention
  *		V0.0.1		initial version
  *		V0.0.2		MISRA-C Rule
  *
  * <h2><center>&copy; COPYRIGHT 2012 CSIN TECH</center></h2>
  ******************************************************************************
  */ 
  
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __USR_CMD_INP_H
#define __USR_CMD_INP_H

/* ------------------------------- Includes ----------------------------------*/
#include "CSIN_TYPE.h"
// jhkang_20190821, #include "tskETH.h"
/* ------------------------------- Includes End ------------------------------*/


/* ------------------------------- Exported defines --------------------------*/
#define SizeOfUsrCmdBuf		64U
#define NbrOfUsrCmdBuf		8U
/* ------------------------------- Exported defines End ----------------------*/


/* ------------------------------- Exported types ----------------------------*/
typedef enum eUsrCmdSrc_tag
{
	RS232_INPUT = 0U,
	USB_INPUT,
	ETHER_INPUT,
	NbrOfUsrCmdInpSrc
}eUsrCmdSrc;

typedef enum eUsrCmdType_tag
{
    ASCII_CHAR = 0U,    /* Printable character */
    ASCII_CTRL,         /* Control character */
    UsrCOMMAND,         /* User Command */
    KEY_CODE,           /* Direction Arrows, F1 ~ F2, HOME, END, INSERT, DELETE, ...*/
	NbrOfUsrCmdInpType
}eUsrCmdType;

typedef struct typeCMD_tag
{
	CHAR08 szCmd[48];
	void (*pFuncCmd)(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
}typeCMD;
	
typedef enum eASCIINonChar_tag
{
	ASCII_SOH 		= 0x01,		/* [Ctrl+A] */
	ASCII_STX		= 0x02,		/* [Ctrl+B] */
	ASCII_ETX		= 0x03,		/* [Ctrl+C] */
	ASCII_EOT		= 0x04,		/* [Ctrl+D] */
	ASCII_ENQ		= 0x05,		/* [Ctrl+E] */
	ASCII_ACK		= 0x06,		/* [Ctrl+F] */
	ASCII_CEL		= 0x07,		/* [Ctrl+G] */
	ASCII_BS		= 0x08,		/* [Ctrl+H, BackSapce] */
	ASCII_HT		= 0x09,		/* [Ctrl+I, Tab] */
	ASCII_LF		= 0x0A,		/* [Ctrl+J, Enter] */
	ASCII_VT		= 0x0B,		/* [Ctrl+K] */
	ASCII_FF		= 0x0C,		/* [Ctrl+L] */
	ASCII_CR		= 0x0D,		/* [Ctrl+M, Enter] */
	ASCII_SO		= 0x0E,		/* [Ctrl+N] */
	ASCII_SI		= 0x0F,		/* [Ctrl+O] */
	ASCII_DLE		= 0x10,		/* [Ctrl+P] */
	ASCII_DC1		= 0x11,		/* [Ctrl+Q] */
	ASCII_DC2		= 0x12,		/* [Ctrl+R] */
	ASCII_DC3		= 0x13,		/* [Ctrl+S] */
	ASCII_DC4		= 0x14,		/* [Ctrl+T] */
	ASCII_NAK		= 0x15,		/* [Ctrl+U] */
	ASCII_SYN		= 0x16,		/* [Ctrl+V] */
	ASCII_ETB		= 0x17,		/* [Ctrl+W] */
	ASCII_CAN		= 0x18,		/* [Ctrl+X] */
	ASCII_EM		= 0x19,		/* [Ctrl+Y] */
	ASCII_SUB		= 0x1A,		/* [Ctrl+Z] */
	ASCII_ESC		= 0x1B,		/* [ESC] */
	ASCII_FS		= 0x1C,		/* [] */
	ASCII_GS		= 0x1D,		/* [] */
	ASCII_RS		= 0x1E,		/* [] */
	ASCII_US		= 0x1F,		/* [] */
	ASCII_SPACE		= 0x20,		/* [SpaceBar] */
	ASCII_DEL		= 0x7F,		/* [Delete] */
	NbrOfASCIINonChar	= 33
}eASCIINonChar;

typedef enum eDIRECTION_KEY_tag
{
	DIRECTION_UP	= 0x41,		/* 'A' Up Arrow Key */
	DIRECTION_DN	= 0x42,		/* 'B' Down Arrow Key */
	DIRECTION_RT	= 0x43,		/* 'C' Right Arrow Key */
	DIRECTION_LT	= 0x44,		/* 'D' Left Arrow Key */
	NbrOfDIRECTION_KEY = 4
}eDIRECTION_KEY;

typedef struct typeUsrInpCmd_tag
{
	IDX32	inpCmd;
	IDX32	outCmd;
	NBR32	nbrOfCurrCmd;
	DATA08	buf[NbrOfUsrCmdBuf][SizeOfUsrCmdBuf];
	DATA08	bufTmp[SizeOfUsrCmdBuf];
}typeUsrInpCmd;		/* UsrInpCmd*/

/* ------------------------------- Exported types End ------------------------*/


/* ------------------------------- Exported constants ------------------------*/
/* ------------------------------- Exported constants End --------------------*/


/* ------------------------------- Exported macro ----------------------------*/
/* ------------------------------- Exported macro End ------------------------*/


/* ------------------------------- Exported variables ------------------------*/
extern uint16_t dbg_flag;
extern uint16_t dbg_flag2;
extern uint16_t com_flag;
/* ------------------------------- Exported variables End --------------------*/
/* COM LOG FLAG */
#define COM_FLAG_DEFAULT		0x0000U
#define COM_FLAG_CAN_TX			0x0001U
#define COM_FLAG_CAN_RX			0x0002U
#define COM_FLAG_SPI_TX			0x0004U
#define COM_FLAG_SPI_RX			0x0008U
#define COM_FLAG_TCMS_TX		0x0010U
#define COM_FLAG_DGNS_TX		0x0010U
#define COM_FLAG_TCMS_RX		0x0040U
#define COM_FLAG_DGNS_RX		0x0080U
#define COM_FLAG_485_TX			0x0100U
#define COM_FLAG_422_TX			0x0200U
#define COM_FLAG_422_RX			0x0400U
#define COM_FLAG_LOG			0x0800U

/* DBG LOG FLAG */

#define DBG_FLAG_DEFAULT		0x0000U
#define DBG_FLAG_DEBUG_ERR		0x0001U
#define DBG_FLAG_I2C_RX			0x0002U
#define DBG_FLAG_CAN			0x0004U
#define DBG_FLAG_SPI			0x0008U
#define DBG_FLAG_TCMS			0x0010U
#define DBG_FLAG_DGNS			0x0020U
#define DBG_FLAG_RS422			0x0040U
#define DBG_FLAG_LOG			0x0080U
#define DBG_FLAG_BALISE_LOC		0x0100U
#define DBG_FLAG_BALISE_CAN		0x0200U
#define DBG_FLAG_BALISE_DBG		0x0400U


#define PRINTF(...) 		{mprintf(__VA_ARGS__);}

/* Debugging */
#define PRINTF_ERROR(...)			{if((dbg_flag & DBG_FLAG_DEBUG_ERR )) 	  {mprintf(__VA_ARGS__);}}
#define PRINTF_I2C_RX(...)			{if((dbg_flag & DBG_FLAG_I2C_RX ))    	  {mprintf(__VA_ARGS__);}}
#define PRINTF_CAN_DBG(...)			{if((dbg_flag & DBG_FLAG_CAN ))    		  {mprintf(__VA_ARGS__);}}
#define PRINTF_SPI_DBG(...)			{if((dbg_flag & DBG_FLAG_SPI ))    	   	  {mprintf(__VA_ARGS__);}}
#define PRINTF_TCMS_DBG(...)		{if((dbg_flag & DBG_FLAG_TCMS ))    	  {mprintf(__VA_ARGS__);}}
#define PRINTF_DGNS_DBG(...)		{if((dbg_flag & DBG_FLAG_DGNS ))    	  {mprintf(__VA_ARGS__);}}
#define PRINTF_RS_422_DBG(...)		{if((dbg_flag & DBG_FLAG_RS422 ))    	  {mprintf(__VA_ARGS__);}}
#define PRINTF_LOG(...)				{if((dbg_flag & DBG_FLAG_LOG ))    		  {mprintf(__VA_ARGS__);}}
#define PRINTF_BALISE_LOC(...)		{if((dbg_flag & DBG_FLAG_BALISE_LOC ))    {mprintf(__VA_ARGS__);}}
#define PRINTF_BALISE_CAN(...)		{if((dbg_flag & DBG_FLAG_BALISE_CAN ))    {mprintf(__VA_ARGS__);}}
#define PRINTF_BALISE_DBG(...)		{if((dbg_flag & DBG_FLAG_BALISE_DBG ))    {mprintf(__VA_ARGS__);}}


/* Communication Debugging */
#define PRINTF_CAN_TX(...)			{if((com_flag & COM_FLAG_CAN_TX )) 	  {mprintf(__VA_ARGS__);}}
#define PRINTF_CAN_RX(...)			{if((com_flag & COM_FLAG_CAN_RX )) 	  {mprintf(__VA_ARGS__);}}
#define PRINTF_SPI_TX(...)			{if((com_flag & COM_FLAG_SPI_TX )) 	  {mprintf(__VA_ARGS__);}}
#define PRINTF_SPI_RX(...)			{if((com_flag & COM_FLAG_SPI_RX )) 	  {mprintf(__VA_ARGS__);}}
#define PRINTF_TCMS_TX(...)			{if((com_flag & COM_FLAG_TCMS_TX ))   {mprintf(__VA_ARGS__);}}
#define PRINTF_DGNS_TX(...)			{if((com_flag & COM_FLAG_DGNS_TX ))   {mprintf(__VA_ARGS__);}}
#define PRINTF_TCMS_RX(...)			{if((com_flag & COM_FLAG_TCMS_RX ))   {mprintf(__VA_ARGS__);}}
#define PRINTF_DGNS_RX(...)			{if((com_flag & COM_FLAG_DGNS_RX ))   {mprintf(__VA_ARGS__);}}
#define PRINTF_485_TX(...)			{if((com_flag & COM_FLAG_485_TX )) 	  {mprintf(__VA_ARGS__);}}

#define DBG_SRC_ERROR(src)	{ src }
#define HEXA_VIEW_RS422_TX(data, size, length) 	{if((com_flag & COM_FLAG_422_TX )) 	 {HEXA_View_new((uint8_t *)"[RS-422 send] Data", data, size, length);}}
#define HEXA_VIEW_RS422_RX(data, size, length) 	{if((com_flag & COM_FLAG_422_RX )) 	 {HEXA_View_new((uint8_t *)"[RS-422 recv] Data", data, size, length);}}
#define HEXA_VIEW_CAN_TX(data, size, length) 	{if((com_flag & COM_FLAG_CAN_TX )) 	 {HEXA_View_new((uint8_t *)"[CAN send] Data", data, size, length);}}
#define HEXA_VIEW_CAN_RX(data, size, length) 	{if((com_flag & COM_FLAG_CAN_RX )) 	 {HEXA_View_new((uint8_t *)"[CAN recv] Data", data, size, length);}}
#define HEXA_VIEW_SPI_TX(data, size, length) 	{if((com_flag & COM_FLAG_SPI_TX )) 	 {HEXA_View_new((uint8_t *)"[SPI send] Data", data, size, length);}}
#define HEXA_VIEW_SPI_RX(data, size, length) 	{if((com_flag & COM_FLAG_SPI_RX )) 	 {HEXA_View_new((uint8_t *)"[SPI recv] Data", data, size, length);}}
#define HEXA_VIEW_ETH_TX(data, size, length) 	{if((com_flag & COM_FLAG_DGNS_TX ))  {HEXA_View_new((uint8_t *)"[ETH send] Data", data, size, length);}}
#define HEXA_VIEW_ETH_RX(data, size, length) 	{if((com_flag & COM_FLAG_DGNS_RX ))  {HEXA_View_new((uint8_t *)"[ETH recv] Data", data, size, length);}}
#define HEXA_VIEW_LOG(data, size, length) 	    {if((com_flag & COM_FLAG_LOG ))  	 {HEXA_View_new((uint8_t *)"[LOG EMMC Save] Data", data, size, length);}}

//#define HEX_VIEW_CAN_TX(name, buf, size, lineFeed)	{if((dbg_flag & COM_FLAG_CAN_TX )) {HEXA_View_new(name, buf, size, lineFeed);}}
/* ------------------------------- Exported functions ----------------------- */
extern eUsrCmdType	
UsrCmd_Parse_Input(DATA08 pBuf[],
					CNT32 *pCnt,
					void (*Send)(DATA08 data[], SIZE32 size),
					void (*Printf)(const CHAR08 format[], ...));

extern void			
UsrCmd_Parse_Command(DATA08 pBuf[], 
					CNT32 cnt, 
					void (*Printf)(const CHAR08 format[], ...));
extern void BootLogDisp(void);

/* ------------------------------- Exported functions End ------------------- */

#endif /* __USR_CMD_INP_H */

/******************* (C) COPYRIGHT 2012 CSIN TECH *****END OF FILE****/



