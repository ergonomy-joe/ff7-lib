/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\sound\\midi1.cpp"

#include "../ff7.h"

#include <mmreg.h>

#ifndef MM_ENSONIQ
	#define MM_ENSONIQ 0x7d
#endif
////////////////////////////////////////
extern int C_0040A545(int *);//get registry ...\MIDI:"MIDI_DeviceID"
extern int C_0040A59E(int *);//get registry ...\MIDI:"Options"
extern int C_0040A771(char *);//get registry ...\MIDI:"MIDI_data"

extern int C_00749C50(int);//SF:init(returns sound font memory size)?
extern int C_00749DC8(char *);//SF:load file
extern void C_00749D6C(void);//SF:release?
////////////////////////////////////////
//for reference, see SMFI.H and SMFREAD.C

#define FOURCC_MThd mmioFOURCC('M','T','h','d')
#define FOURCC_MTrk mmioFOURCC('M','T','r','k')

//MIDIEVENT
//MIDIEVENT.dwDeltaTime to .dwEvent
#define SIZEOF_MIDIEVENT 0xc

struct tMidiTrackInfo {//size 0x1c
	/*00*/int dwLength;//00DDDA28
	/*04*/unsigned char *pData_org;//00DDDA2C
	/*08*/unsigned char *pData_cur;//00DDDA30
	/*0c*/unsigned tkPosition;//00DDDA34
	/*10*/unsigned char bRunningStatus; char __11[3];//00DDDA38
	/*14*/int endOfTrack;//00DDDA3C
	/*18*/int dwIndex;//00DDDA40
};

struct tMidiBuffer {//size 0x448
	/*000*/MIDIHDR sHeader;//00DDE500
	/*040*/char f_040[0x400];
	/*440*/int f_440;//00DDE940
	/*444*/int f_444;//00DDE944
};

struct t_CHUNKHDR {//size 8
	/*00*/FOURCC fourccType;
	/*04*/unsigned dwLength;
};

struct t_FILEHDR {//size 6
	/*00*/unsigned short wFormat;
	/*02*/unsigned short wTracks;
	/*04*/unsigned short wDivision;
};

#define WORDSWAP(w) (  \
	(((w)>>8))|        \
	(((w)<<8)&0xff00)  \
)

#define DWORDSWAP(dw) (     \
	(((dw)>>24))|           \
	(((dw)>>8)&0x0000ff00)| \
	(((dw)<<8)&0x00ff0000)| \
	(((dw)<<24)&0xff000000) \
)
////////////////////////////////////////
//some function sampled
int D_00966B48[] = {
	    0,  7611, 13965, 19384, 24011, 27970, 31363, 34278,
	36789, 38959, 40839, 42475, 43905, 45160, 46268, 47251,
	48128, 48916, 49629, 50277, 50872, 51422, 51933, 52411,
	52861, 53289, 53697, 54088, 54465, 54830, 55185, 55359,
	55531, 55702, 55871, 56038, 56204, 56369, 56532, 56695,
	56856, 57016, 57176, 57335, 57493, 57650, 57807, 57964,
	58120, 58275, 58430, 58584, 58738, 58892, 59046, 59199,
	59352, 59505, 59657, 59810, 59962, 60114, 60265, 60417,
	60569, 60720, 60871, 61023, 61174, 61174, 61325, 61325,
	61476, 61476, 61626, 61626, 61777, 61777, 61928, 61928,
	62079, 62079, 62229, 62229, 62380, 62380, 62530, 62530,
	62681, 62681, 62831, 62831, 62981, 62981, 63132, 63132,
	63282, 63282, 63432, 63432, 63583, 63583, 63733, 63733,
	63883, 63883, 64033, 64033, 64184, 64184, 64334, 64334,
	64484, 64484, 64634, 64634, 64784, 64784, 64934, 64934,
	65085, 65085, 65235, 65235, 65385, 65385, 65535, 65535
};
unsigned char D_00966D48[6] = {0xF0,0x7E,0x7F,0x09,0x01,0xF7};
//00 00
////////////////////////////////////////
unsigned D_00DDD6B0;//master volume
int D_00DDD6B4;
int D_00DDD6B8;//is ensoniq flag[unused]?
int D_00DDD6BC;
int D_00DDD6C0;//linear/exp volume flag?
//00DDD6C4
char D_00DDD6C8[0x10 * SIZEOF_MIDIEVENT];
int D_00DDD788;//midi current volume?
int D_00DDD78C;//"request stop after fade" flag?
void *D_00DDD790;//current song data
unsigned char *D_00DDD794;
int D_00DDD798;//curent song data size
char D_00DDD79C[0x100];
char D_00DDD89C[0x100];//data file path
int D_00DDD99C;//"LB2 soundfont loaded" flag
char D_00DDD9A0[128];
struct {
	unsigned short dwFormat;//D_00DDDA20
	unsigned short dwTracks;//D_00DDDA22
	unsigned short dwTimeDivision;//D_00DDDA24
}midi_temp;
struct tMidiTrackInfo D_00DDDA28[0x40];//check
//00DDDE128
int D_00DDE140;/*midi state?0:stopped,1:playing,2:paused,3:?*/
int D_00DDE144;//current song index?
int D_00DDE148;//midi device type
int D_00DDE14C;//current ticks?
int D_00DDE150;//"next track" time
int D_00DDE154;//"next track" index
//00DDE158
struct tMidiTrackInfo D_00DDE15C[0x20];//check
int D_00DDE4DC;
int D_00DDE4E0;
//00DDE4E4
int D_00DDE4E8;//loopStart:v_time related?
int D_00DDE4EC;//loopEnd:v_time related?
int D_00DDE4F0;//trans:song to play after trans
int D_00DDE4F4;//error state flag?
int D_00DDE4F8;
//00DDE4FC
struct tMidiBuffer D_00DDE500[6];
int D_00DDFEB0;//trans:last time
int D_00DDFEB4;//# of available midi buffers
int D_00DDFEB8;
int D_00DDFEBC;//original system's midi volume
char D_00DDFEC0[0x10 * SIZEOF_MIDIEVENT];
int D_00DDFF80;
//00DDFF84
CRITICAL_SECTION D_00DDFF88;
int D_00DDFFA0;//debug flag?
int D_00DDFFA4;//"volume control supported" flag
int D_00DDFFA8;//MIDI_DeviceID
HMIDIOUT D_00DDFFAC;
int D_00DDFFB0;//buffer_read_index
int D_00DDFFB4;
int D_00DDFFB8;//"use soundfont" flag?
int D_00DDFFBC;//sound font memory size
int D_00DDFFC0;//registry flags
int D_00DDFFC4;//library init flag
int D_00DDFFC8;//destination volume
int D_00DDFFCC;//trans:"trans" flag
int D_00DDFFD0;//trans:volume step
int D_00DDFFD4;
////////////////////////////////////////
void C_00742018(const char *);
int C_007422B6(int);//load midi file?
int C_007424D9(void);//parse tracks info?
int C_00742AF9(void);//determine "next track"?
int C_00742B96(struct tMidiTrackInfo *);//parse multibyte integer
int C_00743E08(int);//midiSetVolume_safe
int C_00743ED9(void);//calls midiStreamOpen
int C_00743F3D(void);//calls midiStreamStop
int C_00743FE1(void);//calls midiStreamClose
void C_0074409A(void);//send "GM system on" message?

