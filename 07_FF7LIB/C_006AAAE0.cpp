/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" -- fast lines[debug]

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
int D_00DB2D28;
int D_00DB2D2C;
int D_00DB2D30;
int D_00DB2D34;
int D_00DB2D38;
////////////////////////////////////////
//[local]
void C_006AAAE0(int bp08, int bp0c, int bp10, int bp14, void *bp18, void *bp1c) {
#if (_MSC_VER < 1500) || !defined(NDEBUG)
	__asm {
		PUSH EBP
		MOV EDX,bp08
		MOV ECX,bp0c
		MOV EBX,bp10
		MOV EAX,bp14
		MOV ESI,bp18
		MOV EDI,bp1c

		MOV EBP,D_00DB2D38
		MOV [ESI],AX
		MOV [EDI],AX
		OR EBP,EBP
		JE C_006AAB70
C_006AAB09:
		ADD ESI,EBX
		SUB EDI,EBX
		OR EDX,EDX
		JGE C_006AAB2C
		;
		MOV [ESI],AX
		ADD ESI,EBX
		;
		MOV [ESI],AX
		;
		MOV [EDI],AX
		SUB EDI,EBX
		;
		MOV [EDI],AX
		ADD EDX,D_00DB2D28
		DEC EBP
		JNE C_006AAB09
		JMP C_006AAB70
C_006AAB2C:
		CMP EDX,D_00DB2D30
		JGE C_006AAB53
		MOV [ESI],AX
		ADD ESI,EBX
		ADD ESI,ECX
		MOV [ESI],AX
		MOV [EDI],AX
		SUB EDI,EBX
		SUB EDI,ECX
		MOV [EDI],AX
		ADD EDX,D_00DB2D2C
		DEC EBP
		JNE C_006AAB09
		JMP C_006AAB70
C_006AAB53:
		ADD ESI,ECX
		MOV [ESI],AX
		ADD ESI,EBX
		MOV [ESI],AX
		SUB EDI,ECX
		MOV [EDI],AX
		SUB EDI,EBX
		MOV [EDI],AX
		ADD EDX,D_00DB2D2C
		DEC EBP
		JNE C_006AAB09
C_006AAB70:
		MOV EBP,D_00DB2D34
		OR EBP,EBP
		JE C_006AABDB
		OR EDX,EDX
		JGE C_006AAB99
		ADD ESI,EBX
		;
		MOV [ESI],AX
		CMP EBP,1
		JLE C_006AABDB
		ADD ESI,EBX
		;
		MOV [ESI],AX
		CMP EBP,2
		JLE C_006AABDB
		SUB EDI,EBX
		;
		MOV [EDI],AX
		JMP C_006AABDB
C_006AAB99:
		CMP EDX,D_00DB2D30
		JGE C_006AABBE
		ADD ESI,EBX
		MOV [ESI],AX
		CMP EBP,1
		JLE C_006AABDB
		ADD ESI,EBX
		ADD ESI,ECX
		MOV [ESI],AX
		CMP EBP,2
		JLE C_006AABDB
		SUB EDI,EBX
		MOV [EDI],AX
		JMP C_006AABDB
C_006AABBE:
		ADD ESI,EBX
		ADD ESI,ECX
		MOV [ESI],AX
		CMP EBP,1
		JLE C_006AABDB
		ADD ESI,EBX
		MOV [ESI],AX
		CMP EBP,2
		JLE C_006AABDB
		SUB EDI,EBX
		;
		;
		SUB EDI,ECX
		;
		MOV [EDI],AX
C_006AABDB:
		POP EBP
	}
#else
	//TODO
#endif
}

