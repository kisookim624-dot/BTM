/**
  ******************************************************************************
  * @file    BSP_Spi.c 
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
/************************************************ Include Start ***********************************************/
#include "main.h"
#include "BSP_Init.h"
#include "BSP_Spi.h"
#include "APP_Spi.h"
#include "msg.h"
#include "rbuff.h"
/************************************************ Variable Start ***********************************************/
static SPI_HandleTypeDef hspi2;
static SPI_HandleTypeDef hspi4;

static DMA_HandleTypeDef hdma_spi2_rx;
static DMA_HandleTypeDef hdma_spi4_rx;

// H7 + D-Cache 대응: 권장) DTCM/Non-Cacheable 로 배치(링커/MPU)하거나 아래 Cache 유지보수 사용
//__attribute__((aligned(32))) static uint8_t rx_spi_2_rx_buf[SPI2_DMA_BUF_LEN];
//__attribute__((aligned(32))) static uint8_t rx_spi_4_rx_buf[SPI4_DMA_BUF_LEN];

uint8_t rx_spi_2_rx_buf[SPI_TOTAL_SIZE] = {0,};
uint8_t rx_spi_4_rx_buf[SPI_TOTAL_SIZE] = {0,};
/************************************************ Variable End ***********************************************/

/************************************************ Functions Start ***********************************************/
static HAL_StatusTypeDef SPI_Rx_DMA_Start(uint8_t spi_ch);
/************************************************ Functions End ***********************************************/

/************************************************ BSP SPI Logic Start ***********************************************/


