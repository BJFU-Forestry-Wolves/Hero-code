/*
 *  Project      : Polaris
 * 
 *  file         : app_remote.c
 *  Description  : This file contains Remote control function
 *  LastEditors  : Polaris
 *  Date         : 2021-05-04 20:53:31
 *  LastEditTime : 2023-05-07 11:26:15
 */


#include "sys_const.h"
#include "protocol_common.h"
#include "app_remote.h"
#include "app_referee.h"
#include "module_shoot.h"
#include "module_gimbal.h"
#include "module_chassis.h"
#include "module_referee.h"
#include "periph_servo.h"
#include "cmsis_os.h"
#include "app_autoaim.h"
#define REMOTE_TASK_PERIOD  1

Remote_RemoteControlTypeDef Remote_remoteControlData;
Math_SlopeParamTypeDef Remote_ChassisFBSlope;


/**
  * @brief          遥控任务
  * @param          NULL
  * @retval         NULL
  */
void Remote_Task(void const * argument) {

    forever {
        Remote_ControlCom(); 						// 执行遥控控制通信操作
        osDelay(REMOTE_TASK_PERIOD); 		// 延时，等待下一个任务周期
    }
}


/**
  * @brief      遥控器控制初始化
  * @param      NULL
  * @retval     NULL
  */
void Remote_RemotrControlInit() {
    Remote_RemoteControlTypeDef *control_data = Remote_GetControlDataPtr();

    Math_InitSlopeParam(&Remote_ChassisFBSlope, MOUSE_CHASSIS_ACCELERATE, MOUSE_CHASSIS_ACCELERATE);
}


/**
  * @brief      Gets the pointer to the remote control data object
  * @param      NULL
  * @retval     Pointer to remote control data object
  */
Remote_RemoteControlTypeDef* Remote_GetControlDataPtr() {
    return &Remote_remoteControlData;
}


/**
* @brief      处理遥控命令
* @param      NULL
* @retval     NULL
*/
void Remote_ControlCom() {
		// 获取遥控器的控制数据指针
    Remote_RemoteControlTypeDef *control_data = Remote_GetControlDataPtr();
		Remote_RemoteDataTypeDef *data = Remote_GetRemoteDataPtr();
	
    control_data->pending = 1;// 标记遥控器控制命令正在处理中

    // 根据左侧开关的位置选择相应的控制模式
    switch (data->remote.s[0]) {
        case Remote_SWITCH_UP: {
            // 左侧开关向上时进入普通模式
            Remote_RemoteProcess();
            break;
        }
        case Remote_SWITCH_MIDDLE: {
            // 左侧开关中间时进入射击模式
            Remote_RemoteShooterModeSet();
            break;
        }
        case Remote_SWITCH_DOWN: {
            // 左侧开关向下时进入自动瞄准模式
//            Remote_KeyMouseProcess();
//            Remote_MouseShooterModeSet();
            break;
        }
        default:
            break;
    }

    control_data->pending = 0;// 任务处理完成，清除标记
}


/**
* @brief      Mouse shoot mode set
* @param      NULL
* @retval     NULL
*/
void Remote_MouseShooterModeSet() {
    Remote_RemoteDataTypeDef *data = Remote_GetRemoteDataPtr();
    Shoot_StatusTypeDef *shooter = Shooter_GetShooterControlPtr();

    // Prevent launching without opening the friction wheel
//    if ((shooter->shooter_mode != Shoot_REFEREE) || (fabs(Motor_ShootLeftMotor.encoder.speed) <= 30) || (fabs(Motor_ShootRightMotor.encoder.speed) <= 30)) {
//        Shooter_ChangeFeederMode(Feeder_FINISH);
//        return;
//    }
    if ((fabs(Motor_ShootLeftMotor.encoder.speed) <= 30) || (fabs(Motor_ShootRightMotor.encoder.speed) <= 30)) {
        Shooter_ChangeFeederMode(Feeder_FINISH);
        return;
    }

    static int count_mouse_L = 0;
    if (data->mouse.l == 1) {
        count_mouse_L++;
        if (count_mouse_L >= 50) {
            Shooter_ChangeFeederMode(Feeder_FAST_CONTINUE);
            count_mouse_L = 50;
        }
    }
    else {
        if (0 < count_mouse_L && count_mouse_L < 50) {
            Shooter_SingleShootReset();
            Shooter_ChangeFeederMode(Feeder_SINGLE);
        }
        else Shooter_ChangeFeederMode(Feeder_FINISH);
        count_mouse_L = 0;
    }
}


