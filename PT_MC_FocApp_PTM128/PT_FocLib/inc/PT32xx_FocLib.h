/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
#include "motoTypedef.h"
/*************************************************************************************************/
#define		FOC_UARTPRO_VERSION		0x00010200
#define		FOC_FW_VERSION				0x00010200
#define		FOC_CHIP_INFO					0x50313230
/*************************************************************************************************/
#define		MC_FAULT_STALL		(MC_FAULT_VSTALL | MC_FAULT_BSTALL | MC_FAULT_VERRSTALL)
/*************************************************************************************************/
/*************************************************************************************************/
uint16_t crc16table(uint8_t *ptr, uint16_t len);
/*************************************************************************************************/
void PtLib_Moto_PidReset(MOTO_INSTANCE * pUserMoto);
void PTMC_FaultReset(MOTO_INSTANCE * pUserMoto);
void	PtLib_SetFocFunc_Null(MOTO_INSTANCE * pMoto);
void	mainMoto_IdelCurrent_Zero(void * pParam);
void	mainMoto_Observer_Init(void * pParam);
/*************************************************************************************************/
bool PtLib_StopMotor(MOTO_INSTANCE * pUserMoto);
bool PtLib_IsMotorRunning(MOTO_INSTANCE * pUserMoto);
bool PtLib_IsMotorAllignComplete(MOTO_INSTANCE * pUserMoto);
void	PtLib_InitMoto(MOTO_INSTANCE * pUserMoto,PTMC_CONFIG_PKG * pParam,PTMC_RUN_PARAM *	mMotoRunCfg);
void	PtLib_Before_StartRun(void * pParam);
void	PtLib_MotoContrllLoop(void * pMoto);
void	PtLib_EmptyFunction(void * pMoto);
void	PtLib_PwmChargeState(void * pMoto);
void	PtLib_SetStartRun(MOTO_INSTANCE * pMoto);
void	PtLib_BeforeCloseLoop_Init(void * param);
bool	PtLib_SetSTate_CloseLoop(MOTO_INSTANCE * pUserMoto);
void Mc_AssistMode_Init(void * pParam);
void mainMoto_RtMonitor_Func(void * pParam);
void	PtLib_Moto_SetSeedRef_CB(MOTO_INSTANCE * pUserMoto,Moto_SetSpeedRef_CB  pCb,Moto_SlowToStop_CB pStopCB);
void	PtLib_Moto_SetReadCurrentCb(MOTO_INSTANCE * pUserMoto,Moto_ReadFunction_CB  pCB_callBack);
/*************************************************************************************************/
/*************************************************************************************************/
void	PtMoto_State_Init(MOTO_INSTANCE * pUserMoto);
void	PtMoto_State_InitMoto_State_Init(MOTO_INSTANCE * pUserMoto);
void	PtMoto_RunTime_Manager(MOTO_INSTANCE * pUserMoto);

void	PtMoto_StartRun(MOTO_INSTANCE * pUserMoto,MOTO_RUN_DIR dir);
bool	PtMoto_StopRun(MOTO_INSTANCE * pUserMoto);
bool	PtMoto_IsMotorRunning(MOTO_INSTANCE * pUserMoto);
/*************************************************************************************************/
void	SetMoto_RtMonitor_Default(MOTO_INSTANCE * pUserMoto);
bool PtLib_Motor_SetFaultStat(MOTO_INSTANCE * pUserMoto);
void	App_BeforeCloseLoop_Init(MOTO_INSTANCE * pUserMoto);
int16_t QInvSqrt(float x);
//uint16_t ptMath_Sqrt(uint32_t value);
int16_t utils_mapQ15(int32_t x, LINEMAP_PARAM * pLine);
int16_t utils_mapQ13(int32_t x, LINEMAP_PARAM * pLine);
int16_t utils_mapQ12(int32_t x, LINEMAP_PARAM * pLine);
void	Set_SFunc_MaxStep(S_FUNC_CTRL * pSFuncCtrl,int32_t SpeedFrom,int32_t SpeedTo);
/*************************************************************************************************/
Clark_Item MotoFunction_Clarke( Phrase_Item Current_Input );
Park_Item MotoFunction_Park( Clark_Item Curr_Input, int16_t Theta );
int16_t MotoFunction_DeltaThetaCal( int16_t x,int16_t y, int16_t Theta );
int16_t PI_Controller( PID_Handle_t * pHandle, int32_t wProcessVarError );
void Circle_Limitation( void * param );
Clark_Item MCM_Rev_Park( Park_Item Volt_Input, int16_t Theta );
Vector3Item MCM_Rev_Clark( Clark_Item Volt_Input );
PWM_DUTY PWMC_SetPhaseVoltage( Vector3Item Vabc ,uint16_t deadtmr,uint16_t pwmLimit);
uint16_t PT32_Math_Sqrt(uint32_t n);
void	PtLib_SetClp_SlowRun_CB(MOTO_INSTANCE * pMoto,Moto_FullRun_CB_Slow cb);
void PtLib_ErrProcess_Callback(MOTO_INSTANCE * pMoto,Moto_ErrPost_CB_Slow cb);
void PtLib_SetStopEvent_CB(MOTO_INSTANCE * pMoto,Moto_StopEvent_Notify cb);
void PtLib_SetStartEvent_CB(MOTO_INSTANCE * pMoto,Moto_StartEvent_Notify cb);
void	PtLib_MotoManager_Init(MOTO_INSTANCE * pMoto);
void DeadTime_Compensition( void * param );
void	PtLibMCFoc_PhaseCheck(void * param);
void	PtLibMCFoc_StallCheck(void * param);
int16_t		PtLibFoc_StartUpGetStatus(void * param); 
void PtMoto_iPidCoef_Calc(MOTO_INSTANCE * pUserMoto,float iPid_Dp,float iPid_Qp,float iPid_QDi);
/*************************************************************************************************/
/*************************************************************************************************/
int32_t PtLib_Get_Valid_eSpeed(MOTO_INSTANCE * pMoto);
/*************************************************************************************************/
/*************************************************************************************************/
#define  VAL_LIMIT(a,max,min) {(a)=((a)>=(max))?(max):(a);(a)=((a)<=(min))?(min):(a);}
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
