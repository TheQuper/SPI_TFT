#include "TaskScheduler.h"
#include "TaskScheduler_Cfg.h"


typedef struct {
   uint16_t period;
   void (*TaskHandler)(void);
} task_t;


task_t Tasks_table[NUMBER_OF_TASKS] = TASKS_CONFIGURATION_TABLE;
uint16_t Tasks_elapsed_times[NUMBER_OF_TASKS];
static volatile uint16_t TaskSchedulerTick;

/*Function starts Task Scheduler module*/
void TaskScheduler_Start(void)
{
	timer_start(&TIMER_0);
}


/*Function shall be called when SysTick should be incremented*/
void TaskScheduler_Tick(const struct timer_task *const timer_task)
{
	(void)timer_task;
	TaskSchedulerTick++;
}

/*Function shall be called in main function. It runs tasks in proper order with predefined period*/
void TaskScheduler_Run(void)
{
	static uint16_t prev_TaskSchedulerTick=0U;
	uint16_t current_TaskSchedulerTick;

	current_TaskSchedulerTick = TaskSchedulerTick;

	if( current_TaskSchedulerTick != prev_TaskSchedulerTick )
	{
		/*Increment elapsed times for all tasks*/
		for (uint8_t cntr = 0; cntr < NUMBER_OF_TASKS; cntr++)
		{
			Tasks_elapsed_times[cntr]++;
		}


		/*Call tasks*/
		for (uint8_t cntr = 0; cntr < NUMBER_OF_TASKS; cntr++)
		{
			if(Tasks_elapsed_times[cntr] == Tasks_table[cntr].period )
			{
				Tasks_table[cntr].TaskHandler();
				Tasks_elapsed_times[cntr]= 0;
			}
		}

		prev_TaskSchedulerTick = current_TaskSchedulerTick;

	}
	else
	{
		/*Idle*/
	}



}
