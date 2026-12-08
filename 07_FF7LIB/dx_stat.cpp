/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\dx_stat.cpp"

#include "../ff7.h"

//dx_stat:clean?
void C_00685110(struct t_global_fc *bp08) {
	mem_free(bp08, __FF7FILE__, 0x0e);
}

//dx_stat:init structure(size 0xfc)?
struct t_global_fc *C_00685128() {
	struct t_global_fc *local_1;

	local_1 = (struct t_global_fc *)mem_calloc(1, sizeof(struct t_global_fc), __FF7FILE__, 0x15);
	if(local_1)
		local_1->f_00 = 1;

	return local_1;
}

//dx_stat:reset
void C_0068515B(struct t_global_fc *bp08) {
	int local_1;

	if(bp08) {
		local_1 = bp08->f_00;
		memset(bp08, 0, sizeof(struct t_global_fc));
		bp08->f_00 = local_1;
	}
}

//dx_stat:print report
void C_00685187(int dwX/*bp08*/, int dwY/*bp0c*/, HDC hdc/*bp10*/, void (*bp14)(int, int, const char *, HDC), struct t_global_fc *bp18) {
#pragma pack(1)
	struct {
		double dTime_GDI;//local_100
		double dAvg_M43;//local_98
		double dAvg_M4;//local_96
		int dwSum_TC;//local_94
		double dTime_M43;//local_93
		double local_91;
		float fCount_TS;//local_89
		double dTime_M4;//local_88
		double local_86;
		double local_84;
		double dLVA;//local_82
		double dLVC;//local_80
		double dSST;//local_78
		double dTime_MR;//local_76
		float fCount_TC;//local_74
		double dAvg_MS;//local_73
		double dSUT;//local_71
		double dSUA;//local_69
		float fCount_TD;//local_67
		float fSum_SWT;//local_66
		double dAvg_MR;//local_65
		double dAvg_M3;//local_63
		double dTime_Frame;//local_61
		double dTime_M3;//local_59
		double dTime_MS;//local_57
		double dSSA;//local_55
		double local_53;
		float fCount_VT;//local_51
		char local_50[200];
	}lolo;
#pragma pack()

	if(bp18 && bp18->f_00 && bp14) {
		lolo.dTime_Frame = TS_toDouble(&(bp18->f_98));//F?
		//-- --
		lolo.dTime_M3 = TS_toDouble(&(bp18->f_50));
		lolo.dTime_M43 = TS_toDouble(&(bp18->f_58));
		lolo.dTime_M4 = TS_toDouble(&(bp18->f_60));
		lolo.dTime_MR = TS_toDouble(&(bp18->f_68));
		lolo.dTime_MS = TS_toDouble(&(bp18->f_70));
		if(bp18->f_18 > 0)
			lolo.dAvg_M3 = lolo.dTime_M3 / bp18->f_18;
		else
			lolo.dAvg_M3 = 0.0;
		if(bp18->f_1c > 0)
			lolo.dAvg_M43 = lolo.dTime_M43 / bp18->f_1c;
		else
			lolo.dAvg_M43 = 0.0;
		if(bp18->f_20 > 0)
			lolo.dAvg_M4 = lolo.dTime_M4 / bp18->f_20;
		else
			lolo.dAvg_M4 = 0.0;
		if(bp18->f_24 > 0)
			lolo.dAvg_MR = lolo.dTime_MR / bp18->f_24;
		else
			lolo.dAvg_MR = 0.0;
		if(bp18->f_28 > 0)
			lolo.dAvg_MS = lolo.dTime_MS / bp18->f_28;
		else
			lolo.dAvg_MS = 0.0;
		sprintf(lolo.local_50, "G %d P %d V %d M3 %d %.0f M43 %d %.0f M4 %d %.0f MR %d %.0f MS %d %.0f S2 %d S3 %d     ",
			bp18->f_0c,
			bp18->f_04,
			bp18->f_08,
			bp18->f_18, lolo.dAvg_M3,
			bp18->f_1c, lolo.dAvg_M43,
			bp18->f_20, lolo.dAvg_M4,
			bp18->f_24, lolo.dAvg_MR,
			bp18->f_28, lolo.dAvg_MS,
			bp18->f_10,
			bp18->f_14
		);
		bp14(dwX, dwY, lolo.local_50, hdc);
		//-- --
		lolo.local_84 = 0.0;
		if(bp18->f_04 > 0)
			lolo.local_84 = TS_toDouble(&(bp18->f_80)) / bp18->f_04;
		if(bp18->f_a0.HighPart < 0)
			lolo.local_53 = 0;
		else
			lolo.local_53 = TS_toDouble(&(bp18->f_a0));//A?
		sprintf(lolo.local_50, "C %.0f E %.0f RL %.0f PA %.0f P %.0f F %.0f A %.0f GDI %.0f     ",
			TS_toDouble(&(bp18->f_78)),
			TS_toDouble(&(bp18->f_80)),
			TS_toDouble(&(bp18->f_88)),
			lolo.local_84,
			TS_toDouble(&(bp18->f_90)),
			lolo.dTime_Frame,
			lolo.local_53,
			TS_toDouble(&(bp18->f_a8))//GDI?
		);
		bp14(dwX, dwY + 20, lolo.local_50, hdc);
		//-- --
		if(lolo.dTime_Frame > 0.0) {
			lolo.dTime_GDI = TS_toDouble(&(bp18->f_a8));//GDI?
			sprintf(lolo.local_50, "C %.2f RL %.2f A %.2f GDI %.2f C %.2f RL %.2f A %.2f M3 %.2f M43 %.2f MR %.2f MS %.2f     ",
				TS_toDouble(&(bp18->f_78)) / lolo.dTime_Frame,
				TS_toDouble(&(bp18->f_88)) / lolo.dTime_Frame,
				lolo.local_53 / lolo.dTime_Frame,
				lolo.dTime_GDI / lolo.dTime_Frame,
				TS_toDouble(&(bp18->f_78)) / (lolo.dTime_Frame - lolo.dTime_GDI),
				TS_toDouble(&(bp18->f_88)) / (lolo.dTime_Frame - lolo.dTime_GDI),
				lolo.local_53 / (lolo.dTime_Frame - lolo.dTime_GDI),
				lolo.dTime_M3 / (lolo.dTime_Frame - lolo.dTime_GDI),
				lolo.dTime_M43 / (lolo.dTime_Frame - lolo.dTime_GDI),
				lolo.dTime_MR / (lolo.dTime_Frame - lolo.dTime_GDI),
				lolo.dTime_MS / (lolo.dTime_Frame - lolo.dTime_GDI)
			);
			bp14(dwX, dwY + 40, lolo.local_50, hdc);
		}
		//-- --
		lolo.dLVC = TS_toDouble(&(bp18->f_b0));
		if(bp18->f_2c > 0)
			lolo.dLVA = lolo.dLVC / bp18->f_2c;
		else
			lolo.dLVA = 0.0;
		lolo.dSST = TS_toDouble(&(bp18->f_b8));
		lolo.dSUT = TS_toDouble(&(bp18->f_c0));
		if(bp18->f_30 > 0)
			lolo.dSSA = lolo.dSST / bp18->f_30;
		else
			lolo.dSSA = 0;
		if(bp18->f_34 > 0)
			lolo.dSUA = lolo.dSUT / bp18->f_34;
		else
			lolo.dSUA = 0;
		sprintf(lolo.local_50, "LV %d LVC %.0f LVA %.0f  TSS %03d SSA %.0f SST %.0f TSU %03d SUA %.0f SUT %.0f PC %03d PM %03d     ",
			bp18->f_2c, lolo.dLVC, lolo.dLVA,
			bp18->f_30, lolo.dSSA, lolo.dSST,
			bp18->f_34, lolo.dSUA, lolo.dSUT,
			bp18->f_38,//PC?
			bp18->f_3c //PM?
		);
		bp14(dwX, dwY + 60, lolo.local_50, hdc);
		//-- --
		lolo.dwSum_TC = bp18->f_40 + bp18->f_44 + bp18->f_48 + bp18->f_4c;//TC
		lolo.fCount_VT = TS_toDouble(&(bp18->f_d0));//VT?
		lolo.fCount_TS = TS_toDouble(&(bp18->f_d8));//TS?
		lolo.fCount_TD = TS_toDouble(&(bp18->f_e0));//TD?
		lolo.fCount_TC = TS_toDouble(&(bp18->f_e8));//TC?
		lolo.fSum_SWT = lolo.fCount_VT + lolo.fCount_TS + lolo.fCount_TD + lolo.fCount_TC;//SWT
		if(lolo.fSum_SWT <= 0.0f)
			lolo.fSum_SWT = 1.0f;
		sprintf(lolo.local_50, "WC %d BF %d WC %d HC %d TC %d DR %d   SWT %.0f  D %.0f     ",
			bp18->f_40,//WC
			bp18->f_44,//BF
			bp18->f_48,//WC
			bp18->f_4c,//HC
			lolo.dwSum_TC,
			bp18->f_04 - lolo.dwSum_TC,//DR = P - TC?
			lolo.fSum_SWT,
			TS_toDouble(&(bp18->f_f4))//D?
		);
		bp14(dwX, dwY + 80, lolo.local_50, hdc);
		//-- --
		lolo.local_86 = 0.0;
		if(bp18->f_f0 > 0)
			lolo.local_86 = TS_toDouble(&(bp18->f_e0)) / bp18->f_f0;//AP = TD / TP?

		lolo.local_91 = 0.0;
		if(bp18->f_08 > 0)
			lolo.local_91 = TS_toDouble(&(bp18->f_d0)) / bp18->f_08;//VA = VT / V?

		sprintf(lolo.local_50, "VT %.0f VA %.1f TS %.0f TD %.0f TC %.0f TP %d AP %.1f   TP %.1f SP %.1f DP %.1f CP %.1f   ",
			lolo.fCount_VT * 0.001f,
			lolo.local_91,
			lolo.fCount_TS * 0.001f,
			lolo.fCount_TD * 0.001f,
			lolo.fCount_TC * 0.001f,
			bp18->f_f0,//TP[total pixels]?
			lolo.local_86,//AP?
			(lolo.fCount_VT / lolo.fSum_SWT) * 100.0f,//TP[T percentage?]
			(lolo.fCount_TS / lolo.fSum_SWT) * 100.0f,//SP[S percentage?]
			(lolo.fCount_TD / lolo.fSum_SWT) * 100.0f,//DP[D percentage?]
			(lolo.fCount_TC / lolo.fSum_SWT) * 100.0f //CP[C percentage?]
		);
		bp14(dwX, dwY + 100, lolo.local_50, hdc);
	}
}

