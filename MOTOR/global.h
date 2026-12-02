#ifndef __GLOBAL_H
#define __GLOBAL_H

#include "main.h"

//LED灯
#define LED_GPIO_PIN        GPIO_PIN_1                  
#define LED_GPIO_PORT      	CW_GPIOA            
#define LEDON	  GPIO_WritePin(LED_GPIO_PORT,LED_GPIO_PIN,GPIO_Pin_SET)
#define LEDOFF  GPIO_WritePin(LED_GPIO_PORT,LED_GPIO_PIN,GPIO_Pin_RESET)

//方向控制端口定义
#define DR_GPIO_PIN        	GPIO_PIN_7                  
#define DR_GPIO_PORT      	CW_GPIOB               
            
#define PWM_AP_PORT									(CW_GPIOA)
#define PWM_AP_PIN									(GPIO_PIN_3)
#define PWM_AN_PORT									(CW_GPIOA)
#define PWM_AN_PIN									(GPIO_PIN_6)

#define PWM_BP_PORT									(CW_GPIOB)
#define PWM_BP_PIN									(GPIO_PIN_1)
#define PWM_BN_PORT									(CW_GPIOA)
#define PWM_BN_PIN									(GPIO_PIN_5)

#define PWM_CP_PORT									(CW_GPIOB)
#define PWM_CP_PIN									(GPIO_PIN_0)
#define PWM_CN_PORT									(CW_GPIOA)
#define PWM_CN_PIN									(GPIO_PIN_4)


#define PWM_AH_OFF GPIO_WritePin(PWM_AP_PORT,PWM_AP_PIN,GPIO_Pin_RESET) 
#define PWM_BH_OFF GPIO_WritePin(PWM_BP_PORT,PWM_BP_PIN,GPIO_Pin_RESET)
#define PWM_CH_OFF GPIO_WritePin(PWM_CP_PORT,PWM_CP_PIN,GPIO_Pin_RESET)

#define PWM_AH_ON GPIO_WritePin(PWM_AP_PORT,PWM_AP_PIN,GPIO_Pin_SET) 
#define PWM_BH_ON GPIO_WritePin(PWM_BP_PORT,PWM_BP_PIN,GPIO_Pin_SET) 
#define PWM_CH_ON GPIO_WritePin(PWM_CP_PORT,PWM_CP_PIN,GPIO_Pin_SET) 

//上管调制，下管开关控制, 上高电平开关管导通
#define PWM_AL_OFF GPIO_WritePin(PWM_AN_PORT,PWM_AN_PIN,GPIO_Pin_RESET) 
#define PWM_BL_OFF GPIO_WritePin(PWM_BN_PORT,PWM_BN_PIN,GPIO_Pin_RESET) 
#define PWM_CL_OFF GPIO_WritePin(PWM_CN_PORT,PWM_CN_PIN,GPIO_Pin_RESET) 

#define PWM_AL_ON GPIO_WritePin(PWM_AN_PORT,PWM_AN_PIN,GPIO_Pin_SET)
#define PWM_BL_ON GPIO_WritePin(PWM_BN_PORT,PWM_BN_PIN,GPIO_Pin_SET)
#define PWM_CL_ON GPIO_WritePin(PWM_CN_PORT,PWM_CN_PIN,GPIO_Pin_SET)
              
//=============== Motor Para =================//
#define MotorFlux       (0.0024f)
#define MotorLs         (0.000023f)
#define MotorRs         (0.011f)
#define MotorPolePair   (4)

#define VbusSampleOpa   11
#define IbusSampleOpa   50

//载波频率10k
#define PWM_PERIOD 		4800
#define PWM_FREQUENCY (48000000/PWM_PERIOD)
// (48000000 / 20000 )-1; 

#define OnepercentPWM (PWM_PERIOD+1)/100

#define STATESTARTCHECK 0
#define STATESTARTPID 1
#define STATERUNPID 2
#define STATESTOP 3
#define STATEBREAK 4
#define STATEERROR 5
#define STATEERROROVER 6
#define STATWAITSTART 7
#define STATESTARTDELAY 8
#define STATESTARTOPEN 9
#define STATERUNOPEN 10

#define STOP_STATE 				(0)
#define ORIENT_INIT_STATE (1)
#define ORIENT_END_STATE	(2)
#define FORCE_RUN_STATE		(3)
#define SENSORLESS_STATE	(4)

#define VF_MODE						(0)
#define IF_MODE						(1)
#define CURRENT_MODE			(2)
#define SPEED_MODE				(3)
#define POWER_MODE				(4)

#define DUTY_MIN (450)
#define DUTY_MAX (500)
#define TIME_MIN (75)
#define TIME_MAX (200)

#define PHASE_N_FACTOR      (5242) //升频升压阶段 换相系数N  Vbus*N%
#define BEMF_ZERO_FACTOR    (30000) //理论值为50% 实际情况可以灵活调整

extern uint16_t SampleData[5];

typedef struct
{
  int16_t Real;  /**< \brief Real part */
  int16_t Imag;  /**< \brief Imaginary part */
}sType_Complex;

typedef struct
{
  int16_t A;   /**< \brief Phase A current */
  int16_t B;   /**< \brief Phase B current */
  int16_t C;   /**< \brief Phase C current */
}sType_PhaseCurr;

