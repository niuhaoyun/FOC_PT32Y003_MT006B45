
/**
  ******************************************************************************
  * @file    Project:bldc driver
  * @author  应用开发团队
  * @version V1.0.0
  * @date    2021/12/28
  * @brief   Main 主函数
  *******************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "PT32Y003x.h"
#include "PT32xx_FocLib.h"
#include "PT_Bldc_AppConfig.h"
#include "PTBldc_HwConfig.h"
#include "motoBrd_RamMap.h"
#include "PT32Y003x_MotoBsp.h"
#include "PTMC_MotoParam.h"
#include "UserApp_FaultProc.h"
#ifdef UART_USEAS_OSCROPE
#include "uart_Protocal.h"
#endif

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
//用户配置参数定义--参数保存到FLASH
MOTOR_USERCFG_PARM_T	motorParm;
//定义一个电机控制实例
MOTO_INSTANCE			mMainMoto;

S_FUNC_CTRL				mSfunc_cfg;

/* Private define ------------------------------------------------------------*/
uint32_t					timeTick_Base2ms;
volatile					uint8_t		timeTick2ms_Flag;
/* Private define ------------------------------------------------------------*/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
UserApp_MsgCollect	mUserApp_CtrlMsg;
/**************************************************************************************************
*Function:		mMotoBrd_ParamInit
*Description:	设置电机运行缺省参数
*Input:		    无
*Return:		无
*Others:
**************************************************************************************************/
/*************************************************************************************************/
void mMotoBrd_SetDefParam(void)
{
/******************************************************************************************************/
/******************************************************************************************************/
	motorParm.mMotoCfg.PkgFlash_Ctrl = 0;
	motorParm.mMotoCfg.PkgFlash_Crc = 0;
/******************************************************************************************************/
	motorParm.mMotoCfg.noPolesPairs = MOTOR_POLES;
	motorParm.mMotoCfg.Min_MotoSpeed = CLOSELOOP_MIN_eRPM_SPEED;
	motorParm.mMotoCfg.Max_MotoSpeed = CLOSELOOP_MAX_eRPM_SPEED;
/******************************************************************************************************/
/******************************************************************************************************/
/******************************************************************************************************/
/******************************************************************************************************/
/**PC软件设置参数，不影响控制板参数运行，用于读取保存的参数(默认值)************************************/
/******************************************************************************************************/
/******************************************************************************************************/
	motorParm.mMotoCfg.moto_Rs = MOTOSET_RS;
	motorParm.mMotoCfg.moto_Ls = MOTOSET_LS;
	motorParm.mMotoCfg.Norm_wDt = MOTOSET_wDT;
//	motorParm.mMotoCfg.Ld_Coef = MOTOSET_LD;
//	motorParm.mMotoCfg.Lq_Coef = MOTOSET_LQ;
//	motorParm.mMotoCfg.LqLd_diff = MOTOSET_LQ - MOTOSET_LD;
	motorParm.mMotoCfg.flux_linkage = MOTOSET_FLUX;
/******************************************************************************************************/
/******************************************************************************************************/
/******************************************************************************************************/
/******************************************************************************************************/
/******************************************************************************************************/
/******************************************************************************************************/
	motorParm.mMotoCfg.curSample_TripPos = PWM_ADC_TRIPPOS;
//	motorParm.mMotoCfg.SpPw_PiCalc_Interval = TP_PICALC_INTERVAL;
    motorParm.mMotoCfg.PiCalcInc_Interval = TPINC_PICALC_INTERVAL;  // 加速
	motorParm.mMotoCfg.PiCalcDec_Interval = TPDEC_PICALC_INTERVAL;  // 减速
/******************************************************************************************************/
//定义FOC计算函数的调用次数，相对于PWM周期的分频数
	motorParm.mMotoCfg.BreakStop_SetStep = 1;								//刹车步长，控制刹车电流,值越大，刹车电流峰值越小，时间越长
	motorParm.mMotoCfg.bMotoBemf_LmtMin = WKESTALL_OFFSET;
	motorParm.mMotoCfg.bMotoBemf_LmtMax = 1200;
/******************************************************************************************************/
/******************************************************************************************************/
	motorParm.mMotoCfg.pidIq_OutMax = 29800;
	motorParm.mMotoCfg.pidIq_OutMin = 1500;
//速度环    -- PI系数
	motorParm.mMotoCfg.pidSpeed_hDefKpGain = SPEEDCNTR_PTERM_MIN;
	motorParm.mMotoCfg.pidSpeed_hDefKiGain = SPEEDCNTR_ITERM;
	motorParm.mMotoCfg.pidSpeed_OutMin = OPENLOOP_STARTUP_IREF;
	motorParm.mMotoCfg.mPreChg_TimeLimit = PWM_CHARGE_TIME;
	motorParm.mMotoCfg.mBreakStop_TLimit = BREAK_STOP_TLIMIT;
/******************************************************************************************************/
/******************************************************************************************************/
//	motorParm.mMotoCfg.IdRefComp.kCoef = IDREF_COMP_COMCOEF;
//	motorParm.mMotoCfg.IdRefComp.x1 = (int16_t)IDREF_COMP_INMMAX;
//	motorParm.mMotoCfg.IdRefComp.y1 = (int16_t)IDREF_COMP_OUTMMAX;
/******************************************************************************************************/
	motorParm.mMotoCfg.GammaComp.kCoef = GAMMA_ANGLE_COMCOEF;
	motorParm.mMotoCfg.GammaComp.x1 = (int16_t)GAMMA_COMP_INMIN;
	motorParm.mMotoCfg.GammaComp.y1 = (int16_t)GAMMA_COMP_OUTMIN;
/******************************************************************************************************/
	motorParm.mMotoCfg.Filt_Comp.kCoef = SPFILT_ANGLE_COMCOEF;
	motorParm.mMotoCfg.Filt_Comp.x1 = (int16_t)SPFILT_COMP_INMIN;
	motorParm.mMotoCfg.Filt_Comp.y1 = (int16_t)SPFILT_COMP_OUTMIN;
/******************************************************************************************************/
	motorParm.mMotoCfg.EAOFFSET_Comp.kCoef = EANGLE_COMP_COEF;
	motorParm.mMotoCfg.EAOFFSET_Comp.x1 = (int16_t)EANGLE_COMP_INMIN;
	motorParm.mMotoCfg.EAOFFSET_Comp.y1 = (int16_t)EANGLE_COMP_OUTMIN;
/******************************************************************************************************/
	motorParm.mMotoCfg.SPEEDPi_Comp.kCoef = SEEPPPI_COMP_COEF;
	motorParm.mMotoCfg.SPEEDPi_Comp.x1 = (int16_t)SEEPPPI_COMP_INMIN;
	motorParm.mMotoCfg.SPEEDPi_Comp.y1 = (int16_t)SEEPPPI_COMP_OUTMIN;
/******************************************************************************************************/
	motorParm.mMotoCfg.wSpStall_Coef = WSPSTALL_COEF;
	motorParm.mMotoCfg.wKeStall_Coef = WKESTALL_COEF;
/******************************************************************************************************/
/******************************************************************************************************/
/**电机运行参数****************************************************************************************/
/******************************************************************************************************/
	motorParm.mMotoCfg.Vadc_Vbus_Ratio = VADC_VBUS_Q15VAL;
	motorParm.mMotoCfg.iCurrent_MaxIa = IBUS_MAX_LIMIT_ADCVAL;				//相电流峰值限制阈值 -- ADC转换值
/******************************************************************************************************/
/**电机开环启动参数************************************************************************************/
/******************************************************************************************************/
//设置开环运行启动速度，及结束速度，加速时间 (如果使用PC软件，可以由PC下载启动参数)
	motorParm.mMotoCfg.bMotoSFStart_eRpm = 60;
	motorParm.mMotoCfg.bMotoNFStart_eRpm = -700;
/******************************************************************************************************/
	motorParm.mMotoCfg.PllSpAngle_Com = 0;
/******************************************************************************************************/
/******************************************************************************************************/
/******************************************************************************************************/
//高频注入参数 -- 变电感法，非真正高频注入(仅仅在转子静止启动是使用)
/******************************************************************************************************/
	motorParm.mMotoCfg.Hfi_InsVol = INSVOL_INITPOS_DECT;
	motorParm.mMotoCfg.Hfi_InsPeriod = 4999;
	motorParm.mMotoCfg.bMotoHFI_slRun_Qref = OPENLOOP_STARTUP_IREF;			//开环启动初始Iq值(开环启动电压)
	motorParm.mMotoCfg.bMotoHFI_slRun_Dref = IDREF_COMP_OUTMIN;					//开环启动初始Id值(开环启动电压)
	motorParm.mMotoCfg.eAngle_TestOut = 0;
	motorParm.mMotoCfg.bMotoHFIAngle_comp = 16384;
	motorParm.mMotoCfg.bMotoIF_TimeLimit = 30;
	motorParm.mMotoCfg.bMotoLS_TimeLimit = 30;
/******************************************************************************************************/
/**过流过压/堵转检测参数*******************************************************************************/
/******************************************************************************************************/
	motorParm.mMotoCfg.bMoto_ReStartUp_Interval = 100;			// 1.0秒启动间隔
	motorParm.mMotoCfg.ovCSoft_TLimit = 30;                     // 堵转延时时间
	motorParm.mMotoCfg.phaseLack_iLimit = IPHRASE_FAULT_LIMIT;				//不接电机(三相都异常),缺相检测 -- ADC转换值
}
/*************************************************************************************************/
/*************************************************************************************************/
void	mMotoBrd_ParamInit(void)
{
/******************************************************************************************************/
/******************************************************************************************************/
	float	ff;
/******************************************************************************************************/
	mMainMoto.mPwmOutMode.Pwm_PeriodSet = ADVANCE_TIM_PERIOD-1;
	mMainMoto.mPwmOutMode.Pwm_DtSet = ADVANCE_TIM_DeadTime;
	mMainMoto.InterBuff.speedRef_FromRem = 0;
	mMainMoto.InterBuff.runPwmScale = FOC_TIME_SCALE;
/******************************************************************************************************/
	motorParm.mMotoCfg.iPhrase_NormCoef = (int16_t)((CURR_HW_SCALE * 4096 / MOTOR_IMAX) + 0.5f) * 1024;
	motorParm.mMotoCfg.vPhrase_NormCoef = 4096 / MOTOR_VMAX / 1.732f;
/******************************************************************************************************/
	mMainMoto.qdPowerFilt.Filt_Acc = 0;
	mMainMoto.qdPowerFilt.Filt_out = 0;
/******************************************************************************************************/
//	mSfunc_cfg.j_coef = SFUNC_DELTA_J_COEF;
//	mSfunc_cfg.g_TCCoef = SFUNC_TCNTSC_COEF;
//	mSfunc_cfg.j_acc = 0;
//	Set_SFunc_MaxStep(&mSfunc_cfg,CLOSELOOP_MIN_eRPM_SPEED,CLOSELOOP_MAX_eRPM_SPEED);
/******************************************************************************************************/
/**PC软件设置参数，不影响控制板参数运行，用于读取保存的参数(默认值)************************************/
/******************************************************************************************************/
	motorParm.mMotoCfg.piAnaPll_hDefKpGain	= MOTOR_PLL_KP;//Q15(0.0915);
	motorParm.mMotoCfg.piAnaPll_hDefKiGain	= MOTOR_PLL_KI;//Q15(0.0055);
	mMainMoto.piThetaPll.hLowerOutputLimit = -32768;
	mMainMoto.piThetaPll.hUpperOutputLimit = 32767;
	mMainMoto.piThetaPll.hErrLimit = 10922;
	mMainMoto.piThetaPll.KGainScale = 15;
	mMainMoto.flux_observer.PllAngle_Comp = (0.00012 * 1092.26667f) * 16384;
/******************************************************************************************************/
	mMainMoto.flux_observer.vAlpaBeta_Coef = 24 * motorParm.mMotoCfg.vPhrase_NormCoef;
	mMainMoto.flux_observer.wSpToAngleCoef = (1024 * 60) / FOC_SAMPLE_INTERVAL / 65536;		//14161 = 1024 *  60 / (0.0000662 * 65536)
/******************************************************************************************************/
	mMainMoto.flux_observer.gamma_half = GAMMA_COMP_OUTMIN;
	mMainMoto.flux_observer.PllAngle_Offset = EANGLE_COMP_OUTMIN;
	mMainMoto.flux_observer.speed_filt_coef = SPFILT_COMP_OUTMIN;
/******************************************************************************************************/
	motorParm.mMotoCfg.DeadTmr_ComValue = ((int32_t)MCU_FREQ_MHZ*DEAD_TIME_NS)/(1000);
	motorParm.mMotoCfg.pidSpeed_OutMax = FULLRUN_CURRENT_LIMIT;
/******************************************************************************************************/
	motorParm.mMotoCfg.IdRefComp.kCoef = IDREF_COMP_COMCOEF;
	motorParm.mMotoCfg.IdRefComp.x1 = (int16_t)IDREF_COMP_INMMAX;
	motorParm.mMotoCfg.IdRefComp.y1 = (int16_t)IDREF_COMP_OUTMMAX;
/******************************************************************************************************/
	motorParm.mMotoCfg.FaultDect_VUpLimit = VBUS_UP_LIMIT_ADCVAL;		//Vbus上限保护
	motorParm.mMotoCfg.FaultDect_VDnimit = VBUS_DN_LIMIT_ADCVAL;			//Vbus下限保护
/******************************************************************************************************/
	mMainMoto.pidId.KGainScale = 0;
	ff = D_PI_PTERM_F;
	while(ff < 16384.0f)
	{
		ff = ff*2.0f;
		mMainMoto.pidId.KGainScale++;
		if(mMainMoto.pidId.KGainScale >= 15)	break;
	}
//电流环-ID -- PI系数
	motorParm.mMotoCfg.pidQ_hDefKpGain	= (int16_t)ff;
	ff = QD_PI_ITERM_F;
	ff *= (int32_t)(1<<mMainMoto.pidId.KGainScale);
	motorParm.mMotoCfg.pidQ_hDefKiGain	= (int16_t)ff;
    

	ff = Q_PI_PTERM_F;
	mMainMoto.pidIq.KGainScale = 0;
	while(ff < 16384.0f)
	{
		ff = ff*2.0f;
		mMainMoto.pidIq.KGainScale++;
		if(mMainMoto.pidIq.KGainScale >= 15)	break;
	}
//电流环-IQ -- PI系数
	motorParm.mMotoCfg.pidD_hDefKpGain	= (int16_t)ff;
	ff = QD_PI_ITERM_F;
	ff *= (int32_t)(1<<mMainMoto.pidIq.KGainScale);
	motorParm.mMotoCfg.pidD_hDefKiGain	= (int16_t)ff;

	mMainMoto.pidId.hUpperOutputLimit = 29500;
	mMainMoto.pidId.hLowerOutputLimit = -29500;
	mMainMoto.pidIq.hErrLimit = 3000;
	mMainMoto.pidId.hErrLimit = 3000;
	mMainMoto.pidSpeed.hErrLimit = 3000;
/******************************************************************************************************/
/******************************************************************************************************/
  mMainMoto.pidPowerLp.wIntegralTerm = 0;        /**< integral term */
	mMainMoto.pidPowerLp.hError = 0;
	mMainMoto.pidPowerLp.hErrLimit = 1000;
  mMainMoto.pidPowerLp.hKpGain = Q15(0.7422);              /**< @f$K_{pg}@f$ gain used by PID component */
  mMainMoto.pidPowerLp.hKiGain = Q15(0.00030);              /**< @f$K_{ig}@f$ gain used by PID component */
	mMainMoto.pidPowerLp.KGainScale = 15;
	mMainMoto.pidPowerLp.hUpperOutputLimit = FULLRUN_CURRENT_LIMIT;
	mMainMoto.pidPowerLp.hLowerOutputLimit = OPENLOOP_STARTUP_IREF;
/******************************************************************************************************/
/******************************************************************************************************/
//高频注入参数 -- 变电感法，非真正高频注入(仅仅在转子静止启动时使用)
/******************************************************************************************************/
	mMainMoto.hsaEstim.iPlusInst_Num = INSANG_INITPOS_DECT;
/******************************************************************************************************/
/**过流过压/堵转检测参数*******************************************************************************/
/******************************************************************************************************/
#ifdef FULLRUN_SWITH_TO_POWERMODE
	motorParm.mMotoCfg.PwrSp_Switch_SpSet = SPEEDTOPOWERMODE_SPEED_HOLD * MOTOR_POLES;
	mMainMoto.InterBuff.powerRef_Calculate = POWERMODE_POWER_REF;
#endif
/******************************************************************************************************/
/**其它参数********************************************************************************************/
/******************************************************************************************************/
	mMainMoto.runTime_Monitor.vbus_AccReg = 0;
	mMainMoto.runTime_Monitor.motoPwrOn_Tick = 0;
/******************************************************************************************************/
/******************************************************************************************************/
/******************************************************************************************************/
/**运行选项********************************************************************************************/
/******************************************************************************************************/
	motorParm.mMotoCfg.bRunTimeStat_Enable = 0;						//禁止所有的故障检测
	motorParm.mMotoCfg.bRunTimeStat_Enable |= MC_FAULT_VSTALL;		//基于转速误差堵转检测故障使能	
	motorParm.mMotoCfg.bRunTimeStat_Enable |= MC_FAULT_VERRSTALL;	//基于转速堵异常转检测故障使能		
	motorParm.mMotoCfg.bRunTimeStat_Enable |= MC_FAULT_BSTALL;		//反电动势堵转检测故障使能
	motorParm.mMotoCfg.bRunTimeStat_Enable |= MC_FAULT_PHLACK;			//过压欠压保护使能
	motorParm.mMotoCfg.bRunTimeStat_Enable |= MC_FAULT_OV;					//过压保护使能
	motorParm.mMotoCfg.bRunTimeStat_Enable |= MC_FAULT_UV;					//欠压保护使能
	motorParm.mMotoCfg.bRunTimeStat_Enable |= MC_FAULT_IV;					//软件电流检测异常使能
	motorParm.mMotoCfg.bRunTimeStat_Enable |= MC_FAULT_HWIV;				//软件电流检测异常使能
	
//	motorParm.mMotoCfg.bRunTimeStat_Enable |= MC_STARTUPDETECT_EN;	//启动进入顺逆风检测测试模式

	motorParm.mMotoCfg.bRunTimeStat_Enable |= MC_STARTUPALLIGN_EN;		//使能预定位
	motorParm.mMotoCfg.bRunTimeStat_Enable |= MC_SHUNFENDECT_EN;							//使能顺风启动
	motorParm.mMotoCfg.bRunTimeStat_Enable |= MC_NIFENGDECT_EN;							//使能逆风启动
	motorParm.mMotoCfg.bRunTimeStat_Enable |= MC_FULT_RESTARTM1_EN;					//堵转自动重启
	motorParm.mMotoCfg.bRunTimeStat_Enable |= MC_FULT_AUTO_RESTART_EN;				//堵转自动重启
	
	motorParm.mMotoRunCfg.InterRunTimeCtrl = 0;
	motorParm.mMotoCfg.bMoto_StartUp_Cfg = 0x0000;					//开环运行测试模式
//	motorParm.mMotoCfg.bMoto_StartUp_Cfg |= 0x1000;				//低速闭环测试
	motorParm.mMotoRunCfg.InterRunTimeCtrl |= 0x0200;				//低速启动
//	motorParm.mMotoRunCfg.InterRunTimeCtrl |= 0x0100;			//估算角度--测试模式
//	motorParm.mMotoRunCfg.InterRunTimeCtrl |= 0x0400;			//低速启动--测试模式
}
/*************************************************************************************************/
/*************************************************************************************************/
#ifdef UART_USEAS_OSCROPE
#ifdef UART_USEFOR_DEBUG
void	UartOscrope_SetDefault(void)
{
	
}
#else
void	UartOscrope_SetDefault(void)
{
	FocLibScrope_InitBuffer();
//	FocLibScrope_SetChannelSource(0,(uint32_t)&(mMainMoto.mCurrent.Ia),0);
//	FocLibScrope_SetChannelSource(1,(uint32_t)&(mMainMoto.mCurrent.Ib),0);
//	FocLibScrope_SetChannelSource(2,(uint32_t)&(mMainMoto.mCurrent.Ic),0);
	FocLibScrope_SetChannelSource(0,(uint32_t)&(mMainMoto.InterBuff.speedRef_Slow),0);

//	FocLibScrope_SetChannelSource(0,(uint32_t)&(mMainMoto.hsaEstim.deltahsInter.Iq),0);
//	FocLibScrope_SetChannelSource(1,(uint32_t)&(mMainMoto.hsaEstim.deltahsInter.Id),0);
//	FocLibScrope_SetChannelSource(0,(uint32_t)&(mMainMoto.Ialphabeta.Ialpha),0);
//	FocLibScrope_SetChannelSource(1,(uint32_t)&(mMainMoto.Ialphabeta.Ibeta),0);
//	FocLibScrope_SetChannelSource(0,(uint32_t)&(mMainMoto.valphabeta.Ialpha),0);
//	FocLibScrope_SetChannelSource(1,(uint32_t)&(mMainMoto.valphabeta.Ibeta),0);

//		FocLibScrope_SetChannelSource(0,(uint32_t)&(mMainMoto.flux_observer.iAlpha_norm),0);
//		FocLibScrope_SetChannelSource(1,(uint32_t)&(mMainMoto.flux_observer.iBeta_norm),0);
//		FocLibScrope_SetChannelSource(2,(uint32_t)&(mMainMoto.Moto_MsgInfo.flux_Pll_Speed_Filt),0);

//	FocLibScrope_SetChannelSource(1,(uint32_t)&(mMainMoto.InterBuff.pInParam.Prase_Vu),0);
//	FocLibScrope_SetChannelSource(2,(uint32_t)&(mMainMoto.flux_observer.Pll_Speed_FiltD16),0);
//	FocLibScrope_SetChannelSource(2,(uint32_t)&(mMainMoto.flux_observer.flux_Pll_Speed),0);
//	FocLibScrope_SetChannelSource(0,(uint32_t)&(mMainMoto.Moto_MsgInfo.flux_Pll_Speed_Filt),0);
//	FocLibScrope_SetChannelSource(1,(uint32_t)&(mMainMoto.flux_observer.flux_Pll_qRho),0);
//	FocLibScrope_SetChannelSource(0,(uint32_t)&(mMainMoto.flux_observer.rs_mul_iAlpha),0);
//	FocLibScrope_SetChannelSource(1,(uint32_t)&(mMainMoto.flux_observer.rs_mul_iBeta),0);
//	FocLibScrope_SetChannelSource(0,(uint32_t)&(mMainMoto.flux_observer.fluxSta_Alpha),0);
//	FocLibScrope_SetChannelSource(1,(uint32_t)&(mMainMoto.flux_observer.fluxSta_Beta),0);
//	FocLibScrope_SetChannelSource(0,(uint32_t)&(mMainMoto.flux_observer.ls_mul_iAlpha),0);
//	FocLibScrope_SetChannelSource(1,(uint32_t)&(mMainMoto.flux_observer.ls_mul_iBeta),0);
//	FocLibScrope_SetChannelSource(0,(uint32_t)&(mMainMoto.Iqd.Iq),0);
//	FocLibScrope_SetChannelSource(1,(uint32_t)&(mMainMoto.Iqd.Id),0);
////	FocLibScrope_SetChannelSource(1,(uint32_t)&(mMainMoto.flux_observer.fluxEst_Angle),0);
//	FocLibScrope_SetChannelSource(0,(uint32_t)&(mMainMoto.Vqd.Vd),0);
	FocLibScrope_SetChannelSource(1,(uint32_t)&(mMainMoto.IqdRef.Iq),0);
	FocLibScrope_SetChannelSource(2,(uint32_t)&(mMainMoto.flux_observer.flux_Pll_qRho),0);
//	FocLibScrope_SetChannelSource(2,(uint32_t)&(mMainMoto.qdPowerFilt.Filt_out),0);
//	FocLibScrope_SetChannelSource(2,(uint32_t)&(mMainMoto.IqdRef.Id),0);
//	FocLibScrope_SetChannelSource(0,(uint32_t)&(mMainMoto.flux_observer.alPhy_cos),0);
//	FocLibScrope_SetChannelSource(1,(uint32_t)&(mMainMoto.flux_observer.bePhy_sin),0);
//	FocLibScrope_SetChannelSource(2,(uint32_t)&(mMainMoto.eAngleOut),0);
	
	FocLibScrope_SetDataSource(0,(uint32_t)&(mMainMoto.InterBuff.pInParam.Prase_Vu),0);
	FocLibScrope_SetDataSource(1,(uint32_t)&(mMainMoto.flux_observer.Pll_Speed_FiltD16),0);
	FocLibScrope_SetDataSource(2,(uint32_t)&(mMainMoto.runTime_Monitor.Iab_RmsFilt),0);
//	FocLibScrope_SetDataSource(3,(uint32_t)&(mMainMoto.Iqd.Iq),0);
//	FocLibScrope_SetDataSource(4,(uint32_t)&(mMainMoto.Iqd.Id),0);
	FocLibScrope_SetDataSource(5,(uint32_t)&(mMainMoto.IqdRef.Iq),0);
	FocLibScrope_SetDataSource(6,(uint32_t)&(mMainMoto.Vqd.Vq),0);
	FocLibScrope_SetDataSource(7,(uint32_t)&(mMainMoto.Vqd.Vd),0);
	FocLibScrope_SetDataSource(3,(uint32_t)&(mMainMoto.flux_observer.rs_mul_iAlpha),0);
	FocLibScrope_SetDataSource(4,(uint32_t)&(mMainMoto.flux_observer.rs_mul_iBeta),0);
		
	
//	FocLibScrope_SetDataSource(3,(uint32_t)&(mMainMoto.flux_observer.fluxSta_Alpha),0);
//	FocLibScrope_SetDataSource(3,(uint32_t)&(mMainMoto.flux_observer.fluxSta_Beta),0);	
	FocLibScrope_SetDataSource(13,(uint32_t)&(mMainMoto.qdPowerFilt.Filt_out),0);
	FocLibScrope_SetDataSource(14,(uint32_t)&(mMainMoto.flux_observer.Pll_Speed_FiltD16),0);
	FocLibScrope_SetDataSource(15,(uint32_t)&(mMainMoto.Moto_MsgInfo.Vbus_Voltage),0);
}
#endif
#endif
/*************************************************************************************************/
/*************************************************************************************************/
void	mMotoBrd_RamInit(void)
{
	mMainMoto.motoState_now = MS_IDEL;
	mMainMoto.motoState_set = MS_IDEL;
	mMotoBrd_ParamInit();
	PtLib_MotoManager_Init(&mMainMoto);
}
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/**************************************************************************************************
*Function:		mMotoLib_CbFunc_Init
*Description:	设置电机库回调函数
*  PtLib_Moto_SetReadCurrentCb:  设置对应电机的2路相电流采样回调函数
*  PtLib_Moto_SetSeedRef_CB:     设置 速度闭环运行时的参考速度及停机速度参考（速度加减速控制/设置运行速度）
*  PtLib_Moto_SetReadCurrentCb:  PWM输出更新函数
**************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
void	mMotoLib_CbFunc_Init(void)
{
	PtLib_Moto_SetReadCurrentCb(&mMainMoto,&ReadAdcCur_RawData);	//硬件采样回调
	PtLib_Moto_SetSeedRef_CB(&mMainMoto,&eSpeedCloseLoop_SetReference,&eSpeedToStop_SetReference);	//速度设置
	PtLib_SetClp_SlowRun_CB(&mMainMoto,&MotoSlow_CloseLoop_CallBack);
	PtLib_ErrProcess_Callback(&mMainMoto,&MotoSlow_ErrorPost_CallBack);
	PtLib_SetStopEvent_CB(&mMainMoto,&Moto_StopEvent_CallBack);
	PtLib_SetStartEvent_CB(&mMainMoto,&Moto_StartEvent_CallBack);
}
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
