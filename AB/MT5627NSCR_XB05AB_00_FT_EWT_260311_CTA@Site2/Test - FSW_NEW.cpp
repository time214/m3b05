//Test program

#include "StdAfx.h"
//#include "math.h"

//Global variable declaration��

	StructParamItemData *pParam;
	StructSiteData		*pSite;

//Test function declaration��
_declspec(dllexport) void HSRON_TEST();
_declspec(dllexport) void LSRON_TEST();
_declspec(dllexport) void OUTPUT_Voltage_range();
_declspec(dllexport) void CurrentTest1_F();
_declspec(dllexport) void OS_TEST();
_declspec(dllexport) void Feedback();
_declspec(dllexport) void PostPackageTrim();
_declspec(dllexport) void PostVFB_Check();
_declspec(dllexport) void CurrentTest1();
_declspec(dllexport) void EN_Threshold();
_declspec(dllexport) void UVLO_Threshold();
_declspec(dllexport) void SW_OnTime();
_declspec(dllexport) void OS_TEST_F();
_declspec(dllexport) void CHECK_CONTACT();
_declspec(dllexport) void HardWareCfg();
//******************************************************************//

#define  SITE1    0
#define  SITE2    1
#define  SITE3    2
#define  SITE4    3
#define  SITE5    4
#define  SITE6    5
#define  SITE7    6
#define  SITE8    7
#define NUM_SITES 4
#define Measure_average 0
#define Measure_max 1
#define Measure_min 2
#define V *1
#define mV *1E-3
#define A *1E3
#define mA *1
#define uA *1E-3
#define mS *1
#define uS *1E-3
#define nS *1E-6
#define SITE_NUM 4
#define PosiTrig    1
#define NegeTrig    0
#define RiseUp      1
#define FallDn      0
int site;
double results[NUM_SITES];

//channel define
#define FP_VOUT					FPVI_CH0//CH0
#define FP_SW						FPVI_CH1//CH1

#define FO_EN						FOVI_CH0//CH0
#define FO_VIN					FOVI_CH1//CH1
#define FO_VOUT					FOVI_CH2//CH2 
#define FO_RSEL					FOVI_CH3//CH3
#define FO_XX2					FOVI_CH4//CH4 NO USE 
#define FO_CONTCHK			FOVI_CH5//CH5
#define FO_SITCHK				FOVI_CH6//CH6
#define FO_XX3					FOVI_CH7//CH7 NO USE

#define K1_VOUT_C				0	//RY1 20uF
#define K2_IST_R				1	//RY2 IST-100K-GND
#define K3_RSEL_C				2	//RY3 1nF
#define K4_VIN_C				3	//RY4 NOTUSE
#define K5							4	//RY5 NOTUSE
#define K6_VOUT_FP			5	//RY6 VI(FP)
#define K7_SW		 				6	//RY7 VI(FP)
#define K8_EN						7	//RY8 VI(FO)
#define K9_VIN					8	//RY9 VI(FO)
#define K10_VOUT				9	//RY10 NOTUSE
#define K11_RSEL				10	//RY11 VI(FO)
#define K12_RSEL_25K		11	//RY12 (VOUT=2.8V)
#define K13_RSEL_45K		12  //RY13 (VOUT=3.3V)
#define K14_RSEL_155K		13  //RY14 NOTUSE
#define K15_RSEL_TA			14  //RY15 RSEL(TMU_CHA)
#define K16_CONTCHK	 		15  //RY16 CONTACT CHECK
#define CH0  0
#define CH1  1

//#define SITE_LOOP  for(site=0;site<NUM_SITES;site++)if(pSite->SiteEnable[site])
int check1;
int write_enable = 1;//write_enable(0: dont Trim, 1: Trim)
int sitestates_D, sitestates_o;
int load_pattern = 0;
int flag[NUM_SITES] = { 0,0,0,0 };
int site_flag[NUM_SITES] = { 0,0,0,0 }, site_all = 0;
double temp[NUM_SITES];
double scan_val;
int i;
double j, k;
double tmp_ist[NUM_SITES], Ist[NUM_SITES], PT_VFB[NUM_SITES];
double OVP_Rising[NUM_SITES], OVP_Falling[NUM_SITES], OVP_VHYS[NUM_SITES];
double CurrentLimit[NUM_SITES];
double PG_R_UVLO_SC[NUM_SITES], PG_F_UVLO_SC[NUM_SITES], PG_R_OVP_SC[NUM_SITES], PG_F_OVP_SC[NUM_SITES];
double Ramp[2] = { 0 };
int aaa = 2;
//MT5627NSLR&MT5627NSCR;

int bit1[NUM_SITES] = { 0,0,0,0 };	//bit1,  notrim 0	trim 1-->IST(+1.6uA)
int bit2[NUM_SITES] = { 0,0,0,0 };	//bit2,  notrim 0	trim 1-->IST(-0.8uA)
int bit3[NUM_SITES] = { 0,0,0,0 };	//bit3,  notrim 0	trim 1-->IST(-0.4uA)
int bit4[NUM_SITES] = { 0,0,0,0 };	//bit4,  notrim 0	trim 1-->IST(-0.2uA)
int bit5[NUM_SITES] = { 0,0,0,0 };	//bit5,  notrim 0	trim 1-->IST(-0.1uA)
int bit6[NUM_SITES] = { 0,0,0,0 };	//bit6,  notrim 0	trim 1-->BST MODE
int bit7[NUM_SITES] = { 0,0,0,0 };	//bit7,  notrim 0	trim 1-->FBLO MODE
int bit8[NUM_SITES] = { 0,0,0,0 };	//bit8,  notrim 0	trim 1-->Offset VCMIN
int bit9[NUM_SITES] = { 0,0,0,0 };	//bit9,  notrim 0	trim 1-->VOUT //0X 32BIT VOUT--10 EVEN VOUT(16BIT)--11 ODD VOUT(16BIT)
int bit10[NUM_SITES] = { 0,0,0,0 };	//bit10, notrim 0	trim 1-->VOUT //0X 32BIT VOUT--10 EVEN VOUT(16BIT)--11 ODD VOUT(16BIT)
int bit11[NUM_SITES] = { 0,0,0,0 };	//bit11, notrim 0 trim 1-->Freguency(1M-->2M)
int bit12[NUM_SITES] = { 0,0,0,0 };	//bit12, notrim 0	trim 1-->IPK //00 1A--01 0.5A--10 0.25A--11 1.4A
//int bit13[NUM_SITES] = { 0,0,0,0 };	//bit13, notrim 0	trim 1-->IPK //00 1A--01 0.5A--10 0.25A--11 1.4A, for AA
int bit13[NUM_SITES] = { 1,1,1,1 };	//bit13, notrim 0	trim 1-->IPK //00 1A--01 0.5A--10 0.25A--11 1.4A, for AB
int bit14[NUM_SITES] = { 1,1,1,1 };	//bit14, notrim 0-->Enable,	trim 1-->Disable, PPT

double Target_I = 10;
int QC_Mode = -2;
int EQC_Mode = -2;

////////////// IP
#define SITE_LOOP  for(site=0;site<SITE_NUM;site++)if(pSite->SiteEnable[site])
void FOVI_MEAS(int fFO_JudgeCHh, int mode, double m_t, int m_count, double *result, double unit=1.0);
void FPVI_MEAS(int fFP_ForceCHh, int mode, double m_t, int m_count, double *result, double unit=1.0);
void TMU_MEASURE(int type, int count, double salmple_time, double *result, double unit = 1.0);

void ShowResults(int ParamN,int *rResults,int SubUints,double MultData)				
{				
	for(site=0;site<SITE_NUM;site++)
	{			
		if(pSite->SiteEnable[site])		
			{pSite->RealData[site] = rResults[site];}
	}			
				
	AdToPparam(ParamN,SubUints,MultData);					
}

void ShowResults(int ParamN,double *rResults,int SubUints,double MultData)				
{				
	for(site=0;site<SITE_NUM;site++)
	{			
		if(pSite->SiteEnable[site])		
			{pSite->RealData[site] = rResults[site];}
	}			
				
	AdToPparam(ParamN,SubUints,MultData);					
}

void FPVI_Measure_OS(int pin,double vCurrentValue,double dDLY_AFSETOUTt,double *rRESULTt)
{
	
	//FPVI_SetMode((enum VISource_FPVI)pin, pFV, pFPVI_2V, pFPVI_1mA);
	//DelaymS(2);

	FPVI_SetClamp((enum VISource_FPVI)pin, vCurrentValue / 10e-3 * 100.0, vCurrentValue / 10e-3 * 100.0);
	DelaymS(2);

	FPVI_SetOutVal((enum VISource_FPVI)pin,-2);
	DelaymS(dDLY_AFSETOUTt/*1000*/);
	
	FPVI_MeasureVSamp((enum VISource_FPVI)pin,Average_Value,0.01,10);
	SITE_LOOP{rRESULTt[site]=pSite->RealData[site];}

	FPVI_SetOutVal((enum VISource_FPVI)pin,0.0);
	DelaymS(0.5);

	//FPVI_SetMode((enum VISource_FPVI)pin, pFV, pFPVI_2V, pFPVI_10mA);
	//DelaymS(2);
}

void FOVI_Measure_OS(int pin, double vCurrentValue, double dDLY_AFSETOUTt, double *rRESULTt)
{

	//FOVI_SetMode((enum VISource_FOVI)pin, pFV, pFOVI_2V, pFOVI_1mA);
	//DelaymS(2);

	FOVI_SetClamp((enum VISource_FOVI)pin, vCurrentValue / 10e-3 * 100.0, vCurrentValue / 10e-3 * 100.0);
	DelaymS(2);

	FOVI_SetOutVal((enum VISource_FOVI)pin, -2);
	DelaymS(dDLY_AFSETOUTt/*1000*/);

	FOVI_MeasureVSamp((enum VISource_FOVI)pin, Average_Value, 0.01, 10);
	SITE_LOOP{ rRESULTt[site] = pSite->RealData[site]; }

	FOVI_SetOutVal((enum VISource_FOVI)pin, 0.0);
	DelaymS(0.5);

	//FOVI_SetMode((enum VISource_FOVI)pin, pFV, pFOVI_2V, pFOVI_10mA);
	//DelaymS(2);
}

void FOVI_MEAS(int fFO_ForceCHh,int mode,double m_t, int m_count, double *result, double unit)
{
	if(mode==0)//MV
	{
		FOVI_MeasureVSamp((enum VISource_FOVI)fFO_ForceCHh, Average_Value, m_t, m_count);
		SITE_LOOP
		{
			result[site] = pSite->RealData[site] * unit;
		}
	}

	if(mode==1)//MI
	{
		FOVI_MeasureISamp((enum VISource_FOVI)fFO_ForceCHh, Average_Value, m_t, m_count);
		SITE_LOOP
		{
			result[site] = pSite->RealData[site] * unit;
		}
	}
}

void FPVI_MEAS(int fFP_ForceCHh, int mode, double m_t, int m_count, double *result, double unit)
{
	if (mode == 0)//MV
	{
		FPVI_MeasureVSamp((enum VISource_FPVI)fFP_ForceCHh, Average_Value, m_t, m_count);
		SITE_LOOP
		{
			result[site] = pSite->RealData[site] * unit;
		}
	}

	if (mode == 1)//MI
	{
		FPVI_MeasureISamp((enum VISource_FPVI)fFP_ForceCHh, Average_Value, m_t, m_count);
		SITE_LOOP
		{
			result[site] = pSite->RealData[site] * unit;
		}
	}
}

void TMU_MEASURE(int type, int count, double salmple_time, double *result, double unit)
{
	if(type==0)//AVERAGE
	{
		TMU_MeasureAver(CH0,salmple_time,count);
		SITE_LOOP
		{
			result[site] = pSite->RealData[site] * unit;
		}
	}
	if(type==1)//SINGLE
	{
		TMU_Measure(CH0);
		SITE_LOOP
		{
			result[site] = pSite->RealData[site] * unit;
		}
	}
}