//"M3 count" ++
void __00685AC4() {
	struct t_aa0 *local_1;

	local_1 = C_00676578();
	if(local_1 && local_1->f_794)
		local_1->f_794->f_18 ++;
}

//"M43 count" ++
void __00685B01() {
	struct t_aa0 *local_1;

	local_1 = C_00676578();
	if(local_1 && local_1->f_794)
		local_1->f_794->f_1c ++;
}

//"M4 count" ++
void __00685B3E() {
	struct t_aa0 *local_1;

	local_1 = C_00676578();
	if(local_1 && local_1->f_794)
		local_1->f_794->f_20 ++;
}

//"MR count" ++
void __00685B7B() {
	struct t_aa0 *local_1;

	local_1 = C_00676578();
	if(local_1 && local_1->f_794)
		local_1->f_794->f_24 ++;
}

//"MS count" ++
void __00685BB8() {
	struct t_aa0 *local_1;

	local_1 = C_00676578();
	if(local_1 && local_1->f_794)
		local_1->f_794->f_28 ++;
}

//"S2" ++
void __00685BF5() {
	struct t_aa0 *local_1;

	local_1 = C_00676578();
	if(local_1 && local_1->f_794)
		local_1->f_794->f_10 ++;
}

//"S3" ++
void __00685C32() {
	struct t_aa0 *local_1;

	local_1 = C_00676578();
	if(local_1 && local_1->f_794)
		local_1->f_794->f_14 ++;
}

