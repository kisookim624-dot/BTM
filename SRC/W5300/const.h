#ifndef __CONST_H
#define __CONST_H

#define URX1_LEN 2048
#define UTX1_LEN 128
#define URX2_LEN 513
#define UTX2_LEN 1500
#define	URX3_LEN 128
#define	UTX3_LEN 128
#define	URX4_LEN 128
#define	UTX4_LEN 128
#define ERR_LEN  20
#define BACKSPACE			0x08			// Backspace
#define CRETURN				0x0D			// Carriage Return
#define LF					0x0A			// Line Feed
#define ESC					0x1B			// Escape
#define DEL					0x7F			// Del
//#define CR          		0x0D     		/* Carriage Return */
#define CMD_COUNT (sizeof (cmd) / sizeof (cmd[0]))
#define MST (-7)
#define UTC (0)
#define CCT (+8)
#define GMT (+9)
#define USE_UNIX_TIME		// add by bkpark

#define DLY_SCAN_START      (50)
#define DETAA_COMM_TO       (300)            // 3000ms
#define DLY_MODE_START      (100)

#define ATS_MASTER              (1)
#define ATS_SLAVE               (0)

#define MAX_CHAT_CNT            (30)

#define	VIO_O_ON					0		// VIO�� LED���
#define	VIO_O_OFF					1		//VIO�� LED ��� 

// define light Error type
#define ERR_L_WHEEL             (0x0001)            // light fault
#define ERR_L_ADU_COMM          (0x0002)            // light fault

// define fatal Error type
#define ERR_F_CPU_CHKSUM        (0x0001)            // fatal fault
#define ERR_F_DET_CHKSUM        (0x0002)            // fatal fault
#define ERR_F_ADU_CHKSUM        (0x0004)            // fatal fault
#define ERR_F_FORCED            (0x0008)            // fatal fault
#define ERR_F_LOOP              (0x0010)            // fatal fault
#define ERR_F_LINECUT           (0x0020)            // fatal fault
#define ERR_F_DT_INIT_TO        (0x0040)            // fatal fault
#define ERR_F_DT_COMM           (0x0080)            // fatal fault
#define ERR_F_NOR_FREQ          (0x0100)            // fatal fault
#define ERR_F_CMD_FREQ          (0x0200)            // fatal fault
#define ERR_F_ADU_COMM          (0x0400)            // fatal fault
#define ERR_F_EXT_FUSE          (0x0800)            // fatal fault
#define ERR_F_5V_FUSE           (0x1000)            // fatal fault
#define ERR_F_24V_PWR           (0x2000)            // fatal fault
#define ERR_F_BREAK_CHK         (0x4000)            // fatal fault
#define ERR_F_VIO_CHK           (0x8000)            // fatal fault

// define Atc Status
#define STATE_BUZZER_ALARM		(0x00000001)
#define STATE_FSB_OUT			(0x00000002)
#define STATE_SPEED_100			(0x00000004)
#define STATE_SPEED_80			(0x00000008)
#define STATE_SPEED_70			(0x00000010)
#define STATE_SPEED_60			(0x00000020)
#define STATE_SPEED_40			(0x00000040)
#define STATE_SPEED_25			(0x00000080)
#define STATE_SPEED_15			(0x00000100)