void Power_init()
{	
	FOVI_SetMode(FO_VIN,   pFV, pFOVI_10V, pFOVI_100mA);
	FPVI_SetMode(FP_SW,    pFV, pFPVI_10V, pFPVI_100mA);
	FOVI_SetMode(FO_RSEL,    pFV, pFOVI_10V, pFOVI_100mA);
	FOVI_SetMode(FO_EN,    pFV, pFOVI_10V, pFOVI_100mA);
	FOVI_SetMode(FO_VOUT,    pFV, pFOVI_10V, pFOVI_100mA);
	DelaymS(5);
	FOVI_Connect(FO_VIN, OFF);
	FPVI_Connect(FP_SW,  OFF);
	FOVI_Connect(FO_RSEL,  OFF);
	FOVI_Connect(FO_EN,  OFF);
	FOVI_Connect(FO_VOUT,  OFF);
	DelaymS(2);
}

void Power_down()
{
	FOVI_SetMode(FO_VIN,   pFV, pFOVI_2V, pFOVI_100mA);
	FPVI_SetMode(FP_SW,    pFV, pFPVI_2V, pFPVI_100mA);
	FOVI_SetMode(FO_RSEL,    pFV, pFOVI_2V, pFOVI_100mA);
	FOVI_SetMode(FO_EN,    pFV, pFOVI_2V, pFOVI_100mA);
	FOVI_SetMode(FO_VOUT,    pFV, pFOVI_2V, pFOVI_100mA);
	DelaymS(1);
	
	FOVI_SetClamp(FO_VIN, 30e-3 / 100e-3 * 100.0, 30e-3 / 100e-3 * 100.0);
	FPVI_SetClamp(FP_SW,  30e-3 / 100e-3 * 100.0, 30e-3 / 100e-3 * 100.0);
	FOVI_SetClamp(FO_RSEL,  30e-3 / 100e-3 * 100.0, 30e-3 / 100e-3 * 100.0);
	FOVI_SetClamp(FO_EN,  30e-3 / 100e-3 * 100.0, 30e-3 / 100e-3 * 100.0);
	FOVI_SetClamp(FO_VOUT,  30e-3 / 100e-3 * 100.0, 30e-3 / 100e-3 * 100.0);
	DelaymS(2);
}

void Power_open()
{
	FOVI_Connect(FO_VIN, OFF);
	FPVI_Connect(FP_SW,  OFF);
	FOVI_Connect(FO_RSEL,  OFF);
	FOVI_Connect(FO_EN,  OFF);
	FOVI_Connect(FO_VOUT,  OFF);
	DelaymS(2);
}

void FLAG_INIT()
{
	for (site = 0; site<NUM_SITES; site++)
	{
		flag[site] = 0;
		if (pSite->SiteEnable[site])
		{
			flag[site] = 1;
		}

	}
}

void DATA_COPY(double *result, double unit = 1.0)
{
	SITE_LOOP{ result[site] = pSite->RealData[site] * unit; }
}

void packagetrim(int time)
{
	j = 0;
	/*AWG_CreateSquareData(Ramp, aaa, 5, 2.5, 20);
	FOVI_AwgLoader(FO_RSEL, "WAVE1", Ramp, aaa);	
	FOVI_AwgSelect(FO_RSEL, 0.13, 0, aaa);
	DelaymS(5);*/
	for (j = 0; j < time; j += 1)
	{
		FOVI_AwgRun(FO_RSEL);
		DelaymS(0.3);
	}
	//FOVI_AwgClear(FO_RSEL);
	FOVI_SetOutVal(FO_RSEL, 5);
	DelaymS(4);
	FOVI_SetOutVal(FO_RSEL, 0);
	DelaymS(1);

	//// VI
	/*j=0;
	for(j=0;j<time;j+=1)
	{
		FOVI_SetOutValSite(FO_RSEL,site, 0.0);
		DelaymS(0.1);
		FOVI_SetOutValSite(FO_RSEL,site, 5.0);
		DelaymS(0.1);
	}
	FOVI_SetOutValSite(FO_RSEL,site, 0.0);
	DelaymS(0.1);
	FOVI_SetOutValSite(FO_RSEL,site, 5.0);
	DelaymS(3.0);
	FOVI_SetOutValSite(FO_RSEL,site, 0.0);
	DelaymS(1.0);	*/
}						  



//StartLot
int StartLot(StructSiteData *pSiteData)
{
	pSite = pSiteData;
	return 0;
}

//StartTest
int StartTest(int iParam = 0)
{
	DIO_Init(0);
	DIO_Init(1);
	DelaymS(2);
	site_all = sitestates_o = sitestates_D = 0;

	for (i = 0; i < NUM_SITES; i++)
	{	
		PG_R_UVLO_SC[i] = 0;
		PG_F_UVLO_SC[i] = 0;
		PG_R_OVP_SC[i] = 0;
		PG_F_OVP_SC[i] = 0;
		tmp_ist[i] = 0;
		Ist[i] = 0;
		PT_VFB[i] = 0;
		OVP_Rising[i]=0;
		OVP_Falling[i]=0;
		OVP_VHYS[i]=0;
		CurrentLimit[i]=0;
		bit1[i] = 0;
		bit2[i] = 0;
		bit3[i] = 0;
		bit4[i] = 0;
		bit5[i] = 0;
		temp[i] = 0;
		site_flag[i] = 0;
		flag[i] = 0;		
	}

	//if (load_pattern == 0)
	//{
	//	int scan_temp = GetSiteState();

	//	SetSiteState(1);
	//	DelaymS(0.1);

	//	DIO_SetPatAdd(0, 0);
	//	DIO_LoadPattern(10, 1, "00000000");//0
	//	DIO_LoadPattern(10, 1, "00000000");//1
	//	DIO_LoadPattern(10, 1, "00001111");//2
	//	DIO_LoadPattern(10, 1, "00001111");//3
	//	SetSiteState(scan_temp);
	//	DelaymS(0.1);
	//	load_pattern = 1;
	//}	

	return 0;
}

//Test function
int DLLTest(StructSiteData *pSiteData, StructParamItemData *pParamData)
{
	BOOL IsOk = TRUE;
	pSite = pSiteData;
	pParam = pParamData;
	HardWareCfg();
	if(pParam->FunctionName == "Note")  {}    //The parameter is described as test item,and the test condition is blank
	else if(pParam->FunctionName == "Nop") {} //This parameter has been tested in other test items,this does not deal whit 
	else if(pParam->FunctionName == "HSRON_TEST")  HSRON_TEST();
	else if(pParam->FunctionName == "LSRON_TEST")  LSRON_TEST();
	else if(pParam->FunctionName == "OUTPUT_Voltage_range")  OUTPUT_Voltage_range();
	else if(pParam->FunctionName == "CurrentTest1_F")  CurrentTest1_F();
	else if(pParam->FunctionName == "OS_TEST")  OS_TEST();
	else if(pParam->FunctionName == "Feedback")  Feedback();
	else if(pParam->FunctionName == "PostPackageTrim")  PostPackageTrim();
	else if(pParam->FunctionName == "PostVFB_Check")  PostVFB_Check();
	else if(pParam->FunctionName == "CurrentTest1")  CurrentTest1();
	else if(pParam->FunctionName == "EN_Threshold")  EN_Threshold();
	else if(pParam->FunctionName == "UVLO_Threshold")  UVLO_Threshold();
	else if(pParam->FunctionName == "SW_OnTime")  SW_OnTime();
	else if(pParam->FunctionName == "OS_TEST_F")  OS_TEST_F();
	else if (pParam->FunctionName == "CHECK_CONTACT")  CHECK_CONTACT();

	else
	{
		//Did not find the matching function,for FAIL processing
		IsOk = FALSE;
		for(int i=0;i<pSite->SiteNum;i++)
			if(pSite->SiteEnable[i] == TRUE)
			{
				pParam->IsPass[i] = FALSE;
				pParam->Bin[i]=8;
			}
	}
	if(pParam->FunctionName != "Note" && pParam->FunctionName != "Nop")
	{
		//int i;
		//for(i = 0;i < 8;i++)	
		//{
		//	DVI_Init(i);
		//	PVI_Init(i);
		//}
		//for(i = 0;i < 32;i++)	
		//{
		//	QVI_Init(i);
		//	OVI_Init(i);
		//}
		//for(i = 0;i < 4;i++)	
		//{
		//	HVI_Init(i);
		//}
		for(VISource_FPVI i = FPVI_CH0;i <= FPVI_CH31;i = (VISource_FPVI)(i+1))	
		{
			FPVI_Init(i);
		}
		for(VISource_FOVI i = FOVI_CH0;i <= FOVI_CH127;i = (VISource_FOVI)(i+1))	
		{
			FOVI_Init(i);
		}
	/*	for(VISource_FHVI i = FHVI_CH0;i <= FHVI_CH15;i = (VISource_FHVI)(i+1))	
		{
			FHVI_Init(i);
		}*/
		CBIT_SRelayOn(-1);
	}
	return IsOk;
}


///////////Add function��///////////////////////////

/************************************************************************
*                                                                       *
*              HardWareCfg                                              *
************************************************************************/
void HardWareCfg()
{
	FPVI_SetChCfg(SITE1, 0, 1);
	FPVI_SetChCfg(SITE2, 2, 3);
	FPVI_SetChCfg(SITE3, 4, 5);
	FPVI_SetChCfg(SITE4, 6, 7);

	FOVI_SetChCfg(SITE1, 0, 1, 2, 3, 4, 5, 6, 7);
	FOVI_SetChCfg(SITE2, 8, 9, 10, 11, 12, 13, 14, 15);
	FOVI_SetChCfg(SITE3, 16, 17, 18, 19, 20, 21, 22, 23);
	FOVI_SetChCfg(SITE4, 24, 25, 26, 27, 28, 29, 30, 31);

	CBIT_SetBitCfg(SITE1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15);
	CBIT_SetBitCfg(SITE2, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31);
	CBIT_SetBitCfg(SITE3, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47);
	CBIT_SetBitCfg(SITE4, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63);

	DIO_SetChCfg(SITE1, 0);
	DIO_SetChCfg(SITE2, 0);
	DIO_SetChCfg(SITE3, 0);
	DIO_SetChCfg(SITE4, 0);

	TMU_SetChCfg(SITE1, 0);
	TMU_SetChCfg(SITE2, 1);
	TMU_SetChCfg(SITE3, 2);
	TMU_SetChCfg(SITE4, 3);
}