//MIDI:init
int C_00741780(const char *bp08, HWND _p0c) {
	struct {
		char bp_2f8[128];
		char bp_278[128];
		unsigned bp_1f8;
		char bp_1f4[128];
		MIDIOUTCAPS bp_174;
		char bp_140[0x40];
		char bp_100[256];
	}lolo;

	D_00DDFFA0 = 1;
	dx_dbg_puts("INITIALIZING MIDI...\n");
	C_00742018(bp08);
	D_00DDE4F8 = 0;
	//-- --
	if(D_00DDFFC4) {
		if(D_00DDFFA0)
			dx_dbg_puts("...Again!!!\n");
		return 1;
	}
	//-- --
	if(C_0040A545(&D_00DDFFA8) == 0) {//get registry ...\MIDI:"MIDI_DeviceID"
		if(D_00DDFFA0)
			dx_dbg_puts("no registry entry... selecting MIDI_MAPPER\n");
		D_00DDFFA8 = -1;
	}
	//-- get option flag --
	if(C_0040A59E(&D_00DDFFC0)) {//get registry ...\MIDI:"Options"
		D_00DDD6C0 = D_00DDFFC0 & 1;
	}
	//-- --
	C_0074A071(midiOutGetDevCaps(D_00DDFFA8, &lolo.bp_174, sizeof(MIDIOUTCAPS)/*0x34*/), __FF7FILE__, 0xb4);
	if(D_00DDFFA0) {
		sprintf(lolo.bp_100, "selecting device %d:%s, mid=%d, pid=%d,\n", D_00DDFFA8, lolo.bp_174.szPname, lolo.bp_174.wMid, lolo.bp_174.wPid);
		dx_dbg_puts(lolo.bp_100);
	}
	D_00DDD6B8 = (lolo.bp_174.wMid == MM_ENSONIQ);
	//-- initialize sound font--
	if(lolo.bp_174.wMid == MM_CREATIVE/*2*/) {//else 00741B01
		strcpy(lolo.bp_1f4, bp08);
		lolo.bp_1f8 = C_00749C50(D_00DDFFA8);//SF:init(returns sound font memory size)?
		if(lolo.bp_1f8) {//else 00741B01
			D_00DDFFB8 = 1;
			D_00DDFFBC = lolo.bp_1f8;
			D_00DDD99C = 0;
			if(lolo.bp_1f8 >= 0x400000) {
				strcat(lolo.bp_1f4, "\\sf2\\ff7.sf2");
				strcpy(D_00DDD9A0, lolo.bp_1f4);
				//goto 00741A87
			} else if(lolo.bp_1f8 >= 0x200000) {//else 00741A18
				strcat(lolo.bp_1f4, "\\sf2\\ff7m.sf2");
				strcpy(D_00DDD9A0, lolo.bp_1f4);
				//goto 00741A87
			} else if(lolo.bp_1f8 >= 0x80000) {//else 00741A82
				strcat(lolo.bp_1f4, "\\sf2\\ff7s.sf2");
				strcpy(D_00DDD9A0, lolo.bp_1f4);
				//goto 00741A87
			} else {
				goto C_00741F34_00741B01;
			}
			if(C_00749DC8(lolo.bp_1f4)) {//SF:load file
				if(D_00DDFFA0) {//else 00741B01
					sprintf(lolo.bp_278, "total sound memory: %d MB (%d bytes)\n", lolo.bp_1f8 >> 0x14, lolo.bp_1f8);
					dx_dbg_puts(lolo.bp_278);
					sprintf(lolo.bp_278, "loading soundfont %s\n", lolo.bp_1f4);
					dx_dbg_puts(lolo.bp_278);
				}
			}
		}
	}
C_00741F34_00741B01://00741B01
	//-- --
	if(D_00DDD79C)//nonsense
		strcpy(D_00DDD89C, D_00DDD79C);
	D_00DDE148 = 0;
	//-- determine midi device ? --
	if(C_0040A771(lolo.bp_140)) {//get registry ...\MIDI:"MIDI_data"
		if(strcmp(lolo.bp_140, "GENERAL_MIDI") == 0)
			D_00DDE148 = 0;
		else if(strcmp(lolo.bp_140, "SOUNDFONT_MIDI") == 0)
			D_00DDE148 = 1;
		else if(strcmp(lolo.bp_140, "YAMAHA_XG") == 0)
			D_00DDE148 = 2;
		else if(strcmp(lolo.bp_140, "YAMAHA_GM") == 0)
			D_00DDE148 = 3;
	}
	switch(D_00DDE148) {
		case 1: strcat(D_00DDD89C, "\\awe.lgp"); break;
		case 0:
			if(strcmp(lolo.bp_174.szPname, "YAMAHA SXG70 Driver") == 0) {
				D_00DDE148 = 3;
				strcat(D_00DDD89C, "\\ygm.lgp");
			} else {
				strcat(D_00DDD89C, "\\midi.lgp");
				C_0074409A();//send "GM system on" message?
			}
		break;
		case 3: strcat(D_00DDD89C, "\\ygm.lgp"); break;
		case 2: strcat(D_00DDD89C, "\\xg.lgp"); break;
	}
	switch(D_00DDE148) {
		case 0: dx_dbg_puts("midi data type: GENERAL MIDI\n"); break;
		case 1: dx_dbg_puts("midi data type: AWE SOUNDFONT MIDI\n"); break;
		case 2: dx_dbg_puts("midi data type: YAMAHA XG MIDI\n"); break;
		case 3: dx_dbg_puts("midi data type: YAMAHA GM\n"); break;
	}
	if(D_00DDFFA0) {
		sprintf(lolo.bp_2f8, "using midi data file: %s\n", D_00DDD89C);
		dx_dbg_puts(lolo.bp_2f8);
	}
	if(C_00675511(D_00DDD89C, ARCHIVE_0B) == 0) {//is_lib:open archive?
		sprintf(lolo.bp_100, "Failed to load: %s\n", D_00DDD89C);
		dx_dbg_puts(lolo.bp_100);
		return 0;
	}
	InitializeCriticalSection(&D_00DDFF88);
	D_00DDD788 = D_00DDFFC8 = 0x7F;
	D_00DDD6B0 = 0x64;
	D_00DDD6B4 = 0x40;
	D_00DDFFD4 = 0;
	D_00DDD78C = 0;
	D_00DDFFCC = 0;
	D_00DDE4F4 = 0;
	D_00DDFEB4 = 6;
	D_00DDFF80 = 0;
	if(C_00743ED9()) {//calls midiStreamOpen//else 00741F17
		midiOutGetVolume(D_00DDFFAC, (LPDWORD)&D_00DDFEBC);
		if(D_00DDFEBC == 0)
			D_00DDFEBC = -1;
		D_00DDFFA4 = C_0074A071(midiOutSetVolume(D_00DDFFAC, D_00DDFEBC), __FF7FILE__, 0x164);
		sprintf(lolo.bp_100, "midiOutGetVolume returned: %x\n", D_00DDFEBC);
		dx_dbg_puts(lolo.bp_100);
		if(D_00DDFFA4 == 0)
			dx_dbg_puts("Volume control unsupported\n");
		D_00DDFEBC &= 0xffff;
		D_00DDFFC4 = 1;
		C_00743FE1();//calls midiStreamClose
		D_00DDFFAC = 0;
		D_00DDE140 = 0;
		if(D_00DDFFA0)
			dx_dbg_puts("MIDI INITIALIZED\n");
		//goto 00741F2D
	} else {
		if(D_00DDFFA0)
			dx_dbg_puts("MIDI INIT FAILED - SADNESS :(\n");
	}
//00741F2D

	return D_00DDFFC4;
}

inline void __free_D_00DDD790(void);

//MIDI:reset
void C_00741F5F() {
	if(D_00DDFFC4 == 0)
		return;
	C_00742E2B();//"MIDI stop"
	dx_dbg_puts("resetting MIDI driver volume");
	C_00743ED9();//calls midiStreamOpen
	D_00DDFEBC |= (D_00DDFEBC << 16);
	C_00743E08(D_00DDFEBC);//midiSetVolume_safe
	C_00743FE1();//calls midiStreamClose
	dx_dbg_puts(" - OK\n");
	if(D_00DDD790)
		__free_D_00DDD790();
	if(D_00DDFFB8)
		C_00749D6C();//SF:release?
	DeleteCriticalSection(&D_00DDFF88);
	C_00675F1D(ARCHIVE_0B);//is_lib:close archive
	D_00DDFFC4 = 0;
}