//	#define DLY_SCAN_START      (50)
//	#define DETAA_COMM_TO       (300)            // 3000ms
//	#define DLY_MODE_START      (100)
//	
//	#define ATS_MASTER              (1)
//	#define ATS_SLAVE               (0)
//	
//	#define MAX_CHAT_CNT            (30)
//	
//	#define	VIO_O_ON					0		// VIO�� LED���
//	#define	VIO_O_OFF					1		//VIO�� LED ��� 
//	
//	// define light Error type
//	#define ERR_L_WHEEL             (0x0001)            // light fault
//	#define ERR_L_ADU_COMM          (0x0002)            // light fault
//	
//	// define fatal Error type
//	#define ERR_F_CPU_CHKSUM        (0x0001)            // fatal fault
//	#define ERR_F_DET_CHKSUM        (0x0002)            // fatal fault
//	#define ERR_F_ADU_CHKSUM        (0x0004)            // fatal fault
//	#define ERR_F_FORCED            (0x0008)            // fatal fault
//	#define ERR_F_LOOP              (0x0010)            // fatal fault
//	#define ERR_F_LINECUT           (0x0020)            // fatal fault
//	#define ERR_F_DT_INIT_TO        (0x0040)            // fatal fault
//	#define ERR_F_DT_COMM           (0x0080)            // fatal fault
//	#define ERR_F_NOR_FREQ          (0x0100)            // fatal fault
//	#define ERR_F_CMD_FREQ          (0x0200)            // fatal fault
//	#define ERR_F_ADU_COMM          (0x0400)            // fatal fault
//	#define ERR_F_EXT_FUSE          (0x0800)            // fatal fault
//	#define ERR_F_5V_FUSE           (0x1000)            // fatal fault
//	#define ERR_F_24V_PWR           (0x2000)            // fatal fault
//	#define ERR_F_BREAK_CHK         (0x4000)            // fatal fault
//	#define ERR_F_VIO_CHK           (0x8000)            // fatal fault
//	
//	// define Atc Status
//	#define STATE_BUZZER_ALARM		(0x00000001)
//	#define STATE_FSB_OUT			(0x00000002)
//	#define STATE_SPEED_100			(0x00000004)
//	#define STATE_SPEED_80			(0x00000008)
//	#define STATE_SPEED_70			(0x00000010)
//	#define STATE_SPEED_60			(0x00000020)
//	#define STATE_SPEED_40			(0x00000040)
//	#define STATE_SPEED_25			(0x00000080)
//	#define STATE_SPEED_15			(0x00000100)

typedef uint32_t  u32;
typedef uint16_t u16;
typedef uint8_t  u8;
typedef volatile uint16_t vu16;

typedef struct
{
    u32    BIT0:1;
    u32    BIT1:1;
    u32    BIT2:1;
    u32    BIT3:1;
    u32    BIT4:1;
    u32    BIT5:1;
    u32    BIT6:1;
    u32    BIT7:1;
} __attribute__((packed)) BYTE2BIT;

typedef struct
{
    u32     BIT0:1;
    u32     BIT1:1;
    u32     BIT2:1;
    u32     BIT3:1;
    u32     BIT4:1;
    u32     BIT5:1;
    u32     BIT6:1;
    u32     BIT7:1;
    u32     BIT8:1;
    u32     BIT9:1;
    u32     BITA:1;
    u32     BITB:1;
    u32     BITC:1;
    u32     BITD:1;
    u32     BITE:1;
    u32     BITF:1;
    u32     BITG:1;
    u32     BITH:1;
    u32     BITI:1;
    u32     BITJ:1;
    u32     BITK:1;
    u32     BITL:1;
    u32     BITM:1;
    u32     BITN:1;
    u32     BITO:1;
    u32     BITP:1;
    u32     BITQ:1;
    u32     BITR:1;
    u32     BITS:1;
    u32     BITT:1;
    u32     BITU:1;
    u32     BITV:1;

} WORD2BIT;

#define BIT0(x)             ( ( (BYTE2BIT*) (&(x)) )->BIT0 )        // lsb
#define BIT1(x)             ( ( (BYTE2BIT*) (&(x)) )->BIT1 )
#define BIT2(x)             ( ( (BYTE2BIT*) (&(x)) )->BIT2 )
#define BIT3(x)             ( ( (BYTE2BIT*) (&(x)) )->BIT3 )
#define BIT4(x)             ( ( (BYTE2BIT*) (&(x)) )->BIT4 )
#define BIT5(x)             ( ( (BYTE2BIT*) (&(x)) )->BIT5 )
#define BIT6(x)             ( ( (BYTE2BIT*) (&(x)) )->BIT6 )
#define BIT7(x)             ( ( (BYTE2BIT*) (&(x)) )->BIT7 )        // msb