/**
* @brief      遥控器射击
* @param      NULL
* @retval     NULL
*/
void Remote_RemoteShooterModeSet() {
		
		Remote_RemoteDataTypeDef *data = Remote_GetRemoteDataPtr();
		Shoot_StatusTypeDef* shooter = Shooter_GetShooterControlPtr();

		// 根据右侧开关的位置选择射击模式
    switch (data->remote.s[1]) {
        case Remote_SWITCH_UP: {
            /*	右侧开关向上为停止射击模式	*/
            Shooter_ChangeShooterMode(Shoot_NULL);
            Shooter_ChangeFeederMode(Feeder_NULL);
            break;
        }
        case Remote_SWITCH_MIDDLE: {
            /*	右侧开关中间时进入准备射击模式	*/
						Remote_FeedStateJudge();
            Shooter_ChangeShooterMode(Shoot_FAST);
            Shooter_ChangeFeederMode(Feeder_READY);
            break;
        }
        case Remote_SWITCH_DOWN: {
            /*	右侧开关向下，进入单发射击模式	*/
            Shooter_ChangeShooterMode(Shoot_FAST);
            Shooter_ChangeFeederMode(Feeder_SINGLE);

            break;
        }
        default:
            break;
    }

		
		Chassis_Follow();
		
    GimbalPitch_GimbalPitchTypeDef *gimbalpitch = GimbalPitch_GetGimbalPitchPtr();
    GimbalYaw_GimbalYawTypeDef *gimbalyaw = GimbalYaw_GetGimbalYawPtr();
		gimbalpitch->output_state = 1;
		gimbalyaw->output_state = 1;
    Protocol_DataTypeDef *buscomm = Protocol_GetBusDataPtr();
    buscomm->yaw_ref += Gimbal_LimitYaw((float)data->remote.ch[2] * -Const_WHEELLEG_REMOTE_YAW_GAIN + (float)visionDataGet.yaw_angle.yaw_predict *0.01f*0.004f);
		GimbalYaw_SetYawRef(buscomm->yaw_ref);
    float pitch_ref;
    pitch_ref = (float)data->remote.ch[3] * REMOTE_PITCH_ANGLE_TO_REF+ (float)visionDataGet.pitch_angle.pitch_predict*0.01f*0.002f;
    GimbalPitch_SetPitchRef(Gimbal_LimitPitch(-pitch_ref));
		
}


