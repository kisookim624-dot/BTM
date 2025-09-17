
/************************************************ Variable Start ***********************************************/
#define I2C2_1_READ_ADDR		(0x41)
#define I2C2_2_WRITE_ADDR		(0x44)

/************************************************ Variable Start ***********************************************/

typedef struct
{
	uint8_t v3_3_uv :1;
	uint8_t v3_3_ov :1;
	uint8_t v5_0_uv :1;
	uint8_t reserve :1;
	uint8_t spare1  :1;
	uint8_t spare2  :1;
	uint8_t bd_id0  :1;
	uint8_t bd_id1  :1;
}I2C_Input_Bit;

typedef union
{
	I2C_Input_Bit bit;
	uint8_t value;
}I2c_In_Status;

extern uint8_t i2c_in_dbg;
/************************************************ Global Functions Start ***********************************************/
extern void BSP_I2C2_Init(void);
extern uint8_t BSP_I2C_Send(uint8_t dev, uint8_t *pbuf, uint16_t size);
extern uint8_t BSP_I2C_Receive(uint8_t dev, uint8_t *pbuf, uint16_t size);


