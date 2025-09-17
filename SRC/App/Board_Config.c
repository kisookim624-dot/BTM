#include "main.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include "Board_Config.h"
#include "project_def.h"


volatile char Start_Mark[START_MARK_SIZE] __attribute__((section("Board_Config"))) = "START";
volatile char Project_Code[PROJECT_CODE_SIZE] __attribute__((section("Board_Config"))) = "23043-RS43";
volatile char Board_Kind[BOARD_KIND_SIZE] __attribute__((section("Board_Config"))) = "ATP_BTMCOM";
volatile uint8_t Version_Major __attribute__((section("Board_Config"))) = VERSION_MAJOR;
volatile uint8_t Version_Minor __attribute__((section("Board_Config"))) = VERSION_MINOR;
volatile char build_date[BUILD_DATE_SIZE] __attribute__((section("Board_Config"))) = BUILD_DATE;     /* Date 11Byte */
volatile char build_res_date[BUILD_DATA_RES_SIZE] __attribute__((section("Board_Config"))) = "    "; /* Date Reserved Space 4Byte(0x20) */
volatile char build_time[BUILD_TIME_SIZE] __attribute__((section("Board_Config"))) = BUILD_TIME;     /* Time 8Byte */
volatile char build_res_time[BUILD_TIME_RES_SIZE] __attribute__((section("Board_Config"))) = "  ";   /* Time Reserved Space 2Byte(0x20) */
volatile uint8_t Reserved_Data1 __attribute__((section("Board_Config"))) = 0x00;
volatile uint8_t Reserved_Data2 __attribute__((section("Board_Config"))) = 0x00;
volatile uint8_t Reserved_Data3 __attribute__((section("Board_Config"))) = 0x00;
volatile char End_Mark[END_MARK_SIZE] __attribute__((section("Board_Config"))) = "END";