void C_00742018(const char *bp08) {
	if(bp08)
		strcpy(D_00DDD79C, bp08);
	else
		D_00DDD79C[0] = 0;
}

//"MIDI play"
void C_00742055(int nSongId/*bp08*/, int _p0c, int _bp10) {
	struct {
		char local_128[128];
		char local_96[128];
		char local_64[128];
		char local_32[128];
	}lolo;

	if(D_00DDFFC4 == 0 || D_00DDE4F4)
		return;
	sprintf(lolo.local_32, "MIDI play: %d\n", nSongId);
	dx_dbg_puts(lolo.local_32);
	//-- --
	if(nSongId == 1/*OA*/)
		nSongId = 2;/*OB*/
	//-- --
	if(D_00DDE144 == nSongId && D_00DDE140 == 1) {
		dx_dbg_puts("song is already playing...\n");
		return;
	}
	//-- soundfont patch --
	if(D_00DDFFB8 && D_00DDFFBC >= 0x200000) {//else 0074220A
		if(nSongId == 0x51/*LB2*/) {//else 007421B5
			strcpy(lolo.local_64, D_00DDD79C);
			strcat(lolo.local_64, "\\sf2\\lb2.sf2");
			if(D_00DDFFA0) {
				sprintf(lolo.local_96, "loading soundfont %s\n", lolo.local_64);
				dx_dbg_puts(lolo.local_96);
			}
			if(C_00749DC8(lolo.local_64)) {//SF:load file
				D_00DDD99C = 1;
			} else {
				if(D_00DDFFA0)
					dx_dbg_puts("error loading lb2.sf2");
			}
			//goto 0074220A
		} else if(D_00DDD99C) {//else 0074220A
			if(D_00DDFFA0) {
				sprintf(lolo.local_128, "loading soundfont %s\n", D_00DDD9A0);
				dx_dbg_puts(lolo.local_128);
			}
			if(C_00749DC8(D_00DDD9A0))//SF:load file
				D_00DDD99C = 0;
		}
	}
//0074220A
	//-- --
	C_00743F3D();//calls midiStreamStop
	C_00743FE1();//calls midiStreamClose
	if(D_00DDD790)
		__free_D_00DDD790();
	if(C_007422B6(nSongId)) {//load midi file?//else 007422A3
		if(C_007424D9()) {//parse tracks info?//else 00742271
			D_00DDE144 = nSongId;
			dx_dbg_puts("MIDI is playing SUCCESSFULLY!!!\n");
			return;
		}
		dx_dbg_puts("MIDI ERROR - playback aborted\n");
		__free_D_00DDD790();
	} else {
		dx_dbg_puts("ERROR reading MIDI data\n");
	}
}

//load midi file?
int C_007422B6(int bp08) {
	struct {
		int success;//local_101
		char local_100[8];
		int local_98;
		const char *local_97;
		char local_96[256];
		char local_32[128];
	}lolo;

	lolo.success = 0;

	memcpy(lolo.local_100, "LB2_AWE", 8);//char local_100[] = "LB2_AWE";

	lolo.local_97 = C_0074A0D0(bp08);//getMidiName
	//-- patch for soundfont LB2 --
	if(strcmp(lolo.local_97, "LB2") == 0 && D_00DDFFB8 && D_00DDD99C == 1)
		lolo.local_97 = lolo.local_100;
	//-- --
	strcpy(lolo.local_96, lolo.local_97);
	strcat(lolo.local_96, ".mid");
	if(D_00DDFFA0) {
		sprintf(lolo.local_32, "reading midi file: %s\n", lolo.local_96);
		dx_dbg_puts(lolo.local_32);
	}
	if(D_00DDD790)
		__free_D_00DDD790();
	lolo.local_98 = C_006759D2(lolo.local_96, ARCHIVE_0B);//is_lib:get entry offset?
	if(lolo.local_98) {//else 007424AB
		D_00DDD798 = C_006762EA(lolo.local_98, ARCHIVE_0B);//is_lib:get entry size
		if(D_00DDD798 > 0x14C00) {
			dx_dbg_puts("MIDI LGP ERROR: file size exceeds maxmimum MIDI file size\n");
			D_00DDD798 = 0x14C00;
		}
		D_00DDD790 = mem_malloc(D_00DDD798, __FF7FILE__, 0x245);
		if(D_00DDD790) {//else 007424AB
			if(C_0067633E(lolo.local_98, ARCHIVE_0B, D_00DDD790, D_00DDD798)) {//is_lib:load entry
				lolo.success = 1;
				D_00DDD794 = (unsigned char *)D_00DDD790;
			} else {
				__free_D_00DDD790();
			}
		}
	}

	return lolo.success;
}

unsigned char *C_007424B7(int bp08) {
	unsigned char *local_1;
	
	local_1 = D_00DDD794;
	D_00DDD794 += bp08;

	return local_1;
}

int C_007429D0(struct tMidiBuffer *);//"midiStreamOut" midi buffer?
int C_0074334A(struct tMidiBuffer *);//convert midi data to buffer?
int C_00744193(LPHMIDIOUT, LPMIDIHDR);//midistream:set all channels volume to 0x7f
int C_00744231(LPHMIDIOUT, LPMIDIHDR);//midistream:set all channels pitch to center
void C_00744389(int);//calls midiOutUnprepareHeader