//"M3"
void __00685C6F(PLARGE_INTEGER bp08) {
	struct t_aa0 *local_1;

	local_1 = C_00676578();
	if(local_1 && local_1->f_794)
		TS_add(bp08, &(local_1->f_794->f_50));
}

//"M43"
void __00685CAA(PLARGE_INTEGER bp08) {
	struct t_aa0 *local_1;

	local_1 = C_00676578();
	if(local_1 && local_1->f_794)
		TS_add(bp08, &(local_1->f_794->f_58));
}

//"M4"
void __00685CE5(PLARGE_INTEGER bp08) {
	struct t_aa0 *local_1;

	local_1 = C_00676578();
	if(local_1 && local_1->f_794)
		TS_add(bp08, &(local_1->f_794->f_60));
}

//"MR"
void __00685D20(PLARGE_INTEGER bp08) {
	struct t_aa0 *local_1;

	local_1 = C_00676578();
	if(local_1 && local_1->f_794)
		TS_add(bp08, &(local_1->f_794->f_68));
}

//"MS"
void __00685D5B(PLARGE_INTEGER bp08) {
	struct t_aa0 *local_1;

	local_1 = C_00676578();
	if(local_1 && local_1->f_794)
		TS_add(bp08, &(local_1->f_794->f_70));
}
