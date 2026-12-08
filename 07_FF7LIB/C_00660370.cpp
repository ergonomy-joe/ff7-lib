/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#include "../ff7.h"

//timing functions?

#define RDTSC __asm _emit 0x0f __asm _emit 0x31

//get CPU's time stamp counter
/*00660370*/void TS_getCPUTimeStamp(PLARGE_INTEGER bp08) {
#if (_MSC_VER < 1500) || !defined(NDEBUG)
	_asm {
		MOV EBX,bp08

		RDTSC
		MOV [EBX]LARGE_INTEGER.LowPart,EAX
		MOV [EBX]LARGE_INTEGER.HighPart,EDX
	}
#else
	bp08->QuadPart = __rdtsc();
#endif
}

//LARGE_INTEGER add
/*00660385*/void TS_add(PLARGE_INTEGER bp08, PLARGE_INTEGER bp0c) {
#if (_MSC_VER < 1500) || !defined(NDEBUG)
	_asm {
		MOV EBX,bp08
		MOV ECX,bp0c

		MOV EAX,[EBX]LARGE_INTEGER.LowPart
		MOV EDX,[EBX]LARGE_INTEGER.HighPart
		ADD [ECX]LARGE_INTEGER.LowPart,EAX
		ADC [ECX]LARGE_INTEGER.HighPart,EDX
	}
#else
	bp0c->QuadPart += bp08->QuadPart;
#endif
}

//LARGE_INTEGER diff
/*006603A0*/void TS_diff(PLARGE_INTEGER bp08, PLARGE_INTEGER bp0c, PLARGE_INTEGER bp10) {
#if (_MSC_VER < 1500) || !defined(NDEBUG)
	_asm {
		MOV EBX,bp08
		MOV ECX,bp10

		MOV EAX,[EBX]LARGE_INTEGER.LowPart
		MOV EDX,[EBX]LARGE_INTEGER.HighPart
		MOV EBX,bp0c
		SUB EAX,[EBX]LARGE_INTEGER.LowPart
		SBB EDX,[EBX]LARGE_INTEGER.HighPart
		MOV [ECX]LARGE_INTEGER.LowPart,EAX
		MOV [ECX]LARGE_INTEGER.HighPart,EDX
	}
#else
	bp10->QuadPart = bp08->QuadPart - bp0c->QuadPart;
#endif
}

//LARGE_INTEGER cmp
/*006603C3*/int TS_compare(PLARGE_INTEGER bp08, PLARGE_INTEGER bp0c) {
	int local_1;

	if(bp08->HighPart == bp0c->HighPart) {
		if(bp08->LowPart == bp0c->LowPart) {
			local_1 = 0;
		} else if(bp08->LowPart > bp0c->LowPart) {
			local_1 = 1;
		} else {
			local_1 = -1;
		}
	} else {
		if(bp08->HighPart > bp0c->HighPart) {
			local_1 = 1;
		} else {
			local_1 = -1;
		}
	}

	return local_1;
}

//double D_007B7A48 = 4294967296.0;//1 << 32;

//LARGE_INTEGER to double?
/*0066042D*/double TS_toDouble(PLARGE_INTEGER bp08) {
	return bp08->HighPart * 4294967296.0 + bp08->LowPart;
}

//double to LARGE_INTEGER?
/*00660457*/void TS_doubleToTimestamp(double bp0c, PLARGE_INTEGER bp10) {
	bp10->HighPart = (int)(bp0c / 4294967296.0);
	bp10->LowPart = (unsigned)(bp0c - 4294967296.0 * bp10->HighPart);
}

//compute CPU's # of cycles per seconds?
/*00660489*/double TS_getCyclesPerSecond(PLARGE_INTEGER bp08) {
#pragma pack(1)
	struct {
		LARGE_INTEGER local_9;
		unsigned dwDelay;//local_7
		unsigned dwDivisor;//local_6
		double local_5;
		LARGE_INTEGER local_3;
		unsigned dwTime;//local_1
	} lolo;
#pragma pack()

	lolo.dwDelay = 1000;
	lolo.dwDivisor = 1;
	if(lolo.dwDivisor > 0)
		lolo.dwDelay /= lolo.dwDivisor;
	//-- to avoid timestamp loop --
	lolo.dwTime = timeGetTime();
	while((~0 - lolo.dwTime) <= (lolo.dwDelay * 2))
		lolo.dwTime = timeGetTime();
	//-- --
	lolo.dwTime = timeGetTime();
	while(lolo.dwTime == timeGetTime());
	//-- start --
	lolo.dwTime = timeGetTime();
	TS_getCPUTimeStamp(&lolo.local_9);
	while((timeGetTime() - lolo.dwTime) <= lolo.dwDelay);
	TS_getCPUTimeStamp(&lolo.local_3);
	TS_diff(&lolo.local_3, &lolo.local_9, bp08);
	lolo.local_5 = TS_toDouble(bp08);

	return lolo.local_5;
}