void  CHECK_CONTACT()
{
	double SITE_V[NUM_SITES]={0,0,0,0};
	double ipin[NUM_SITES]={0,0,0,0},vpin[NUM_SITES]={0,0,0,0};

	CBIT_RelaySetOn(K16_CONTCHK,-1);
	DelaymS(2);

	FOVI_SetMode(FO_SITCHK, pFI,pFOVI_10V,pFOVI_10mA);
	FOVI_SetMode(FO_CONTCHK,pFI,pFOVI_5V, pFOVI_10mA);
	DelaymS(3);

	FOVI_SetOutValSite(FO_SITCHK,0,5.0/1.0);//1K 
	FOVI_SetOutValSite(FO_SITCHK,1,5.0/2.0);//2K 
	FOVI_SetOutValSite(FO_SITCHK,2,5.0/3.0);//3K 
	FOVI_SetOutValSite(FO_SITCHK,3,5.0/3.9);//3.9K 
	DelaymS(1); 

	FOVI_MEAS(FO_SITCHK, MV, 0.01, 30, SITE_V);
	
	if(SITE_V[0]>4.8&&SITE_V[0]<5.2)
	{	
		SITE_V[0]=1;
	}else{
		SITE_V[0]=0;	
	}

	if(SITE_V[1]>4.8&&SITE_V[1]<5.2)
	{	
		SITE_V[1]=2;
	}else{
		SITE_V[1]=0;	
	}

	if(SITE_V[2]>4.8&&SITE_V[2]<5.2)
	{	
		SITE_V[2]=3;
	}else{
		SITE_V[2]=0;	
	}

	if(SITE_V[3]>4.8&&SITE_V[3]<5.2)
	{	
		SITE_V[3]=4;
	}else{
		SITE_V[3]=0;	
	}

	FOVI_SetOutValSite(FO_SITCHK,0,0);//1K 
	FOVI_SetOutValSite(FO_SITCHK,1,0);//2K 
	FOVI_SetOutValSite(FO_SITCHK,2,0);//3K 
	FOVI_SetOutValSite(FO_SITCHK,3,0);//3.9K 

	FOVI_SetOutVal(FO_CONTCHK,5.0);   
	DelaymS(1);        
	    
	FOVI_MEAS(FO_CONTCHK, MV, 0.01, 30, vpin);
	
	FOVI_SetOutVal(FO_CONTCHK,0.0);     
	DelaymS(0.5); 

	int test_no = 0;
	ShowResults(test_no++, SITE_V, 0, 1);//LOG ITEM 0
	ShowResults(test_no++, vpin, 0, 1);//LOG ITEM 1
}
void  OS_TEST()
{	
	double VIN_GND[NUM_SITES] = { -999,-999,-999,-999 }, SW_GND[NUM_SITES] = { -999,-999,-999,-999 }, RSEL_GND[NUM_SITES] = { -999,-999,-999,-999 };
	double EN_GND[NUM_SITES] = { -999,-999,-999,-999 }, VOUT_GND[NUM_SITES] = { -999,-999,-999,-999 }, SW_VCC[NUM_SITES] = { -999,-999,-999,-999 };
		
	QC_Mode = (int)pParam->TestConditionValue[0];
	EQC_Mode = (int)pParam->TestConditionValue[1];
	if (EQC_Mode) 
	{	
		DelaymS(1000);
	}

	FOVI_SetMode(FO_VIN,  pFV, pFOVI_2V, pFOVI_10mA);
	FPVI_SetMode(FP_SW,   pFV, pFPVI_2V, pFPVI_10mA);
	FOVI_SetMode(FO_EN,   pFV, pFOVI_2V, pFOVI_10mA);
	FOVI_SetMode(FO_VOUT, pFV, pFOVI_2V, pFOVI_10mA);
	FOVI_SetMode(FO_RSEL, pFV, pFOVI_2V, pFOVI_10mA);
	DelaymS(2);
	CBIT_RelaySetOn(K9_VIN, K7_SW, K8_EN, K10_VOUT, K11_RSEL, -1);
	DelaymS(1);

	FOVI_Measure_OS(FO_VIN, 1e-3, 0.5, VIN_GND);
	FOVI_Measure_OS(FO_RSEL, 0.5e-3, 2.0, RSEL_GND);
	FPVI_Measure_OS(FP_SW, 1e-3, 0.5, SW_GND);
	FOVI_Measure_OS(FO_EN, 1e-3,0.5, EN_GND);
	FOVI_Measure_OS(FO_VOUT, 1e-3, 0.5, VOUT_GND);
	FPVI_SetMode(FP_SW, pFI, pFPVI_2V, pFPVI_10mA);
	DelaymS(2);	
	FPVI_SetOutVal(FP_SW, 1);
	DelaymS(2);
	FPVI_MEAS(FP_SW, MV, 0.01, 10, SW_VCC);
	FPVI_SetOutVal(FP_SW, 0);
	DelaymS(0.5);
	FPVI_SetMode(FP_SW, pFV, pFPVI_2V, pFPVI_10mA);
	DelaymS(2);
	CBIT_SRelayOn(-1);
	DelaymS(1);
	
	int test_no = 0;
	ShowResults(test_no++, VIN_GND, 0, 1);//LOG ITEM 0
	ShowResults(test_no++, SW_GND, 0, 1);//LOG ITEM 1
	ShowResults(test_no++, RSEL_GND, 0, 1);//LOG ITEM 2
	ShowResults(test_no++, VOUT_GND, 0, 1);//LOG ITEM 3
	ShowResults(test_no++, EN_GND, 0, 1);//LOG ITEM 4
	ShowResults(test_no++, SW_VCC, 0, 1);//LOG ITEM 5
}

void  Feedback()
{	
	double PreTrimIST[NUM_SITES] = { -999,-999,-999,-999 }, VREF[NUM_SITES] = { -999,-999,-999,-999 };

	FOVI_SetMode(FO_VIN, pFV, pFOVI_10V, pFOVI_1A);
	FOVI_SetMode(FO_EN,  pFV, pFOVI_10V, pFOVI_10mA);
	FOVI_SetMode(FO_RSEL,  pFV, pFOVI_10V, pFOVI_10mA);
	DelaymS(3);
	FOVI_SetClamp(FO_VIN, 100e-3 / 1000e-3 * 100.0, 100e-3 / 1000e-3 * 100.0);
	CBIT_RelaySetOn(K9_VIN, K8_EN, K11_RSEL, /*K4_VIN_C,*/ -1);//SOT563
	DelaymS(2);
	 
	//===== TEST MODE =====
	FOVI_SetOutValSlow(FO_RSEL, 0, 6.5, 0.5);
	DelaymS(0.2);
	FOVI_SetOutValSlow(FO_VIN, 0, 5.0, 0.5);	
	DelaymS(0.2);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(1);
	 
	FOVI_SetOutVal(FO_RSEL, 0);
	DelaymS(1);
	FOVI_SetMode(FO_RSEL, pFV, pFOVI_1V, pFOVI_10uA);
	DelaymS(3);
	FOVI_SetClamp(FO_RSEL, 1e-12 / 10e-6 * 100.0, 1e-12 / 10e-6 * 100.0);
	
	////---------------- VREF --------------------------
	//TM1
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM2
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);
	
	//TM3
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM4, TEST FB
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3); 
	FOVI_MEAS(FO_RSEL, MV, 0.01, 30, VREF,1e3);

	////---------------- IST --------------------------
  // MV
	/*CBIT_RelaySetOn(K2_IST_R, -1);
	DelaymS(3);
	//TM5
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(1);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(1);

	FOVI_MEAS(FO_RSEL, MV, 0.01, 30, PreTrimIST);
	SITE_LOOP
	{
		PreTrimIST[site] = (PreTrimIST[site] / 100e3)*1e6;//R=100K
	}*/
	// MI
	FOVI_ChangeIRang(FO_RSEL, pFOVI_100uA);
	DelaymS(3);

	//TM5, TEST IST
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(1);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(1);
	FOVI_MEAS(FO_RSEL, MI, 0.01, 30, PreTrimIST, -1e3);	// uA
	
	int code_check[4] = { 0,0,0,0 }, check_o;
	SITE_LOOP
	{		
		Ist[site] = PreTrimIST[site];
		tmp_ist[site] = (Ist[site] - Target_I); 
		
		//------------- Trim Code --------------- ,		trim lsb 0.1uA judgement
		if (tmp_ist[site] >0.1)					// decreae
		{
			tmp_ist[site] *= 10;
			code_check[site] = (ceil(tmp_ist[site]))-1;
			if (code_check[site] >= 15)
			{
				bit2[site] = 1;
				bit3[site] = 1;
				bit4[site] = 1;
				bit5[site] = 1;
			}
			else {
				for (i = 0; i < 4; i++)
				{
					check_o = (code_check[site] >> i) & 0x01;
					if (i == 0 && check_o == 1)
					{bit5[site] = 1;}
					if (i == 1 && check_o == 1)
					{bit4[site] = 1;}
					if (i == 2 && check_o == 1)
					{bit3[site] = 1;}
					if (i == 3 && check_o == 1)
					{bit2[site] = 1;}
				}
			}
		}

		if (tmp_ist[site] <-0.1)		// increase
		{				
			tmp_ist[site] *= -10;
			code_check[site] = 16-ceil(tmp_ist[site]);
			bit1[site] = 1;
			if (code_check[site] <= 0)
			{
				bit2[site] = 0;
				bit3[site] = 0;
				bit4[site] = 0;
				bit5[site] = 0;
			}
			else {
				for (i = 0; i < 4; i++)
				{
					check_o = (code_check[site] >> i) & 0x01;
					if (i == 0 && check_o == 1)
					{bit5[site] = 1;}
					if (i == 1 && check_o == 1)
					{bit4[site] = 1;}
					if (i == 2 && check_o == 1)
					{bit3[site] = 1;}
					if (i == 3 && check_o == 1)
					{bit2[site] = 1;}
				}
			}
		}
	}

	FOVI_SetOutVal(FO_EN, 0.0);
	DelaymS(0.2);
	FOVI_SetOutVal(FO_VIN, 0);
	DelaymS(2);
	CBIT_SRelayOn(-1);
	DelaymS(1);

	int test_no = 0;
	ShowResults(test_no++, PreTrimIST, 0, 1);//LOG ITEM 0
	ShowResults(test_no++, VREF, 0, 1);//LOG ITEM 1
}

void  PostPackageTrim()
{	
	FOVI_SetMode(FO_VIN, pFV, pFOVI_10V, pFOVI_1A);
	FOVI_SetMode(FO_EN, pFV, pFOVI_10V, pFOVI_10mA);
	FOVI_SetMode(FO_RSEL, pFV, pFOVI_10V, pFOVI_100mA);
	DelaymS(3);
	FOVI_SetClamp(FO_VIN, 100e-3 / 1000e-3 * 100.0, 100e-3 / 1000e-3 * 100.0);
	CBIT_RelaySetOn(K9_VIN, K8_EN, K11_RSEL, /*K4_VIN_C,*/ -1);//SOT563
	DelaymS(2);   

	//===== TEST MODE =====
	FOVI_SetOutVal(FO_RSEL, 6.5);
	FOVI_SetOutValSlow(FO_VIN, 0, 5.0, 0.5);
	DelaymS(0.5);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(1);
	FOVI_SetOutVal(FO_RSEL, 0.0);
	DelaymS(1);

	//TM1
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM2
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM3
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM4
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM5
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM6
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM7
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);
	//FOVI_SetOutVal(FO_VIN, 6.0); 
	//DelaymS(10);
	
	AWG_CreateSquareData(Ramp, aaa, 5, 2.5, 20);
	FOVI_AwgLoader(FO_RSEL, "WAVE1", Ramp, aaa);
	FOVI_AwgSelect(FO_RSEL, 0.13, 0, aaa);
	DelaymS(5); 

	//===== Trim Bit =====
	FOR_EACH_SITE(site, NUM_SITES)
	{
		BEGIN_SINGLE_SITE(site)
		if(bit1[site]==1)	
		{packagetrim(1);}
		
		if(bit2[site]==1)	
		{packagetrim(2);}
		
		if(bit3[site]==1)	
		{packagetrim(3);}

		if(bit4[site]==1)
		{packagetrim(4);}
		
		if(bit5[site]==1)
		{packagetrim(5);}
       
		if(bit6[site]==1)	 
		{packagetrim(6);}
		
		if(bit7[site]==1)
		{packagetrim(7);}

		if(bit8[site]==1)
		{packagetrim(8);}

		if(bit9[site]==1)
		{packagetrim(9);}

		if(bit10[site]==1)
		{packagetrim(10);}

		if(bit11[site]==1)
		{packagetrim(11);}

		if(bit12[site]==1)
		{packagetrim(12);}

		if(bit13[site]==1)
		{packagetrim(13);}

		if(bit14[site]==1)
		{packagetrim(14);}
		END_SINGLE_SITE()
	}

	FOVI_SetOutVal(FO_RSEL, 0);
	FOVI_SetOutVal(FO_EN, 0);
	//FOVI_ChangeIRang(FO_VIN, pFOVI_10mA);
	//DelaymS(2);
	FOVI_SetOutVal(FO_VIN, 0);
	DelaymS(2);
	CBIT_SRelayOn(-1);
	DelaymS(1);

	int test_no = 0;
	ShowResults(test_no++, bit1, 0, 1);//LOG ITEM 0
	ShowResults(test_no++, bit2, 0, 1);//LOG ITEM 1
	ShowResults(test_no++, bit3, 0, 1);//LOG ITEM 2
	ShowResults(test_no++, bit4, 0, 1);//LOG ITEM 3
	ShowResults(test_no++, bit5, 0, 1);//LOG ITEM 4
	ShowResults(test_no++, bit6, 0, 1);//LOG ITEM 5
	ShowResults(test_no++, bit7, 0, 1);//LOG ITEM 6
	ShowResults(test_no++, bit8, 0, 1);//LOG ITEM 7
	ShowResults(test_no++, bit9, 0, 1);//LOG ITEM 8
	ShowResults(test_no++, bit10, 0, 1);//LOG ITEM 9
	ShowResults(test_no++, bit11, 0, 1);//LOG ITEM 10
	ShowResults(test_no++, bit12, 0, 1);//LOG ITEM 11	
	ShowResults(test_no++, bit13, 0, 1);//LOG ITEM 12	
	ShowResults(test_no++, bit14, 0, 1);//LOG ITEM 13	
}

