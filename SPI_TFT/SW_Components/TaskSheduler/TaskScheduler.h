#ifndef INC_TASKSCHEDULER_H_
#define INC_TASKSCHEDULER_H_

#include <hal_timer.h>

/*Function starts Task Scheduler module*/
void TaskScheduler_Start(void);
/*Function shall be called when SysTick should be incremented*/
void TaskScheduler_Tick(const struct timer_task *const timer_task);
/*Function shall be called in main function. It runs tasks in proper order with predefined period*/
void TaskScheduler_Run(void);

#endif /* INC_TASKSCHEDULER_H_ */