//parse tracks info?
int C_007424D9() {
	struct {
		unsigned dwVolume;//local_39
		char local_38[128];
		MIDIPROPTIMEDIV local_6;
		int bufIndex;//local_4
		struct t_CHUNKHDR *local_3;
		int i;//local_2
		struct t_FILEHDR *local_1;
	}lolo;

	D_00DDE14C = 0;
	D_00DDE150 = 0;
	D_00DDD794 = (unsigned char*)D_00DDD790;
	D_00DDFFB0 = 0;
	D_00DDFFB4 = 0;
	D_00DDE4DC = 0;
	D_00DDE4E0 = 0;
	D_00DDE4E8 = 0;
	D_00DDE4EC = 0;
	lolo.local_3 = (struct t_CHUNKHDR *)C_007424B7(sizeof(struct t_CHUNKHDR));
	if(lolo.local_3->fourccType != FOURCC_MThd)//0x6468544D
		return 0;
	lolo.local_1 = (struct t_FILEHDR *)C_007424B7(sizeof(struct t_FILEHDR));
	midi_temp.dwFormat       = WORDSWAP(lolo.local_1->wFormat);
	midi_temp.dwTracks       = WORDSWAP(lolo.local_1->wTracks);
	midi_temp.dwTimeDivision = WORDSWAP(lolo.local_1->wDivision);

	for(lolo.i = 0; lolo.i < midi_temp.dwTracks; lolo.i ++) {
		lolo.local_3 = (struct t_CHUNKHDR *)C_007424B7(sizeof(struct t_CHUNKHDR));
		if(lolo.local_3->fourccType != FOURCC_MTrk) {//0x6B72544D
			midi_temp.dwTracks = lolo.i;
			break;
		}
		D_00DDDA28[lolo.i].dwLength = DWORDSWAP(lolo.local_3->dwLength);
		D_00DDDA28[lolo.i].pData_cur =
		D_00DDDA28[lolo.i].pData_org = C_007424B7(D_00DDDA28[lolo.i].dwLength);
		D_00DDDA28[lolo.i].bRunningStatus = 0;
		D_00DDDA28[lolo.i].dwIndex = lolo.i;
		D_00DDDA28[lolo.i].endOfTrack = 0;
		D_00DDDA28[lolo.i].tkPosition = C_00742B96(&(D_00DDDA28[lolo.i]));//parse multibyte integer
	}
	C_00742AF9();//determine "next track"?
	if(C_00743ED9()) {//calls midiStreamOpen//else 007429C3
		//-- volume related --
		sprintf(lolo.local_38, "current volume: %d\n", D_00DDD788);
		dx_dbg_puts(lolo.local_38);
		if(D_00DDFFA4) {//else 007427D2
			lolo.dwVolume = (D_00DDD788 * D_00DDD6B0) / 100;
			lolo.dwVolume = /*lolo.local_40*/D_00DDD6C0?D_00966B48[lolo.dwVolume]:(lolo.dwVolume * 0xffff) / 0x7f;
			lolo.dwVolume |= lolo.dwVolume << 16;
			if(C_00743E08(lolo.dwVolume) == 0) {//midiSetVolume_safe
				C_00743FE1();//calls midiStreamClose
				return 0;
			}
		}
		//-- --
		lolo.local_6.cbStruct = sizeof(MIDIPROPTIMEDIV);
		lolo.local_6.dwTimeDiv = midi_temp.dwTimeDivision;
		if(C_0074A071(midiStreamProperty((HMIDISTRM)D_00DDFFAC, (LPBYTE)&lolo.local_6, MIDIPROP_SET|MIDIPROP_TIMEDIV), __FF7FILE__, 0x2aa) == 0) {
			C_00743FE1();
			return 0;
		}
		//-- --
		lolo.bufIndex = 0;
		//-- buffer 0 --
		D_00DDE500[lolo.bufIndex].f_440 = lolo.bufIndex;
		if(C_00744193(&D_00DDFFAC, &(D_00DDE500[lolo.bufIndex].sHeader))) {//midistream:set all channels volume to 0x7f
			lolo.bufIndex ++;
			D_00DDFEB4 --;
		} else {
			D_00DDFEB4 = 6;
			return 0;
		}
		//-- buffer 1 --
		D_00DDE500[lolo.bufIndex].f_440 = lolo.bufIndex;
		if(C_00744231(&D_00DDFFAC, &(D_00DDE500[lolo.bufIndex].sHeader))) {//midistream:set all channels pitch to center
			lolo.bufIndex ++;
			D_00DDFEB4 --;
		} else {
			C_00744389(lolo.bufIndex);//calls midiOutUnprepareHeader
			return 0;
		}
		//-- buffer 2~5 --
		for(lolo.i = lolo.bufIndex; lolo.i < 6; lolo.i ++) {
			D_00DDE500[lolo.i].f_440 = lolo.i;
			if(C_0074334A(&(D_00DDE500[lolo.i]))) {//convert midi data to buffer?//else 0074295C
				if(C_007429D0(&(D_00DDE500[lolo.i]))) {//"midiStreamOut" midi buffer?
					D_00DDFEB4 --;
				} else {
					C_00742E2B();//"MIDI stop"
					return 0;
				}
			} else {
				break;
			}
		}
		//-- --
		if(D_00DDFFD4) {
			D_00DDFFD4 = 0;
			C_0074304C(0x7f, D_00DDFEB8);//"MIDI set volume trans"
		}
		//-- --
		D_00DDE140 = 1;
		//-- --
		if(C_0074A071(midiStreamRestart((HMIDISTRM)D_00DDFFAC), __FF7FILE__, 0x2e7) == 0) {
			C_00744389(lolo.bufIndex);//calls midiOutUnprepareHeader
			return 0;
		}
	} else {
		return 0;
	}

	return 1;
}

//"midiStreamOut" midi buffer?
int C_007429D0(struct tMidiBuffer *bp08) {
	LPMIDIHDR local_2;
	LPMIDIHDR local_1;

	local_1 = &(bp08->sHeader);
	local_1->lpData = bp08->f_040;
	local_1->dwBufferLength = 0x400;
	local_1->dwBytesRecorded = bp08->f_444;
	local_1->dwFlags = 0;
	local_1->dwUser = (DWORD)bp08;
	if(midiOutPrepareHeader(D_00DDFFAC, local_1, sizeof(MIDIHDR)) == MMSYSERR_NOERROR) {//else 00742ADA
		if(midiStreamOut((HMIDISTRM)D_00DDFFAC, local_1, sizeof(MIDIHDR)) != MMSYSERR_NOERROR) {//else 00742AD8
			midiOutUnprepareHeader(D_00DDFFAC, local_1, sizeof(MIDIHDR));
			//-- in case of error try a second time --
			local_2 = &(bp08->sHeader);
			local_2->lpData = bp08->f_040;
			local_2->dwBufferLength = 0x400;
			local_2->dwBytesRecorded = bp08->f_444;
			local_2->dwFlags = 0;
			local_2->dwUser = (DWORD)bp08;
			if(midiOutPrepareHeader(D_00DDFFAC, local_2, sizeof(MIDIHDR)) == MMSYSERR_NOERROR) {//else 00742AD8
				if(midiStreamOut((HMIDISTRM)D_00DDFFAC, local_2, sizeof(MIDIHDR)) != MMSYSERR_NOERROR) {//else 00742AD8
					midiOutUnprepareHeader(D_00DDFFAC, local_2, sizeof(MIDIHDR));
				}
			}
		}
	} else {
		midiOutUnprepareHeader(D_00DDFFAC, local_1, sizeof(MIDIHDR));
		return 0;
	}

	return 1;
}

//determine "next track"?
int C_00742AF9() {
	struct {
		int success;//local_4
		unsigned tkMinRelTime;//local_3
		int i;//local_2
		int nextTrackIndex;//local_1
	}lolo;

	lolo.nextTrackIndex = 0;
	lolo.tkMinRelTime = 0xffffffff;
	lolo.success = 0;
	for(lolo.i = 0; lolo.i < midi_temp.dwTracks; lolo.i ++) {
		if(D_00DDDA28[lolo.i].endOfTrack)
			continue;
		if(D_00DDDA28[lolo.i].tkPosition < lolo.tkMinRelTime) {
			lolo.nextTrackIndex = lolo.i;
			D_00DDE150 = D_00DDDA28[lolo.nextTrackIndex].tkPosition;
			D_00DDE154 = lolo.nextTrackIndex;
			lolo.success = 1;
			lolo.tkMinRelTime = D_00DDDA28[lolo.i].tkPosition;
		}
	}

	return lolo.success;
}

//parse multibyte integer
int C_00742B96(struct tMidiTrackInfo *bp08) {
	int local_1;
	unsigned char local_2;

	local_1 = 0;
	do {
		local_2 = *(bp08->pData_cur ++);
		local_1 = (local_1 << 7) | (local_2 & 0x7f);
	} while(local_2 & 0x80);

	return local_1;
}

//"MIDI cross fade"
void C_00742BEE(int nSongId/*bp08*/, int bp0c) {
	char local_32[128];

	if(D_00DDFFC4 == 0 || D_00DDE4F4)
		return;
	sprintf(local_32, "MIDI cross fade: %d, time: %d\n", nSongId, bp0c);
	dx_dbg_puts(local_32);
	D_00DDFFD4 = 0;
	D_00DDD78C = 0;
	//-- --
	if(nSongId == 0) {
		if(D_00DDFFA4 == 0) {
			C_00742E2B();//"MIDI stop"
			return;
		}
		D_00DDD78C = 1;
		C_0074304C(0, bp0c);//"MIDI set volume trans"
		return;
	}
	//-- --
	switch(nSongId) {
		case 1/*OA*/: nSongId = (D_00DDE144 == 2)?2:1; break;
		case 2/*OB*/: nSongId = (D_00DDE144 != 1)?2:1; break;
	}
	//-- --
	if(D_00DDFFA4 == 0) {
		C_00742055(nSongId, 0, 0);//"MIDI play"
		return;
	}
	if(D_00DDE144 == nSongId && D_00DDE140 == 1) {
		D_00DDFEB8 = bp0c;
		C_0074304C(0x7f, D_00DDFEB8);//"MIDI set volume trans"
		return;
	}
	if(C_00742EB3() != 0) {//"MIDI status"
		D_00DDFFD4 = 1;
		D_00DDFEB8 = bp0c / 2;
		D_00DDE4F0 = nSongId;
		C_0074304C(0xf, D_00DDFEB8);//"MIDI set volume trans"
		return;
	}
	D_00DDFEB8 = bp0c;
	D_00DDD788 = 0xf;
	C_0074304C(0x7f, D_00DDFEB8);//"MIDI set volume trans"
	C_00742055(nSongId, 0, 0);//"MIDI play"
}