void  PostVFB_Check()
{	
	double Post_Trim_IST[NUM_SITES] = { -999,-999,-999,-999 };

	FOVI_SetMode(FO_VIN,	pFV, pFOVI_10V, pFOVI_1A);
	FOVI_SetMode(FO_EN,		pFV, pFOVI_10V, pFOVI_10mA);
	FOVI_SetMode(FO_RSEL, pFV, pFOVI_10V, pFOVI_10mA);
	DelaymS(3);
	FOVI_SetClamp(FO_VIN, 100e-3 / 1000e-3 * 100.0, 100e-3 / 1000e-3 * 100.0);
	CBIT_RelaySetOn(K9_VIN, K8_EN, K11_RSEL, /*K4_VIN_C,*/ -1);//SOT563
	DelaymS(2);

	//===== TEST MODE =====
	FOVI_SetOutValSlow(FO_RSEL, 0, 6.5, 0.5);
	DelaymS(0.2);
	FOVI_SetOutValSlow(FO_VIN, 0, 5.0, 0.5);
	DelaymS(0.2);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(1);

	FOVI_SetOutVal(FO_RSEL, 0);
	DelaymS(1);
	FOVI_SetMode(FO_RSEL, pFV, pFOVI_1V, pFOVI_10uA);
	DelaymS(3);
	FOVI_SetClamp(FO_RSEL, 1e-12 / 10e-6 * 100.0, 1e-12 / 10e-6 * 100.0);
	DelaymS(3);

	////---------------- IST --------------------------
	//TM1
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM2
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM3
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM4
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM5
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	FOVI_ChangeIRang(FO_RSEL, pFOVI_100uA);
	DelaymS(3);
	FOVI_MEAS(FO_RSEL, MI, 0.01, 30, Post_Trim_IST, -1e3);
	
	FOVI_SetOutVal(FO_EN, 0.0);
	DelaymS(0.2);
	FOVI_SetOutVal(FO_VIN, 0);
	DelaymS(2);
	CBIT_SRelayOn(-1);
	DelaymS(1);

	int test_no = 0;
	ShowResults(test_no++, Post_Trim_IST, 0, 1);//LOG ITEM 0
}

void  CurrentTest1()
{	
	double IQ_VIN[NUM_SITES] = { -999,-999,-999,-999 }, IQ_VOUT[NUM_SITES] = { -999,-999,-999,-999 }, IQBYP[NUM_SITES] = { -999,-999,-999,-999 };
	double IOUTBYP[NUM_SITES] = { -999,-999,-999,-999 }, ISD[NUM_SITES] = { -999,-999,-999,-999 };

	FOVI_SetMode(FO_VIN,	pFV, pFOVI_5V, pFOVI_1mA);
	FOVI_SetMode(FO_VOUT, pFV, pFOVI_5V, pFOVI_10mA);
	FOVI_SetMode(FO_EN,		pFV, pFOVI_5V, pFOVI_1mA);
	FOVI_SetMode(FO_RSEL, pFV, pFOVI_10V, pFOVI_10mA);
	DelaymS(3);
	CBIT_RelaySetOn(K9_VIN, K8_EN, K11_RSEL, /*K13_RSEL_45K,*//*K12_RSEL_25K,*/ K10_VOUT, -1);
	DelaymS(2);	

	//---------------- IQ ---------------------------
	FOVI_SetOutVal(FO_RSEL, -0.01);//0,260303-2
	DelaymS(0.5);

	//FOVI_SetOutValSlow(FO_VOUT, 0, 4.8, 5.0);
	FOVI_SetOutValSlow(FO_VOUT, 0, 2.8, 5.0);//260303-2
	//FOVI_SetOutVal(FO_EN, 3.0);//AA
	FOVI_SetOutVal(FO_EN, 1.2);//AB
	FOVI_SetOutVal(FO_VIN, 1.2);
	DelaymS(50);
	FOVI_SetOutVal(FO_VOUT, 2.8);

	DelaymS(3);
	FOVI_ChangeIRang(FO_VOUT, pFOVI_1mA);
	FOVI_ChangeIRang(FO_VIN, pFOVI_2uA);
	DelaymS(10.0);
	FOVI_MEAS(FO_VIN, MI, 0.01, 100, IQ_VIN, 1e6);
	FOVI_MEAS(FO_VOUT, MI, 0.01, 100, IQ_VOUT, 1e6);
	FOVI_ChangeIRang(FO_VIN, pFOVI_1mA);
	DelaymS(3.0);
	DelaymS(30.0);
	//-------------------- IQ_BTYPASS ---------------------
	//FOVI_ChangeIRang(FO_VOUT, pFOVI_10mA);
	//DelaymS(10.0);

	//FOVI_SetOutValSlow(FO_VOUT, 0, 4.6, 5.0);
	FOVI_SetOutValSlow(FO_VOUT, 0, 3.3, 5.0);//260303-2
	FOVI_SetOutVal(FO_EN, 3.0);
	FOVI_SetOutVal(FO_VIN, 3.0);
	DelaymS(1.5);
	FOVI_SetOutVal(FO_VOUT, 3.3);
	DelaymS(20);
	//FOVI_ChangeIRang(FO_VOUT, pFOVI_10uA);
	FOVI_ChangeIRang(FO_VOUT, pFOVI_1mA);

	DelaymS(2);
	FOVI_MEAS(FO_VOUT, MI, 0.01, 100, IOUTBYP, 1e6);
 	FOVI_MEAS(FO_VIN, MI, 0.01, 100, IQBYP, 1e6);

	//-------------------- ISD ---------------------
	FOVI_SetOutVal(FO_VOUT, 4.8);
	DelaymS(0.5);
	FOVI_SetOutVal(FO_VIN, 3.6);
	DelaymS(0.5);
	FOVI_SetOutVal(FO_EN, 0.0);
	DelaymS(2);
	FOVI_SetOutVal(FO_VOUT, 0.0);
	DelaymS(1);
	FOVI_ChangeIRang(FO_VIN, pFOVI_10uA);
	DelaymS(3);
	FOVI_MEAS(FO_VIN, MI, 0.01, 300, ISD, 1e6);

	FOVI_ChangeIRang(FO_VIN, pFOVI_10mA);
	DelaymS(2);
	FOVI_SetOutVal(FO_VIN, 0.0);
	DelaymS(1);
	CBIT_SRelayOn(-1);
	DelaymS(1);

	SITE_LOOP
	{
		IQBYP[site] += 35;//offset for rd corr
		IOUTBYP[site] += 130;//offset for rd corr

	}
	int test_no = 0;
	ShowResults(test_no++, IQ_VIN, 0, 1);//LOG ITEM 0
	ShowResults(test_no++, IQ_VOUT, 0, 1);//LOG ITEM 1
	ShowResults(test_no++, IQBYP, 0, 1);//LOG ITEM 2
	ShowResults(test_no++, IOUTBYP, 0, 1);//LOG ITEM 3
	ShowResults(test_no++, ISD, 0, 1);//LOG ITEM 4
}

