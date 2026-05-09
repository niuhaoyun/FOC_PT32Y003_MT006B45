


#ifndef _MOTOBRD_TYPEDEF_HEADER_
#define	_MOTOBRD_TYPEDEF_HEADER_

//#define		MC_ASSIST_MODE_ENABLE	


#define	FALSE		0
#define	TRUE		1
#include "stdint.h"
#include "stdbool.h"
#include "string.h"

//#ifdef PTLIB_VER2_1
//typedef enum {FALSE = 0, TRUE = !FALSE} bool;
//#endif
#define Q15(Float_Value)	\
        ((Float_Value < 0.0) ? (int)(32768 * (Float_Value) - 0.5) \
        : (int)(32767 * (Float_Value) + 0.5))
#define Q12(Float_Value)	\
        ((Float_Value < 0.0) ? (int)(4096 * (Float_Value) - 0.5) \
        : (int)(4096 * (Float_Value) + 0.5))

#define	divSQRT_3	Q15((double)(0.5773315))
//#define	SQRT_3		Q15((double)(0.8660254))
#define	SQRT_3		28378	
#define LOG2(x) \
  ((x) == 65535 ? 16 : \
   ((x) == 2*2*2*2*2*2*2*2*2*2*2*2*2*2*2 ? 15 : \
    ((x) == 2*2*2*2*2*2*2*2*2*2*2*2*2*2 ? 14 : \
     ((x) == 2*2*2*2*2*2*2*2*2*2*2*2*2 ? 13 : \
      ((x) == 2*2*2*2*2*2*2*2*2*2*2*2 ? 12 : \
       ((x) == 2*2*2*2*2*2*2*2*2*2*2 ? 11 : \
        ((x) == 2*2*2*2*2*2*2*2*2*2 ? 10 : \
         ((x) == 2*2*2*2*2*2*2*2*2 ? 9 : \
          ((x) == 2*2*2*2*2*2*2*2 ? 8 : \
           ((x) == 2*2*2*2*2*2*2 ? 7 : \
            ((x) == 2*2*2*2*2*2 ? 6 : \
             ((x) == 2*2*2*2*2 ? 5 : \
              ((x) == 2*2*2*2 ? 4 : \
               ((x) == 2*2*2 ? 3 : \
                ((x) == 2*2 ? 2 : \
                 ((x) == 2 ? 1 : \
                  ((x) == 1 ? 0 : -1)))))))))))))))))

typedef enum
{
	DIR_NONE = 0,
	DIR_CCW = 1,
	DIR_CW = -1,
}MOTO_RUN_DIR;

typedef enum
{
	PWM_STATE_ALLOFF = 0,
	PWM_STATE_CHARGE,
	PWM_STATE_ALLIGN,
	PWM_STATE_FULRUN,
	PWM_STATE_BREAK
}PWM_OUTPUT_MODE;

typedef enum
{
	MC_FAULT_VSTALL 	= 0x0001,
	MC_FAULT_VERRSTALL 	= 0x0002,
	MC_FAULT_BSTALL 	= 0x0004,
	MC_FAULT_PHLACK	= 0x0008,
	MC_FAULT_OV    = 0x0010,
	MC_FAULT_UV  	  = 0x0020,
	MC_FAULT_IV			= 0x0040,
	MC_FAULT_HWIV		= 0x0080,
	MC_FAULT_HWPERR	 = 0x100,
	
	MC_STARTUPDETECT_EN = 0x0400,
	MC_STARTUPALLIGN_EN = 0x0800,
	MC_SHUNFENDECT_EN = 0x1000,
	MC_NIFENGDECT_EN = 0x2000,
	MC_FULT_RESTARTM1_EN = 0x4000,
	MC_FULT_AUTO_RESTART_EN = 0x8000
}PTMC_FAULT_TPFLAG;

typedef struct _inParam_
{
	volatile uint16_t	current_Ia;
	volatile uint16_t	current_Ib;
	volatile uint16_t	current_Ic;
	volatile uint16_t	speed_Vref;
	volatile uint16_t	iBus_Val;
	volatile uint16_t	vBus_Val;
	volatile uint16_t	vIpmTemp;
	volatile uint16_t Prase_Vu;
	volatile uint16_t Prase_Vv;
	volatile uint16_t Prase_Vw;
	volatile uint16_t	SampleCounter;
}IN_PARAM;