//"MIDI pause"
void C_00742D7B() {
	if(D_00DDFFC4 == 0 || D_00DDE4F4)
		return;
	dx_dbg_puts("MIDI pause\n");
	if(D_00DDFFAC) {
		C_0074A071(midiStreamPause((HMIDISTRM)D_00DDFFAC), __FF7FILE__, 0x39c);
		D_00DDE140 = 2;
	}
}

//"MIDI resume"
void C_00742DD3() {
	if(D_00DDFFC4 == 0 || D_00DDE4F4)
		return;
	dx_dbg_puts("MIDI resume\n");
	if(D_00DDFFAC) {
		C_0074A071(midiStreamRestart((HMIDISTRM)D_00DDFFAC), __FF7FILE__, 0x3aa);
		D_00DDE140 = 1;
	}
}

//"MIDI stop"
void C_00742E2B() {
	if(D_00DDFFC4 == 0 || D_00DDE4F4)
		return;
	dx_dbg_puts("MIDI stop");
	D_00DDFFD4 = 0;
	C_00743F3D();//calls midiStreamStop
	C_00743FE1();//calls midiStreamClose
	if(D_00DDD790)
		__free_D_00DDD790();
	dx_dbg_puts(" - OK\n");
	D_00DDD788 = D_00DDFFC8 = 0x7f;
}

inline void __free_D_00DDD790() {
	//this function was certainly declared
	//around line 0x49b
	mem_free(D_00DDD790, __FF7FILE__, 0x49b);
	D_00DDD790 = 0;
}

//"MIDI status"
int C_00742EB3() {
	switch(D_00DDE140) {
		case 1:
		case 3:
			return 1;
	}

	return 0;
}

//"MIDI set master volume"
void C_00742EDA(unsigned bp08) {
	char local_32[128];

	if(D_00DDFFC4 == 0)
		return;
	if(bp08 > 100)
		bp08 = 100;
	//-- --
	sprintf(local_32, "MIDI set master volume: %d\n", bp08);
	dx_dbg_puts(local_32);
	//-- --
	D_00DDD6B0 = bp08;
	C_00742F37(D_00DDD788);//"MIDI set volume"
}

//"MIDI set volume"
void C_00742F37(unsigned newVolume/*bp08*/) {
	struct {
		char local_33[128];
		unsigned dwVolume;//local_1
	}lolo;

	if(D_00DDFFC4 == 0 || D_00DDFFA4 == 0 || D_00DDE4F4)
		return;
	//-- --
	sprintf(lolo.local_33, "MIDI set volume: %d\n", newVolume);
	dx_dbg_puts(lolo.local_33);
	//-- --
	if(newVolume > 0x7f)
		newVolume = 0x7f;
	D_00DDD788 = D_00DDFFC8 = newVolume;
	lolo.dwVolume = (D_00DDD788 * D_00DDD6B0) / 100;
	//-- --
	sprintf(lolo.local_33, "%d%% of %d = %d\n", D_00DDD6B0, newVolume, lolo.dwVolume);
	dx_dbg_puts(lolo.local_33);
	//-- --
	lolo.dwVolume = /*lolo.local_34*/D_00DDD6C0?D_00966B48[lolo.dwVolume]:(lolo.dwVolume * 0xffff) / 0x7f;
	lolo.dwVolume |= lolo.dwVolume << 16;
	C_00743E08(lolo.dwVolume);//midiSetVolume_safe
}

//"MIDI set volume trans"
void C_0074304C(unsigned toVolume/*bp08*/, int step/*bp0c*/) {
	struct {
		int local_33;
		char local_32[128];
	}lolo;

	if(D_00DDFFC4 == 0 || D_00DDE4F4)
		return;
	if(step == 0) {
		if(toVolume == 0) {
			C_00742E2B();//"MIDI stop"
			return;
		}
		C_00742F37(toVolume);//"MIDI set volume"
		return;
	}
	if(toVolume > 0x7f)
		toVolume = 0x7f;
	//-- --
	sprintf(lolo.local_32, "MIDI set volume trans: %d->%d; step=%d\n", D_00DDD788, toVolume, step);
	dx_dbg_puts(lolo.local_32);
	//-- --
	D_00DDFFC8 = toVolume;
	if(step >= 10) {
		lolo.local_33 = D_00DDFFC8 - D_00DDD788;
		D_00DDFFD0 = lolo.local_33 / (step / 60.0);
	} else {
		C_00742F37(toVolume);//"MIDI set volume"
		if(toVolume == 0)
			C_00742E2B();//"MIDI stop"
	}
	D_00DDFEB0 = timeGetTime();
	D_00DDFFCC = 1;
	C_00743C57();//midi1:refresh "trans"
}

//"MIDI fade volume"
void C_0074313D(int step/*bp08*/, unsigned fromVolume/*bp0c*/, unsigned toVolume/*bp10*/) {
	char local_32[128];

	if(D_00DDFFC4 == 0 || D_00DDE4F4)
		return;
	//-- --
	sprintf(local_32, "MIDI fade volume: %d->%d, step=%d\n", fromVolume, toVolume, step);
	dx_dbg_puts(local_32);
	//-- --
	if(fromVolume > 0x7f)
		fromVolume = 0x7f;
	if(toVolume > 0x7f)
		toVolume = 0x7f;
	C_00742F37(fromVolume);//"MIDI set volume"
	C_0074304C(toVolume, step);//"MIDI set volume trans"
}

int C_00743E6D(int);//calls midiStreamProperty[MIDIPROP_TEMPO]

//"MIDI set tempo"
void C_007431BD(char bp08) {
#pragma pack(1)
	struct {
		double local_5;
		int local_3;
		double local_2;
	}lolo;
#pragma pack()

	if(D_00DDFFC4 == 0 || D_00DDE4F4)
		return;
	lolo.local_2 = bp08;
	lolo.local_5 = (lolo.local_2 < 0.0)?
		1.0 + (lolo.local_2 / -128.0):
		1.0 - (0.5 * lolo.local_2) / 127.0
	;
	lolo.local_3 = D_00DDD6B4 * lolo.local_5;
	dx_dbg_puts("MIDI set tempo");
	if(C_00743E6D(lolo.local_3))//calls midiStreamProperty[MIDIPROP_TEMPO]
		dx_dbg_puts(" - OK\n");
	else
		dx_dbg_puts(" - FAILED\n");
}

//"MIDI set tempo trans"
void C_0074327A(char bp08, int _p0c) {
	if(D_00DDFFC4 == 0 || D_00DDE4F4)
		return;
	dx_dbg_puts("MIDI set tempo trans - NOT IMPLEMENTED\n");
	C_007431BD(bp08);//"MIDI set tempo"
}

//"MIDI fade tempo"
void C_007432AC(char _p08, unsigned char _p0c, char bp10) {
	if(D_00DDFFC4 == 0 || D_00DDE4F4)
		return;
	dx_dbg_puts("MIDI fade tempo - NOT IMPLEMENTED\n");
	C_007431BD(bp10);//"MIDI set tempo"
}

void __007432DE() {
	dx_dbg_puts("MIDI set pitch - NOT IMPLEMENTED\n");
}

void __007432F0() {
	dx_dbg_puts("MIDI set pitch trans - NOT IMPLEMENTED\n");
}

void __00743302() {
	dx_dbg_puts("MIDI fade pitch - NOT IMPLEMENTED\n");
}

void __00743314() {
	dx_dbg_puts("MIDI set pan - NOT IMPLEMENTED\n");
}

void __00743326() {
	dx_dbg_puts("MIDI set pan trans - NOT IMPLEMENTED\n");
}

void __00743338() {
	dx_dbg_puts("MIDI fade pan - NOT IMPLEMENTED\n");
}

int C_007433B4(struct tMidiBuffer *);//parse next event?

