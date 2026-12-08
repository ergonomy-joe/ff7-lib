/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//SF related

#include "../ff7.h"

int D_00DE6610;
SFDEVINDEX D_00DE6614;

//SF:init(returns sound font memory size)?
int C_00749C50(int bp08) {
	struct {
		unsigned local_5;
		SFDEVINDEX local_4;
		int local_3;
		unsigned local_2;
		unsigned local_1;
	}lolo;

	if(C_0074ADE0()) {
		D_00DE6614 = 0xffff;
		if(bp08 == -1) {
			D_00DE6614 = C_0074AFBA(&lolo.local_2, &lolo.local_5);
		} else {
			lolo.local_3 = C_0074B860();
			if(lolo.local_3) {
				for(lolo.local_4 = 0; lolo.local_4 < lolo.local_3; lolo.local_4 ++) {
					if(bp08 == C_0074B746(lolo.local_4))
						D_00DE6614 = lolo.local_4;
				}
			}
		}
		if(D_00DE6614 != 0xffff) {
			D_00DE6610 = !C_0074AF7D(D_00DE6614);
			if(D_00DE6610) {
				C_0074B275(D_00DE6614);
				C_0074AF09(D_00DE6614);//sfutils:SF_GetSynthEmulation
				C_0074B3AF(D_00DE6614);//sfutils:SF_ClearLoadedBank
				C_0074B6EE(D_00DE6614, &lolo.local_2, &lolo.local_1);//sfutils:SF_QueryStaticSampleMemorySize

				return lolo.local_2;
			}
		}
		C_0074AFA9(D_00DE6614);//sfutils:free library
	}

	return 0;
}

//SF:release?
void C_00749D6C() {
	if(D_00DE6610) {
		C_0074B3AF(D_00DE6614);//sfutils:SF_ClearLoadedBank
		C_0074AF57(D_00DE6614);//sfutils:SF_SelectSynthEmulation
		C_0074B438(D_00DE6614);//sfutils:SF_LoadBank(2)
		C_0074AF93(D_00DE6614);//sfutils:SF_Close
		C_0074AFA9(D_00DE6614);//sfutils:free library
	}
}

//SF:load file
//(but where)?
int C_00749DC8(char *bp08) {
	int local_1;

	if(D_00DE6610 && bp08) {
		C_0074B3AF(D_00DE6614);//sfutils:SF_ClearLoadedBank
		local_1 = C_0074B4B4(D_00DE6614, 1, bp08);//sfutils:SF_LoadBank
		if(local_1 == 0)
			return 1;
		OutputDebugString(C_0074B96C(local_1));
	}

	return 0;
}

int __00749E2B(const char *bp08, unsigned short bp0c, unsigned short bp10) {
	int local_1;

	if(D_00DE6610 && bp08) {
		local_1 = C_0074B4F6(D_00DE6614, 0x8000, bp0c, 0x8000, bp10, bp08);//sfutils:SF_LoadPreset
		if(local_1 == 0)
			return 1;
		OutputDebugString(C_0074B96C(local_1));
	}

	return 0;
}

int __00749E8E() {
	int local_1;

	if(D_00DE6610) {
		local_1 = C_0074B87F(D_00DE6614);//sfutils:SF_ClearLoadedPreset
		if(local_1 == 0)
			return 1;
		OutputDebugString(C_0074B96C(local_1));
	}

	return 0;
}