void  EN_Threshold()
{	
	double EN_VIH_1V[NUM_SITES] = { -999,-999,-999,-999 }, EN_VIL_1V[NUM_SITES] = { -999,-999,-999,-999 }, EN_VIH_2V[NUM_SITES] = { -999,-999,-999,-999 }, EN_VIL_2V[NUM_SITES] = { -999,-999,-999,-999 };
	double EN_PD_R[NUM_SITES] = { -999,-999,-999,-999 }, IEN[NUM_SITES] = { -999,-999,-999,-999 }, EN_IEN[NUM_SITES] = { -999,-999,-999,-999 };
	FLAG_INIT();
	sitestates_D = GetSiteState();

	FOVI_SetMode(FO_VIN, pFV, pFOVI_10V, pFOVI_1mA);
	FOVI_SetMode(FO_EN, pFV, pFOVI_10V, pFOVI_1mA);
	FOVI_SetMode(FO_VOUT, pFV, pFOVI_10V, pFOVI_10mA);//AB
	DelaymS(3);
	//FOVI_SetClamp(FO_VIN, 200e-3 / 1 * 100.0, 200e-3 / 1 * 100.0);
	CBIT_RelaySetOn(K9_VIN, K8_EN, -1);//AA
	CBIT_RelaySetOn(K9_VIN, K8_EN, K10_VOUT, /*K12_RSEL_25K,*/ -1);//AB
	DelaymS(2);
		
	FOVI_SetOutVal(FO_EN, 1.0);
	DelaymS(1);
	FOVI_SetOutVal(FO_VIN, 1.0);
	DelaymS(2);  
	FOVI_SetOutVal(FO_VOUT, 2.0);
	DelaymS(0.5);

	
	//--------------------- EN Threshold_VIN_1V -------------------
	//--------------------- EN Rising ---------------------- 
	//for (scan_val = 0.68; scan_val <= 0.9; scan_val +=10e-3)
	for (scan_val = 0.6; scan_val >= 0.3; scan_val += -10e-3)//260303-2
  {       
		FOVI_SetOutVal(FO_EN, scan_val);
    DelaymS(0.5);	
		//FOVI_MeasureISamp(FO_VIN, Average_Value, 0.01, 10);//AA
		FOVI_MeasureISamp(FO_VOUT, Average_Value, 0.01, 10);//AB

		SITE_LOOP
		{ 
			if ((pSite->RealData[site] >2.0)&&(flag[site]==1))// 2mA
			{	EN_VIH_1V[site] = scan_val;
				flag[site] = pSite->SiteEnable[site] = 0;}
		}
        if ((flag[0] == 0) && (flag[1] == 0) && (flag[2] == 0) && (flag[3] == 0))
        {break;}
  }
    SetSiteState(sitestates_D); 
    FLAG_INIT();
	
	//--------------------- EN Falling ----------------------
	FOVI_SetOutVal(FO_EN, 0.6);
	DelaymS(1.0);
	
	//for (scan_val = 0.5; scan_val >= 0.3; scan_val -=10e-3)
	for (scan_val = 0.5; scan_val <= 0.95; scan_val += 10e-3)
	{
		FOVI_SetOutVal(FO_EN,scan_val);		
    DelaymS(0.1);	
		//FOVI_MeasureISamp(FO_VIN, Average_Value, 0.01, 10);//AA
		FOVI_MeasureISamp(FO_VOUT, Average_Value, 0.01, 10);//AB

		SITE_LOOP
		{
			//if ((pSite->RealData[site] <0.05)&&(flag[site]==1))
			if ((pSite->RealData[site] <0.5) && (flag[site] == 1))//500uA
			{	EN_VIL_1V[site] = scan_val;
				flag[site] = pSite->SiteEnable[site] = 0;}
		}
        if ((flag[0] == 0) && (flag[1] == 0) && (flag[2] == 0) && (flag[3] == 0))
        {break;}
    }
    SetSiteState(sitestates_D);
    FLAG_INIT();
	

		//--------------------- EN Threshold_VIN_2V -------------------
		//--------------------- EN Rising ----------------------
		FOVI_SetOutVal(FO_VIN, 2.0);
		DelaymS(1);
		FOVI_SetOutVal(FO_EN, 0.5);
		DelaymS(1);

		for (scan_val = 0.6; scan_val >= 0.3; scan_val += -10e-3)//260303-2
		{
			FOVI_SetOutVal(FO_EN, scan_val);
			DelaymS(0.5);
			FOVI_MeasureISamp(FO_VOUT, Average_Value, 0.01, 10);//AB

			SITE_LOOP
			{
				if ((pSite->RealData[site] >2.0) && (flag[site] == 1))// 2mA
				{
					EN_VIH_2V[site] = scan_val;
					flag[site] = pSite->SiteEnable[site] = 0;
				}
			}
				if ((flag[0] == 0) && (flag[1] == 0) && (flag[2] == 0) && (flag[3] == 0))
				{
					break;
				}
		}
		SetSiteState(sitestates_D);
		FLAG_INIT();

/*
		//for (scan_val = 0.68; scan_val <= 0.9; scan_val += 10e-3)
		for (scan_val = 0.5; scan_val <= 0.9; scan_val += 10e-3)//260303-2
		{
			FOVI_SetOutVal(FO_EN, scan_val);
			DelaymS(0.5);
			FOVI_MeasureISamp(FO_VIN, Average_Value, 0.01, 10);

			SITE_LOOP
			{
				if ((pSite->RealData[site] >0.2) && (flag[site] == 1))
				{
					EN_VIH_2V[site] = scan_val;
					flag[site] = pSite->SiteEnable[site] = 0;
				}
			}
				if ((flag[0] == 0) && (flag[1] == 0) && (flag[2] == 0) && (flag[3] == 0))
				{
					break;
				}
		}
		SetSiteState(sitestates_D);
		FLAG_INIT();
*/
		//--------------------- EN Falling ----------------------
		FOVI_SetOutVal(FO_EN, 0.78);
		DelaymS(1.0);
		FOVI_SetOutVal(FO_EN, 0.68);
		DelaymS(1.0);
		FOVI_SetOutVal(FO_EN, 0.58);
		DelaymS(1.0);
		FOVI_SetOutVal(FO_EN, 0.5);
		DelaymS(1.0);


		//for (scan_val = 0.5; scan_val >= 0.3; scan_val -=10e-3)
		for (scan_val = 0.4; scan_val <= 0.95; scan_val += 10e-3)
		{
			FOVI_SetOutVal(FO_EN, scan_val);
			DelaymS(0.1);
			//FOVI_MeasureISamp(FO_VIN, Average_Value, 0.01, 10);//AA
			FOVI_MeasureISamp(FO_VOUT, Average_Value, 0.01, 10);//AB

			SITE_LOOP
			{
				if ((pSite->RealData[site] <0.5) && (flag[site] == 1))//500uA
				{
					EN_VIL_2V[site] = scan_val;
					flag[site] = pSite->SiteEnable[site] = 0;
				}
			}
				if ((flag[0] == 0) && (flag[1] == 0) && (flag[2] == 0) && (flag[3] == 0))
				{
					break;
				}
		}
		SetSiteState(sitestates_D);
		FLAG_INIT();


/*
		for (scan_val = 0.5; scan_val >= 0.3; scan_val -= 10e-3)
		{
			FOVI_SetOutVal(FO_EN, scan_val);
			DelaymS(0.1);
			FOVI_MeasureISamp(FO_VIN, Average_Value, 0.01, 10);

			SITE_LOOP
			{
				if ((pSite->RealData[site] <0.1) && (flag[site] == 1))
				{
					EN_VIL_2V[site] = scan_val;
					flag[site] = pSite->SiteEnable[site] = 0;
				}
			}
				if ((flag[0] == 0) && (flag[1] == 0) && (flag[2] == 0) && (flag[3] == 0))
				{
					break;
				}
		}
		SetSiteState(sitestates_D);
		FLAG_INIT();
*/
	//---------------- EN Pull down Resistor ------------------------------
	FOVI_SetOutValSlow(FO_VIN, 0, 5.0, 0.5);
	FOVI_SetOutVal(FO_EN,0.3);
	DelaymS(0.5);
	FOVI_ChangeIRang(FO_EN,pFOVI_100uA);
	DelaymS(1);
	FOVI_MeasureISamp(FO_EN,Average_Value,0.01,20);
	FOVI_ChangeIRang(FO_EN, pFOVI_10mA);
	DelaymS(1);
	SITE_LOOP
	{
		IEN[site]=pSite->RealData[site];
		EN_PD_R[site]=(0.3/fabs(IEN[site]+0.9e-9));
	}
	double EN_IEN1[NUM_SITES] = { -999,-999,-999,-999 }, EN_IEN2[NUM_SITES] = { -999,-999,-999,-999 }, EN_IEN3[NUM_SITES] = { -999,-999,-999,-999 };
	//--------------------- IEN -------------------
	FOVI_SetOutVal(FO_EN, 5);
	DelaymS(1);
	FOVI_ChangeIRang(FO_EN, pFOVI_10uA);
	DelaymS(20);
	FOVI_MEAS(FO_EN, MI, 0.01, 100, EN_IEN1, 1e6);
	FOVI_MEAS(FO_EN, MI, 0.01, 300, EN_IEN, 1e6);
	FOVI_ChangeIRang(FO_EN, pFOVI_10mA);
	DelaymS(1);
	FOVI_SetOutVal(FO_EN, 0);
	FOVI_SetOutVal(FO_VIN, 0);
	DelaymS(2);
	CBIT_SRelayOn(-1);
	DelaymS(1);

	int test_no = 0;
	ShowResults(test_no++, EN_VIL_1V, 0, 1);//LOG ITEM 0
	ShowResults(test_no++, EN_VIH_1V, 0, 1);//LOG ITEM 1
	ShowResults(test_no++, EN_VIL_2V, 0, 1);//LOG ITEM 2
	ShowResults(test_no++, EN_VIH_2V, 0, 1);//LOG ITEM 3
	ShowResults(test_no++, EN_PD_R, 0, 1);//LOG ITEM 4
	ShowResults(test_no++, EN_IEN, 0, 1);//LOG ITEM 5

}

void  UVLO_Threshold()
{	
	double VUVLO[NUM_SITES] = { -999,-999,-999,-999 }, VIN_MIN[NUM_SITES] = { -999,-999,-999,-999 }, VIN_OVPH[NUM_SITES] = { -999,-999,-999,-999 }, VIN_OVPL[NUM_SITES] = { -999,-999,-999,-999 };
	FLAG_INIT();
	sitestates_D = GetSiteState();

	FOVI_SetMode(FO_VIN, pFV, pFOVI_10V, pFOVI_100mA);
	FOVI_SetMode(FO_EN, pFV, pFOVI_10V, pFOVI_1mA);
	FOVI_SetMode(FO_VOUT, pFV, pFOVI_5V, pFOVI_100mA);
	DelaymS(3);
	FOVI_SetClamp(FO_VIN, 50e-3 / 100e-3 * 100.0, 50e-3 / 100e-3 * 100.0);
	CBIT_RelaySetOn(K9_VIN, K8_EN, K10_VOUT, /*K11_RSEL,*/ /*K4_VIN_C,*/ K12_RSEL_25K, -1);
	DelaymS(2);

	FOVI_SetOutValSlow(FO_VIN, 0, 2.0, 0.2);
	FOVI_SetOutVal(FO_EN, 2.0);
	DelaymS(0.2);
	FOVI_SetOutVal(FO_VOUT, 2.0);
	DelaymS(0.5);
	FOVI_SetOutVal(FO_VIN, 0.5);
	DelaymS(2.0);

	//--------------------- VUVLO ----------------------
	for (scan_val = 0.5; scan_val >= 0.1; scan_val -=5e-3)
  {       
		FOVI_SetOutVal(FO_VIN,scan_val);		
    DelaymS(0.3);	
		FOVI_MeasureISamp(FO_VOUT, Average_Value, 0.01, 10);

		SITE_LOOP
		{
			if ((pSite->RealData[site] >=2.0)&&(flag[site]==1))
			{	VUVLO[site] = scan_val;
				flag[site] = pSite->SiteEnable[site] = 0;}
		}
        if ((flag[0] == 0) && (flag[1] == 0) && (flag[2] == 0) && (flag[3] == 0))
        {break;}
    }
    SetSiteState(sitestates_D);
    FLAG_INIT();
	
	//--------------------- VIN ----------------------
	FOVI_SetOutVal(FO_VIN,0.35);		
  DelaymS(2.0);	
	
	for (scan_val = 0.35; scan_val <= 1.0; scan_val +=2e-3)
  {       
		FOVI_SetOutVal(FO_VIN,scan_val);		
    DelaymS(0.3);	
		FOVI_MeasureISamp(FO_VOUT, Average_Value, 0.01, 10);

	SITE_LOOP
	{
		if ((pSite->RealData[site] <=0.5)&&(flag[site]==1))
		{	VIN_MIN[site] = scan_val;
			flag[site] = pSite->SiteEnable[site] = 0;}
	}
    if ((flag[0] == 0) && (flag[1] == 0) && (flag[2] == 0) && (flag[3] == 0))
    {break;}
   }
   SetSiteState(sitestates_D);
   FLAG_INIT();

	//==================== VIN OVPH ============================
	FOVI_SetOutVal(FO_VIN,4.0);		
  DelaymS(2.0);	
	
	for (scan_val = 5.0; scan_val <= 7.0; scan_val +=10e-3)
	{
		FOVI_SetOutVal(FO_VIN,scan_val);		
    DelaymS(0.5);	
		FOVI_MeasureISamp(FO_VOUT, Average_Value, 0.01, 10);

		SITE_LOOP 
		{
			if ((pSite->RealData[site] >10)&&(flag[site]==1))
			{	VIN_OVPH[site] = scan_val;
				flag[site] = pSite->SiteEnable[site] = 0;}
		}
        if ((flag[0] == 0) && (flag[1] == 0) && (flag[2] == 0) && (flag[3] == 0))
        {break;}
  }
  SetSiteState(sitestates_D);
  FLAG_INIT();

	//==================== VIN OVPL ============================
	FOVI_SetOutVal(FO_VIN, 7.0);
	DelaymS(2.0);

	for (scan_val = 6.5; scan_val >= 5.0; scan_val -= 10e-3)
	{
		FOVI_SetOutVal(FO_VIN, scan_val);
		DelaymS(0.5);
		FOVI_MeasureISamp(FO_VOUT, Average_Value, 0.01, 10);

		SITE_LOOP
		{
			if ((pSite->RealData[site] <1.0) && (flag[site] == 1))
			{
				VIN_OVPL[site] = scan_val;
				flag[site] = pSite->SiteEnable[site] = 0;
			}
		}
			if ((flag[0] == 0) && (flag[1] == 0) && (flag[2] == 0) && (flag[3] == 0))
			{
				break;
			}
	}
	SetSiteState(sitestates_D);
	FLAG_INIT();



	FOVI_SetOutVal(FO_VOUT, 0);
	FOVI_SetOutVal(FO_EN, 0);
	FOVI_SetOutVal(FO_VIN, 0);
	DelaymS(2);
	CBIT_SRelayOn(-1);
	DelaymS(1);
	 
	int test_no = 0;
	ShowResults(test_no++, VUVLO, 0, 1);//LOG ITEM 0
	ShowResults(test_no++, VIN_MIN, 0, 1);//LOG ITEM 1
	ShowResults(test_no++, VIN_OVPH, 0, 1);//LOG ITEM 2
	ShowResults(test_no++, VIN_OVPL, 0, 1);//LOG ITEM 2
}