//convert midi data to buffer?
int C_0074334A(struct tMidiBuffer *bp08) {
	int local_1;

	local_1 = 0;
	bp08->f_444 = 0;
	if(D_00DDFFB4)
		return local_1;
	while(bp08->f_444 < 0x338) {
		if(C_007433B4(bp08))//parse next event?
			local_1 = 1;
		if(C_00742AF9() == 0) {//determine "next track"?
			D_00DDFFB4 = 1;
			break;
		}
	}

	return local_1;
}

void C_0074399B(struct tMidiBuffer *);//after "loopEnd" encountered

//parse next event?
int C_007433B4(struct tMidiBuffer *bp08) {
	struct {
		int bp_80;
		char bp_7c[0x40];
		unsigned *pEvent;//bp_3c
		int i;//bp_38
		int dwDataLenAligned;//bp_34
		int dwByteCount;//bp_30
		MIDIEVENT midiEvent;//bp_2c
		unsigned char *bp_1c;
		int dwHasEvent;//bp_18
		unsigned char bp_14[4];
		unsigned dwDataLen;//bp_10
		DECL_unsigned_char(bEvent);//bp_0c
		struct tMidiTrackInfo *bp_08;
		unsigned *bp_04;
	}lolo;

	lolo.dwHasEvent = 0;
	lolo.bp_08 = &(D_00DDDA28[D_00DDE154]);
	if(lolo.bp_08->endOfTrack)
		return 0;
	lolo.bEvent = *(lolo.bp_08->pData_cur ++);

	if(lolo.bEvent < 0x80) {
		if(lolo.bp_08->bRunningStatus == 0)
			return 0;
		lolo.bEvent = lolo.bp_08->bRunningStatus;
		lolo.bp_08->pData_cur --;
	}
	lolo.bp_08->bRunningStatus = lolo.bEvent;
	//-----------
	//-- sysex --
	lolo.bp_04 = (unsigned *)&(bp08->f_040[bp08->f_444]);
	if(lolo.bEvent == 0xf0) {//else 007435C5
		lolo.dwDataLen = C_00742B96(lolo.bp_08);//parse multibyte integer
		*(lolo.bp_04 ++) = lolo.bp_08->tkPosition - D_00DDE14C;
		*(lolo.bp_04 ++) = 0;

		lolo.pEvent = lolo.bp_04;
		*(lolo.bp_04 ++) = (0x80 << 24) | (lolo.dwDataLen & 0xffffff);

		lolo.bp_1c = (unsigned char *)lolo.bp_04;
		*(lolo.bp_1c ++) = lolo.bEvent;//i.e 0xf0
		for(lolo.i = 0; lolo.i < lolo.dwDataLen; lolo.i ++) {
			if((*(lolo.bp_1c ++) = *(lolo.bp_08->pData_cur ++)) == 0xf7)
				break;
		}
		lolo.dwDataLenAligned = lolo.dwDataLen + 1;
		//-- double word align --
		while(lolo.dwDataLenAligned % 4) {
			*(lolo.bp_1c ++) = 0;
			lolo.dwDataLenAligned ++;
		}
		//-- --
		*lolo.pEvent = (0x80 << 24) | (lolo.dwDataLenAligned & 0xffffff);
		bp08->f_444 += SIZEOF_MIDIEVENT + lolo.dwDataLenAligned;

		D_00DDE14C = lolo.bp_08->tkPosition;
		lolo.bp_08->tkPosition += C_00742B96(lolo.bp_08);//parse multibyte integer
		return 1;
	}
	//--     --
	//---------
	if(lolo.bEvent == 0xff) {//else 007437CB
		//------------------
		//-- meta message --
		//------------------
		lolo.bp_14[0] = lolo.bEvent;//i.e 0xff
		lolo.bp_14[1] = *(lolo.bp_08->pData_cur ++);
		lolo.dwDataLen = C_00742B96(lolo.bp_08);//parse multibyte integer
		lolo.bEvent = lolo.bp_14[1];
		switch(lolo.bEvent) {
			case 0x2f://"end of track"
				lolo.bp_08->endOfTrack = 1;
				lolo.bp_08->pData_cur += lolo.dwDataLen;
				return 0;
			case 0x51://"set tempo"
				D_00DDD6B4 = (lolo.bp_08->pData_cur[0] << 16) | (lolo.bp_08->pData_cur[1] << 8) | lolo.bp_08->pData_cur[2];
				lolo.midiEvent.dwEvent = D_00DDD6B4;
				lolo.midiEvent.dwEvent |= (0x01) << 24;
				lolo.dwByteCount = SIZEOF_MIDIEVENT;
				lolo.dwHasEvent = 1;
			break;
			case 0x06://marker
				strncpy(lolo.bp_7c, (const char *)lolo.bp_08->pData_cur, lolo.dwDataLen);
				lolo.bp_7c[lolo.dwDataLen] = 0;
				if(strncmp(lolo.bp_7c, "loopEnd", 7) == 0) {
					D_00DDE4EC = lolo.bp_08->tkPosition;
					C_0074399B(bp08);//after "loopEnd" encountered
					return 0;
				}
				if(strcmp(lolo.bp_7c, "loopStart") == 0) {
					D_00DDE4DC = 1;
					D_00DDE4E8 = lolo.bp_08->tkPosition;
					lolo.bp_08->pData_cur += lolo.dwDataLen;
					lolo.bp_08->tkPosition += C_00742B96(lolo.bp_08);//parse multibyte integer
					//-- backup track info --
					for(lolo.bp_80 = 0; lolo.bp_80 < midi_temp.dwTracks; lolo.bp_80 ++) {
						D_00DDE15C[lolo.bp_80] = D_00DDDA28[lolo.bp_80];//size 0x1c
					}
					//-- --
					return 0;
				}
			break;
			case 0x02://"copyright notice"
			break;
			//case 0x03://some string?
			//break;
			//case 0x21://?
			//break;
			//case 0x58://?
			//break;
			//case 0x59://?
			//break;
		}
		lolo.bp_08->pData_cur += lolo.dwDataLen;
		//goto 007438B3
	} else {
		//-------------------
		//-- other message --
		//-------------------
		lolo.bp_14[0] = lolo.bEvent;
		lolo.bp_08->bRunningStatus = lolo.bEvent;
		lolo.bEvent &= 0xf0;
		lolo.bp_14[1] = *(lolo.bp_08->pData_cur ++);
		lolo.bp_14[2] = 0;
		if(lolo.bEvent == 0xc0) {//else 00743848
			//-- "program change" --
			lolo.midiEvent.dwEvent = lolo.bp_14[0] | (lolo.bp_14[1] << 8) | (lolo.bp_14[2] << 16);
			lolo.dwByteCount = SIZEOF_MIDIEVENT;
			lolo.dwHasEvent = 1;
			//goto 007438B3
		} else if(lolo.bEvent == 0xd0) {
			//-- "chan pressure" --
			//goto 007438B3
		} else {
			lolo.bp_14[2] = *(lolo.bp_08->pData_cur ++);
			//-- --
			switch(lolo.bEvent) {
				case 0x00: break;//0x00 or whatever
				//case 0x80: //NOTEOFF
				//case 0x90: //NOTEON
				//...
				//case 0xB0: //CONTROLCHANGE
				//...
			}
			//-- --
			lolo.midiEvent.dwEvent = lolo.bp_14[0] | (lolo.bp_14[1] << 8) | (lolo.bp_14[2] << 16);
			lolo.dwByteCount = SIZEOF_MIDIEVENT;
			lolo.dwHasEvent = 1;
		}
	}
	//-- --
	if(lolo.dwHasEvent) {
		lolo.midiEvent.dwDeltaTime = lolo.bp_08->tkPosition - D_00DDE14C;
		lolo.midiEvent.dwStreamID = 0;
		memcpy(&(bp08->f_040[bp08->f_444]), &(lolo.midiEvent), lolo.dwByteCount);
		bp08->f_444 += lolo.dwByteCount;
		D_00DDE14C = lolo.bp_08->tkPosition;
	}
	//-- --
	lolo.bp_08->tkPosition += C_00742B96(lolo.bp_08);//parse multibyte integer

	return lolo.dwHasEvent;
}