typedef struct
{
	uint16_t Low;
	uint16_t High;
}stype_PWMDuty;

typedef struct
{
	stype_PWMDuty comp60;
	stype_PWMDuty comp61;
	stype_PWMDuty comp62;
	
	uint16_t ShiftCntLimMin;
	uint16_t ShiftCntLimMin_x2;
	
	uint8_t   ADC_TrigDelayCnt;
	uint16_t  ADC_Trig1Cnt;
	uint16_t  ADC_Trig2Cnt;
}sType_ActPwms;

typedef struct
{
	uint16_t  KdcFactorVp;
	uint16_t  KdcFactorLim;
	boolean_t SwapPhase;
}sType_InvParam;

typedef struct
{
	sType_Complex Vs; /*fixdt(1,16,15)*/
	uint8_t Sector;
	uint8_t SectorOld;
	int16_t kCurrDir;
}sType_Svm;

typedef struct
{
	unsigned char 	CurrentLoopRunState;
	unsigned char 	SpeedLoopRUNState;
	unsigned char 	Phase;
	unsigned char 	DemagnetizationTimeCnt;
	unsigned char 	ForceState;
	unsigned char 	SensorlessState;
	unsigned char 	Slope;
	unsigned int 		DetectBEMF_Times;
	unsigned int  	ForceRunTimeCnt;
	unsigned int  	ForceRunTimeBase;
	unsigned int  	Duty;
	unsigned int  	TerminalVoltage;
	unsigned int  	TerminalVoltageMax; //端电压最大阈值
  unsigned int  	TerminalVoltageMin; //端电压最小阈值
  unsigned int  	VbusZcp;//1/2Vbus反电动势过零比较值
	unsigned int  	Vbus;
	unsigned int  	CeventTime;
	unsigned int  	SixTyRunTime[6]; //每个相序的运行时间
	unsigned int  	Speed_u32;
	unsigned int  	Speed_u32_1_6;
	unsigned int  	Speed;
	unsigned int  	SpeedRef;
	unsigned short  SpdToAngAcc;
	unsigned short	Angle;
	unsigned short	Angle_Est;
	unsigned short  AngleAccStep;
	
	sType_Complex RotCurrRef;
	sType_Complex AngSinCos;
	sType_Complex StatCurr;
	sType_Complex RotCurr;
	sType_Complex StatVolt;
	sType_Complex RotVolt;
	
	sType_PhaseCurr PhaseCurr;
	
	sType_InvParam  InvParam;
	
	sType_Svm				Svm;
}Motor_Type;

typedef struct
{
	unsigned char OverTurn_Flag;
	unsigned char SpeedClcDown_FristFlag;
	unsigned int  Orient_Time;
	int16_t  CurrentLoopRunTime1;
	int16_t  CurrentLoopRunTime2;
	int16_t  CurrentLoopRunTime3;
	unsigned char SampleTimeTooLow_Flag;
}System_Type;

typedef struct
{
	int16_t Kp;
	int16_t Ki;
	int16_t PIMin;
	int16_t PIMax;
	int32_t IntegPart;
	int32_t Out;
}PI_Type;

typedef struct
{
	float  	 Fsmopos;		   //滑膜常数1
  float  	 Gsmopos;			 //滑膜常数2

  int32_t  Ealpha;       //二相静止坐标系alpha-轴反电动势
	int32_t  Ebeta;  	     //二相静止坐标系beta-轴反电动势
  int32_t  Gsmoposn;     //滑膜常数1的Q15标幺值
  int32_t  Fsmoposn;     //滑膜常数2的Q15标幺值
  int32_t  Zbeta;        //beta轴滑膜观测器的z平面
	int32_t  Zalpha;       //alfa轴滑膜观测器的z平面
	
	int32_t  Valpha;       //二相静止坐标系alpha-轴电压
	int32_t  Vbeta;        //二相静止坐标系beta-轴电压	
  int32_t  Ialpha;  	   //二相静止坐标系alpha-轴电流 
  int32_t  Ibeta;  	     //二相静止坐标系beta-轴电流
	int32_t  IalphaError;  //二相静止坐标系beta-轴电流误差
  int32_t  IbetaError;   //二相静止坐标系beta-轴电流误差
	int32_t  EstIalpha;    //滑膜估算alpha-轴电流
  int32_t  EstIbeta;     //滑膜估算beta-轴电流 
	
  int32_t  Kslide;       //滤波器系数	
  int32_t  Kslf;         //滤波器系数
  int32_t  E0;	         //滑膜的电流误差的限幅值 0.5
	
	uint16_t Angle_Est;		 //估算角度
	uint16_t JZIQAngle;	 //相位误差矫正后的估算角度
}SMO_Type;
#define VDH_MAX_VALUE  50
#define CUR_FULL_VALUE 100

#define Read_Mode 		 0
#define Program_Mode 	 1
#define PageErase_Mpde 2
#define ChipErase_Mpde 3

#define SpeedWrite_PgaeBase 120
#define SpeedWrite_PgaeLong 8

typedef struct
{
	unsigned char RunMode;
	unsigned char Flash_Read[4];
	unsigned int 	SpeedWrite_AddrNow;
}FLASH_Type;

#endif
