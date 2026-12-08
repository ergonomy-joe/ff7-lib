/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//ACCESS.CPP?

#include "../ff7.h"
////////////////////////////////////////
int D_00DDD6A8;
////////////////////////////////////////
int C_007416A3(int);//is song midi/wave?

int C_00740D80(
	unsigned short wOpCode/*bp08*/,
	int dwParam0/*bp0c*/,
	int dwParam1/*bp10*/,
	int dwParam2/*bp14*/,
	int dwParam3/*bp18*/,
	int dwParam4/*bp1c*/,
	int dwParam5_unused/*_p20*/,
	int dwParam6_unused/*_p24*/,
	int dwParam7_unused/*_p28*/
) {
	struct {
		int dwResult;//bp_08
		int nSongId;//bp_04
	}lolo;

	lolo.dwResult = 0;
	switch(wOpCode) {
		case SOUND_OP_10://"MUSIC"
		case SOUND_OP_14://"MUSVT"
			lolo.nSongId = dwParam0;
			if(lolo.nSongId == 0) {
				C_00747AED();//sound:stop "wav" music?
				C_00742E2B();//"MIDI stop"
			}
			if(lolo.nSongId <= 0 || lolo.nSongId > NUM_SONGS)
				break;
			D_00DDD6A8 = C_007416A3(lolo.nSongId);//is song midi/wave?
			switch(D_00DDD6A8) {
				case 0://wave
					C_00742E2B();//"MIDI stop"
					C_007478BD(lolo.nSongId, 0);//sound:play "wav" music?
				break;
				case 1://midi
					C_00747AED();//sound:stop "wav" music?
					C_00742055(lolo.nSongId, 0, 0);//"MIDI play"
				break;
			}//end switch
			lolo.dwResult = 1;
		break;
		case SOUND_OP_15://"MUSVM"
			dx_dbg_puts("!!!!SADNESS!!!!  ACCESS.CPP::SOUND_SIDE_SWITCH");
		break;
		case SOUND_OP_18://"MUSIC"+cross fade
		case SOUND_OP_19://"MUSVT"+cross fade
			lolo.nSongId = dwParam0;
			if(lolo.nSongId == 0) {
				C_00747AED();//sound:stop "wav" music?
				C_00742E2B();//"MIDI stop"
			}
			if(lolo.nSongId <= 0 || lolo.nSongId > NUM_SONGS)
				break;
			D_00DDD6A8 = C_007416A3(lolo.nSongId);//is song midi/wave?
			switch(D_00DDD6A8) {
				case 0://wave
					C_00742BEE(0, dwParam1);//"MIDI cross fade"
					C_00748525(lolo.nSongId, dwParam1);//sound:"cross play music"
				break;
				case 1://midi
					C_00748525(0, dwParam1);//sound:"cross play music"
					C_00742BEE(lolo.nSongId, dwParam1 & 0xff);//"MIDI cross fade"
				break;
			}//end switch
			lolo.dwResult = 1;
		break;
		//-- --
		case SOUND_OP_9B:
			C_00747B53();//sound:pause "wav" music
			C_00742D7B();//"MIDI pause"
			lolo.dwResult = 1;
		break;
		case SOUND_OP_9A:
			C_00747B9A();//sound:resume "wav" music
			C_00742DD3();//"MIDI resume"
			lolo.dwResult = 1;
		break;
		//-- --
		case SOUND_OP_C0://volume(music)
			C_00748669(dwParam0);//sound:"set music volume"
			C_00742F37(dwParam0);//"MIDI set volume"
			lolo.dwResult = 1;
		break;
		case SOUND_OP_C1://volume trans(music)
			C_00748750(dwParam1, dwParam0);//sound:"set music volume trans"
			C_0074304C(dwParam1, dwParam0);//"MIDI set volume trans"
			lolo.dwResult = 1;
		break;
		case SOUND_OP_C2:
			C_00748861(dwParam0, dwParam1, dwParam2);//sound:"fade music volume"
#if 0
			C_0074313D(dwParam0, dwParam1 & 0xff, dwParam2 & 0xff);//"MIDI fade volume"
#else
			//"dwParam0 & 0xff" looks like an error
			C_0074313D(dwParam0 & 0xff, dwParam1 & 0xff, dwParam2 & 0xff);//"MIDI fade volume"
#endif
		break;
		case SOUND_OP_F0:
			C_00747AED();//sound:stop "wav" music?
			C_00742E2B();//"MIDI stop"
			lolo.dwResult = 1;
		break;
		//-- --
		case SOUND_OP_D0: C_007431BD(dwParam0); break;//"MIDI set tempo"
		case SOUND_OP_D1: C_0074327A(dwParam0, dwParam1 & 0xff); break;//"MIDI set tempo trans"
		case SOUND_OP_D2: C_007432AC(dwParam0 & 0xff, dwParam1, dwParam2); break;//"MIDI fade tempo"
		//-- --
		case SOUND_OP_F1: C_00745B64(); lolo.dwResult = 1; break;//sound:stop(2)?
		//-- play SFX --
		case SOUND_OP_28: C_00745160(dwParam0, dwParam1, 1); lolo.dwResult = 1; break;
		case SOUND_OP_29: C_00745160(dwParam0, dwParam1, 2); lolo.dwResult = 1; break;
		case SOUND_OP_2A: C_00745160(dwParam0, dwParam1, 3); lolo.dwResult = 1; break;
		case SOUND_OP_2B: C_00745160(dwParam0, dwParam1, 4); lolo.dwResult = 1; break;
		//-- --
		case SOUND_OP_20://"SOUND"//play 1 sfx
		case SOUND_OP_24:
			C_00745606(dwParam0, dwParam1, 0, 0, 0);//sound:...
			lolo.dwResult = 1;
		break;
		case SOUND_OP_21://play 2 sfx
		case SOUND_OP_25:
			C_00745606(dwParam0, dwParam1, dwParam2, 0, 0);//sound:...
			lolo.dwResult = 1;
		break;
		case SOUND_OP_22://play 3 sfx
		case SOUND_OP_26:
			C_00745606(dwParam0, dwParam1, dwParam2, dwParam3, 0);//sound:...
			lolo.dwResult = 1;
		break;
		case SOUND_OP_23://play 4 sfx
		case SOUND_OP_27:
			C_00745606(dwParam0, dwParam1, dwParam2, dwParam3, dwParam4);//sound:...
			lolo.dwResult = 1;
		break;
		//-- Volume --
		case SOUND_OP_A0: C_00747C4B(dwParam0, 1); lolo.dwResult = 1; break;
		case SOUND_OP_A1: C_00747C4B(dwParam0, 2); lolo.dwResult = 1; break;
		case SOUND_OP_A2: C_00747C4B(dwParam0, 3); lolo.dwResult = 1; break;
		case SOUND_OP_A3: C_00747C4B(dwParam0, 4); lolo.dwResult = 1; break;
		case SOUND_OP_B8: C_00747BE3(dwParam0); lolo.dwResult = 1; break;
		//-- Volume transition --
		case SOUND_OP_A4: C_00747DDA(dwParam1, 1, dwParam0); lolo.dwResult = 1; break;
		case SOUND_OP_A5: C_00747DDA(dwParam1, 2, dwParam0); lolo.dwResult = 1; break;
		case SOUND_OP_A6: C_00747DDA(dwParam1, 3, dwParam0); lolo.dwResult = 1; break;
		case SOUND_OP_A7: C_00747DDA(dwParam1, 4, dwParam0); lolo.dwResult = 1; break;
		case SOUND_OP_B9: C_00747C15(dwParam1, dwParam0); lolo.dwResult = 1; break;
		//-- PAN --
		case SOUND_OP_A8: C_00747F99(dwParam0, 1); lolo.dwResult = 1; break;
		case SOUND_OP_A9: C_00747F99(dwParam0, 2); lolo.dwResult = 1; break;
		case SOUND_OP_AA: C_00747F99(dwParam0, 3); lolo.dwResult = 1; break;
		case SOUND_OP_AB: C_00747F99(dwParam0, 4); lolo.dwResult = 1; break;
		case SOUND_OP_BA: C_00747F31(dwParam0); lolo.dwResult = 1; break;
		//-- Pan transition --
		case SOUND_OP_AC: C_0074809E(dwParam1, 1, dwParam0); lolo.dwResult = 1; break;
		case SOUND_OP_AD: C_0074809E(dwParam1, 2, dwParam0); lolo.dwResult = 1; break;
		case SOUND_OP_AE: C_0074809E(dwParam1, 3, dwParam0); lolo.dwResult = 1; break;
		case SOUND_OP_AF: C_0074809E(dwParam1, 4, dwParam0); lolo.dwResult = 1; break;
		case SOUND_OP_BB: C_00747F63(dwParam1, dwParam0); lolo.dwResult = 1; break;
		//-- Tempo --
		case SOUND_OP_B0: C_00748215(dwParam0, 1); lolo.dwResult = 1; break;
		case SOUND_OP_B1: C_00748215(dwParam0, 2); lolo.dwResult = 1; break;
		case SOUND_OP_B2: C_00748215(dwParam0, 3); lolo.dwResult = 1; break;
		case SOUND_OP_B3: C_00748215(dwParam0, 4); lolo.dwResult = 1; break;
		case SOUND_OP_BC: C_007481AD(dwParam0); lolo.dwResult = 1; break;
		//-- Tempo transition --
		case SOUND_OP_B4: C_00748309(dwParam1, 1, dwParam0); lolo.dwResult = 1; break;
		case SOUND_OP_B5: C_00748309(dwParam1, 2, dwParam0); lolo.dwResult = 1; break;
		case SOUND_OP_B6: C_00748309(dwParam1, 3, dwParam0); lolo.dwResult = 1; break;
		case SOUND_OP_B7: C_00748309(dwParam1, 4, dwParam0); lolo.dwResult = 1; break;
		case SOUND_OP_BD: C_007481DF(dwParam1, dwParam0); lolo.dwResult = 1; break;
		//-- --
		case SOUND_OP_9D: C_00745873(); lolo.dwResult = 1; break;//sound:pause
		case SOUND_OP_9C: C_00745995(); lolo.dwResult = 1; break;//sound:resume
		case SOUND_OP_30: C_0074580A(dwParam0); lolo.dwResult = 1; break;//sound:play SE?
		case SOUND_OP_99:
			C_00745873();//sound:pause
			C_00747B53();//sound:pause "wav" music
			C_00742D7B();//"MIDI pause"
			lolo.dwResult = 1;
		break;
		case SOUND_OP_98:
			C_00745995();//sound:resume
			C_00747B9A();//sound:resume "wav" music
			C_00742DD3();//"MIDI resume"
			lolo.dwResult = 1;
		break;
	}//end switch

	return lolo.dwResult;
}

//is song midi/wave?
int C_007416A3(int nSongId/*bp08*/) {
	switch(nSongId) {
		//-- these songs may have a wave version(not implemented) --
		//-- set through "wave_music" registry --
		case 0x01://OA
		case 0x02://OB
		case 0x07://BAT
		case 0x51://LB2
			if(D_00DDFFE4)
				return 0;//song is WAVE
		break;
		//-- these songs are wave only --
		case 0x0f://SATO
		case 0x41://WIND
		case 0x58://SENSUI
		case 0x61://HEART
			return 0;//song is WAVE
		//-- --
		case 0x32://CINTRO
		case 0x5b://NOINTRO
		case 0x5e://MOGU
		break;
		//-- --
		default:
			return 1;//song is MIDI
	}//end switch

	return 1;//song is MIDI
}