/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_SPI1_Init
|  BRIEF      : SPI CH1 Init Function
|  PARAMETERS : None
|  RETURNS    : None
|  NOTES	  : SPI CH1(Master) -> Spare
+----------------------------------------------------------------------------*/
void BSP_SPI1_Init(void)
{

}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_SPI2_Init
|  BRIEF      : SPI CH2 Init Function
|  PARAMETERS : None
|  RETURNS    : None
|  NOTES	  : SPI CH2(Slave) -> TPM to COM#1
+----------------------------------------------------------------------------*/
void BSP_SPI2_Init(void)
{
    RCC_PeriphCLKInitTypeDef RCC_PeriphCLKInitStruct = {0};

    RCC_PeriphCLKInitStruct.PeriphClockSelection = RCC_PERIPHCLK_SPI2;
    RCC_PeriphCLKInitStruct.Spi123ClockSelection = RCC_SPI123CLKSOURCE_PLL3;
    CLK_pll2(&RCC_PeriphCLKInitStruct.PLL2);
    CLK_pll3(&RCC_PeriphCLKInitStruct.PLL3);
    HAL_RCCEx_PeriphCLKConfig(&RCC_PeriphCLKInitStruct);

    hspi2.Instance               = SPI2;
    hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16; /* 10Mbps */
    hspi2.Init.Direction         = SPI_DIRECTION_2LINES_RXONLY;
    hspi2.Init.CLKPhase          = SPI_PHASE_1EDGE;
    hspi2.Init.CLKPolarity       = SPI_POLARITY_LOW;
    hspi2.Init.DataSize          = SPI_DATASIZE_8BIT;
    hspi2.Init.FirstBit          = SPI_FIRSTBIT_MSB;
    hspi2.Init.TIMode            = SPI_TIMODE_DISABLE;
    hspi2.Init.CRCCalculation    = SPI_CRCCALCULATION_DISABLE;
    hspi2.Init.CRCPolynomial     = 7;
    hspi2.Init.CRCLength         = SPI_CRC_LENGTH_8BIT;
    hspi2.Init.NSS               = SPI_NSS_HARD_INPUT;
    hspi2.Init.FifoThreshold     = SPI_FIFO_THRESHOLD_04DATA;
    hspi2.Init.NSSPMode          = SPI_NSS_PULSE_DISABLE;
    /* 글리치/플로팅 상태 막는 레지스터 -> 마스터에서 관장하기 때문에 슬레이브 모드에서는 미사용 */
    hspi2.Init.MasterKeepIOState = SPI_MASTER_KEEP_IO_STATE_DISABLE;
    hspi2.Init.Mode              = SPI_MODE_SLAVE;

    HAL_SPI_DeInit(&hspi2);

    if (HAL_SPI_Init(&hspi2) != HAL_OK)
    {
    	while(1); 
    }

    /* DMA 순환 수신 시작 */
    if (SPI_Rx_DMA_Start(SPI_CH2) != HAL_OK)
    {
    	while(1);
    }

}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_SPI4_Init
|  BRIEF      : SPI CH1 Init Function
|  PARAMETERS : None
|  RETURNS    : None
|  NOTES	  : SPI CH4(Slave) -> TPM to COM#2
+----------------------------------------------------------------------------*/
void BSP_SPI4_Init(void)
{
	RCC_PeriphCLKInitTypeDef RCC_PeriphCLKInitStruct = { 0, };
	
	RCC_PeriphCLKInitStruct.PeriphClockSelection = RCC_PERIPHCLK_SPI4;
	RCC_PeriphCLKInitStruct.Spi45ClockSelection = RCC_SPI45CLKSOURCE_PLL2;
	CLK_pll2(&RCC_PeriphCLKInitStruct.PLL2);
	CLK_pll3(&RCC_PeriphCLKInitStruct.PLL3);
	HAL_RCCEx_PeriphCLKConfig(&RCC_PeriphCLKInitStruct);
	
	hspi4.Instance               = SPI4;
	hspi4.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16; //SPI Speed -> 10MBPS
	hspi4.Init.Direction         = SPI_DIRECTION_2LINES_RXONLY;
	hspi4.Init.CLKPhase          = SPI_PHASE_1EDGE;
	hspi4.Init.CLKPolarity       = SPI_POLARITY_LOW;
	hspi4.Init.DataSize          = SPI_DATASIZE_8BIT;
	hspi4.Init.FirstBit          = SPI_FIRSTBIT_MSB;
	hspi4.Init.TIMode            = SPI_TIMODE_DISABLE;
	hspi4.Init.CRCCalculation    = SPI_CRCCALCULATION_DISABLE;
	hspi4.Init.CRCPolynomial     = 7;
	hspi4.Init.CRCLength         = SPI_CRC_LENGTH_8BIT;
	hspi4.Init.NSS               = SPI_NSS_HARD_INPUT;
	hspi4.Init.FifoThreshold     = SPI_FIFO_THRESHOLD_04DATA; /* 4Bytes 단위 수신 */
	hspi4.Init.NSSPMode          = SPI_NSS_PULSE_DISABLE;
	hspi4.Init.MasterKeepIOState = SPI_MASTER_KEEP_IO_STATE_ENABLE;
	hspi4.Init.Mode              = SPI_MODE_SLAVE;
	
	if(HAL_SPI_DeInit(&hspi4) != HAL_OK)
	{
		while(1);
	}
	if(HAL_SPI_Init(&hspi4) != HAL_OK)
	{
		while(1);
	}
	
    if(SPI_Rx_DMA_Start(SPI_CH4) != HAL_OK)
    { 
    	while(1);
    }

}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : HAL_SPI_MspInit
|  BRIEF      : SPI Msp Init Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void HAL_SPI_MspInit(SPI_HandleTypeDef *hspi)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	__HAL_RCC_SPI2_CLK_ENABLE();	
	__HAL_RCC_SPI4_CLK_ENABLE();

    __HAL_RCC_DMA1_CLK_ENABLE();
    __HAL_RCC_DMA2_CLK_ENABLE(); // 매핑에 따라 하나만 필요할 수도 있음

	/* SPI CH2 */
	if (hspi->Instance == SPI2)
	{
		GPIO_InitStruct.Pin       = GPIO_PIN_12; // NSS
		GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
		GPIO_InitStruct.Pull      = GPIO_PULLUP;
		GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
		GPIO_InitStruct.Alternate = GPIO_AF5_SPI2;
		HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
		
		GPIO_InitStruct.Pin       = GPIO_PIN_1 | GPIO_PIN_2; // MOSI, MISO
		GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
		GPIO_InitStruct.Pull      = GPIO_NOPULL;
		GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
		GPIO_InitStruct.Alternate = GPIO_AF5_SPI2;
		HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
		
		GPIO_InitStruct.Pin       = GPIO_PIN_3; // SCK
		GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
		GPIO_InitStruct.Pull      = GPIO_NOPULL;
		GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
		GPIO_InitStruct.Alternate = GPIO_AF5_SPI2;
		HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);	
		
        // === DMA(SPI2 RX) ===
        // ※ 칩/보드에 따라 아래 Instance/Request는 달라질 수 있음 (CubeMX 기준으로 맞춰줘)
        // 예1) H743: DMA1_Stream3, Request SPI2_RX
        hdma_spi2_rx.Instance                 = DMA1_Stream3;
        hdma_spi2_rx.Init.Request             = DMA_REQUEST_SPI2_RX;
        hdma_spi2_rx.Init.Direction           = DMA_PERIPH_TO_MEMORY;
        hdma_spi2_rx.Init.PeriphInc           = DMA_PINC_DISABLE;
        hdma_spi2_rx.Init.MemInc              = DMA_MINC_ENABLE;
        hdma_spi2_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
        hdma_spi2_rx.Init.MemDataAlignment    = DMA_MDATAALIGN_BYTE;
        hdma_spi2_rx.Init.Mode                = DMA_CIRCULAR;
        hdma_spi2_rx.Init.Priority            = DMA_PRIORITY_HIGH;
        hdma_spi2_rx.Init.FIFOMode            = DMA_FIFOMODE_DISABLE;
        
        if (HAL_DMA_Init(&hdma_spi2_rx) != HAL_OK)
        {
        	while(1);
        }
        __HAL_LINKDMA(hspi, hdmarx, hdma_spi2_rx);

        /* DMA IRQ 우선순위 / Enable */
        HAL_NVIC_SetPriority(DMA1_Stream3_IRQn, 1, 0);
        HAL_NVIC_EnableIRQ(DMA1_Stream3_IRQn);        
        
	}	
	/* SPI CH4 */
	else if (hspi->Instance == SPI4)
	{
		GPIO_InitStruct.Pin       = GPIO_PIN_2 | GPIO_PIN_5 | GPIO_PIN_6; // SCK, MISO, MOSI
		GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
		GPIO_InitStruct.Pull      = GPIO_NOPULL;
		GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
		GPIO_InitStruct.Alternate = GPIO_AF5_SPI4;
		HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);
		
		GPIO_InitStruct.Pin       = GPIO_PIN_4; // NSS
		GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
		GPIO_InitStruct.Pull      = GPIO_PULLUP;
		GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
		GPIO_InitStruct.Alternate = GPIO_AF5_SPI4;
		HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);	

        // === DMA(SPI4 RX) ===
        // 예1) H743: DMA2_Stream0, Request SPI4_RX
        hdma_spi4_rx.Instance                 = DMA2_Stream0;
        hdma_spi4_rx.Init.Request             = DMA_REQUEST_SPI4_RX;
        hdma_spi4_rx.Init.Direction           = DMA_PERIPH_TO_MEMORY;
        hdma_spi4_rx.Init.PeriphInc           = DMA_PINC_DISABLE;
        hdma_spi4_rx.Init.MemInc              = DMA_MINC_ENABLE;
        hdma_spi4_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
        hdma_spi4_rx.Init.MemDataAlignment    = DMA_MDATAALIGN_BYTE;
        hdma_spi4_rx.Init.Mode                = DMA_CIRCULAR;
        hdma_spi4_rx.Init.Priority            = DMA_PRIORITY_HIGH;
        hdma_spi4_rx.Init.FIFOMode            = DMA_FIFOMODE_DISABLE;

        if (HAL_DMA_Init(&hdma_spi4_rx) != HAL_OK)
        {
        	while(1);
        }
        __HAL_LINKDMA(hspi, hdmarx, hdma_spi4_rx);

        HAL_NVIC_SetPriority(DMA2_Stream0_IRQn, 1, 0);
        HAL_NVIC_EnableIRQ(DMA2_Stream0_IRQn);		
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : SPI_Rx_DMA_Start
|  BRIEF      : SPI Rx DMA Start Function
|  PARAMETERS : None
|  RETURNS    : None
|  NOTES	  : HAL Status
+----------------------------------------------------------------------------*/
HAL_StatusTypeDef SPI_Rx_DMA_Start(uint8_t spi_ch)
{
    SPI_HandleTypeDef *hspi;
    uint8_t *pbuf;
    uint16_t len;

    if (spi_ch == SPI_CH2)
    {
        hspi = &hspi2;
        pbuf = rx_spi_2_rx_buf;
        len = SPI2_DMA_BUF_LEN;
    }
    else
    {
        hspi = &hspi4;
        pbuf = rx_spi_4_rx_buf;
        len = SPI4_DMA_BUF_LEN;
    }

    // D-Cache 사용 시: 시작 전 Clean (송신이 아니더라도 초기값을 메모리에 반영)
    // SCB_CleanDCache_by_Addr((uint32_t*)pbuf, len);

    return HAL_SPI_Receive_DMA(hspi, pbuf, len);
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : HAL_SPI_RxCpltCallback
|  BRIEF      : HAL SPI DMA 완료 Callback 함수
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == SPI2)
    {
        // D-Cache 사용 시 Full 영역 Invalidate
        // SCB_InvalidateDCache_by_Addr((uint32_t*)(rx_spi_2_rx_buf + SPI2_DMA_BUF_LEN/2), SPI2_DMA_BUF_LEN/2);
        osEventFlagsSet(spi_evtHandle, SPI_CH2_EVT); // Full-ready
    }
    else if (hspi->Instance == SPI4)
    {
        // SCB_InvalidateDCache_by_Addr((uint32_t*)(rx_spi_4_rx_buf + SPI4_DMA_BUF_LEN/2), SPI4_DMA_BUF_LEN/2);
        osEventFlagsSet(spi_evtHandle, SPI_CH4_EVT); // Full-ready
    }
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : HAL_SPI_ErrorCallback
|  BRIEF      : 에러/오버런 케어(옵션)
|  PARAMETERS : *hspi
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void HAL_SPI_ErrorCallback(SPI_HandleTypeDef *hspi)
{
    uint32_t err = HAL_SPI_GetError(hspi);
    
    if (err & HAL_SPI_ERROR_OVR)
    {
        __HAL_SPI_CLEAR_OVRFLAG(hspi);
    }

	/* 리커버리 루틴, SPI 영구적으로 멈출수 있는 현상 해결을 위해 아래 함수 적용 */
    HAL_DMA_Abort(hspi->hdmarx);
	SPI_Rx_DMA_Start((hspi->Instance==SPI2) ? SPI_CH2 : SPI_CH4);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : DMA1_Stream3_IRQHandler
|  BRIEF      : SPI2 DMA Handler
|  PARAMETERS : *hspi
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void DMA1_Stream3_IRQHandler(void)
{
	HAL_DMA_IRQHandler(&hdma_spi2_rx); 
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : DMA2_Stream0_IRQHandler
|  BRIEF      : SPI4 DMA Handler
|  PARAMETERS : *hspi
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void DMA2_Stream0_IRQHandler(void)
{
	HAL_DMA_IRQHandler(&hdma_spi4_rx); 
}
/************************************************ BSP SPI Logic End ***********************************************/


