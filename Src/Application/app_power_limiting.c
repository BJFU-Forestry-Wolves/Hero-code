#include "app_power_limit.h"

void powerLimitTask(void const * argument)
{
	PowerLimitInit();
	for(;;)
	{
		ChassisPowerCalculate();
		ChassisPowerControl();	
		osDelay(10);
	}
}