void  SW_OnTime()
{	
	double SW_OnTime[NUM_SITES] = { -999,-999,-999,-999 }, SW_OffTime[NUM_SITES] = { -999,-999,-999,-999 };
	double SW_Freg[NUM_SITES] = { -999,-999,-999,-999 };

	FOVI_SetMode(FO_VIN,	pFV, pFOVI_10V, pFOVI_100mA);
	FOVI_SetMode(FO_EN,		pFV, pFOVI_10V, pFOVI_10mA);
	FOVI_SetMode(FO_RSEL, pFV, pFOVI_10V, pFOVI_10mA);
	FOVI_SetMode(FO_VOUT, pFV, pFOVI_5V,	pFOVI_1mA);
	DelaymS(3);
	//FOVI_SetClamp(FO_VIN, 200e-3 / 1 * 100.0, 200e-3 / 1 * 100.0);
	//CBIT_RelaySetOn(K9_VIN, K8_EN, K10_VOUT, K11_RSEL, /*K4_VIN_C,*/ K15_RSEL_TA, -1);//SOT563
	CBIT_RelaySetOn(K9_VIN, K8_EN, K10_VOUT, K11_RSEL, K4_VIN_C, K14_RSEL_155K,K15_RSEL_TA, -1);//SOT563
	DelaymS(2);

	//===== TEST MODE =====
	//FOVI_SetOutValSlow(FO_RSEL, 0, 6.5, 0.5);
	FOVI_SetOutValSlow(FO_VIN, 0, 5.0, 0.5);
	DelaymS(0.2);
	//FOVI_SetOutVal(FO_VOUT, 2.0);//AA
	//FOVI_SetOutVal(FO_VOUT, 3.5);//AB
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(1);
	
	CBIT_RelaySetOff(K14_RSEL_155K, -1);//SOT563
	DelaymS(2);
	
	FOVI_SetOutValSlow(FO_RSEL, 0, 6.5, 0.5);
	////CBIT_RelaySetOff(K11_RSEL, -1);
	DelaymS(2);
	//FOVI_SetOutValSlow(FO_RSEL, 0, 0.63, 0.5);
	//DelaymS(0.2);
	//CBIT_RelaySetOff(K11_RSEL, -1);
	//DelaymS(2);

	//TM1
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM2
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);


	//TM3
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM4
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM5
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM6
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(1);

	//CBIT_RelaySetOff(K11_RSEL, -1);
	//DelaymS(2);

	FOVI_SetOutVal(FO_VIN, 3.0);//AB
	//FOVI_SetOutVal(FO_VOUT, 2.8);
	FOVI_SetOutVal(FO_VOUT, 3.5);
	DelaymS(1.5); 
	 
	CBIT_RelaySetOff(K11_RSEL, -1);
	DelaymS(2);

	//-------------- SW On/Off Time ------------------------------
	//TMU_SetMode(CH0, pTMU_HighLevel, pImpedance_1MOhm, pTMU_Vrange_10V, pFilter_0ns, 3.1, 2.5, 0.001);
	TMU_SetMode(CH0, pTMU_HighLevel, pImpedance_1MOhm, pTMU_Vrange_10V, pFilter_0ns, 2.7 , 2.6, 0.001);
	DelaymS(3);
	TMU_MEASURE(1, 10, 0.02, SW_OnTime,1e3);

	TMU_SetMode(CH0, pTMU_LowLevel, pImpedance_1MOhm, pTMU_Vrange_10V, pFilter_0ns, 2.4, 3.4, 0.001);
	DelaymS(3);
	TMU_MEASURE(1, 10, 0.02, SW_OffTime,1e6);
	 
	SITE_LOOP
	{
		SW_Freg[site] = (1/SW_OnTime[site])*1e3;
	}  

	FOVI_SetOutVal(FO_VOUT, 0.0);
	FOVI_SetOutVal(FO_RSEL, 0.0);
	DelaymS(0.5);
	FOVI_SetOutVal(FO_VIN, 0);
	DelaymS(2);
	CBIT_SRelayOn(-1);
	DelaymS(1);

	int test_no = 0;
	ShowResults(test_no++, SW_OnTime, 0, 1);//LOG ITEM 0
	ShowResults(test_no++, SW_OffTime, 0, 1);//LOG ITEM 1
	ShowResults(test_no++, SW_Freg, 0, 1);//LOG ITEM 2	
}

void  OS_TEST_F()
{	
	double VIN_GND_F[NUM_SITES] = { -999,-999,-999,-999 }, SW_GND_F[NUM_SITES] = { -999,-999,-999,-999 }, RSEL_GND_F[NUM_SITES] = { -999,-999,-999,-999 };
	double EN_GND_F[NUM_SITES] = { -999,-999,-999,-999 }, VOUT_GND_F[NUM_SITES] = { -999,-999,-999,-999 }, SW_VCC_F[NUM_SITES] = { -999,-999,-999,-999 };

	FOVI_SetMode(FO_VIN, pFV, pFOVI_2V, pFOVI_10mA);
	FPVI_SetMode(FP_SW, pFV, pFPVI_2V, pFPVI_10mA);
	FOVI_SetMode(FO_EN, pFV, pFOVI_2V, pFOVI_10mA);
	FOVI_SetMode(FO_VOUT, pFV, pFOVI_2V, pFOVI_10mA);
	FOVI_SetMode(FO_RSEL, pFV, pFOVI_2V, pFOVI_10mA);
	DelaymS(2);
	CBIT_RelaySetOn(K9_VIN, K7_SW, K8_EN, K10_VOUT, K11_RSEL, -1);
	DelaymS(1);

	FOVI_Measure_OS(FO_VIN, 1e-3, 0.5, VIN_GND_F);
	FOVI_Measure_OS(FO_RSEL, 0.5e-3, 2.0, RSEL_GND_F);
	FPVI_Measure_OS(FP_SW, 1e-3, 0.5, SW_GND_F);
	FOVI_Measure_OS(FO_EN, 1e-3, 0.5, EN_GND_F);
	FOVI_Measure_OS(FO_VOUT, 1e-3, 0.5, VOUT_GND_F);
	FPVI_SetMode(FP_SW, pFI, pFPVI_2V, pFPVI_10mA);
	DelaymS(2);
	FPVI_SetOutVal(FP_SW, 1);
	DelaymS(2);
	FPVI_MEAS(FP_SW, MV, 0.01, 10, SW_VCC_F);
	FPVI_SetOutVal(FP_SW, 0);
	DelaymS(0.5);
	FPVI_SetMode(FP_SW, pFV, pFPVI_2V, pFPVI_10mA);
	DelaymS(2);
	CBIT_SRelayOn(-1);
	DelaymS(1);

	int test_no = 0;
	ShowResults(test_no++, VIN_GND_F, 0, 1);//LOG ITEM 0
	ShowResults(test_no++, SW_GND_F, 0, 1);//LOG ITEM 1
	ShowResults(test_no++, RSEL_GND_F, 0, 1);//LOG ITEM 2
	ShowResults(test_no++, VOUT_GND_F, 0, 1);//LOG ITEM 3
	ShowResults(test_no++, EN_GND_F, 0, 1);//LOG ITEM 4
	ShowResults(test_no++, SW_VCC_F, 0, 1);//LOG ITEM 5
}

void  CurrentTest1_F()
{
	double ISD_F[NUM_SITES] = { -999,-999,-999,-999 }, IQ_F[NUM_SITES] = { -999,-999,-999,-999 }, HS_Leak_F[NUM_SITES] = { -999,-999,-999,-999 };
	double LS_Leak_F[NUM_SITES] = { -999,-999,-999,-999 };

	
	int test_no = 0;
	ShowResults(test_no++, ISD_F, 0, 1);//LOG ITEM 0
	ShowResults(test_no++, IQ_F, 0, 1);//LOG ITEM 1
	ShowResults(test_no++, HS_Leak_F, 0, 1);//LOG ITEM 2
	ShowResults(test_no++, LS_Leak_F, 0, 1);//LOG ITEM 3
}

