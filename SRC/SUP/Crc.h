#include "CSIN_TYPE.h"
/************************************************ Global Functions Start ***********************************************/
extern unsigned int set_crc32_init_value(unsigned int start);
extern void InitCRC32(uint32_t start);
extern uint32_t CalculateCRC32(unsigned char *p, uint32_t len);
extern uint32_t BYTE_Reverse32(uint32_t data);
extern DATA32 CRC_Get_CRC32(DATA32 crc, uint8_t buf[], SIZE32 size);
extern void CRC_Generate_Table32(void);
extern DATA32 calc_crc;

#define CRC32_START		0xFFFFFFFFU
