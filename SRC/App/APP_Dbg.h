/************************************************ include Start ***********************************************/
#include "CSIN_TYPE.H"

/************************************************ Define Start ***********************************************/
#define ERR_MAX_CNT 25

/************************************************ Struct Start ***********************************************/
typedef struct
{
	uint8_t v3_3_uv :1;
	uint8_t v3_3_ov :1;
	uint8_t v5_0_uv :1;
	uint8_t spare1  :1;
	uint8_t spare2  :1;
	uint8_t spare3  :1;
	uint8_t spare4  :1;
	uint8_t spare5  :1;
}Status_Fault_Bit;

typedef union
{
	Status_Fault_Bit bit;
	uint8_t value;
}Fault_Status;

/************************************************ External Variable Start ***********************************************/
extern uint8_t Clk_Mon_Status_Err_Cnt;

/************************************************ External Functions Start ***********************************************/
extern __NO_RETURN void DBG_Task(void *arg);
extern void POWER_MON_100ms_Callback(void *argument);
extern void Clear_Clk_Mon_Status_Err_Cnt(void);

