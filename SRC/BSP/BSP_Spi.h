/**
  ******************************************************************************
  * @file    BSP_Spi.h 
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    9-Sep-2025
  * @brief   Spi Com BSP APP
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  ******************************************************************************
  */

/************************************************ include Start ***********************************************/

/************************************************ Define Start ***********************************************/
#define SPI_CH_TOTAL	2
#define SPI_CH2			0
#define SPI_CH4			1

#define SPI_TOTAL_SIZE 116U

#define SPI2_DMA_BUF_LEN   SPI_TOTAL_SIZE
#define SPI4_DMA_BUF_LEN   SPI_TOTAL_SIZE
/************************************************ Define End ***********************************************/


/************************************************ External Variable Start ***********************************************/
extern uint8_t rx_spi_2_rx_buf[SPI_TOTAL_SIZE];
extern uint8_t rx_spi_4_rx_buf[SPI_TOTAL_SIZE];
/************************************************ External Variable End ***********************************************/

/************************************************ External Functions Start ***********************************************/
extern void BSP_SPI1_Init(void);
extern void BSP_SPI2_Init(void);
extern void BSP_SPI4_Init(void);
/************************************************ External Functions End ***********************************************/