typedef	union _VECTOR3_
{
	struct{
		int16_t	Va;
		int16_t Vb;
		int16_t Vc;
	};
	struct 
	{
		int16_t Ia;
		int16_t Ib;
		int16_t Ic;
	};
} Vector3Item,Phrase_Item;

typedef	union _VECTOR2_
{
	struct{
		int16_t Ialpha;
		int16_t Ibeta;
	};
	struct 
	{
		int16_t Iq;
		int16_t Id;
	};
	struct 
	{
		int16_t Vq;
		int16_t Vd;
	};
} Vector2Item,Clark_Item,Park_Item;

typedef struct
{
	uint8_t result;
	int16_t value;
}CB_Result;

typedef struct 
{
	int16_t Da;
	int16_t Db;
	int16_t Dc;
	uint8_t sector;
}PWM_DUTY,PWM_OUTPUT;

typedef struct
{
	int16_t hCos;
	int16_t hSin;
}Math_Components;


/**
  * @brief Handle of a PID component
  *
  * @detail This structure stores all the parameters needed to perform a proportional,
  * integral and derivative regulation computation. It also stores configurable limits
  * in order to saturate the integral terms and the output value. This structure is
  * passed to each PID component function.
  */
typedef struct PID_Handle
{
  int32_t   wIntegralTerm;        /**< integral term */
	int16_t		hError;
	int16_t		hErrLimit;
  int16_t   hKpGain;              /**< @f$K_{pg}@f$ gain used by PID component */
  int16_t   hKiGain;              /**< @f$K_{ig}@f$ gain used by PID component */
  int16_t   hUpperOutputLimit;    /**< Upper limit used to saturate the PI output */
  int16_t   hLowerOutputLimit;    /**< Lower limit used to saturate the PI output */
	uint8_t		KGainScale;
} PID_Handle_t;


typedef struct _moto_PWMINST_Handle_ MOTO_PWMINST_Handle_t;

typedef void ( *Moto_AdcChannelParase_Cb_t )( uint16_t adcValue );

typedef enum
{
	EANGLE_FROM_GEN = 0,
	EANGLE_FROM_OBS
}EANGLE_TYPE;
/**
  * @brief  State_t enum type definition, it lists all the possible state machine states
  */
typedef enum
{
	STATE_PWR_RST = 0,
	STATE_STOP_IDEL,		//停机且空闲状态
	STATE_START_DELAY,		//启动前等待时间,用于连续启停间隔控制
	STATE_START_INIT,		//启动前准备工作，部分参数初始设置等
	STATE_CHARGE_CAP,		//PWM输出,驱动电路'预热'等待时间
	STATE_CAL_OFFSET,		//相电路偏移校准采样时间
	STATE_START_PREPARE,	//运行参数初始计算
	
	STATE_ALLIGN_STEP_1,	//转子初始角度估算状态 1~8(保留)
	STATE_ALLIGN_STEP_2,	//转子初始角度估算状态 1~8(保留)
	STATE_ALLIGN_STEP_3,	//转子初始角度估算状态 1~8(保留)
	STATE_ALLIGN_STEP_4,	//转子初始角度估算状态 1~8(保留)
	STATE_ALLIGN_STEP_5,	//转子初始角度估算状态 1~8(保留)
	STATE_ALLIGN_STEP_6,	//转子初始角度估算状态 1~8(保留)
	STATE_ALLIGN_STEP_7,	//转子初始角度估算状态 1~8(保留)
	STATE_ALLIGN_STEP_8,	//转子初始角度估算状态 1~8(保留)
	
	STATE_START_OPEN_LP,	//开环启动
	STATE_OPEN_LP_DELAY,	//启动延时
	STATE_OPEN_LP_GO,		//加速过程
	STATE_OPEN_LP_END,
	STATE_OLP_CLP_SWITCH,	//加速完成
	
	STATE_CLOSE_LOOP_RUN,	//闭环运行
	
	STATE_FAULT_STATE,		//故障异常入口
	STATE_FAULT_OVER,		//故障异常出口
	
	STATE_ANY_STOP,			//停机入口
	STATE_STOP_OVER,		//停机出口

	STATE_MAX_LIMIT
} MOTO_RUN_STATE_t;

typedef struct
{
  uint16_t MaxModule;
  uint8_t  Start_index;
} CCLimitation_Handle_t;