void  OUTPUT_Voltage_range()
{
	double VOUT_25K[NUM_SITES] = { -999,-999,-999,-999 }, VOUT_45K[NUM_SITES] = { -999,-999,-999,-999 }, VOUT_155K[NUM_SITES] = { -999,-999,-999,-999 };
	double Accu_25K[NUM_SITES] = { -999,-999,-999,-999 }, Accu_45K[NUM_SITES] = { -999,-999,-999,-999 }, Accu_155K[NUM_SITES] = { -999,-999,-999,-999 };
	double VOUT_RDIS[NUM_SITES] = { -999,-999,-999,-999 }, IVOUT[NUM_SITES] = { -999,-999,-999,-999 };
	FLAG_INIT();
	sitestates_D = GetSiteState();

	FOVI_SetMode(FO_VIN, pFV, pFOVI_10V, pFOVI_1A);
	FOVI_SetMode(FO_EN, pFV, pFOVI_10V, pFOVI_10mA);
	FOVI_SetMode(FO_VOUT, pFV, pFOVI_10V, pFOVI_1A);
	DelaymS(3);
	//FOVI_SetClamp(FO_VIN, 500e-3 / 1 * 100.0, 500e-3 / 1 * 100.0);
	CBIT_RelaySetOn(K9_VIN, K8_EN, K10_VOUT, /*K4_VIN_C,*/ K12_RSEL_25K,-1);
	DelaymS(2);
		
	FOVI_SetOutVal(FO_VOUT, 2.91);
	DelaymS(5.0);
	FOVI_SetOutVal(FO_EN, 3.0);
	DelaymS(2);
	FOVI_SetOutValSlow(FO_VIN, 0.0, 1.8,2);
	DelaymS(2);
	FOVI_ChangeIRang(FO_VOUT, pFOVI_1mA);
	DelaymS(3);
	//--------------------- VOUT_25K(VOUT=2.8V) ---------------------- 
	for (scan_val = 2.91; scan_val >= 2.68; scan_val -=2e-3)
	{       
		FOVI_SetOutVal(FO_VOUT,scan_val);		
	  DelaymS(0.5);	
		FOVI_MeasureISamp(FO_VOUT, Average_Value, 0.01, 100);
   
		SITE_LOOP
		{
			if ((pSite->RealData[site] >0.2)&&(flag[site]==1))
			{	VOUT_25K[site] = scan_val;
				flag[site] = pSite->SiteEnable[site] = 0;}
		}
				if ((flag[0] == 0) && (flag[1] == 0) && (flag[2] == 0) && (flag[3] == 0))
			  {break;}
	}   
	SetSiteState(sitestates_D);
	FLAG_INIT();

	FOVI_SetOutVal(FO_VOUT, 0);
	DelaymS(0.2);
	FOVI_SetOutVal(FO_EN, 0);
	FOVI_SetOutVal(FO_VIN, 0);
	DelaymS(0.5);
	CBIT_RelaySetOff(K12_RSEL_25K,-1);
	CBIT_RelaySetOn(K13_RSEL_45K,-1);
	FOVI_ChangeIRang(FO_VOUT, pFOVI_1A);
	DelaymS(2);
	FOVI_SetOutVal(FO_VOUT, 3.41);
	DelaymS(5.0);
	FOVI_SetOutVal(FO_EN, 3.0);
	DelaymS(2);
	FOVI_SetOutValSlow(FO_VIN, 0.0, 1.8, 2);
	DelaymS(2);
	FOVI_ChangeIRang(FO_VOUT, pFOVI_1mA); 
	DelaymS(3);
	//--------------------- VOUT_45K(VOUT=3.3V) ---------------------- 
	for (scan_val = 3.41; scan_val >= 3.18; scan_val -= 2e-3)
	{
		FOVI_SetOutVal(FO_VOUT, scan_val);
		DelaymS(0.5);
		FOVI_MeasureISamp(FO_VOUT, Average_Value, 0.01, 100);

		SITE_LOOP
		{
			if ((pSite->RealData[site] >0.2) && (flag[site] == 1))
			{
				VOUT_45K[site] = scan_val;
				flag[site] = pSite->SiteEnable[site] = 0;
			}
		}
			if ((flag[0] == 0) && (flag[1] == 0) && (flag[2] == 0) && (flag[3] == 0))
			{
				break;
			}
	}
	SetSiteState(sitestates_D);
	FLAG_INIT();
	
	FOVI_SetOutVal(FO_VOUT, 0);
	DelaymS(0.2);
	FOVI_SetOutVal(FO_EN, 0);
	FOVI_SetOutVal(FO_VIN, 0);
	DelaymS(0.5);
	CBIT_RelaySetOff(K13_RSEL_45K, -1);
	CBIT_RelaySetOn(K14_RSEL_155K, -1);
	FOVI_ChangeIRang(FO_VOUT, pFOVI_1A);
	DelaymS(2);
	FOVI_SetOutVal(FO_VOUT, 5.11);
	DelaymS(5.0);
	FOVI_SetOutVal(FO_EN, 3.0);
	DelaymS(2);
	FOVI_SetOutValSlow(FO_VIN, 0.0, 1.8, 2);
	DelaymS(2);
	FOVI_ChangeIRang(FO_VOUT, pFOVI_1mA);
	DelaymS(3);
	//--------------------- VOUT_155K(VOUT=5.0V) ---------------------- 
	for (scan_val = 5.11; scan_val >= 4.88; scan_val -= 2e-3)
	{
		FOVI_SetOutVal(FO_VOUT, scan_val);
		DelaymS(0.5);
		FOVI_MeasureISamp(FO_VOUT, Average_Value, 0.01, 100);

		SITE_LOOP
		{
			if ((pSite->RealData[site] >0.2) && (flag[site] == 1))
			{
				VOUT_155K[site] = scan_val;
				flag[site] = pSite->SiteEnable[site] = 0;
			}
		}
			if ((flag[0] == 0) && (flag[1] == 0) && (flag[2] == 0) && (flag[3] == 0))
			{
				break;
			}
	}
	SetSiteState(sitestates_D);
	FLAG_INIT();
	
	////FOVI_SetOutVal(FO_VOUT, 0);
	////DelaymS(0.2);
	////FOVI_SetOutVal(FO_EN, 0);
	////DelaymS(0.2);
	////
	//////--------------------- VOUT_RDIS ---------------------- 
	////FOVI_SetOutVal(FO_EN, 0);
	////DelaymS(0.2);
	////FOVI_SetOutVal(FO_VIN, 0);
	////DelaymS(0.5);
	CBIT_SRelayOn(-1);
	DelaymS(200);
	

	FOVI_SetMode(FO_VIN, pFV, pFOVI_2V, pFOVI_10mA);
	FOVI_SetMode(FO_EN, pFV, pFOVI_5V, pFOVI_10mA);
	FOVI_SetMode(FO_VOUT, pFV, pFOVI_2V, pFOVI_10mA);
	//FOVI_SetMode(FO_VOUT, pFI, pFOVI_5V, pFOVI_10mA);
	DelaymS(3);
	DelaymS(10);
	//CBIT_RelaySetOn(K9_VIN, K8_EN, K10_VOUT, K4_VIN_C, -1);
	////CBIT_RelaySetOn(K9_VIN, K8_EN, K10_VOUT, -1);// , K1_VOUT_C, K4_VIN_C, -1);//AA
	CBIT_RelaySetOn(K8_EN, K10_VOUT, K1_VOUT_C , K4_VIN_C ,-1);// , K1_VOUT_C, K4_VIN_C, -1);//AB, RELEASE VIN
	DelaymS(2);


	//FOVI_SetOutVal(FO_EN, 0.0);
	//DelaymS(2.0);

	//FOVI_SetOutValSlow(FO_VIN, 0, 2.8, 0.1);//AA
	//FOVI_SetOutVal(FO_VOUT, 2.8);//AA
	////FOVI_SetOutValSlow(FO_VIN, 0, 2.0, 0.1);//AB
	//FOVI_SetOutVal(FO_VIN, 2.0);//AB
	DelaymS(2.0);
	////FOVI_SetOutVal(FO_VOUT, 2.0);//AB
	FOVI_SetOutVal(FO_VOUT, 2.0);//AB
	DelaymS(2.0);
	FOVI_SetOutVal(FO_EN, 0.0);
	DelaymS(2.0);

	//FOVI_SetOutVal(FO_VOUT, 2.0);//AB
	//DelaymS(2.0);
	//DelaymS(0.2);
	//FOVI_SetOutVal(FO_EN, 0.0);
	//DelaymS(2);

	FOVI_ChangeIRang(FO_VOUT, pFOVI_10mA); // 260303-2
	//FOVI_ChangeIRang(FO_EN, pFOVI_100mA); // 260303-2
	DelaymS(3);

	//double Load200mAISW[2];
	//FPVI_MEAS(FO_VOUT, MI, 0.01, 20, Load200mAISW, 1e-3);

	FOVI_MeasureISamp(FO_VOUT, Average_Value, 0.1, 100);// 0.01ms, 20 samples
	//FOVI_MeasureISamp(FO_VOUT, Average_Value, 0.01, 20);// 0.01ms, 20 samples
	//FOVI_MeasureVSamp(FO_VOUT, Average_Value, 0.01, 20);// 0.01ms, 20 samples
	
	SITE_LOOP
	{
		IVOUT[site] = pSite->RealData[site];			// mA
		VOUT_RDIS[site] = (2.0 / fabs(IVOUT[site] + 0.0e-9))*1e3;
		Accu_25K[site] = ((VOUT_25K[site] - 2.8) / 2.8) * 100;// TARGET=2.8V
		Accu_45K[site] = ((VOUT_45K[site] - 3.3) / 3.3) * 100;// TARGET=3.3V
		Accu_155K[site] = ((VOUT_155K[site] - 5.0) / 5.0) * 100;// TARGET=5.0V

	}
	FOVI_SetOutVal(FO_VOUT, 0.0);
	DelaymS(0.5);
	FOVI_SetOutVal(FO_EN, 0);
	DelaymS(0.2);
	FOVI_SetOutVal(FO_VIN, 0);
	DelaymS(2);
	CBIT_SRelayOn(-1);
	DelaymS(1);

	int test_no = 0;
	ShowResults(test_no++, VOUT_25K, 0,1 );//LOG ITEM 0
	ShowResults(test_no++, VOUT_45K, 0, 1);//LOG ITEM 0
	ShowResults(test_no++, VOUT_155K, 0, 1);//LOG ITEM 0
	ShowResults(test_no++, Accu_25K, 0, 1);//LOG ITEM 0
	ShowResults(test_no++, Accu_45K, 0, 1);//LOG ITEM 0
	ShowResults(test_no++, Accu_155K, 0, 1);//LOG ITEM 0
	ShowResults(test_no++, VOUT_RDIS, 0,1);//LOG ITEM 1
	ShowResults(test_no++, IVOUT, 0, 1);//LOG ITEM 1
}

