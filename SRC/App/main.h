/************************************************ Include Start ***********************************************/
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

#include "RTE_Components.h"
#include "cmsis_os2.h"
#include "EventRecorder.h"

#include "stm32h7xx_hal.h"
#include "stm32h7xx_it.h"
/************************************************ Define Start ***********************************************/

/* Delay Setting */
#define HAL_DELAY(n)		((n) * 1U)
#define RTX_DELAY(n)		((n) * 10U)

#define RTX_TIMER(n)		((n) * 10U)

#define EVENT_CHECK(X,Y)	((X & Y) == Y)

#define SEQ_MIN				0U
#define SEQ_MAX				255U
/********** GPIO PIN/PORT Setting **********/
/* GPIO A */


/* GPIO B */
#define WDI_PIN				GPIO_PIN_0
#define WDI_PORT			GPIOB
#define CPU_PWR_ALM_PIN		GPIO_PIN_1
#define CPU_PWR_ALM_PORT	GPIOB
#define CPU_RUN_LED_PIN		GPIO_PIN_2
#define CPU_RUN_LED_PORT	GPIOB

/* GPIO C */
#define DBG_LED1_PIN			GPIO_PIN_3
#define DBG_LED1_PORT			GPIOC
#define DBG_LED2_PIN			GPIO_PIN_4
#define DBG_LED2_PORT			GPIOC
#define UART4_RTS_PIN			GPIO_PIN_14
#define UART4_RTS_PORT			GPIOC

/* GPIO D */
#define UART8_RTS_PIN			GPIO_PIN_6
#define UART8_RTS_PORT			GPIOD

/* GPIO G */
#define TPM_IN_1_PIN			GPIO_PIN_0
#define TPM_IN_1_PORT			GPIOG
#define TRM_ANA_IN_1_PIN		GPIO_PIN_2
#define TRM_ANA_IN_1_PORT		GPIOG
#define OTHER_SPARE_IN_PIN		GPIO_PIN_3
#define OTHER_SPARE_IN_PORT 	GPIOG
#define TPM_OUT1_PIN			GPIO_PIN_4
#define TPM_OUT1_PORT			GPIOG
#define TRM_ANA_OUT_1_PIN		GPIO_PIN_5
#define TRM_ANA_OUT_1_PORT		GPIOG
#define TRM_ANA_OUT_2_PIN		GPIO_PIN_6
#define TRM_ANA_OUT_2_PORT		GPIOG
#define WDOG_HOLD_PIN			GPIO_PIN_7
#define WDOG_HOLD_PORT			GPIOG
#define OTHER_SPARE_OUT_PIN 	GPIO_PIN_8
#define OTHER_SPARE_OUT_PORT 	GPIOG

/* GPIO F */
#define MASTER_ID_PIN		GPIO_PIN_11
#define MASTER_ID_PORT		GPIOF




/************************************************ Global Type Start ***********************************************/

/************************************************ Global Variable Start ***********************************************/
extern uint8_t g_board_master_id;
extern uint8_t g_board_board_id0;
extern uint8_t g_board_board_id1;

