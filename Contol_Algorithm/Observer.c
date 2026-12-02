#include "Observer.h"
#include "Atan.h"
#include "math.h"

#define _IQmpy(A,B)    (int32_t)((A*B)>>15)  //IQ格式相乘
#define _IQmpy2(A)     (int32_t)(A<<1)       //乘2
#define Abs(A)    ((A>=0)?A:-A)  // 绝对值函数

void Smo_ObserverInit(SMO_Type *Smo)
{
	Smo->Fsmopos = exp((-MotorRs/MotorLs)*(0.000125));
	Smo->Gsmopos = (VDH_MAX_VALUE/CUR_FULL_VALUE)*(1/MotorRs)*(1-Smo->Fsmopos);
	Smo->Fsmoposn = (int32_t)(Smo->Fsmopos*32768);
	Smo->Gsmoposn = (int32_t)(Smo->Gsmopos*32768);
	Smo->Kslide = 2000;    
	Smo->Kslf = 2000;     
	Smo->E0 = 16384;
}

int32_t  IQsat( int32_t Uint,int32_t  U_max, int32_t U_min) 
{
	int32_t Uout; 
 	if(Uint<= U_min)
		Uout= U_min;
	else if( Uint>=U_max)
		Uout= U_max;
	else
	  Uout= Uint;
 
  return  Uout; 
}

uint16_t detha1 = 0,detha2 = 0 ;
uint16_t Smo_Observer(sType_Complex *StatCurr ,sType_Complex *StatVolt ,SMO_Type *Smo)
{
	Smo->Valpha = StatVolt->Real;
	Smo->Vbeta	= StatVolt->Imag;
	Smo->Ialpha	= StatCurr->Real;
	Smo->Ibeta	= StatCurr->Imag;
	
  /*	Sliding mode current observer	*/
  Smo->EstIalpha = _IQmpy(Smo->Fsmoposn,Smo->EstIalpha) + _IQmpy(Smo->Gsmoposn,(Smo->Valpha-Smo->Ealpha-Smo->Zalpha));
  Smo->EstIbeta  = _IQmpy(Smo->Fsmoposn,Smo->EstIbeta)  + _IQmpy(Smo->Gsmoposn,(Smo->Vbeta -Smo->Ebeta -Smo->Zbeta ));

	/*	Current errors	*/
  Smo->IalphaError = Smo->EstIalpha - Smo->Ialpha;
  Smo->IbetaError  = Smo->EstIbeta  - Smo->Ibeta;
	
	/*  Sliding control calculator	*/
	/* pV->Zalpha=pV->IalphaError*pV->Kslide/pV->E0) where E0=0.5 here*/
	Smo->Zalpha = _IQmpy(IQsat(Smo->IalphaError,Smo->E0,-Smo->E0),_IQmpy2(Smo->Kslide));
	Smo->Zbeta  = _IQmpy(IQsat(Smo->IbetaError ,Smo->E0,-Smo->E0),_IQmpy2(Smo->Kslide));

	Smo->Ealpha = LowPass_Fliter(Smo->Zalpha ,Smo->Ealpha);
	Smo->Ebeta	= LowPass_Fliter(Smo->Zbeta ,Smo->Ebeta);
	/*	Sliding control filter -> back EMF calculator	*/
//  Smo->Ealpha = Smo->Ealpha + _IQmpy(Smo->Kslf,(Smo->Zalpha-Smo->Ealpha));
//  Smo->Ebeta  = Smo->Ebeta  + _IQmpy(Smo->Kslf,(Smo->Zbeta -Smo->Ebeta));
	
	Smo->Angle_Est = GFLIB_ATanYX(-Smo->Ealpha ,Smo->Ebeta);
	
//	detha2= 8* AngSpd.SpeedRef;		 
//	if(detha1>= detha2)
//	detha1-=5; 
//	if(detha1<= detha2)
//	detha1+=5; 
//	if( Abs( detha1-detha2 )<=5 )
//	detha1= detha2; 
//	Smo->JZIQAngle = Smo->Angle_Est + detha1; //矫正无感角度相位偏差
//	if( Smo->JZIQAngle >=65536)
//	Smo->JZIQAngle-=65536;
//	Smo->Angle_Est = Smo->JZIQAngle;
	
	return Smo->Angle_Est;
}