typedef struct
{
	int16_t		kCoef;
	int16_t		x1;
	int16_t		y1;
}LINEMAP_PARAM;

typedef struct{
	int32_t		fluxSta_Alpha_Acc;
	int32_t		fluxSta_Beta_Acc;
	int32_t		PllQvelAcc;
	int32_t		PllSpAcc;
	int32_t		flux_Pll_Speed;
	int32_t		gamma_half;
	int32_t		PllThetaAcc;
	int32_t		i32EmEstimE2_Acc;
	int16_t		i32EmEstimE2_Filt;
	int16_t		flux_Pll_wSpeed;
//	int16_t		Norm_Dt;
	int16_t		Pll_Speed_FiltD16;
	int16_t		fluxSta_Alpha;
	int16_t		fluxSta_Beta;
	int16_t		ls_mul_iAlpha;
	int16_t		ls_mul_iBeta;
//	int16_t		ls_mul_iAlBk;
//	int16_t		ls_mul_iBeBk;
//	int16_t		Pll_wSpeed_FltCoef;
	int16_t		PllAngle_Offset;
//	int16_t		PllAngle_NiCom;
	int16_t		PllAngle_Comp;
	int16_t		vAlpaBeta_Coef;
	int16_t		wSpToAngleCoef;
	int16_t		iAlpha_norm;
	int16_t		iBeta_norm;
	int16_t		fluxEst_acc;
//	uint16_t	fluxEst_Angle;
	int16_t		flux_Pll_qRho;
	int16_t		flux_Arct_qRho;
	int16_t		speed_filt_coef;
	int16_t		rs_mul_iAlpha;
	int16_t		rs_mul_iBeta;
	int16_t		alPhy_cos;
	int16_t		bePhy_sin;
}PTMC_OBSERVER_PARAM_t;

typedef	struct _RunTime_calDat_
{
//逐周期(PWM周期)-电流限幅
	uint32_t		MC_Fault_RawFlag;
	uint32_t		MC_Fault_TrpFlag;
	uint32_t		motoPwrOn_Tick;
	int32_t			bemf_AccReg;
	int32_t			vbus_AccReg;
	int32_t			mIa_Acc;
	int32_t			mIb_Acc;
	int32_t			mIc_Acc;
	int32_t			iRmsFilt_Acc;
	int32_t			assist_Speed;
	uint32_t		motoLpOn_Tick;
	int16_t			assist_wSpeed;
	uint16_t			SpInvErrCnt;
	int16_t			mIa_PHL_cnt;
	int16_t			mIb_PHL_cnt;
	int16_t			mIc_PHL_cnt;
	uint16_t		mIabc_Avg_cnt;

	uint16_t		Ia_PhErrRstCnt;
	uint16_t		Ia_PhErrTmrCnt;
	uint16_t		WinUp_ImFltRdyCnt;
	uint16_t		bemf_AvrErrRstCnt;
	uint16_t		bemf_AvrErrTmrCnt;
	uint16_t		bemf_LpStartDelay;
	uint16_t		EmOv_cnt;
	uint16_t		RtFualt_DectState;				//故障代码：对应标志位一旦被置位，由应用代码清除
	int16_t			vBus_FiltOut;
	int16_t			Iab_RmsFilt;
	uint16_t		ovCSoft_TCnt;
	uint16_t		fault_resetCnt;
	int8_t			StartUp_DectDir;
	uint8_t			StartUP_CtrlFlag;
	uint8_t			ovErr_Count;
	uint8_t			uvErr_Count;
}RT_Monitor;

typedef struct _hsitem_
{
	int16_t			AllignAmpInter;
	uint16_t		runCounter;
	
	uint8_t			iPlusCurrentSec;
	uint8_t			iPlusSecOut;
	uint8_t			iPlusInst_Index;
	uint8_t			iPlusInst_Num;
}HFI_estim;

typedef struct _moto_ctrl_
{
	uint8_t		runPwmCounter;
	uint8_t		runPwmScale;
	uint8_t		remCmd;
	int16_t		powerRef_Slow;
	int16_t		powerRef_Calculate;
	int16_t		powerRef_FromRem;
	int32_t		speedRef_Slow;
	int32_t		speedRef_Calculate;
	int32_t		speedRef_FromRem;
	IN_PARAM	pInParam;
}MOTO_INTER_DATA;