//after "loopEnd" encountered
void C_0074399B(struct tMidiBuffer *bp08) {
	struct {
		int dwByteCount;//local_8
		MIDIEVENT midiEvent;//local_7
		int local_3;
		int i;//local_2
		struct tMidiTrackInfo *local_1;
	}lolo;

	lolo.local_3 = 0;
	lolo.local_1 = &(D_00DDDA28[D_00DDE154]);

	lolo.midiEvent.dwDeltaTime = D_00DDE4EC - D_00DDE14C;
	lolo.midiEvent.dwStreamID = 0;
	D_00DDE14C = D_00DDE4E8;
	//-- restore track info --
	for(lolo.i = 0; lolo.i < midi_temp.dwTracks; lolo.i ++) {
		D_00DDDA28[lolo.i] = D_00DDE15C[lolo.i];
	}
	//-- --
	lolo.dwByteCount = SIZEOF_MIDIEVENT;

	//-- macro? --
	lolo.midiEvent.dwEvent = 0xb0;//MIDI_CTRLCHANGE?
	lolo.midiEvent.dwEvent |= (0x7b << 8);
	lolo.midiEvent.dwEvent = lolo.midiEvent.dwEvent;//???
	//-- --
	memcpy(&(bp08->f_040[bp08->f_444]), &lolo.midiEvent, lolo.dwByteCount);
	bp08->f_444 += lolo.dwByteCount;

	lolo.midiEvent.dwDeltaTime = 0;
	for(lolo.i = 1; lolo.i < 0x10; lolo.i ++) {
		//-- macro? --
		lolo.midiEvent.dwEvent = 0xb0 + lolo.i;//MIDI_CTRLCHANGE?
		lolo.midiEvent.dwEvent |= (0x7b << 8);
		lolo.midiEvent.dwEvent = lolo.midiEvent.dwEvent;//???
		//-- --
		memcpy(&(bp08->f_040[bp08->f_444]), &lolo.midiEvent, lolo.dwByteCount);
		bp08->f_444 += lolo.dwByteCount;
	}
	//-- --
}

//midiStreamOpen's callback
void CALLBACK C_00743AEE(HMIDIOUT hmo, UINT wMsg, LPDWORD dwInstance, LPDWORD dwParam1, LPDWORD dwParam2) {
	struct tMidiBuffer *local_1;

	switch(wMsg) {
		case MM_MOM_OPEN:
		break;
		case MM_MOM_CLOSE:
			D_00DDE140 = 0;
			D_00DDFFAC = 0;
			D_00DDFF80 = 0;
		break;
		case MM_MOM_DONE:
			//%% midi_fix %%
			local_1 = &(D_00DDE500[D_00DDFFB0]);
			//%% %%
			midiOutUnprepareHeader(D_00DDFFAC, &(local_1->sHeader), sizeof(MIDIHDR));
			//-- --
			D_00DDFEB4 ++;
			//-- some patch? --
			if(D_00DDFFB4) {
				(++ D_00DDFFB0) %= 6;
				if(D_00DDFEB4 == 6) {
					D_00DDD6BC = 0;
					D_00DDE140 = 0;
				}
				break;
			}
			//-- --
			EnterCriticalSection(&D_00DDFF88);
			if(C_0074334A(local_1)) {//convert midi data to buffer?
				if(C_007429D0(local_1)) {//"midiStreamOut" midi buffer?
					D_00DDFEB4 --;
				} else {
					D_00DDE4F4 = 1;
					D_00DDFFB4 = 1;
					dx_dbg_puts("KABOOM!: MIDI is HOSED - unable to recover.\n");
					break;
				}
			}
			(++ D_00DDFFB0) %= 6;
			LeaveCriticalSection(&D_00DDFF88);
			//-- --
		break;
	}
}

//midi1:refresh "trans"
void C_00743C57() {
	struct {
		int dwNow;//local_3
		unsigned dwVolume;//local_2
		int local_1;
	}lolo;

	lolo.dwNow = timeGetTime();
	if(D_00DDFFC4 == 0 || D_00DDE4F4)
		return;
	if(D_00DDFFCC) {//else 00743DFC
		//-- compute new volume --
		lolo.local_1 = ((lolo.dwNow - D_00DDFEB0) * D_00DDFFD0) / 1000;
		if(lolo.local_1 == 0)
			lolo.local_1 = (D_00DDFFD0 > 0)?1:-1;
		D_00DDD788 += lolo.local_1;
		if(
			(lolo.local_1 < 0 && D_00DDD788 < D_00DDFFC8) ||
			(lolo.local_1 > 0 && D_00DDD788 > D_00DDFFC8)
		) D_00DDD788 = D_00DDFFC8;
		//-- set it --
		lolo.dwVolume = (D_00DDD788 * D_00DDD6B0) / 100;
		lolo.dwVolume = /*lolo.local_4*/D_00DDD6C0?D_00966B48[lolo.dwVolume]:(lolo.dwVolume * 0xffff) / 0x7f;
		lolo.dwVolume |= lolo.dwVolume << 16;
		C_00743E08(lolo.dwVolume);//midiSetVolume_safe
		//-- reached destination volume? --
		if(D_00DDD788 == D_00DDFFC8) {//else 00743DFC
			D_00DDFFCC = 0;
			//-- --
			if(D_00DDD78C) {
				C_00743F3D();//calls midiStreamStop
				C_00743FE1();//calls midiStreamClose
				D_00DDD78C = 0;
				D_00DDD788 = D_00DDFFC8 = 0x7F;
				return;
			}
			//-- --
			if(D_00DDFFD4) {
				C_00743F3D();//calls midiStreamStop
				C_00743FE1();//calls midiStreamClose
				if(D_00DDE4F0) {
					C_00742055(D_00DDE4F0, 0, 0);//"MIDI play"
					D_00DDE4F0 = 0;
				}
			}
			//-- --
			if(D_00DDFFC8 == 0)
				C_00742E2B();//"MIDI stop"
		}
	}
//00743DFC
	D_00DDFEB0 = lolo.dwNow;
}

//midiSetVolume_safe
int C_00743E08(int dwVolume/*bp08*/) {
	int local_1;

	local_1 = 0;
	if(D_00DDFFA4 == 0)
		return 0;
	//-- --
	EnterCriticalSection(&D_00DDFF88);
	if(D_00DDFFAC)
		local_1 = C_0074A071(midiOutSetVolume(D_00DDFFAC, dwVolume), __FF7FILE__, 0x640);
	LeaveCriticalSection(&D_00DDFF88);
	//-- --

	return local_1;
}

//calls midiStreamProperty[MIDIPROP_TEMPO]
int C_00743E6D(int bp08) {
	struct {
		int local_3;
		MIDIPROPTEMPO local_2;
	}lolo;

	lolo.local_3 = 0;
	lolo.local_2.cbStruct = sizeof(MIDIPROPTEMPO);
	lolo.local_2.dwTempo = bp08;
	//-- --
	EnterCriticalSection(&D_00DDFF88);
	if(D_00DDFFAC)
		lolo.local_3 = C_0074A071(midiStreamProperty((HMIDISTRM)D_00DDFFAC, (LPBYTE)&lolo.local_2, MIDIPROP_SET|MIDIPROP_TEMPO), __FF7FILE__, 0x650);
	LeaveCriticalSection(&D_00DDFF88);
	//-- --

	return lolo.local_3;
}

//calls midiStreamOpen
int C_00743ED9() {
	int local_1;

	local_1 = 0;
	//-- --
	EnterCriticalSection(&D_00DDFF88);
	if(C_0074A071(midiStreamOpen((LPHMIDISTRM)&D_00DDFFAC, (LPUINT)&D_00DDFFA8, 1, (DWORD)C_00743AEE, 0, CALLBACK_FUNCTION), __FF7FILE__, 0x65c))
		local_1 = 1;
	LeaveCriticalSection(&D_00DDFF88);
	//-- --

	return local_1;
}

