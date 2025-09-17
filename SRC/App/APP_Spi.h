/**
  ******************************************************************************
  * @file    APP_Spi.h 
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    9-Sep-2025
  * @brief   Spi Com App APP
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  ******************************************************************************
  */

/************************************************ Define Start ***********************************************/
#define TOTAL_SPI_EVT			 		 0x0003U
#define SPI_CH2_EVT			 			 0x0001U
#define SPI_CH4_EVT			 			 0x0002U

/* SPI_PACKET DEFINITION */
#define	SPI_PKT_SUCCESS	1U
#define SPI_PKT_FAIL	0U


#define SPI_TO_CAN_SEND	    0
#define SPI_TO_CAN_NOSEND	1
/************************************************ Define End ***********************************************/
/************************************************ Struct Start ***********************************************/
typedef struct {
    uint8_t seq;
    uint8_t telegram; /* 0x01 : Long, bit : 0x2 : Short 0x80 : Mode */
    uint8_t status_info;
    uint8_t send_lev;
    uint8_t rcv_lev;
    uint8_t spare[3];
    uint8_t balise_data[104]; /* Total_Balise Data */
    uint32_t crc32;
} __attribute__((packed)) BTM_SPI_Packet;
/************************************************ Struct End ***********************************************/



/************************************************ External Variable Start ***********************************************/
extern osEventFlagsId_t spi_evtHandle;
/************************************************ External Variable End ***********************************************/
/************************************************ External Functions Start ***********************************************/
extern void SPARE_SPI1_Task(void *arg);
extern void TRM_TO_COM_SPI2_Task(void *arg);
extern void TRM_TO_COM_SPI4_Task(void *arg);
/************************************************ External Functions End ***********************************************/



