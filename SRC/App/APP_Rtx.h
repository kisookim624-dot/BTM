
/************************************************ Include Start ***********************************************/
#include "CSIN_TYPE.h"
/************************************************ External Variable Start ***********************************************/

/************************************************ External Functions Start ***********************************************/
extern void RTX5_Init_Proc(void);
extern void Timer_OS_Start(void);

extern void UsrCmd_TASK_Stack_Mon(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
extern void UsrCmd_TASK_Status_Mon(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
extern void TaskCmd_Help(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);

