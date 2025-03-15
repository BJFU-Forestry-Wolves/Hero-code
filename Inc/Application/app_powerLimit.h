/*
 *  Project      : 
 * 
 *  file         : 
 *  Description  : 
 *  LastEditors  : 
 *  Date         : 2021-05-04 20:53:31
 *  LastEditTime : 2023-05-05 13:20:47
 */


#ifndef APP_REMOTE_H
#define APP_REMOTE_H

#include "main.h"

#include "periph_remote.h"
#include "periph_motor.h"



typedef struct{
		float power[4];
		float all_power;
		float power_limit;


}Power_limit;


extern Power_limit Chassis_Powerlimit;
void get_ChassisPower();
void Power_LimitInit();




Power_limit* Chassis_PowerlimitPtr();




#ifdef __cplusplus
extern "C" {
#endif



#endif

#ifdef __cplusplus
}
#endif