//[local]
void C_006AABE1(int bp08, int bp0c, int bp10, int bp14, void *bp18, void *bp1c) {
#if (_MSC_VER < 1500) || !defined(NDEBUG)
	__asm {
		PUSH EBP
		MOV EDX,bp08
		MOV ECX,bp0c
		MOV EBX,bp10
		MOV EAX,bp14
		MOV ESI,bp18
		MOV EDI,bp1c

		MOV EBP,D_00DB2D38
		MOV [ESI],AX
		MOV [EDI],AX
		OR EBP,EBP
		JE C_006AAC79
C_006AAC0A:
		ADD ESI,EBX
		SUB EDI,EBX
		OR EDX,EDX
		JLE C_006AAC35
		ADD ESI,ECX
		MOV [ESI],AX
		ADD ESI,EBX
		ADD ESI,ECX
		MOV [ESI],AX
		SUB EDI,ECX
		MOV [EDI],AX
		SUB EDI,EBX
		SUB EDI,ECX
		MOV [EDI],AX
		ADD EDX,D_00DB2D28
		DEC EBP
		JNE C_006AAC0A
		JMP C_006AAC79
C_006AAC35:
		CMP EDX,D_00DB2D30
		JGE C_006AAC5C
		MOV [ESI],AX
		ADD ESI,EBX
		ADD ESI,ECX
		MOV [ESI],AX
		MOV [EDI],AX
		SUB EDI,EBX
		SUB EDI,ECX
		MOV [EDI],AX
		ADD EDX,D_00DB2D2C
		DEC EBP
		JNE C_006AAC0A
		JMP C_006AAC79
C_006AAC5C:
		ADD ESI,ECX
		MOV [ESI],AX
		ADD ESI,EBX
		MOV [ESI],AX
		SUB EDI,ECX
		MOV [EDI],AX
		SUB EDI,EBX
		MOV [EDI],AX
		ADD EDX,D_00DB2D2C
		DEC EBP
		JNE C_006AAC0A
C_006AAC79:
		MOV EBP,D_00DB2D34
		OR EBP,EBP
		JE C_006AACF2
		OR EDX,EDX
		JLE C_006AACA8
		ADD ESI,EBX
		ADD ESI,ECX
		MOV [ESI],AX
		CMP EBP,1
		JLE C_006AACF2
		ADD ESI,EBX
		ADD ESI,ECX
		MOV [ESI],AX
		CMP EBP,2
		JLE C_006AACF2
		SUB EDI,EBX
		SUB EDI,ECX
		MOV [EDI],AX
		JMP C_006AACF2
C_006AACA8:
		CMP EDX,D_00DB2D30
		JGE C_006AACCD
		ADD ESI,EBX
		MOV [ESI],AX
		CMP EBP,1
		JLE C_006AACF2
		ADD ESI,EBX
		ADD ESI,ECX
		MOV [ESI],AX
		CMP EBP,2
		JLE C_006AACF2
		SUB EDI,EBX
		MOV [EDI],AX
		JMP C_006AACF2
C_006AACCD:
		ADD ESI,EBX
		ADD ESI,ECX
		MOV [ESI],AX
		CMP EBP,1
		JLE C_006AACF2
		ADD ESI,EBX
		MOV [ESI],AX
		CMP EBP,2
		JLE C_006AACF2
		SUB EDI,EBX
		CMP EDX,D_00DB2D30
		JLE C_006AACEF
		SUB EDI,ECX
C_006AACEF:
		MOV [EDI],AX
C_006AACF2:
		POP EBP
	}
#else
	//TODO
#endif
}

//[local]V_LINE
void C_006AACF8(int dwHeight/*bp08*/, int dwPitch/*bp0c*/, int bp10/*val*/, void *bp14) {
#if (_MSC_VER < 1500) || !defined(NDEBUG)
	__asm {
		MOV EAX,bp10
		MOV EDI,bp14
		MOV EDX,dwPitch
		MOV ECX,dwHeight

C_006AAD0A:
		MOV [EDI],AX
		ADD EDI,EDX
		DEC ECX
		JG SHORT C_006AAD0A
	}
#else
	//TODO
#endif
}

