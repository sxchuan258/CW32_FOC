/*<PHPHead>
******************************************************************************
*             PHP Electronic Equipments, Co,Ltd                               
*                      (C) All rights reserved                                
******************************************************************************
* $Filename__: GMC_ElimDcBusRip.c
* $Author____: hxt
* $Function__: GMC_ElimDcBusRip.c file 
******************************************************************************
* $Date______:2022-08-07 17:31
* $Variant___:1.00$
* $Revision__:0$
******************************************************************************
* List Of Changes
* $History___:
* 1.00; 2022-08-07 17:31 first edition for GMC_ElimDcBusRip.c -hxt
* 
******************************************************************************
</PHPHead>*/
/* Include Headerfiles  */
#include "GMC_ElimDcBusRip.h"

/* ===================                                                      */
/* Macros Local To This Module                                              */

/* ===========================                                              */
/* Local Module RAM-Definitions (attribute static)                          */

/* ===========================================                              */
/* Definition of variables only local to this module. That is, not to   */
/* be exported to other modules.                                        */

/* Exported Variables Definitions */
/* ============================================================             */

/****************************************************************************/
/*                 Static Function Definitions                              */
/****************************************************************************/

/****************************************************************************/
/*                 Global Definitions                                       */
/****************************************************************************/
const uint16_t Table_Vdh[38] = {
    75, 73, 72, 71, 69,
    68, 67, 65, 64, 63,
    62, 61, 60, 59, 58,
    57, 56, 55, 54, 54,
    53, 52, 51, 50, 50,
    49, 48, 48, 47, 47,
    46, 45, 45, 44, 44,
    43, 43, 42
};

//__attribute__((used,section(".__RW_BASE"))) void GMC_ElimDcBusRip(int16_T DCVolRaw,
void GMC_ElimDcBusRip(int16_t DCVolRaw, uint16_t KdcFactorVp, sType_Complex * pOut_Vs, sType_Complex * pIn_StatVolt)
{
	int8_t i16BaseVp;

	/* 原代码为i16BaseVp = ((int32_t)DCVolRaw  * (int32_t)KdcFactorVp)>>16u
						 pOut_Vs->Real = (((int32_t)pIn_StatVolt->Real)<<15)/i16BaseVp
						 pOut_Vs->Imag = (((int32_t)pIn_StatVolt->Imag)<<15)/i16BaseVp，由于该代码包含除法，严重影响执行时间
		 故改为查表法，DCVolRaw作为输入，查询i16BaseVp的倒数并<<19，新的倒数同样命名i16BaseVp，这样就可以直接使用定子
		 电压乘以新的倒数在>>4就可以得到和原来一样的值。 */
	i16BaseVp = Table_Vdh[(DCVolRaw - 756)>>4];
	pOut_Vs->Real = ((int32_t)pIn_StatVolt->Real)*i16BaseVp;
	pOut_Vs->Imag = ((int32_t)pIn_StatVolt->Imag)*i16BaseVp;
}