void  HSRON_TEST()
{
	double HS_Ron[NUM_SITES] = { -999,-999,-999,-999 }, IVLY[NUM_SITES] = { -999,-999,-999,-999 }, IVLY_3P3[NUM_SITES] = { -999,-999,-999,-999 },IZX[NUM_SITES] = { -999,-999,-999,-999 };
	double Load1mAVSW[NUM_SITES] = { -999,-999,-999,-999 }, Load1mAISW[NUM_SITES] = { -999,-999,-999,-999 };
	double Load200mAVSW[NUM_SITES] = { -999,-999,-999,-999 }, Load200mAISW[NUM_SITES] = { -999,-999,-999,-999 };
	FLAG_INIT();
	sitestates_D = GetSiteState();

	FOVI_SetMode(FO_VIN,	pFV, pFOVI_10V, pFOVI_100mA);
	FOVI_SetMode(FO_EN,		pFV, pFOVI_10V, pFOVI_10mA);
	FOVI_SetMode(FO_RSEL, pFV, pFOVI_10V, pFOVI_10mA);
	FPVI_SetMode(FP_SW,		pFI, pFPVI_10V, pFPVI_10mA);
	FPVI_SetMode(FP_VOUT,	pFV, pFPVI_10V, pFPVI_10mA);
	DelaymS(3);
	//FOVI_SetClamp(FO_VIN, 250e-3 / 1000e-3 * 100.0, 250e-3 / 1000e-3 * 100.0);
	CBIT_RelaySetOn(K9_VIN, K8_EN, K7_SW, K11_RSEL, K4_VIN_C, K6_VOUT_FP, /*K1_VOUT_C,*/ -1);
	DelaymS(2);

	FOVI_SetOutValSlow(FO_RSEL, 0, 6.5, 0.5);
	DelaymS(0.2);
	FOVI_SetOutValSlow(FO_VIN, 0, 2.0, 0.5);
	DelaymS(0.5);
	FPVI_SetOutVal(FP_VOUT, 2.8);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(1);

	//TM1
	FOVI_SetOutVal(FO_EN, 0.0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);
	
	FPVI_ChangeIRang(FP_SW, pFPVI_1A);
	FPVI_ChangeIRang(FP_VOUT, pFPVI_1A);
	DelaymS(2);
	//----------------- HS Ron ------------------------
	FPVI_SetOutVal(FP_SW, -100.0);
	DelaymS(2.0);

	FPVI_MEAS(FP_SW, MV, 0.01, 20, Load1mAVSW);
	FPVI_MEAS(FP_SW, MI, 0.01, 20, Load1mAISW, 1e-3);

	FPVI_SetOutVal(FP_SW, -200.0);
	DelaymS(2.0);

	FPVI_MEAS(FP_SW, MV, 0.01, 20, Load200mAVSW);
	FPVI_MEAS(FP_SW, MI, 0.01, 20, Load200mAISW, 1e-3);

	FPVI_SetOutVal(FP_SW, 1e-6);
	DelaymS(0.5);

	SITE_LOOP
	{ HS_Ron[site] = ((fabs(Load1mAVSW[site] - Load200mAVSW[site])) / (fabs(Load200mAISW[site] - Load1mAISW[site]) + 0.1e-9));
	HS_Ron[site] = HS_Ron[site] * 1e3;
	}

	//------------------------- HS IVLY ---------------------------- 
	FOVI_SetOutVal(FO_VOUT, 0.0);
	DelaymS(0.2);
	FPVI_SetMode(FP_SW,		pFV, pFPVI_5V, pFPVI_10A);
	FPVI_SetMode(FP_VOUT, pFI, pFPVI_5V, pFPVI_10A);
	FOVI_ChangeIRang(FO_RSEL, pFOVI_100uA);
	DelaymS(3);
	FOVI_SetOutVal(FO_VIN,2.8);
	DelaymS(0.2);
	FPVI_SetOutVal(FP_SW, 2.8);
	DelaymS(0.2);
	FOVI_SetOutVal(FO_RSEL, 2.8);
	DelaymS(0.2);
	FOVI_SetClamp(FO_RSEL, 10e-6 / 100e-6 * 100.0, 10e-6 / 100e-6 * 100.0);
	DelaymS(3.0);
	
	FPVI_SetOutValSlow(FP_VOUT, -10, -300, 1.0);
	DelaymS(0.5);

	//for (scan_val = 500; scan_val <= 1200; scan_val += 20)	// defaulat biy 00b
	for (scan_val = 200; scan_val <= 700; scan_val += 20)		// 01b
	{
		FPVI_SetOutVal(FP_VOUT, -scan_val);
		DelaymS(0.25);
		FOVI_MeasureVSamp(FO_RSEL, Average_Value, 0.01, 30);

		SITE_LOOP
		{
			if ((pSite->RealData[site] >2.0) && (flag[site] == 1))
			{
				IVLY[site] = scan_val;
				flag[site] = pSite->SiteEnable[site] = 0;
			}
		}
			if ((flag[0] == 0) && (flag[1] == 0) && (flag[2] == 0) && (flag[3] == 0))
			{
				break;
			}
	}
	SetSiteState(sitestates_D);
	FLAG_INIT();

	FPVI_SetOutValSlow(FP_VOUT, -500, -10, 1.5);
	DelaymS(0.5);
	FPVI_SetOutVal(FP_VOUT, 1e-6);
	DelaymS(0.5);

	FOVI_SetOutVal(FO_VIN, 3.3);
	DelaymS(0.5);
	FPVI_SetOutVal(FP_SW, 3.3);
	FOVI_SetOutVal(FO_RSEL, 3.3);
	DelaymS(0.2);
	FPVI_SetOutValSlow(FP_VOUT, -10, -300, 1.0);
	DelaymS(0.5);

	//for (scan_val = 500; scan_val <= 1200; scan_val += 20)
	for (scan_val = 200; scan_val <= 700; scan_val += 20)
	{
		FPVI_SetOutVal(FP_VOUT, -scan_val);
		DelaymS(0.25);
		FOVI_MeasureVSamp(FO_RSEL, Average_Value, 0.01, 30);

		SITE_LOOP
		{
			if ((pSite->RealData[site] >2.0) && (flag[site] == 1))
			{
				IVLY_3P3[site] = scan_val;
				flag[site] = pSite->SiteEnable[site] = 0;
			}
		}
			if ((flag[0] == 0) && (flag[1] == 0) && (flag[2] == 0) && (flag[3] == 0))
			{
				break;
			}
	}
	SetSiteState(sitestates_D);
	FLAG_INIT();

	FPVI_SetOutValSlow(FP_VOUT, -500, -10, 1.5);
	DelaymS(0.5);
	FPVI_SetOutVal(FP_VOUT, 1e-6);
	DelaymS(0.5);


	FPVI_ChangeIRang(FP_VOUT, pFPVI_10mA);
	FPVI_ChangeIRang(FP_SW,		pFPVI_100mA);
	DelaymS(1);
	FPVI_SetOutVal(FP_SW, 0);
	FOVI_SetOutVal(FO_EN, 0);
	FOVI_SetOutVal(FO_RSEL, 0);
	FOVI_SetOutVal(FO_VIN, 0);
	DelaymS(2);

	//------------------------- HS IZX ---------------------------- 
	FOVI_SetMode(FO_RSEL, pFV, pFOVI_10V, pFOVI_10mA);
	FPVI_SetMode(FP_SW, pFI, pFPVI_10V, pFPVI_10mA);
	FPVI_SetMode(FP_VOUT, pFV, pFPVI_10V, pFPVI_10mA);
	DelaymS(3);

	FOVI_SetOutValSlow(FO_RSEL, 0, 6.5, 0.5);
	DelaymS(0.2);
	FOVI_SetOutValSlow(FO_VIN, 0, 2.0, 0.5);
	DelaymS(0.5);
	FPVI_SetOutVal(FP_VOUT, 2.8);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(1);
	
	//TM1
	FOVI_SetOutVal(FO_EN, 0.0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);
	//TM2
	FOVI_SetOutVal(FO_EN, 0.0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	FOVI_SetOutVal(FO_VOUT, 0.0);
	DelaymS(0.2);
	FPVI_SetMode(FP_SW, pFV, pFPVI_5V, pFPVI_1A);
	FPVI_SetMode(FP_VOUT, pFI, pFPVI_5V, pFPVI_1A);
	FOVI_ChangeIRang(FO_RSEL, pFOVI_100uA);
	DelaymS(3);
	FOVI_SetOutVal(FO_VIN, 2.8);
	FPVI_SetOutVal(FP_SW, 2.8);
	FOVI_SetOutVal(FO_RSEL, 2.8);
	DelaymS(0.2);
	FOVI_SetClamp(FO_RSEL, 10e-6 / 100e-6 * 100.0, 10e-6 / 100e-6 * 100.0);
	DelaymS(3.0);

	for (scan_val = 0; scan_val <= 50; scan_val += 2)
	{
		FPVI_SetOutVal(FP_VOUT, -scan_val);
		DelaymS(0.2);
		FOVI_MeasureVSamp(FO_RSEL, Average_Value, 0.01, 30);

		SITE_LOOP
		{
			if ((pSite->RealData[site] >1) && (flag[site] == 1))
			{
				IZX[site] = scan_val;
				flag[site] = pSite->SiteEnable[site] = 0;
			}
		}
			if ((flag[0] == 0) && (flag[1] == 0) && (flag[2] == 0) && (flag[3] == 0))
			{
				break;
			}
	}
	SetSiteState(sitestates_D);
	FLAG_INIT();
	
	FPVI_SetOutVal(FP_VOUT, 1e-6);
	DelaymS(0.5);

	FPVI_ChangeIRang(FP_VOUT, pFPVI_10mA);
	FPVI_ChangeIRang(FP_SW, pFPVI_100mA);
	DelaymS(1);
	FPVI_SetOutVal(FP_SW, 0);
	FOVI_SetOutVal(FO_EN, 0);
	FOVI_SetOutVal(FO_RSEL, 0);
	FOVI_SetOutVal(FO_VIN, 0);
	DelaymS(2);

	CBIT_SRelayOn(-1);
	DelaymS(1);
	
	int test_no = 0;
	ShowResults(test_no++, HS_Ron, 0, 1);//LOG ITEM 0
	ShowResults(test_no++, IVLY, 0, 1);//LOG ITEM 1
	ShowResults(test_no++, IVLY_3P3, 0, 1);//LOG ITEM 2
	ShowResults(test_no++, IZX, 0, 1);//LOG ITEM 3
}

void  LSRON_TEST()
{
	double LS_Ron[NUM_SITES] = { -999,-999,-999,-999 }, IPK[NUM_SITES] = { -999,-999,-999,-999 };
	double Load1mAVSW[NUM_SITES] = { -999,-999,-999,-999 }, Load1mAISW[NUM_SITES] = { -999,-999,-999,-999 };
	double Load200mAVSW[NUM_SITES] = { -999,-999,-999,-999 }, Load200mAISW[NUM_SITES] = { -999,-999,-999,-999 };
	FLAG_INIT();
	sitestates_D = GetSiteState();

	FOVI_SetMode(FO_VIN,	pFV, pFOVI_10V, pFOVI_100mA);
	FOVI_SetMode(FO_EN,		pFV, pFOVI_10V, pFOVI_10mA);
	FOVI_SetMode(FO_RSEL, pFV, pFOVI_10V, pFOVI_10mA);
	FPVI_SetMode(FP_SW,		pFI, pFPVI_10V, pFPVI_10mA);
	DelaymS(3);
	//FOVI_SetClamp(FO_VIN, 250e-3 / 1000e-3 * 100.0, 250e-3 / 1000e-3 * 100.0);
	CBIT_RelaySetOn(K9_VIN, K8_EN,K7_SW, K11_RSEL, K4_VIN_C, -1);
	DelaymS(2);

	FOVI_SetOutValSlow(FO_RSEL, 0, 6.5, 0.5);
	FOVI_SetOutValSlow(FO_VIN, 0, 2.8, 0.5);
	DelaymS(0.2);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(1);
	
	//TM1
	FOVI_SetOutVal(FO_EN, 0.0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM2
	FOVI_SetOutVal(FO_EN, 0.0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//TM3
	FOVI_SetOutVal(FO_EN, 0.0);
	DelaymS(0.3);
	FOVI_SetOutVal(FO_EN, 5.0);
	DelaymS(0.3);

	//FPVI_ChangeIRang(FP_SW, pFPVI_1A);//AA
	//FOVI_ChangeIRang(FO_VOUT, pFOVI_1A);//AA
	FPVI_ChangeIRang(FP_SW, pFPVI_10A);//AB
	FOVI_ChangeIRang(FO_VOUT, pFOVI_1A);//AB
	DelaymS(2);
	//----------------- LS Ron ------------------------
	FPVI_SetOutVal(FP_SW, 100.0);
	DelaymS(2.0);
	FPVI_MEAS(FP_SW, MV, 0.01, 20, Load1mAVSW);
	FPVI_MEAS(FP_SW, MI, 0.01, 20, Load1mAISW, 1e-3);

	FPVI_SetOutVal(FP_SW, 200.0);
	DelaymS(2.0);
	FPVI_MEAS(FP_SW, MV, 0.01, 20, Load200mAVSW);
	FPVI_MEAS(FP_SW, MI, 0.01, 20, Load200mAISW, 1e-3);

	FPVI_SetOutVal(FP_SW, 1e-6);
	DelaymS(0.5);

	SITE_LOOP
	{ LS_Ron[site] = ((fabs(Load1mAVSW[site] - Load200mAVSW[site])) / (fabs(Load200mAISW[site] - Load1mAISW[site]) + 0.1e-9));
	LS_Ron[site] = LS_Ron[site] * 1e3;
	}

	//------------------------- IPK ---------------------------- 
	FOVI_SetOutVal(FO_RSEL, 5.0);
	DelaymS(0.2);
	FOVI_SetClamp(FO_RSEL, 0.01e-3 / 10e-3 * 100.0, 0.01e-3 / 10e-3 * 100.0);
	DelaymS(3.0);
		
	FPVI_SetOutValSlow(FP_SW, 10, 200, 1.0);
	DelaymS(0.5);

	//for (scan_val = 440; scan_val <= 1500; scan_val += 20)	// 00b
	for (scan_val = 200; scan_val <= 900; scan_val += 20)	// 01b
	{
		FPVI_SetOutVal(FP_SW, scan_val);
		DelaymS(0.25);
		FOVI_MeasureVSamp(FO_RSEL, Average_Value, 0.01, 30);

		SITE_LOOP
		{
			if ((pSite->RealData[site] <2.0) && (flag[site] == 1))
			{
				IPK[site] = scan_val;
				flag[site] = pSite->SiteEnable[site] = 0;
			}
		}
			if ((flag[0] == 0) && (flag[1] == 0) && (flag[2] == 0) && (flag[3] == 0))
			{
				break;
			}
	}
	SetSiteState(sitestates_D);
	FLAG_INIT();

	FPVI_SetOutValSlow(FP_SW, 200, 1, 1.0);
	DelaymS(0.5);
	FPVI_SetOutVal(FP_SW, 1e-6);
	DelaymS(0.5);

	FPVI_ChangeIRang(FP_SW, pFPVI_10mA);
	//FOVI_ChangeIRang(FO_VIN, pFOVI_100mA);
	DelaymS(1);
	FPVI_SetOutVal(FP_SW, 0);
	FOVI_SetOutVal(FO_EN, 0);
	FOVI_SetOutVal(FO_RSEL, 0);
	FOVI_SetOutVal(FO_VIN, 0);
	DelaymS(2);
	CBIT_SRelayOn(-1);
	DelaymS(1);

	int test_no = 0;
	ShowResults(test_no++, LS_Ron, 0, 1);//LOG ITEM 0
	ShowResults(test_no++, IPK, 0, 1);//LOG ITEM 1
}

//EndTest
int EndTest(int iParam = 0)
{
	return 0;
}

//FinishLot
int FinishLot(int iStation = 0)
{
	return 0;
}



//LoadInit
int LoadInit(int iParam = 0)
{
	return 0;
}