//fast line[debug]
void C_006AAD17(int dwX1/*bp08*/, int dwY1/*bp0c*/, int dwX2/*bp10*/, int dwY2/*bp14*/, int bp18, struct t_aa0 *bp1c) {
	struct {
		int local_26,local_25;
		int local_24,local_23;
		int local_22;
		int local_21;
		int local_20;
		//
		int dwAbsDeltaY;//local_19
		int dwAbsDeltaX;//local_18
		int local_17;
		int dwPitch;//local_16
		int dwRightY;//local_15
		int local_14;
		int local_13;
		int dwLeftY;//local_12
		int dwLeftX;//local_11
		int local_10;
		int dwRightX;//local_9
		int local_8;
		int local_7;
		int local_6;
		int local_5;
		int local_4;
		int dwDeltaX;//local_3
		int dwDeltaY;//local_2
		int local_1;
	}lolo;

	//-- --
	if(bp1c->f_930->f_00000.f_10)
		lolo.dwPitch = 0x1000;
	else
		lolo.dwPitch = bp1c->f_79c.dwPitch;
	//-- delta x --
	lolo.dwDeltaX = dwX2 - dwX1;
	if(lolo.dwDeltaX < 0) {
		lolo.local_7 = -1;
		lolo.dwAbsDeltaX = -lolo.dwDeltaX;
		//goto 006AADDE
	} else {
		//-- V_line --
		if(lolo.dwDeltaX == 0) {//else 006AADD1
			lolo.dwDeltaY = dwY2 - dwY1;
			if(lolo.dwDeltaY < 0)
				C_006AACF8(-lolo.dwDeltaY, lolo.dwPitch, bp18, C_0067F5F0(dwX1, dwY2, bp1c));//V_LINE
			else
				C_006AACF8(lolo.dwDeltaY, lolo.dwPitch, bp18, C_0067F5F0(dwX1, dwY1, bp1c));//V_LINE
			return;
		}
		//-- --
		lolo.local_7 = 1;
		lolo.dwAbsDeltaX = lolo.dwDeltaX;
	}
	//-- delta y --
	lolo.dwDeltaY = dwY2 - dwY1;
	if(lolo.dwDeltaY < 0) {
		lolo.local_8 = -1;
		lolo.dwAbsDeltaY = -lolo.dwDeltaY;
	} else {
		lolo.local_8 = 1;
		lolo.dwAbsDeltaY = lolo.dwDeltaY;
	}
	//-- --
	if(lolo.local_7 == lolo.local_8)
		lolo.local_17 = 1;
	else
		lolo.local_17 = -1;
	//-- --
	if(lolo.dwAbsDeltaY > lolo.dwAbsDeltaX) {//else 006AAE85
#define XSWAP(a,b) ((a) ^= (b), (b) ^= (a), (a) ^= (b))
		XSWAP(dwX1, dwY1);
		XSWAP(dwX2, dwY2);
		XSWAP(lolo.dwAbsDeltaX, lolo.dwAbsDeltaY);
#undef XSWAP
		lolo.local_6 = 1;
	} else {
		lolo.local_6 = 0;
	}
	//-- --
	if(dwX1 > dwX2) {
		lolo.dwLeftX = dwX2;
		lolo.dwLeftY = dwY2;
		lolo.dwRightX = dwX1;
		lolo.dwRightY = dwY1;
	} else {
		lolo.dwLeftX = dwX1;
		lolo.dwLeftY = dwY1;
		lolo.dwRightX = dwX2;
		lolo.dwRightY = dwY2;
	}
	//-- --
	lolo.local_10 = (lolo.dwAbsDeltaX - 1) >> 2;
	lolo.local_1 = (lolo.dwAbsDeltaX - 1) & 3;
	//-- --
	if(lolo.local_6 == 0) {//else 006AB03F
		lolo.local_14 = lolo.dwAbsDeltaY * 4 - lolo.dwAbsDeltaX * 2;
		if(lolo.local_14 < 0) {//else 006AAF9F
			lolo.local_4 = lolo.dwAbsDeltaY * 2;
			lolo.local_13 = lolo.local_4 * 2;
			lolo.local_5 = lolo.local_13 - lolo.dwAbsDeltaX;
			D_00DB2D28 = lolo.local_13;
			D_00DB2D2C = lolo.local_14;
			D_00DB2D30 = lolo.local_4;
			D_00DB2D34 = lolo.local_1;
			D_00DB2D38 = lolo.local_10;
			//-- --
			lolo.local_20 = lolo.dwPitch;
			if(lolo.local_17 < 0)
				lolo.local_20 = -lolo.local_20;
			//
			//-- --
			C_006AAAE0(lolo.local_5, lolo.local_20, 2, bp18, C_0067F5F0(lolo.dwLeftX, lolo.dwLeftY, bp1c), C_0067F5F0(lolo.dwRightX, lolo.dwRightY, bp1c));
		} else {
			lolo.local_4 = (lolo.dwAbsDeltaY - lolo.dwAbsDeltaX) * 2;
			lolo.local_13 = lolo.local_4 * 2;
			lolo.local_5 = lolo.local_13 + lolo.dwAbsDeltaX;
			D_00DB2D28 = lolo.local_13;
			D_00DB2D2C = lolo.local_14;
			D_00DB2D30 = lolo.local_4;
			D_00DB2D34 = lolo.local_1;
			D_00DB2D38 = lolo.local_10;
			//-- --
			lolo.local_21 = lolo.dwPitch;
			if(lolo.local_17 < 0)
				lolo.local_21 = -lolo.local_21;
			//
			//-- --
			C_006AABE1(lolo.local_5, lolo.local_21, 2, bp18, C_0067F5F0(lolo.dwLeftX, lolo.dwLeftY, bp1c), C_0067F5F0(lolo.dwRightX, lolo.dwRightY, bp1c));
		}
	} else {
		SWAP(lolo.dwLeftX, lolo.dwLeftY, lolo.local_22);
		SWAP(lolo.dwRightX, lolo.dwRightY, lolo.local_22);
		//-- --
		lolo.local_14 = lolo.dwAbsDeltaY * 4 - lolo.dwAbsDeltaX * 2;
		if(lolo.local_14 < 0) {//else 006AB123
			lolo.local_4 = lolo.dwAbsDeltaY * 2;
			lolo.local_13 = lolo.local_4 * 2;
			lolo.local_5 = lolo.local_13 - lolo.dwAbsDeltaX;
			D_00DB2D28 = lolo.local_13;
			D_00DB2D2C = lolo.local_14;
			D_00DB2D30 = lolo.local_4;
			D_00DB2D34 = lolo.local_1;
			D_00DB2D38 = lolo.local_10;
			//-- --
			lolo.local_24 = 2;
			if(lolo.local_17 < 0)
				lolo.local_24 = -lolo.local_24;
			lolo.local_23 = lolo.dwPitch;
			//-- --
			C_006AAAE0(lolo.local_5, lolo.local_24, lolo.local_23, bp18, C_0067F5F0(lolo.dwLeftX, lolo.dwLeftY, bp1c), C_0067F5F0(lolo.dwRightX, lolo.dwRightY, bp1c));
		} else {
			lolo.local_4 = (lolo.dwAbsDeltaY - lolo.dwAbsDeltaX) * 2;
			lolo.local_13 = lolo.local_4 * 2;
			lolo.local_5 = lolo.local_13 + lolo.dwAbsDeltaX;
			D_00DB2D28 = lolo.local_13;
			D_00DB2D2C = lolo.local_14;
			D_00DB2D30 = lolo.local_4;
			D_00DB2D34 = lolo.local_1;
			D_00DB2D38 = lolo.local_10;
			//-- --
			lolo.local_26 = 2;
			if(lolo.local_17 < 0)
				lolo.local_26 = -lolo.local_26;
			lolo.local_25 = lolo.dwPitch;
			//-- --
			C_006AABE1(lolo.local_5, lolo.local_26, lolo.local_25, bp18, C_0067F5F0(lolo.dwLeftX, lolo.dwLeftY, bp1c), C_0067F5F0(lolo.dwRightX, lolo.dwRightY, bp1c));
		}
	}
}