/**
* @brief      遥控器控制流程
* @param      NULL
* @retval     NULL
*/
void Remote_RemoteProcess() {
    // 获取遥状态,数据指针
    Protocol_DataTypeDef *buscomm = Protocol_GetBusDataPtr();
    Remote_RemoteDataTypeDef *data = Remote_GetRemoteDataPtr();

    // 获取云台俯仰和偏航的控制结构体指针
    GimbalPitch_GimbalPitchTypeDef *gimbalpitch = GimbalPitch_GetGimbalPitchPtr();
    GimbalYaw_GimbalYawTypeDef *gimbalyaw = GimbalYaw_GetGimbalYawPtr();
    
    // 初始化云台俯仰和偏航的输出状态为0
    gimbalpitch->output_state = 0;
    gimbalyaw->output_state = 0;

    // 根据右侧开关的位置选择相应的控制模式
    switch (data->remote.s[1]) {
        case Remote_SWITCH_UP: {
            // 右侧开关向上时云台和底盘都不输出
            gimbalpitch->output_state = 0;
            gimbalyaw->output_state = 0;
            Chassis_SetChassisMode(Chassis_NULL);			//设置底盘模式为下电
						Chassis_SetChassisRef(NULL,NULL,NULL);		//底盘速度设置为0
					
						Shooter_ChangeShooterMode(Shoot_NULL);		//云台摩擦轮下电
            break;
        }
        case Remote_SWITCH_MIDDLE: {
            // 右侧开关中间时云台和底盘跟随遥控器控制
            gimbalpitch->output_state = 1;
            gimbalyaw->output_state = 1;
						Chassis_Follow();
//            Chassis_SetChassisMode(Chassis_FOLLOW);
//            // 设置底盘的参考值（前后、左右移动和偏航角度）
//            float deg = Chassis_ResetYawAngle(Motor_YawMotor.encoder.limited_angle,
//																							CHASSIS_YAW_ANGLE_OFFSET);
//						Chassis_SetChassisRef((float)data->remote.ch[1], (float)data->remote.ch[0], deg);
////						Chassis_SetChassisRef((float)data->remote.ch[1], (float)data->remote.ch[0], 
//																						(float)data->remote.ch[2] * 0.1);//yaw轴电机掉线用这个
            break;
        }
        case Remote_SWITCH_DOWN: {
            // 右侧开关向下时进入小陀螺模式
            gimbalpitch->output_state = 1;
            gimbalyaw->output_state = 1;
            Chassis_SetChassisYawAngle(Motor_YawMotor.encoder.limited_angle, CHASSIS_YAW_ANGLE_OFFSET);
            Chassis_SetChassisMode(Chassis_XTL);
            Chassis_SetChassisRef((float)data->remote.ch[1], (float)data->remote.ch[0], CHASSIS_XTL_WZ);
            break;
        }
        default:
            break;
    }
    
    // 计算并设置云台的偏航参考值，如果云台处于下电状态则不更改其期待值
		if (gimbalyaw->output_state != 0)
		{
			buscomm->yaw_ref += Gimbal_LimitYaw((float)data->remote.ch[2] * -Const_WHEELLEG_REMOTE_YAW_GAIN 
                                        + (float)visionDataGet.yaw_angle.yaw_predict * 0.01f * 0.004f);
			GimbalYaw_SetYawRef(buscomm->yaw_ref);
		}

    
    // 计算并设置云台的俯仰参考值
		if (gimbalpitch->output_state != 0)
		{
			float pitch_ref;
			pitch_ref = (float)data->remote.ch[3] * REMOTE_PITCH_ANGLE_TO_REF 
									+ (float)visionDataGet.pitch_angle.pitch_predict * 0.01f * 0.002f;
			GimbalPitch_SetPitchRef(Gimbal_LimitPitch(-pitch_ref));
		}
}