void C_00744078(void);//wait for D_00DDD6BC to zeroed?
void C_00744060(void);//wait for D_00DDFF80 to zeroed?

//calls midiStreamStop
int C_00743F3D() {
	int local_2;

	local_2 = 0;
	C_00744078();//wait for D_00DDD6BC to zeroed?
	C_00744060();//wait for D_00DDFF80 to zeroed?
	int local_1 = D_00DDE140;
	if(local_1 == 0)
		return 0;
	//-- --
	EnterCriticalSection(&D_00DDFF88);
	if(D_00DDFFAC && D_00DDFEB4 < 6) {
		D_00DDFFB4 = 1;
		D_00DDD6BC = 1;
		local_2 = C_0074A071(midiStreamStop((HMIDISTRM)D_00DDFFAC), __FF7FILE__, 0x677);
		if(local_2 == 0)
			D_00DDD6BC = 0;
	}
	LeaveCriticalSection(&D_00DDFF88);
	//-- --
	C_00744078();//wait for D_00DDD6BC to zeroed?

	return local_2;
}

//calls midiStreamClose
int C_00743FE1() {
#if (_MSC_VER < 1500)
	int local_1;
#else
	int local_1 = 0;
#endif

	C_00744078();//wait for D_00DDD6BC to zeroed?
	C_00744060();//wait for D_00DDFF80 to zeroed?
	//-- --
	EnterCriticalSection(&D_00DDFF88);
	if(D_00DDFFAC) {
		D_00DDFFB4 = 1;
		D_00DDFF80 = 1;
		local_1 = C_0074A071(midiStreamClose((HMIDISTRM)D_00DDFFAC), __FF7FILE__, 0x68c);
		if(local_1 == 0)
			D_00DDFF80 = 0;
	}
	LeaveCriticalSection(&D_00DDFF88);
	//-- --
	C_00744060();//wait for D_00DDFF80 to zeroed?

	return local_1;
}

//wait for D_00DDFF80 to zeroed?
void C_00744060() {
	int local_1;

	while(local_1 = D_00DDFF80);//should make volatile?
}

//wait for D_00DDD6BC to zeroed?
void C_00744078() {
	int local_1;

	while(local_1 = D_00DDD6BC);
}

//get "volume control supported" flag
int C_00744090() {
	return D_00DDFFA4;
}

//send "GM system on" message?
void C_0074409A() {
	struct {
		HMIDIOUT local_17;
		MIDIHDR local_16;
	}lolo;

	if(C_0074A071(midiOutOpen(&lolo.local_17, D_00DDFFA8, 0, 0, 0), __FF7FILE__, 0x6ad)) {
		lolo.local_16.lpData = (char *)D_00966D48;//= "GM system on"
		lolo.local_16.dwBufferLength = 6;
		lolo.local_16.dwBytesRecorded = 0;
		lolo.local_16.dwUser = 0;
		lolo.local_16.dwFlags = 0;
		lolo.local_16.lpNext = 0;
		lolo.local_16.reserved = 0;
		C_0074A071(midiOutPrepareHeader(lolo.local_17, &lolo.local_16, sizeof(MIDIHDR)), __FF7FILE__, 0x6b7);
		C_0074A071(midiOutLongMsg(lolo.local_17, &lolo.local_16, sizeof(MIDIHDR)), __FF7FILE__, 0x6b8);
		C_0074A071(midiOutUnprepareHeader(lolo.local_17, &lolo.local_16, sizeof(MIDIHDR)), __FF7FILE__, 0x6b9);
		C_0074A071(midiOutClose(lolo.local_17), __FF7FILE__, 0x6ba);
		lolo.local_17 = 0;
	}
}

int C_007442C7(LPHMIDIOUT, LPMIDIHDR, char *, int);//calls midiStreamOut(2)

//midistream:set all channels volume to 0x7f
int C_00744193(LPHMIDIOUT bp08, LPMIDIHDR bp0c) {
	struct {
		int dwByteCount;//local_6
		MIDIEVENT midiEvent;//local_5
		int i;//local_1
	}lolo;

	lolo.dwByteCount = SIZEOF_MIDIEVENT;
	lolo.midiEvent.dwStreamID = 0;
	lolo.midiEvent.dwDeltaTime = 0;
	for(lolo.i = 0; lolo.i < 0x10; lolo.i ++) {
		//-- macro? --
		lolo.midiEvent.dwEvent = 0xb0 + lolo.i;//MIDI_CTRLCHANGE?
		lolo.midiEvent.dwEvent |= (0x0b) << 8;
		lolo.midiEvent.dwEvent |= (0x7f) << 16;
		lolo.midiEvent.dwEvent = lolo.midiEvent.dwEvent;//???
		//-- --
		memcpy(&(D_00DDFEC0[lolo.i * lolo.dwByteCount]), &lolo.midiEvent, lolo.dwByteCount);
	}//end for

	return C_007442C7(bp08, bp0c, D_00DDFEC0, sizeof(D_00DDFEC0));//calls midiStreamOut(2)
}

//midistream:set all channels pitch to center
int C_00744231(LPHMIDIOUT bp08, LPMIDIHDR bp0c) {
	struct {
		int dwByteCount;//local_6
		MIDIEVENT midiEvent;//local_5
		int i;//local_1
	}lolo;

	lolo.dwByteCount = SIZEOF_MIDIEVENT;
	lolo.midiEvent.dwStreamID = 0;
	lolo.midiEvent.dwDeltaTime = 0;
	for(lolo.i = 0; lolo.i < 0x10; lolo.i ++) {
		//-- macro? --
		lolo.midiEvent.dwEvent = 0xe0 + lolo.i;//PitchChange?
		lolo.midiEvent.dwEvent |= (0x40) << 16;
		lolo.midiEvent.dwEvent = lolo.midiEvent.dwEvent;//???
		//-- --
		memcpy(&(D_00DDD6C8[lolo.i * lolo.dwByteCount]), &lolo.midiEvent, lolo.dwByteCount);
	}//end for

	return C_007442C7(bp08, bp0c, D_00DDD6C8, sizeof(D_00DDD6C8));//calls midiStreamOut(2)
}

//calls midiStreamOut(2)
int C_007442C7(LPHMIDIOUT bp08, LPMIDIHDR bp0c, char *bp10, int bp14) {
	bp0c->lpData = bp10;
	bp0c->dwBufferLength = bp14;
	bp0c->dwBytesRecorded = bp14;
	bp0c->dwFlags = 0;
	bp0c->dwUser = 0;
	if(C_0074A071(midiOutPrepareHeader(*bp08, bp0c, sizeof(MIDIHDR)), __FF7FILE__, 0x6f0) == 0)
		return 0;
	if(C_0074A071(midiStreamOut((HMIDISTRM)*bp08, bp0c, sizeof(MIDIHDR)), __FF7FILE__, 0x6f6) == 0) {
		OutputDebugString("unpreparing header...\n");
		C_0074A071(midiOutUnprepareHeader(*bp08, bp0c, sizeof(MIDIHDR)), __FF7FILE__, 0x6f9);
		return 0;
	}

	return 1;
}

//calls midiOutUnprepareHeader
void C_00744389(int bp08) {
	int i;//local_1

	for(i = 0; i < bp08; i ++) {
#if (_MSC_VER < 1500)
		//why address?bug?
		C_0074A071(midiOutUnprepareHeader(&D_00DDFFAC, &(D_00DDE500[bp08].sHeader), sizeof(MIDIHDR)), __FF7FILE__, 0x705);
#else
		C_0074A071(midiOutUnprepareHeader(D_00DDFFAC, &(D_00DDE500[bp08].sHeader), sizeof(MIDIHDR)), __FF7FILE__, 0x705);
#endif
	}
	D_00DDFEB4 = 6;
}

//MIDI:get archive's name
const char *C_007443E7() {
	if(D_00DDFFC4 == 0)
		return 0;

	return D_00DDD89C;
}