typedef void ( *Moto_StateFucntion_t )( void * pParam );
typedef void ( *Moto_ReadFunction_CB ) (void * pMoto );
typedef void ( *Moto_CurrentProcess_CB ) (void * pMoto );
typedef void ( *Moto_RtMonitorProcess ) (void * pMoto );
typedef void ( *Moto_PwmOutPut_CB ) (PWM_OUTPUT * pDutyOut );
typedef int16_t		( *Moto_SetSpeedRef_CB ) (void * pParam );
typedef void		( *Moto_Fun_ControllLoop ) (void * pParam );
typedef void		( *Moto_VqdPost_ProCB ) ( void * param );
typedef CB_Result	( *Moto_SlowToStop_CB ) ( void * param );
typedef void	( *Moto_eAngleCal_CB ) ( void * param );
typedef void	( *Moto_FullRun_CB_Slow ) ( void * param );
typedef void	( *Moto_ErrPost_CB_Slow ) ( void * param );
typedef void	( *Moto_StopEvent_Notify ) ( void * param );
typedef void	( *Moto_StartEvent_Notify ) ( void * param );


typedef enum {
	MS_IDEL 	    = 0,
	MS_WAITSTART	= 1,
	MS_PWM_CHARGE	= 2,
	MS_ALIGN_INIT	= 3,
	MS_ALIGN_NOR	= 4,
	MS_ALIGN_POL	= 5,
	MS_ALIGN_RAMUP	= 6,
	MS_ALIGN_END	= 7,
	MS_OPENLOOPRUN	= 8,
	MS_RUN			= 9,
	MS_SLOWRUN 	    = 10,
	MS_STOP			= 11,
	MS_WAIT_CMD		= 12,
	MS_STATE_NUM
} MOTO_STATE_T;


typedef struct _moto_param_
{
	int32_t		PkgFlash_Ctrl;
	uint16_t	PkgFlash_Crc;
	uint16_t	hwVersion;
	uint32_t	ReserveA;
	uint32_t	ReserveB;
	int32_t		Min_MotoSpeed;
	int32_t		Max_MotoSpeed;
	uint16_t	noPolesPairs;
//-----------------------------------------------------------------------------------------
	int16_t		pidSpeed_OutMax;
	int16_t		pidSpeed_OutMin;
	int16_t		pidIq_OutMax;
	int16_t		pidIq_OutMin;
	int16_t		Vadc_Vbus_Ratio;		//VDC转VBUS系数
	int16_t		DeadTmr_ComValue;
//-----------------------------------------------------------------------------------------
	int16_t		iPhrase_NormCoef;
	int16_t		vPhrase_NormCoef;
//-----------------------------------------------------------------------------------------
	int16_t		pidQ_hDefKpGain;			//q轴PI控制器比例系数
	int16_t		pidQ_hDefKiGain;			//q轴PI控制器积分系数
	int16_t		pidD_hDefKpGain;			//d轴PI控制器比例系数
	int16_t		pidD_hDefKiGain;			//d轴PI控制器积分系数
	int16_t		pidSpeed_hDefKpGain;	//速度PI控制器比例系数
	int16_t		pidSpeed_hDefKiGain;	//速度PI控制器积分系数
	int16_t		piAnaPll_hDefKpGain;	//角度估算器PI比例系数
	int16_t		piAnaPll_hDefKiGain;	//角度估算器PI积分系数
/********************************************************************************************/	
	int16_t		Norm_wDt;
	int16_t		moto_Rs;
	int16_t		moto_Ls;
	int16_t		Ld_Coef;
	int16_t		Lq_Coef;
	int16_t		LqLd_diff;
	int16_t		flux_linkage;
/********************************************************************************************/	
	uint16_t			mPreChg_TimeLimit;
	uint16_t			mBreakStop_TLimit;
/********************************************************************************************/	
	LINEMAP_PARAM	IdRefComp;
	LINEMAP_PARAM	GammaComp;
	LINEMAP_PARAM	Filt_Comp;
	LINEMAP_PARAM	EAOFFSET_Comp;
	LINEMAP_PARAM	SPEEDPi_Comp;
//---总线电压，上下限保护设置参数---对应的ADC采样值------
	int16_t				FaultDect_VUpLimit;				//Vbus上限保护
	int16_t				FaultDect_VDnimit;				//Vbus下限保护
//---相电流，  上限保护设置参数---对应的ADC采样值------
	int16_t				iCurrent_MaxIa;
//---故障检测使能开关------
	uint16_t			bRunTimeStat_Enable;
/********************************************************************************************/	
/**IF运行参数:********************************************************************************/	
/********************************************************************************************/
	uint16_t		Hfi_InsPeriod;							//注入周期
	uint16_t		Hfi_InsVol;									//注入电压幅度
	uint16_t		bMotoIF_TimeLimit;					//IF运行时间控制
	uint16_t		bMotoLS_TimeLimit;					//SF低速运行时间控制
	int16_t			bMotoHFI_slRun_Qref;				//开环启动Q参考值
	int16_t			bMotoHFI_slRun_Dref;				//开环和速度闭环启动Q参考值
	uint16_t		bMoto_StartUp_Cfg;					//启动运行参数选项
/**开环加速控制参数******************************************************************************/
	uint16_t		bMoto_ReStartUp_Interval;		//电机启停后，再次启动运行的时间间隔(5毫秒时间单位)
	int16_t			bMotoHFIAngle_comp;
	int16_t			bMotoBemf_LmtMin;
	int16_t			bMotoBemf_LmtMax;
	int16_t			wKeStall_Coef;
	int16_t			bMotoSFStart_eRpm;
	int16_t			bMotoNFStart_eRpm;
/********************************************************************************************/	
/**软件过流检测参数******************************************************************************/	
	uint16_t		ovCSoft_TLimit;
	uint16_t		phaseLack_iLimit;							//不接电机(三相都异常),缺相检测
/********************************************************************************************/
	int16_t			wSpStall_Coef;
/********************************************************************************************/	
	uint16_t		eAngle_TestOut;			//测试电角度位置
	uint16_t		BreakStop_SetStep;
	int16_t			PllSpAngle_Com;			//反向角度补偿
/********************************************************************************************/
	uint16_t		SpPw_PiCalc_Interval;
    uint16_t		PiCalcInc_Interval;   // 增加速度
	uint16_t		PiCalcDec_Interval;   // 降低速度
	uint16_t		curSample_TripPos;
	uint16_t		PwrSp_Switch_SpSet;
	uint16_t		pkgLengthMath_resv;
/********************************************************************************************/
/********************************************************************************************/	
}PTMC_CONFIG_PKG;

