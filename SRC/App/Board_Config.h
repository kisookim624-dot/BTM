#define START_MARK_SIZE		 5U
#define PROJECT_CODE_SIZE	16U
#define BOARD_KIND_SIZE		10U
#define BUILD_DATE_SIZE		11U
#define BUILD_DATA_RES_SIZE  4U
#define BUILD_TIME_SIZE		 8U
#define BUILD_TIME_RES_SIZE  2U
#define END_MARK_SIZE		 3U



extern volatile char Start_Mark[START_MARK_SIZE];
extern volatile char Project_Code[PROJECT_CODE_SIZE];
extern volatile char Board_Kind[BOARD_KIND_SIZE];
extern volatile uint8_t Version_Major;
extern volatile uint8_t Version_Minor;
extern volatile char build_date[BUILD_DATE_SIZE];
extern volatile char build_res_date[BUILD_DATA_RES_SIZE];
extern volatile char build_time[BUILD_TIME_SIZE];
extern volatile char build_res_time[BUILD_TIME_RES_SIZE];
extern volatile uint8_t Reserved_Data1;
extern volatile uint8_t Reserved_Data2;
extern volatile uint8_t Reserved_Data3;
extern volatile char End_Mark[END_MARK_SIZE];




