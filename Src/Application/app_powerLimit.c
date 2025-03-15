#include "app_powerLimit.h"

#define		Power_LimitConfig		3000


Power_limit Chassis_Powerlimit;


void Power_LimitInit()
{
		Power_limit *Chassis_Power = Chassis_PowerlimitPtr();
		Chassis_Power->power_limit = Power_LimitConfig;
}


void get_ChassisPower()
{
		Power_limit *Chassis_Power = Chassis_PowerlimitPtr();
		Chassis_Power->power[0] = Motor_ChassisFontRightMotor.encoder.current;
		Chassis_Power->power[1] = Motor_ChassisFontLeftMotor.encoder.current;
		Chassis_Power->power[2]	= Motor_ChassisBackLeftMotor.encoder.current;
		Chassis_Power->power[3]	= Motor_ChassisBackRightMotor.encoder.current;

		
		Chassis_Power->all_power = Chassis_Power->power[0] + 
																Chassis_Power->power[1] + 
																Chassis_Power->power[2] + 
																Chassis_Power->power[3];
}


Power_limit* Chassis_PowerlimitPtr(){
		return &Chassis_Powerlimit;
}

