#ifndef INC_TASKSCHEDULER_CFG_H_
#define INC_TASKSCHEDULER_CFG_H_

#include <atmel_start.h>
#include "SW_Components/utilities.h"

/*Macro defines number of used tasks */
#define NUMBER_OF_TASKS 1U

#define Task_Dummy_Period		1000

/*Here shall be put tasks callbacks and the tasks period*
 * Format {Period_in_ms,Task Handler}
 */
#define TASKS_CONFIGURATION_TABLE \
{\
	{Task_Dummy_Period		,TFT_Counter_prints		},\
}

#endif /* INC_TASKSCHEDULER_CFG_H_ */