/**
* @brief      KeyMouse control process
* @param      NULL
* @retval     NULL
*/
void Remote_KeyMouseProcess() { 
    Remote_RemoteDataTypeDef *data = Remote_GetRemoteDataPtr();
    Remote_RemoteControlTypeDef *control_data = Remote_GetControlDataPtr();
    Shoot_StatusTypeDef *shooter = Shooter_GetShooterControlPtr();
    GimbalPitch_GimbalPitchTypeDef *gimbal = GimbalPitch_GetGimbalPitchPtr();
    Protocol_DataTypeDef *buscomm = Protocol_GetBusDataPtr();
    
	
		//chassis control
		float chassis_vx;
		float chassis_vy;
		
		if(data->key.w == 1)
		{
			chassis_vx = 200.0f;
		}	
		else if(data->key.s == 1)
		{
			chassis_vx = -200.0f;
		}
		else
		{
			chassis_vx = 0.0f;
		}
		
		if(data->key.a == 1)
		{
			chassis_vy = -200.0f;
		}
		else if(data->key.d == 1)
		{
			chassis_vy = 200.0f;
		}
		else
		{
			chassis_vy = 0.0f;
		}
		
		if(data->key.shift == 1)
		{
		  Chassis_SetChassisYawAngle(Motor_YawMotor.encoder.limited_angle,CHASSIS_YAW_ANGLE_OFFSET);
		  Chassis_SetChassisMode(Chassis_XTL);
		  Chassis_SetChassisRef(chassis_vx  , chassis_vy , CHASSIS_XTL_WZ);
		}
		else if(data->key.shift == 0)
		{
			Chassis_SetChassisMode(Chassis_FOLLOW);
			Chassis_SetChassisRef(chassis_vx  , chassis_vy , (float)(Motor_YawMotor.encoder.limited_angle - CHASSIS_YAW_ANGLE_OFFSET));	
		}

		if(data->key.q == 1)
		{
			Servo_SetServoAngle(&Servo_ammoContainerCapServo, 90);
		}
		else if(data->key.q == 0)
		{
			Servo_SetServoAngle(&Servo_ammoContainerCapServo, 0);
		}
	
		
		//autoaim control
		float autoaim_yaw;
		float autoaim_pitch;
		if(data->mouse.r == 1)
		{
			autoaim_yaw = (float)visionDataGet.yaw_angle.yaw_predict *0.01f*0.004f;
			autoaim_pitch = (float)visionDataGet.pitch_angle.pitch_predict*0.01f*0.002f;
		}
		else if(data->mouse.r == 0)
		{
			autoaim_yaw = 0.0f;
			autoaim_pitch = 0.0f;
		}
		
		
		//gimbal control
    GimbalPitch_GimbalPitchTypeDef *gimbalpitch = GimbalPitch_GetGimbalPitchPtr();
    GimbalYaw_GimbalYawTypeDef *gimbalyaw = GimbalYaw_GetGimbalYawPtr();
		gimbalpitch->output_state = 1;
		gimbalyaw->output_state = 1;
    buscomm->yaw_ref += Gimbal_LimitYaw((float)data->mouse.x * -MOUSE_YAW_ANGLE_TO_FACT + autoaim_yaw);
		GimbalYaw_SetYawRef(buscomm->yaw_ref);
    float pitch_ref;
    pitch_ref = ((float)data->mouse.y * -MOUSE_PITCH_ANGLE_TO_FACT - autoaim_pitch);
    GimbalPitch_SetPitchRef(Gimbal_LimitPitch(-pitch_ref));

		
		//shoot control(fric)
    if (data->key.f == 1)      
        Shooter_ChangeShooterMode(Shoot_FAST);
    if (data->key.g == 1)      
        Shooter_ChangeShooterMode(Shoot_NULL);

}

/**
 * @brief 控制底盘进入跟随模式，并根据遥控器输入设置底盘的运动参考值。
 * 
 * 本函数通过获取遥控器的输入数据，计算偏航角度并设置底盘的运动参考值， 
 * 使底盘按照遥控器的指令进行前后、左右移动以及调整偏航角度。
 * 
 * @note 偏航角度的计算时会考虑舵机的当前角度以及预定的偏航角度补偿值。
 * @note 如果偏航轴电机掉线，可以使用遥控器的第三通道作为替代的偏航角度参考值（此部分代码已被注释掉）。
 */
void Chassis_Follow()
{
	    Remote_RemoteDataTypeDef *data = Remote_GetRemoteDataPtr();
	
			Chassis_SetChassisMode(Chassis_FOLLOW);
			// 设置底盘的参考值（前后、左右移动和偏航角度）
			float deg = Chassis_ResetYawAngle(Motor_YawMotor.encoder.limited_angle,
																				CHASSIS_YAW_ANGLE_OFFSET);
			Chassis_SetChassisRef((float)data->remote.ch[1], (float)data->remote.ch[0], deg);
//			Chassis_SetChassisRef((float)data->remote.ch[1], (float)data->remote.ch[0], 
//																				(float)data->remote.ch[2] * 0.1);//yaw轴电机掉线用这个
}


/**
* @brief      供弹状态判断
* @param      NULL
* @retval     NULL
*/
void Remote_FeedStateJudge()
{
		Remote_RemoteDataTypeDef *data = Remote_GetRemoteDataPtr();
		Shoot_StatusTypeDef* shooter = Shooter_GetShooterControlPtr();

		if(data->remote.ch[4] == 0)
		{
				shooter->feeder_state = Feeder_Nomal;
		}
		else if(data->remote.ch[4] > 0)
		{
				shooter->feeder_state = Feeder_Back;
		}
		else if(data->remote.ch[4] < 0)
		{
				shooter->feeder_state = Feeder_Add;
		}
}
