/******************************************************************************
 * PTMC_FocPwm.h
*****************************************************************************/
#ifndef __MOTOR_PWM_H__
#define __MOTOR_PWM_H__
#include "motoTypedef.h"
void PWM_UVW_ALLOff(void);
void Pwm_UVW_HOffLOut(int16_t i16DutyU,int16_t i16DutyV,int16_t i16DutyW);
//void PWMSetUVWDuty(int16_t i16DutyU,int16_t i16DutyV,int16_t i16DutyW);
void PWMSetUVWDuty(int16_t i16DutyU,int16_t i16DutyV,int16_t i16DutyW,uint16_t period);
void	Enable_BKI_Protected(void);
void	Disable_BKI_Protected(void);
#endif //__MOTOR_PWM_H__
/*** (C) COPYRIGHT 2022 TM. ***/