typedef struct _s_function_
{
	int32_t			j_coef;
	int32_t			j_acc;
	int32_t			speed_Start;
	int16_t			g_TCCoef;
	uint16_t		g_MaxCnt;
	uint16_t		g_Cnt;
}S_FUNC_CTRL;
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
typedef		struct
{
	PWM_OUTPUT_MODE		Pwm_OutMode;
	uint16_t					Pwm_PeriodSet;
	uint16_t					Pwm_DtSet;
	uint16_t					PwmPreChg_Duty;
}PTMC_RUN_CTRL;

typedef struct
{
	int32_t			Filt_Acc;
	int16_t			powFilt_out;
	int16_t			Filt_out;
}MC_FiltCtrl;
/*************************************************************************************************/
/*************************************************************************************************/
typedef struct _moto_runparam_
{
	MOTO_RUN_DIR			bRun_Dir;
	MOTO_RUN_STATE_t	bState;
	uint16_t					bStateDelay;
	uint16_t					bStateTmrCnt;
	uint16_t					FastStartDelay;
	uint16_t					InterRunTimeCtrl;
/********************************************************************************************/
/********************************************************************************************/
	uint16_t			mBreakStop_TCnt;
/********************************************************************************************/	
/**VBUS/相电压电流:**************************************************************************/	
/********************************************************************************************/
/********************************************************************************************/
/********************************************************************************************/	
/********************************************************************************************/	
/**运行控制参数******************************************************************************/	
/********************************************************************************************/	
	uint16_t			bStartUp_LockDelay;
}PTMC_RUN_PARAM;
/*************************************************************************************************/
/*************************************************************************************************/
typedef struct _moto_info_
{
	int32_t				flux_Pll_Speed_Filt;
	int32_t				Stall_SpErrLmt;
	int32_t				Stall_SpErrCal;
	uint32_t			MC_Fault_UserFlag;
	int16_t				Stall_KeErrLmt;
	int16_t				Stall_KeErrCal;
	int16_t				Iabc_RmsAvg;
	uint16_t			Vbus_Voltage;								//VBUS电源电压--单位(伏)
	uint16_t			allign_qRho;
	uint8_t				motoRunState;
}PTMC_MOTO_RUNINFO;
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
typedef struct
{
		PTMC_CONFIG_PKG		mMotoCfg;
		PTMC_RUN_PARAM		mMotoRunCfg;
} MOTOR_USERCFG_PARM_T;
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
//#pragma pack (1)
typedef struct _moto_Inst_
{
/********************************************************************************************/	
/**堵转检测设置参数******************************************************************************/	
	IN_PARAM							mCurrentOffset;					//相电流0点校准值
	MOTO_STATE_T					motoState_set;
	MOTO_STATE_T					motoState_now;
	EANGLE_TYPE						motoEangle_Src;
/********************************************************************************************/	
/**FOC 函数指针定义**************************************************************************/	
	Moto_StateFucntion_t *	MotoFunction;					//FOC-LIB 状态控制函数指针数组
	Moto_ReadFunction_CB 		Moto_ReadCurrent;			//电流采样回调函数指针
	Moto_CurrentProcess_CB	CurrentIn_PreProcess;	//FOC电流预处理函数指针
	Moto_RtMonitorProcess		Moto_MonitorProcess;	//电机运行监控函数指针
	Moto_SetSpeedRef_CB			Moto_SetSpeedRef;				//FOC闭环运行过程回调函数，用于更新速度等参数
	Moto_VqdPost_ProCB			Moto_Compensation_CB;
	Moto_VqdPost_ProCB			Moto_VqdPostProcess;		//FOC Vqd数据后处理函数指针
	Moto_SlowToStop_CB			Moto_SetSlowToStopRef;	//停机控制函数
	Moto_FullRun_CB_Slow		Moto_FullRun_ClpCB;			//低速进程闭环运行回调函数
	Moto_ErrPost_CB_Slow		Moto_ErrPost_CB;				//异常时间处理程序，(堵转/过流/过压/过流/缺相)
	Moto_StopEvent_Notify		Moto_StopEvent_CB;
	Moto_StartEvent_Notify	Moto_StartEvent_CB;
/********************************************************************************************/
/*FOC计算寄配置参数**************************************************************************/
	PTMC_MOTO_RUNINFO			Moto_MsgInfo;
	MOTO_INTER_DATA				InterBuff;								//保存AD采样值等运行参数
	PTMC_CONFIG_PKG	*			mMotoCfg;									//电机配置参数
	PTMC_RUN_PARAM		*		mMotoRunCfg;							//电机运行参数
	PTMC_RUN_CTRL					mPwmOutMode;
	uint16_t							eAngleIn;								//上次输出的电角度
	uint16_t							eAngleOut;							//本次将输出的电角度
	Phrase_Item						mCurrent;								//AD采样0点校准后，经过预处理后的2相电流
	Phrase_Item						mPhraseVol;
	Clark_Item						Ialphabeta;							//保存2相Clark变换输出结果
	Park_Item							Iqd;										//保存2相Park变换输出结果
	Park_Item							IqdRef;									//Iqd 参考
	Park_Item							Vqd;
	MC_FiltCtrl						qdPowerFilt;
	Clark_Item						valphabeta;							//保存2相逆Park变换输出结果
	Vector3Item						mVoltage;								//输入到SVPWM的三相电压值
	PID_Handle_t					pidIq;									//q轴 PI 控制器参数
	PID_Handle_t					pidId;									//d轴 PI 控制器参数
	PID_Handle_t					pidSpeed;								//速度 PI 控制器参数
	PID_Handle_t					pidPowerLp;							//功率环 PI 控制器参数
	PID_Handle_t					piThetaPll;							//锁相环 PI 控制器参数
	PTMC_OBSERVER_PARAM_t	flux_observer;
	CCLimitation_Handle_t	circleLimit;						//旋转轴下，输出功率限制
	HFI_estim							hsaEstim;								//运行参数
	RT_Monitor						runTime_Monitor;				//电机运行状态监控参数
	PWM_OUTPUT						mPwmOutput;							//对应逆变器三路输出PWM的占空比寄存器的值
}MOTO_INSTANCE;
//#pragma pack ()
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
#endif