#define WBIT0(x)            ( ( (WORD2BIT*) (&(x)) )->BIT0 )        // lsb
#define WBIT1(x)            ( ( (WORD2BIT*) (&(x)) )->BIT1 )
#define WBIT2(x)            ( ( (WORD2BIT*) (&(x)) )->BIT2 )
#define WBIT3(x)            ( ( (WORD2BIT*) (&(x)) )->BIT3 )
#define WBIT4(x)            ( ( (WORD2BIT*) (&(x)) )->BIT4 )
#define WBIT5(x)            ( ( (WORD2BIT*) (&(x)) )->BIT5 )
#define WBIT6(x)            ( ( (WORD2BIT*) (&(x)) )->BIT6 )
#define WBIT7(x)            ( ( (WORD2BIT*) (&(x)) )->BIT7 )
#define WBIT8(x)            ( ( (WORD2BIT*) (&(x)) )->BIT8 )
#define WBIT9(x)            ( ( (WORD2BIT*) (&(x)) )->BIT9 )
#define WBITA(x)            ( ( (WORD2BIT*) (&(x)) )->BITA )
#define WBITB(x)            ( ( (WORD2BIT*) (&(x)) )->BITB )
#define WBITC(x)            ( ( (WORD2BIT*) (&(x)) )->BITC )
#define WBITD(x)            ( ( (WORD2BIT*) (&(x)) )->BITD )
#define WBITE(x)            ( ( (WORD2BIT*) (&(x)) )->BITE )
#define WBITF(x)            ( ( (WORD2BIT*) (&(x)) )->BITF )        // msb
#define WBITG(x)            ( ( (WORD2BIT*) (&(x)) )->BITG )        // msb
#define WBITH(x)            ( ( (WORD2BIT*) (&(x)) )->BITH )        // msb
#define WBITI(x)            ( ( (WORD2BIT*) (&(x)) )->BITI )        // msb
#define WBITJ(x)            ( ( (WORD2BIT*) (&(x)) )->BITJ )        // msb
#define WBITK(x)            ( ( (WORD2BIT*) (&(x)) )->BITK )        // msb
#define WBITL(x)            ( ( (WORD2BIT*) (&(x)) )->BITL )        // msb
#define WBITM(x)            ( ( (WORD2BIT*) (&(x)) )->BITM )        // msb
#define WBITN(x)            ( ( (WORD2BIT*) (&(x)) )->BITN )        // msb
#define WBITO(x)            ( ( (WORD2BIT*) (&(x)) )->BITO )        // msb
#define WBITP(x)            ( ( (WORD2BIT*) (&(x)) )->BITP )        // msb
#define WBITQ(x)            ( ( (WORD2BIT*) (&(x)) )->BITQ )        // msb
#define WBITR(x)            ( ( (WORD2BIT*) (&(x)) )->BITR )        // msb
#define WBITS(x)            ( ( (WORD2BIT*) (&(x)) )->BITS )        // msb
#define WBITT(x)            ( ( (WORD2BIT*) (&(x)) )->BITT )        // msb
#define WBITU(x)            ( ( (WORD2BIT*) (&(x)) )->BITU )        // msb
#define WBITV(x)            ( ( (WORD2BIT*) (&(x)) )->BITV )        // msb

#define RD_REG_08(addr)         (*((volatile  u8 *)(addr)))
#define RD_REG_16(addr)         (*((volatile u16 *)(addr)))
#define RD_REG_32(addr)         (*((volatile u32 *)(addr)))

#define WR_REG_08(addr, value)  *((volatile  u8 *)(addr)) = (value)
#define WR_REG_16(addr, value)  *((volatile u16 *)(addr)) = (value)
#define WR_REG_32(addr, value)  *((volatile u32 *)(addr)) = (value)

typedef struct
{
    u8      cnt;
    u8      flag;
} __attribute__((packed)) chat_t;

#endif


