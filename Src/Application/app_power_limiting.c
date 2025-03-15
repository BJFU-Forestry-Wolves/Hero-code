#include "alg_power_limit.h"

void powerLimitTask(void const * argument)
{
	   Power_limiting_Init();
     while(1){
			Tyres_Power_Cal();
			Chassic_Power_Control();
		  osDelay(10);
		 }

}
