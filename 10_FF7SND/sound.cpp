/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\sound\\sound.cpp"

#include "../ff7.h"
////////////////////////////////////////
#include <mmreg.h>
#include <msacm.h>

extern void C_007499C9(struct t_sound_thread_10 *);//sound_thread:start?
extern void C_00749C0D(int);//sound_thread:wait thread?

extern /*0074A910*/void C_0074A910(int, LPWAVEFORMATEX, LPWAVEFORMATEX);//acm:init WAVEFORMATEX?
extern /*0074A992*/int ACM_STREAMSIZE_SRC2DEST(HACMSTREAM, int);
extern /*0074A9FE*/int ACM_STREAMOPEN(LPHACMSTREAM, LPWAVEFORMATEX, LPWAVEFORMATEX, int);
extern /*0074AAD8*/void ACM_PREPAREHEADER(HACMSTREAM, LPACMSTREAMHEADER, unsigned char *, int, unsigned char*, int);
extern /*0074AA76*/void ACM_STREAMCONVERT(HACMSTREAM, LPACMSTREAMHEADER, int);
extern /*0074AB3A*/void ACM_UNPREPAREHEADER(HACMSTREAM, LPACMSTREAMHEADER);
extern /*0074AB61*/void ACM_STREAMCLOSE(HACMSTREAM);
extern /*0074A9C8*/int ACM_STREAMSIZE_DEST2SRC(HACMSTREAM, int);

extern /*0074A606*/void DX_SND_RELEASE(LPDIRECTSOUNDBUFFER);
extern /*0074A36B*/int DX_SND_INIT(HWND, LPGUID);
extern /*0074A472*/LPDIRECTSOUNDBUFFER DX_SND_CREATEPRIMARYBUFFER(LPWAVEFORMATEX);
extern /*0074A3FE*/void DX_SND_CLEAN(void);
extern /*0074A606*/void DX_SND_RELEASE(LPDIRECTSOUNDBUFFER);
extern /*0074A872*/int DX_SND_SETVOLUME(LPDIRECTSOUNDBUFFER, int);
extern /*0074A800*/void DX_SND_STOP(LPDIRECTSOUNDBUFFER);
extern /*0074A82A*/int DX_SND_SETPAN(LPDIRECTSOUNDBUFFER, int);
extern /*0074A8B7*/int DX_SND_SETFREQUENCY(LPDIRECTSOUNDBUFFER, unsigned);
extern /*0074A72A*/void DX_SND_SETPOSITION(LPDIRECTSOUNDBUFFER, int);
extern /*0074A5B7*/LPDIRECTSOUNDBUFFER DX_SND_DUPLICATE(LPDIRECTSOUNDBUFFER);
extern /*0074A795*/int DX_SND_PLAY(LPDIRECTSOUNDBUFFER, int);
extern /*0074A758*/int DX_SND_GETPOSITION(LPDIRECTSOUNDBUFFER);
extern /*0074A540*/LPDIRECTSOUNDBUFFER DX_SND_CREATEBUFFER(int, LPWAVEFORMATEX);
extern /*0074A630*/int DX_SND_LOCK(LPDIRECTSOUNDBUFFER, int, void **, unsigned long *, void **, unsigned long *, int);
extern /*0074A6F0*/void DX_SND_UNLOCK(LPDIRECTSOUNDBUFFER, void *, unsigned long, void *, int);

extern int C_0040A4EC(LPGUID);//get registry ...\SOUND:"Sound_GUID"
extern int C_0040A49C(unsigned *);//get registry ...\SOUND:"Options"

extern int D_00DDE4F8;//from midi1.cpp?
////////////////////////////////////////
const char D_007B7E70[] = FF7_REG_PATH;
////////////////////////////////////////
//Volume data
int D_00967660[] = {
	//DSBVOLUME_MIN == -10000
	//DSBVOLUME_MAX == 0
	-10000, -9205, -9800, -8559, -8250, -7958, -7650, -7398,
	-7100, -6878, -6600, -6393, -6150, -5942, -5750, -5523,
	-5300, -5132, -4950, -4769, -4431, -4250, -4116, -3975,
	-3824, -3700, -3551, -3425, -3298, -3150, -3062, -2950,
	-2842, -2750, -2638, -2550, -2448, -2271, -2190, -2106,
	-1975, -1953, -1880, -1810, -1740, -1678, -1610, -1554,
	-1490, -1439, -1380, -1333, -1280, -1233, -1190, -1140,
	-1100, -1060, -1030, -1000, -970, -940, -910, -890,
	-870, -850, -830, -797, -765, -735, -705, -677,
	-649, -623, -597, -573, -549, -526, -504, -482,
	-462, -442, -423, -404, -386, -369, -353, -337,
	-321, -306, -292, -278, -265, -252, -239, -227,
	-216, -205, -194, -183, -173, -164, -154, -145,
	-137, -128, -120, -112, -105, -98, -91, -84,
	-77, -71, -65, -59, -53, -48, -43, -38,
	-33, -28, -24, -19, -15, -11, -7, 0
};
//PAN data
int D_00967860[] = {
	//DSBPAN_LEFT == -10000
	//DSBPAN_CENTER == 0
	//DSBPAN_RIGHT == 10000
	-10000, -9205, -8559, -7958, -7398, -6878, -6393, -5942,
	-5523, -5132, -4769, -4431, -4116, -3824, -3551, -3298,
	-3062, -2842, -2638, -2448, -2271, -2106, -1953, -1810,
	-1678, -1554, -1439, -1333, -1233, -1140, -1054, -974,
	-900, -830, -765, -705, -649, -597, -549, -504,
	-462, -423, -386, -353, -321, -292, -265, -239,
	-216, -194, -173, -154, -137, -120, -105, -91,
	-77, -65, -53, -43, -33, -24, -15, -7,
	0, 15, 24, 33, 43, 53, 65, 77,
	91, 105, 120, 137, 154, 173, 194, 216,
	239, 265, 292, 321, 353, 386, 423, 462,
	504, 549, 597, 649, 705, 765, 830, 900,
	974, 1054, 1140, 1233, 1333, 1439, 1554, 1678,
	1810, 1953, 2106, 2271, 2448, 2638, 2842, 3062,
	3298, 3551, 3824, 4116, 4431, 4769, 5132, 5523,
	5942, 6393, 6878, 7398, 7958, 8559, 9205, 10000
};
//static sounds indexes
int D_00967A60[0x11] = {
	0x001,
	0x002,
	0x003,
	0x004,
	0x029,
	0x02B,
	0x02C,
	0x02D,
	0x0D0,
	0x107,
	0x108,
	0x180,
	0x1BF,
	0x1C3,
	0x1E1,
	0x1D3,
	0x1E3
};
////////////////////////////////////////
struct tTransitionInfo {//size 0x14
	/*00*/int bTrans;
	/*04*/int cur;
	/*08*/int dst;
	/*0c*/int delta;
	/*10*/int step;
};

struct tSoundInfo {//size 0x1c
	/*00*/unsigned cbLength;
	/*04*/int dwOffset;//in "audio.dat"?
	/*08*/unsigned char bLooping; char __09[3];
	/*0c*/int dwLoopStart_1;
	/*10*/int dwLoopStart_2;
	/*14*/int dwLoopEnd;
	//-- --
	/*18*/LPWAVEFORMATEX lpWaveFormatEx;
};

struct tChannel {//size 0x54
	/*00*/struct tTransitionInfo vol;
	/*14*/struct tTransitionInfo pan;
	/*28*/struct tTransitionInfo frq;
	/*3c*/int nSamplesPerSec;
	/*40*/int nSoundId;
	/*44*/LPDIRECTSOUNDBUFFER pDSBuffer_main;
	/*48*/LPDIRECTSOUNDBUFFER pDSBuffer_loop;
	/*4c*/int f_4c;//loop related flag?
	/*50*/int nBackupSoundId;//(for battle only)?
};

struct tStream {//size 0xb8
	/*00*/LPDIRECTSOUNDBUFFER pDSBuffer;
	/*04*/struct tSoundInfo *f_04;
	/*08*/int dwSourceType;//0:audio.dat/1:*.wav
	/*0c*/int dwBufferBytes;
	/*10*/int f_10;//source dest buffer size?
	/*14*/int dwIsPlaying;
	/*18*/int f_18;
	/*1c*/int f_1c;
	/*20*/int f_20;
	/*24*/int f_24;
	/*28*/int dwWriteCursor;
	/*2c*/int f_2c;
	/*30*/int f_30;
	/*34*/int f_34;
	/*38*/unsigned char *f_38;//stream source buffer?
	/*3c*/int f_3c;//stream source size?
	/*40*/unsigned char *pWAVData;
	/*44*/HACMSTREAM hACM;
	/*48*/ACMSTREAMHEADER acmStreamHeader;
	/*9c*/int f_9c;
	/*a0*/int f_a0;
	/*a4*/char __a4[4];
	/*a8*/int dwFilePos;
	/*ac*/int f_ac;
	/*b0*/int dwReadCursor;
	/*b4*/int f_b4;
};

#define NUM_SOUNDS 0x2ee
#define NUM_SONGS 0x62
#define NUM_CHANNELS 5

struct t_sound_6448 {//size 0x6448
	/*0000*/int dwInitialized;//00DE0120
	/*0004*/LPDIRECTSOUNDBUFFER pDSPrimary;//00DE0124
	/*0008*/LPDIRECTSOUNDBUFFER aDSBuffers[NUM_SOUNDS];//00DE0128
	/*0bc0*/struct tChannel aChannels[NUM_CHANNELS];//00DE0CE0
	/*0d64*/struct tSoundInfo aSoundInfos[NUM_SOUNDS];//00DE0E84

	/*5f6c*/char *f_5f6c[NUM_SONGS];//song's names?//00DE608C

	/*60f4*/char f_60f4[0x80];//size ok?//00DE6214
	/*6174*/char __6174[0x24];//00DE6294
	/*6198*/int nSongId;//00de62b8
	/*619c*/struct tSoundInfo f_619c;//00de62bc
	/*61b8*/struct tStream f_61b8;//"wav" music?//00DE62D8

	/*6270*/int f_6270;//some index//00DE6390
	/*6274*/struct tStream f_6274;//== sound_1?//00DE6394

	/*632c*/struct t_file_18 *f_632c;//audio.dat//00DE644C
	/*6330*/struct t_file_18 *f_6330;//*.wav?//00DE6450
	/*6334*/int dwDoTransition;//00DE6454
	/*6338*/char f_6338[128];//sound path//00DE6458
	/*63b8*/char f_63b8[128];//music path//00DE64D8
	/*6438*/int dwVolumeMusic;//00DE6558
	/*643c*/int dwSFXVolume;//00DE655C
	/*6440*/unsigned dwOptions;//(from registry)//00DE6560
	/*6444*/int dwPanReverse;//00DE6564
};
////////////////////////////////////////
int D_00DDFFD8;//timeEvent handler
LONG D_00DDFFDC;//for time event(2)
int D_00DDFFE0;//timeEvent related flag
int D_00DDFFE4;//"wave_music" flag
int D_00DDFFE8;//step for music transition
int D_00DDFFEC;//sound_id after trans?
struct t_sound_thread_10 D_00DDFFF0;
int D_00DE0000;//a flag
//00DE0004
CRITICAL_SECTION D_00DE0008;//for time event(1)//D_00DE0120.f_6274//size 0x18?
struct t_sound_thread_10 D_00DE0020[0x10];
struct t_sound_6448 D_00DE0120;
CRITICAL_SECTION D_00DE6568;//for time event(2)//D_00DE0120.f_61b8//size 0x18?
struct tTransitionInfo D_00DE6580;//for D_00DE0120.f_61b8
int D_00DE6594;//a flag
CRITICAL_SECTION D_00DE6598;//for lolo.pChannel->pDSBuffer_loop//size 0x18?
int D_00DE65B0;//time event id
LONG D_00DE65B4;//for time event(1)
int D_00DE65B8;//flag "time event"
int D_00DE65BC;//trans last ticks
////////////////////////////////////////
void C_0074496D(void);//read "music.idx"
int C_00746139(void);//parse audio.fmt/open audio.dat
void C_00748447(int, unsigned char, int);//init/reset channel?
void C_00749512(void);//registry:wave_music ENABLED/DISABLED?

//sound:init?
int C_00744400(const char *bp08, const char *bp0c, HWND hWnd/*bp10*/) {
	struct {
		unsigned local_12;
		GUID guid;//local_11
		LPGUID lpGuid;//local_7
		int i;//local_6
		WAVEFORMATEX wfe;//local_5
	}lolo;

	dx_dbg_puts("initializing sound...\n");
	D_00DDE4F8 = 0;
	if(D_00DE0120.dwInitialized) {
		dx_dbg_puts("...Again!!!\n");
		return 1;
	}
	memset(&D_00DE0120, 0, sizeof(struct t_sound_6448));
	memset(&D_00DDFFF0, 0, sizeof(struct t_sound_thread_10));
	//-- set sound path --
	if(bp08)
		strcpy(D_00DE0120.f_6338, bp08);
	else
		D_00DE0120.f_6338[0] = 0;
	//-- set music path --
	if(bp0c)
		strcpy(D_00DE0120.f_63b8, bp0c);
	else
		D_00DE0120.f_63b8[0] = 0;
	//-- --
	C_0074496D();//read "music.idx"
	//-- --
	lolo.lpGuid = 0;
	if(C_0040A4EC(&lolo.guid))//get registry ...\SOUND:"Sound_GUID"
		lolo.lpGuid = &lolo.guid;
	//-- --
	if(C_0040A49C(&D_00DE0120.dwOptions))//get registry ...\SOUND:"Options"
		D_00DE0120.dwPanReverse = (D_00DE0120.dwOptions & 1)?-1:1;
	//-- --
	if(DX_SND_INIT(hWnd, lolo.lpGuid) == 0)
		return 0;
	//-- --
	dx_dbg_puts("creating dsound primary buffer\n");
	lolo.wfe.wFormatTag = WAVE_FORMAT_PCM;
	lolo.wfe.nChannels = 2;
	lolo.wfe.nSamplesPerSec = 44100;
	lolo.wfe.nAvgBytesPerSec = 44100 * 2 * 2;
	lolo.wfe.nBlockAlign = 4;
	lolo.wfe.wBitsPerSample = 16;
	lolo.wfe.cbSize = 0;
	D_00DE0120.pDSPrimary = DX_SND_CREATEPRIMARYBUFFER(&lolo.wfe);
	if(D_00DE0120.pDSPrimary == 0) {
		DX_SND_CLEAN();
		return 0;
	}
#if (_MSC_VER < 1500)
	//
#else
	//
	DX_SND_SETVOLUME(D_00DE0120.pDSPrimary, DSBVOLUME_MAX);
#endif
	//-- --
	dx_dbg_puts("reading audio file\n");
	if(C_00746139()) {//parse audio.fmt/open audio.dat
		D_00DE0120.dwInitialized = 1;
		//-- load static sounds --
		dx_dbg_puts("loading static sounds\n");
		for(lolo.local_12 = 0; lolo.local_12 < 0x11; lolo.local_12 ++)
			sound_load(D_00967A60[lolo.local_12], 0);
		//-- --
	} else {
		if(D_00DE0120.pDSPrimary) {
			DX_SND_RELEASE(D_00DE0120.pDSPrimary);
			D_00DE0120.pDSPrimary = 0;
		}
		DX_SND_CLEAN();
		return 0;
	}
	D_00DE0120.dwDoTransition = 0;
	D_00DE6580.cur = D_00DE6580.dst = 0x7f;
	D_00DE6580.bTrans = 0;
	C_00744B13();//sound:refresh trans?

	for(lolo.i = 1; lolo.i <= NUM_CHANNELS; lolo.i ++)
		C_00748447(lolo.i, 0x40, D_00DE0120.aSoundInfos[1].lpWaveFormatEx->nSamplesPerSec);//init/reset channel?

	InitializeCriticalSection(&D_00DE0008);
	InitializeCriticalSection(&D_00DE6568);
	InitializeCriticalSection(&D_00DE6598);

	D_00DE0120.dwSFXVolume = 100;
	D_00DE0120.dwVolumeMusic = 100;
	D_00DE0000 = 0;
	dx_dbg_puts("sound initialized\n");
	C_00749512();//registry:wave_music ENABLED/DISABLED?

	return D_00DE0120.dwInitialized;
}

void C_00746451(void);//kill time event(1)
void C_00746540(void);//kill time event(2)
void C_00746D3D(struct tStream *);//relase "struct tStream" obj?

//sound:clean?
void C_007446D7() {
	struct {
		int i;//local_34
		char local_33[128];
		struct tChannel *pChannel;//local_1
	}lolo;

	if(D_00DE0120.dwInitialized) {
		C_00746451();//kill time event(1)
		C_00746540();//kill time event(2)
		//-- release static sounds --
		for(lolo.i = 0; (unsigned)lolo.i < 0x11; lolo.i ++)
			sound_unload(D_00967A60[lolo.i], 0xf);
		//-- release channels --
		for(lolo.i = 0; lolo.i < NUM_CHANNELS; lolo.i ++) {
			lolo.pChannel = &(D_00DE0120.aChannels[lolo.i]);
			if(lolo.pChannel->pDSBuffer_main) {
				DX_SND_RELEASE(lolo.pChannel->pDSBuffer_main);
				lolo.pChannel->pDSBuffer_main = 0;
			}
			if(lolo.pChannel->pDSBuffer_loop) {
				DX_SND_RELEASE(lolo.pChannel->pDSBuffer_loop);
				lolo.pChannel->pDSBuffer_loop = 0;
			}
		}//end for
		//-- --
		for(lolo.i = 0; lolo.i < NUM_SOUNDS; lolo.i ++) {
			if(D_00DE0120.aSoundInfos[lolo.i].lpWaveFormatEx)
				mem_free(D_00DE0120.aSoundInfos[lolo.i].lpWaveFormatEx, __FF7FILE__, 0x136);

			if(D_00DE0120.aDSBuffers[lolo.i]) {
				sprintf(lolo.local_33, "SOUND NOT UNLOADED: %d\n", lolo.i + 1);
				OutputDebugString(lolo.local_33);

				DX_SND_RELEASE(D_00DE0120.aDSBuffers[lolo.i]);
				D_00DE0120.aDSBuffers[lolo.i] = 0;
			}
		}//end for
		//-- release songs'names --
		for(lolo.i = 0; lolo.i < NUM_SONGS; lolo.i ++) {
			if(D_00DE0120.f_5f6c[lolo.i])
				mem_free(D_00DE0120.f_5f6c[lolo.i], __FF7FILE__, 0x143);
		}//end for
		//-- --
		if(D_00DE0120.f_619c.lpWaveFormatEx)
			mem_free(D_00DE0120.f_619c.lpWaveFormatEx, __FF7FILE__, 0x147);
		C_00746D3D(&D_00DE0120.f_6274);//relase "struct tStream" obj?
		C_00746D3D(&D_00DE0120.f_61b8);//relase "struct tStream" obj?

		if(D_00DE0120.pDSPrimary) {
			DX_SND_RELEASE(D_00DE0120.pDSPrimary);
			D_00DE0120.pDSPrimary = 0;
		}

		file_close(D_00DE0120.f_632c);

		DX_SND_CLEAN();

		DeleteCriticalSection(&D_00DE0008);
		DeleteCriticalSection(&D_00DE6568);
		DeleteCriticalSection(&D_00DE6598);

		D_00DE0120.dwInitialized = 0;
	}
}

//read "music.idx"
void C_0074496D() {
	struct {
		char local_40[128];
		struct t_file_18 *local_8;
		int dwLen;//local_7
		int i;//local_6
		char local_5[20];
	}lolo;

	lolo.i = 0;
	lolo.dwLen = 0;
	if(D_00DE0120.f_63b8) {//???nonsense
		strcpy(lolo.local_40, D_00DE0120.f_63b8);
		strcat(lolo.local_40, "\\music.idx");
	} else {
		strcpy(lolo.local_40, "music.idx");
	}
	lolo.local_8 = file_open(1/*READ TEXT*/, lolo.local_40);
	if(lolo.local_8) {
		for(lolo.i = 0; lolo.i < NUM_SONGS; lolo.i ++) {
			lolo.dwLen = 0;
			do {
				if(file_read2(1, &(lolo.local_5[lolo.dwLen ++]), lolo.local_8) == 0)
					break;
			} while(lolo.local_5[lolo.dwLen - 1] != '\n');
			lolo.local_5[lolo.dwLen - 1] = 0;

			D_00DE0120.f_5f6c[lolo.i] = (char *)mem_malloc(strlen(lolo.local_5) + 1, __FF7FILE__, 0x181);
			if(D_00DE0120.f_5f6c[lolo.i])
				strcpy(D_00DE0120.f_5f6c[lolo.i], lolo.local_5);
		}//end for
	}
	file_close(lolo.local_8);
}

int C_007483FA(int, int);//compute frequency?

//sound:refresh trans?
void C_00744B13() {
	struct {
		int local_9;
		int local_8;
		int i;//local_7
		struct tChannel *pChannel;//local_6
		int local_5;
		int local_4;
		int dwNowTick;//local_3
		int dwVolume;//local_2
		int local_1;
	}lolo;

	C_00743C57();//midi1:refresh "trans"
	if(D_00DE0120.dwInitialized == 0)
		return;
	lolo.dwNowTick = GetTickCount();
	if(D_00DE0120.dwDoTransition) {//else 00745153
		D_00DE0120.dwDoTransition = 0;
		//-- volume transition --
		if(D_00DE6580.cur != D_00DE6580.dst) {//else 00744C9A
			if(D_00DE6580.bTrans) {//else 00744C90
				D_00DE6580.step += lolo.dwNowTick - D_00DE65BC;
				lolo.local_4 = (D_00DE6580.step * D_00DE6580.delta) / 1000;
				if(lolo.local_4)
					D_00DE6580.step = 0;
				D_00DE6580.cur += lolo.local_4;
				if(
					(lolo.local_4 < 0 && D_00DE6580.cur < D_00DE6580.dst) ||
					(lolo.local_4 > 0 && D_00DE6580.cur > D_00DE6580.dst)
				) D_00DE6580.cur = D_00DE6580.dst;
				if(D_00DE6580.cur == D_00DE6580.dst) {//else 00744C33
					D_00DE6580.bTrans = 0;
					if(D_00DE6594)
						C_007478BD(D_00DDFFEC, 0);//sound:play "wav" music?
					if(D_00DE0000) {//else 00744C33
						C_00747AED();//sound:stop "wav" music?
						C_00748669(0x7f);//sound:"set music volume"
					}
				}
//00744C33
				//-- --
				lolo.local_8 = (D_00DE0120.dwVolumeMusic * D_00DE6580.cur) / 100; lolo.local_8 = lolo.local_8;//???because of macro?
				lolo.dwVolume = D_00967660[lolo.local_8];
				EnterCriticalSection(&D_00DE6568);
				if(D_00DE0120.f_61b8.pDSBuffer)
					DX_SND_SETVOLUME(D_00DE0120.f_61b8.pDSBuffer, lolo.dwVolume);
				LeaveCriticalSection(&D_00DE6568);
				//-- --
				//goto 00744C9A
			} else {
				D_00DE6580.bTrans = 1;
			}
		}
		//-------------------------
		//-- channels transition --
		//-------------------------
		for(lolo.i = 0; lolo.i < NUM_CHANNELS; lolo.i ++) {
			lolo.pChannel = &(D_00DE0120.aChannels[lolo.i]);
			//-- volume transition --
			if(lolo.pChannel->vol.cur != lolo.pChannel->vol.dst) {//else 00744EAC
				if(lolo.pChannel->vol.bTrans) {//else 00744EA3
					lolo.pChannel->vol.step += lolo.dwNowTick - D_00DE65BC;
					lolo.local_4 = (lolo.pChannel->vol.step * lolo.pChannel->vol.delta) / 1000;
					if(lolo.local_4)
						lolo.pChannel->vol.step = 0;
					lolo.pChannel->vol.cur += lolo.local_4;
					if(
						(lolo.local_4 < 0 && lolo.pChannel->vol.cur < lolo.pChannel->vol.dst) ||
						(lolo.local_4 > 0 && lolo.pChannel->vol.cur > lolo.pChannel->vol.dst)
					) lolo.pChannel->vol.cur = lolo.pChannel->vol.dst;
					if(lolo.pChannel->vol.cur == lolo.pChannel->vol.dst) {//else 00744DEA
						lolo.pChannel->vol.bTrans = 0;
						if(lolo.pChannel->vol.cur == 0) {//else 00744DEA
							//-- --
							if(lolo.pChannel->pDSBuffer_main) {
#if (_MSC_VER < 1500)
	//
#else
	lolo.dwVolume = 0;
#endif
								DX_SND_STOP(lolo.pChannel->pDSBuffer_main);
								DX_SND_SETVOLUME(lolo.pChannel->pDSBuffer_main, lolo.dwVolume);
							}
							//-- --
							if(lolo.pChannel->pDSBuffer_loop) {//else 00744DEA
								EnterCriticalSection(&D_00DE6598);
								lolo.pChannel->f_4c = 0;
								DX_SND_STOP(lolo.pChannel->pDSBuffer_loop);
								LeaveCriticalSection(&D_00DE6598);
							}
							//-- --
						}
					}
//00744DEA
					lolo.local_9 = (D_00DE0120.dwSFXVolume * lolo.pChannel->vol.cur) / 100;
					lolo.dwVolume = D_00967660[lolo.local_9];
					if(lolo.pChannel->pDSBuffer_main)
						DX_SND_SETVOLUME(lolo.pChannel->pDSBuffer_main, lolo.dwVolume);
					//-- --
					if(lolo.pChannel->pDSBuffer_loop) {
						EnterCriticalSection(&D_00DE6598);
						lolo.pChannel->f_4c = 0;
						DX_SND_SETVOLUME(lolo.pChannel->pDSBuffer_loop, lolo.dwVolume);
						LeaveCriticalSection(&D_00DE6598);
					}
					//-- --
					if(lolo.i == 0) {
						EnterCriticalSection(&D_00DE0008);
						if(D_00DE0120.f_6274.pDSBuffer)
							DX_SND_SETVOLUME(D_00DE0120.f_6274.pDSBuffer, lolo.dwVolume);
						LeaveCriticalSection(&D_00DE0008);
					}
					//-- --
					//goto 00744EAC
				} else {
					lolo.pChannel->vol.bTrans = 1;
				}
			}//end for
//00744EAC
			//-- pan transition --
			if(lolo.pChannel->pan.cur != lolo.pChannel->pan.dst) {//else 00744FDB
				if(lolo.pChannel->pan.bTrans) {//else 00744FD1
					lolo.pChannel->pan.step += lolo.dwNowTick - D_00DE65BC;
					lolo.local_4 = (lolo.pChannel->pan.step * lolo.pChannel->pan.delta) / 1000;
					if(lolo.local_4)
						lolo.pChannel->pan.step = 0;
					lolo.pChannel->pan.cur += lolo.local_4;
					if(
						(lolo.local_4 < 0 && lolo.pChannel->pan.cur < lolo.pChannel->pan.dst) ||
						(lolo.local_4 > 0 && lolo.pChannel->pan.cur > lolo.pChannel->pan.dst)
					) lolo.pChannel->pan.cur = lolo.pChannel->pan.dst;
					if(lolo.pChannel->pan.cur == lolo.pChannel->pan.dst)
						lolo.pChannel->pan.bTrans = 0;
					lolo.local_1 = D_00967860[lolo.pChannel->pan.cur] * D_00DE0120.dwPanReverse;
					if(lolo.pChannel->pDSBuffer_main)
						DX_SND_SETPAN(lolo.pChannel->pDSBuffer_main, lolo.local_1);
					//-- --
					if(lolo.i == 0) {
						EnterCriticalSection(&D_00DE0008);
						if(D_00DE0120.f_6274.pDSBuffer)
							DX_SND_SETPAN(D_00DE0120.f_6274.pDSBuffer, lolo.local_1);
						LeaveCriticalSection(&D_00DE0008);
					}
					//-- --
					//goto 00744FDB
				} else {
					lolo.pChannel->pan.bTrans = 1;
				}
			}
//00744FDB
			//-- frequence transition--
			if(lolo.pChannel->frq.cur != lolo.pChannel->frq.dst) {//else 0074510D
				if(lolo.pChannel->frq.bTrans) {//else 00745103
					lolo.pChannel->frq.step += lolo.dwNowTick - D_00DE65BC;
					lolo.local_4 = (lolo.pChannel->frq.step * lolo.pChannel->frq.delta) / 1000;
					if(lolo.local_4)
						lolo.pChannel->frq.step = 0;
					lolo.pChannel->frq.cur += lolo.local_4;
					if(
						(lolo.local_4 < 0 && lolo.pChannel->frq.cur < lolo.pChannel->frq.dst) ||
						(lolo.local_4 > 0 && lolo.pChannel->frq.cur > lolo.pChannel->frq.dst)
					) lolo.pChannel->frq.cur = lolo.pChannel->frq.dst;
					if(lolo.pChannel->frq.cur == lolo.pChannel->frq.dst)
						lolo.pChannel->frq.bTrans = 0;
					lolo.local_5 = C_007483FA(lolo.pChannel->frq.cur, lolo.pChannel->nSamplesPerSec);//compute frequency?
					if(lolo.pChannel->pDSBuffer_main)
						DX_SND_SETFREQUENCY(lolo.pChannel->pDSBuffer_main, lolo.local_5);
					//-- --
					if(lolo.i == 0) {
						EnterCriticalSection(&D_00DE0008);
						if(D_00DE0120.f_6274.pDSBuffer)
							DX_SND_SETFREQUENCY(D_00DE0120.f_6274.pDSBuffer, lolo.local_5);
						LeaveCriticalSection(&D_00DE0008);
					}
					//-- --
					//goto 0074510D
				} else {
					lolo.pChannel->frq.bTrans = 1;
				}
			}
//0074510D
			//-- transitions over? --
			if(
				lolo.pChannel->vol.cur != lolo.pChannel->vol.dst ||
				lolo.pChannel->pan.cur != lolo.pChannel->pan.dst ||
				lolo.pChannel->frq.cur != lolo.pChannel->frq.dst ||
				D_00DE6580.cur != D_00DE6580.dst
			) {
				D_00DE0120.dwDoTransition = 1;
			}
			//-- --
		}//end for
	}
	D_00DE65BC = lolo.dwNowTick;
}

void C_00749656(struct tSoundInfo *, struct tChannel *);
void CALLBACK C_00749754(UINT uTimerID, UINT uMsg, DWORD dwUser, DWORD dw1, DWORD dw2);//"loop callback"

//sound:play SFX
void C_00745160(unsigned char dwPan/*bp08*/, int nSoundId/*bp0c*/, int nChannelId/*bp10*/) {
	struct {
		int local_8;
		int dwVolume;//local_7
		struct tSoundInfo *local_6;
		int local_5;
		int local_4;
		DWORD dwStatus;//local_3
		int local_2;
		struct tChannel *pChannel;//local_1
	}lolo;

	if(D_00DE0120.dwInitialized == 0)
		return;
	C_00749C0D(0xf);//sound_thread:wait thread?
	lolo.pChannel = &(D_00DE0120.aChannels[nChannelId - 1]);
	if(D_00DE0120.aSoundInfos[nSoundId - 1].cbLength > 0x20000 && D_00DE0120.aSoundInfos[nSoundId - 1].bLooping == 0)
		C_00745606(dwPan, nSoundId, 0, 0, 0);//sound:...
	//-- 0 means, stop/reset this channel? --
	if(nSoundId == 0) {//else 00745295
		//-- --
		if(lolo.pChannel->pDSBuffer_main) {
			DX_SND_STOP(lolo.pChannel->pDSBuffer_main);
			DX_SND_SETPOSITION(lolo.pChannel->pDSBuffer_main, 0);
		}
		//-- --
		if(lolo.pChannel->pDSBuffer_loop) {
			EnterCriticalSection(&D_00DE6598);
			lolo.pChannel->f_4c = 0;
			DX_SND_STOP(lolo.pChannel->pDSBuffer_loop);
			DX_SND_SETPOSITION(lolo.pChannel->pDSBuffer_loop, 0);
			LeaveCriticalSection(&D_00DE6598);
		}
		//-- --
		EnterCriticalSection(&D_00DE0008);
		if(D_00DE0120.f_6274.pDSBuffer) {
			C_00746451();//kill time event(1)
			C_00746D3D(&D_00DE0120.f_6274);//relase "struct tStream" obj?
		}
		LeaveCriticalSection(&D_00DE0008);
		//-- --
		lolo.pChannel->vol.cur = lolo.pChannel->vol.dst = 0x7f;
		//goto 00745602
		return;
	}
	//-- --
	lolo.local_2 = nSoundId - 1;
	if(lolo.local_2 < 0 || lolo.local_2 > NUM_SOUNDS)
		return;
	if(D_00DE0120.aSoundInfos[lolo.local_2].cbLength == 0)
		return;
	if(lolo.pChannel->nSoundId == nSoundId && lolo.pChannel->pDSBuffer_main) {//else 0074537D
		if(D_00DE0120.aSoundInfos[lolo.local_2].bLooping) {//else 00745358
			lolo.pChannel->pDSBuffer_main->GetStatus(&lolo.dwStatus);
			if(lolo.dwStatus & DSBSTATUS_PLAYING)
				return;
			if(lolo.pChannel->pDSBuffer_loop) {
				lolo.pChannel->pDSBuffer_loop->GetStatus(&lolo.dwStatus);
				if(lolo.dwStatus & DSBSTATUS_PLAYING)
					return;
				DX_SND_SETPOSITION(lolo.pChannel->pDSBuffer_loop, 0);
			}
		}
		DX_SND_STOP(lolo.pChannel->pDSBuffer_main);
		DX_SND_SETPOSITION(lolo.pChannel->pDSBuffer_main, 0);
		//goto 00745466
	} else {
		if(lolo.pChannel->pDSBuffer_main) {
			DX_SND_RELEASE(lolo.pChannel->pDSBuffer_main);
			lolo.pChannel->pDSBuffer_main = 0;
		}
		if(lolo.pChannel->pDSBuffer_loop) {
			DX_SND_RELEASE(lolo.pChannel->pDSBuffer_loop);
			lolo.pChannel->pDSBuffer_loop = 0;
		}
		if(D_00DE0120.aDSBuffers[lolo.local_2]) {
			lolo.pChannel->pDSBuffer_main = DX_SND_DUPLICATE(D_00DE0120.aDSBuffers[lolo.local_2]);
			//goto 0074545D
		} else {
			//-- --
			EnterCriticalSection(&D_00DE0008);
			lolo.local_4 = (D_00DE0120.f_6274.pDSBuffer != 0);
			LeaveCriticalSection(&D_00DE0008);
			if(lolo.local_4)
				return;
			//-- --
			lolo.local_5 = timeGetTime();
			sound_load(nSoundId, &(lolo.pChannel->pDSBuffer_main));
			if(D_00DE0120.aSoundInfos[lolo.local_2].dwLoopStart_2)
				C_00749656(&(D_00DE0120.aSoundInfos[lolo.local_2]), lolo.pChannel);
			//-- --
		}
		lolo.pChannel->nSoundId = nSoundId;
	}
//00745466
	//-- --
	if(lolo.pChannel->pDSBuffer_main) {
		lolo.pChannel->nSamplesPerSec = D_00DE0120.aSoundInfos[lolo.local_2].lpWaveFormatEx->nSamplesPerSec;
		C_00747F99(dwPan, nChannelId);//sound:PAN
		lolo.dwVolume = (D_00DE0120.dwSFXVolume * D_00DE0120.aChannels[nChannelId - 1].vol.cur) / 100;
		DX_SND_SETVOLUME(lolo.pChannel->pDSBuffer_main, D_00967660[lolo.dwVolume]);
		DX_SND_SETFREQUENCY(lolo.pChannel->pDSBuffer_main, C_007483FA(D_00DE0120.aChannels[nChannelId - 1].frq.cur, lolo.pChannel->nSamplesPerSec));//compute frequency?
		lolo.local_6 = &(D_00DE0120.aSoundInfos[lolo.local_2]);
		if(lolo.local_6->dwLoopStart_2 && lolo.pChannel->pDSBuffer_loop) {//else 007455E4
			DX_SND_PLAY(lolo.pChannel->pDSBuffer_main, 0);
			lolo.local_8 = lolo.local_6->dwLoopStart_2 * 8;
			lolo.local_8 /= (lolo.local_6->lpWaveFormatEx->nSamplesPerSec * 0x10) / 1000;
			DX_SND_SETVOLUME(lolo.pChannel->pDSBuffer_loop, D_00967660[lolo.dwVolume]);
			DX_SND_SETFREQUENCY(lolo.pChannel->pDSBuffer_loop, C_007483FA(D_00DE0120.aChannels[nChannelId - 1].frq.cur, lolo.pChannel->nSamplesPerSec));//compute frequency?
			lolo.pChannel->f_4c = 1;
			if(timeSetEvent(lolo.local_8, 5, C_00749754, (DWORD)lolo.pChannel, TIME_ONESHOT) == 0)
				dx_dbg_puts("ERROR: could not create loop callback\n");
		} else {
			DX_SND_PLAY(lolo.pChannel->pDSBuffer_main, D_00DE0120.aSoundInfos[lolo.local_2].bLooping);
		}
	}
}

int C_00746404(void);//set time event(1)
void C_007494C2(void);//release "D_00DE0120.f_6274"[safe]
int C_00746DC3(int, struct tStream *);//sound:load/prepare sound from "audio.dat"?

//sound:...
void C_00745606(unsigned char dwPan/*bp08*/, int nSoundId_1/*bp0c*/, int nSoundId_2/*bp10*/, int nSoundId_3/*bp14*/, int nSoundId_4/*bp18*/) {
	struct {
		int local_2;
		struct tStream *local_1;
	}lolo;

	if(D_00DE0120.dwInitialized == 0)
		return;
	C_00746451();//kill time event(1)
	C_007494C2();//release "D_00DE0120.f_6274"[safe]
	if(nSoundId_2) {//else 0074568D
		C_00749C0D(0xf);//sound_thread:wait thread?
		C_00745160(dwPan, nSoundId_1, 1);//sound:play SFX
		C_00745160(dwPan, nSoundId_2, 2);//sound:play SFX
		if(nSoundId_3)
			C_00745160(dwPan, nSoundId_3, 3);//sound:play SFX
		if(nSoundId_4)
			C_00745160(dwPan, nSoundId_4, 4);//sound:play SFX
		//goto 00745806
	} else if(D_00DE0120.aSoundInfos[nSoundId_1 - 1].cbLength <= 0x20000) {
		C_00745160(dwPan, nSoundId_1, 1);//sound:play SFX
		//goto 00745806
	} else if(D_00DE0120.aSoundInfos[nSoundId_1 - 1].bLooping) {
		C_00745160(dwPan, nSoundId_1, 1);//sound:play SFX
		//goto 00745806
	} else if(D_00DE0120.aSoundInfos[nSoundId_1 - 1].cbLength == 0) {
		//goto 00745806
	} else {
		lolo.local_1 = &D_00DE0120.f_6274;
		if(C_00746DC3(nSoundId_1, lolo.local_1)) {//sound:load/prepare sound from "audio.dat"?//else 00745806
			D_00DE0120.f_6270 = nSoundId_1;

			DX_SND_RELEASE(D_00DE0120.aChannels[0].pDSBuffer_main);
			D_00DE0120.aChannels[0].pDSBuffer_main = 0;

			DX_SND_RELEASE(D_00DE0120.aChannels[0].pDSBuffer_loop);
			D_00DE0120.aChannels[0].pDSBuffer_loop = 0;

			D_00DE0120.aChannels[0].nSamplesPerSec = D_00DE0120.aSoundInfos[nSoundId_1 - 1].lpWaveFormatEx->nSamplesPerSec;
			DX_SND_SETFREQUENCY(lolo.local_1->pDSBuffer, C_007483FA(D_00DE0120.aChannels[0].frq.cur, D_00DE0120.aChannels[0].nSamplesPerSec));//compute frequency?

			DX_SND_SETPAN(D_00DE0120.f_6274.pDSBuffer, D_00967860[dwPan] * D_00DE0120.dwPanReverse);

			lolo.local_2 = (D_00DE0120.dwSFXVolume * D_00DE0120.aChannels[0].vol.cur) / 100;
			DX_SND_SETVOLUME(lolo.local_1->pDSBuffer, D_00967660[lolo.local_2]);

			DX_SND_PLAY(lolo.local_1->pDSBuffer, DSBPLAY_LOOPING/*1*/);
			D_00DE0120.f_6274.dwIsPlaying = 1;
			C_00746404();//set time event(1)
		}
	}
}

//sound:play SE?
void C_0074580A(int nSoundId/*bp08*/) {
	int local_2;
	struct tSoundInfo *local_1;

	if(D_00DE0120.dwInitialized == 0)
		return;
	local_2 = nSoundId - 1;
	if(local_2 < 0 || local_2 > NUM_SOUNDS)
		return;
	local_1 = &(D_00DE0120.aSoundInfos[local_2]);
	if(D_00DE0120.aDSBuffers[local_2] == 0)
		sound_load(nSoundId, 0);
	C_00745160(0x40, nSoundId, 5);//sound:play SFX
}

//sound:pause
void C_00745873() {
	int local_2;
	int i;//local_1

	if(D_00DE0120.dwInitialized == 0)
		return;
	dx_dbg_puts("pause_sound\n");
	//-- --
	EnterCriticalSection(&D_00DE0008);
	if(D_00DE0120.f_6274.pDSBuffer) {
		D_00DE0120.f_6274.f_18 = 1;
		DX_SND_STOP(D_00DE0120.f_6274.pDSBuffer);
	}
	LeaveCriticalSection(&D_00DE0008);
	//-- --
	for(i = 0; i < NUM_CHANNELS; i ++) {
		if(D_00DE0120.aChannels[i].pDSBuffer_main)
			DX_SND_STOP(D_00DE0120.aChannels[i].pDSBuffer_main);
		if(D_00DE0120.aChannels[i].pDSBuffer_loop)
			DX_SND_STOP(D_00DE0120.aChannels[i].pDSBuffer_loop);
	}//end for
	//-- threaded sounds? --
	for(i = 0; i < NUM_THREADSOUNDS; i ++) {
		if(D_00DDFFF0.aSoundId[i]) {
			local_2 = D_00DDFFF0.aSoundId[i] - 1;
			if(D_00DE0120.aDSBuffers[local_2])//why twice?
			if(D_00DE0120.aDSBuffers[local_2])//why twice?
				DX_SND_STOP(D_00DE0120.aDSBuffers[local_2]);
		}
	}//end for
	//-- --
}

//sound:resume
void C_00745995() {
	struct {
		int local_3;
		int i;//local_2
		struct tStream *local_1;
	}lolo;

	if(D_00DE0120.dwInitialized == 0)
		return;
	dx_dbg_puts("resume_sound ()\n");
	//-- --
	EnterCriticalSection(&D_00DE0008);
	lolo.local_1 = &(D_00DE0120.f_6274);
	if(lolo.local_1->pDSBuffer) {
		lolo.local_1->f_18 = 0;
		DX_SND_PLAY(lolo.local_1->pDSBuffer, DSBPLAY_LOOPING/*1*/);
	}
	LeaveCriticalSection(&D_00DE0008);
	//-- --
	for(lolo.i = 0; lolo.i < NUM_CHANNELS; lolo.i ++) {
		if(D_00DE0120.aChannels[lolo.i].pDSBuffer_main) {
			lolo.local_3 = D_00DE0120.aChannels[lolo.i].nSoundId - 1;
			if(D_00DE0120.aSoundInfos[lolo.local_3].bLooping) {//else 00745ABB
				if(D_00DE0120.aChannels[lolo.i].pDSBuffer_loop) {//else 00745A89
					if(DX_SND_GETPOSITION(D_00DE0120.aChannels[lolo.i].pDSBuffer_loop))
						DX_SND_PLAY(D_00DE0120.aChannels[lolo.i].pDSBuffer_loop, DSBPLAY_LOOPING/*1*/);
					//goto 00745AB9
				} else {
					if(DX_SND_GETPOSITION(D_00DE0120.aChannels[lolo.i].pDSBuffer_main))
						DX_SND_PLAY(D_00DE0120.aChannels[lolo.i].pDSBuffer_main, DSBPLAY_LOOPING/*1*/);
				}
				//goto 00745AEB
			} else {
				if(DX_SND_GETPOSITION(D_00DE0120.aChannels[lolo.i].pDSBuffer_main))
					DX_SND_PLAY(D_00DE0120.aChannels[lolo.i].pDSBuffer_main, 0);
			}
		}
	}//end for
	//-- threaded sounds? --
	for(lolo.i = 0; lolo.i < NUM_THREADSOUNDS; lolo.i ++) {
		if(D_00DDFFF0.aSoundId[lolo.i]) {
			lolo.local_3 = D_00DDFFF0.aSoundId[lolo.i] - 1;
			if(D_00DE0120.aDSBuffers[lolo.local_3] && DX_SND_GETPOSITION(D_00DE0120.aDSBuffers[lolo.local_3]))
				DX_SND_PLAY(D_00DE0120.aDSBuffers[lolo.local_3], 0);
		}
	}//end for
	//-- --
}

//sound:stop(2)?
void C_00745B64() {
	int local_2;
	int i;//local_1

	if(D_00DE0120.dwInitialized == 0)
		return;
	dx_dbg_puts("stop_sound\n");
	C_00746451();//kill time event(1)
	for(i = 0; i < NUM_CHANNELS; i ++) {
		//-- --
		if(D_00DE0120.aChannels[i].pDSBuffer_main) {
			DX_SND_STOP(D_00DE0120.aChannels[i].pDSBuffer_main);
			DX_SND_SETPOSITION(D_00DE0120.aChannels[i].pDSBuffer_main, 0);
		}
		//-- --
		if(D_00DE0120.aChannels[i].pDSBuffer_loop) {
			EnterCriticalSection(&D_00DE6598);
			D_00DE0120.aChannels[i].f_4c = 0;
			DX_SND_STOP(D_00DE0120.aChannels[i].pDSBuffer_loop);
			DX_SND_SETPOSITION(D_00DE0120.aChannels[i].pDSBuffer_loop, 0);
			LeaveCriticalSection(&D_00DE6598);
		}
		//-- --
		D_00DE0120.aChannels[i].vol.cur = D_00DE0120.aChannels[i].vol.dst = 0x7f;
	}//end for
	//-- threaded sounds? --
	for(i = 0; i < NUM_THREADSOUNDS; i ++) {
		if(D_00DDFFF0.aSoundId[i]) {
			local_2 = D_00DDFFF0.aSoundId[i] - 1;
			if(D_00DE0120.aDSBuffers[local_2] && D_00DE0120.aDSBuffers[local_2]) {
				DX_SND_STOP(D_00DE0120.aDSBuffers[local_2]);
				DX_SND_SETPOSITION(D_00DE0120.aDSBuffers[local_2], 0);
			}
		}
	}//end for
	//-- --
	C_007494C2();//release "D_00DE0120.f_6274"[safe]
	D_00DE0120.f_6270 = 0;
}

LPDIRECTSOUNDBUFFER C_00745E22(struct tSoundInfo *, struct t_file_18 *);//create soundBuffer/load data?

//sound:load/prepare SFX?
/*00745CF3*/int sound_load(int nSoundId/*bp08*/, LPDIRECTSOUNDBUFFER *lpDSBuffer/*bp0c*/) {
#if (_MSC_VER < 1500) || !defined(NDEBUG)
	struct {
		LPDIRECTSOUNDBUFFER *pDSBuffer;//local_2
		int local_1;
	}lolo;

	lolo.local_1 = nSoundId - 1;
	if(lolo.local_1 < 0 || lolo.local_1 > NUM_SOUNDS)
		return 0;
	if(D_00DE0120.dwInitialized == 0)
		return 0;
	if(D_00DE0120.aDSBuffers[lolo.local_1])
		return 1;
	if(D_00DE0120.aSoundInfos[lolo.local_1].cbLength == 0)
		return 0;
	lolo.pDSBuffer = /*lolo.local_3*/lpDSBuffer?lpDSBuffer:&(D_00DE0120.aDSBuffers[lolo.local_1]);
	file_lseek(D_00DE0120.f_632c, D_00DE0120.aSoundInfos[lolo.local_1].dwOffset);
	*lolo.pDSBuffer = C_00745E22(&(D_00DE0120.aSoundInfos[lolo.local_1]), D_00DE0120.f_632c);//create soundBuffer/load data?

	return (*lolo.pDSBuffer != 0);
#else
	LPDIRECTSOUNDBUFFER *pDSBuffer;//local_2
	int local_1;

	local_1 = nSoundId - 1;
	if(local_1 < 0 || local_1 > NUM_SOUNDS)
		return 0;
	if(D_00DE0120.dwInitialized == 0)
		return 0;
	if(D_00DE0120.aDSBuffers[local_1])
		return 1;
	if(D_00DE0120.aSoundInfos[local_1].cbLength == 0)
		return 0;
	pDSBuffer = /*local_3*/lpDSBuffer?lpDSBuffer:&(D_00DE0120.aDSBuffers[local_1]);
	file_lseek(D_00DE0120.f_632c, D_00DE0120.aSoundInfos[local_1].dwOffset);
	*pDSBuffer = C_00745E22(&(D_00DE0120.aSoundInfos[local_1]), D_00DE0120.f_632c);//create soundBuffer/load data?

	return (*pDSBuffer != 0);
#endif
}

//sound:free SFX?
/*00745DBB*/void sound_unload(int nSoundId/*bp08*/, int dwGroupId/*bp0c*/) {
	int local_1;

	local_1 = nSoundId - 1;
	if(local_1 < 0 || local_1 > NUM_SOUNDS)
		return;
	if(D_00DE0120.dwInitialized == 0)
		return;
	C_00749C0D(dwGroupId);//sound_thread:wait thread?
	if(D_00DE0120.aDSBuffers[local_1]) {
		DX_SND_RELEASE(D_00DE0120.aDSBuffers[local_1]);
		D_00DE0120.aDSBuffers[local_1] = 0;
	}
}

//create soundBuffer/load data?
LPDIRECTSOUNDBUFFER C_00745E22(struct tSoundInfo *bp08, struct t_file_18 *bp0c) {
	struct {
		HACMSTREAM hACM;//local_34
		int dwLoopSize;//local_33
		unsigned long dwLockedSize;//local_32
		ACMSTREAMHEADER acmStreamHeader;//local_31
		WAVEFORMATEX waveFormatEx; char _ocal_10[2];//local_10
		int dwDstSize;//local_5
		unsigned char *pLockedBuffer;//local_4
		unsigned char *pData;//local_3
		LPDIRECTSOUNDBUFFER pDSBuffer;//local_2
		unsigned char *pLoopData;//local_1
	}lolo;

	lolo.pData = 0;
	lolo.pLoopData = 0;
	if(bp08->cbLength == 0)
		return 0;
	switch(bp08->lpWaveFormatEx->wFormatTag) {
		case WAVE_FORMAT_PCM:
		break;
		case WAVE_FORMAT_ADPCM:
			lolo.pData = (unsigned char *)mem_malloc(bp08->cbLength, __FF7FILE__, 0x4a4);
			if(lolo.pData) {
				file_read2(bp08->cbLength, lolo.pData, bp0c);
				C_0074A910(bp08->cbLength, bp08->lpWaveFormatEx, &lolo.waveFormatEx);//acm:init WAVEFORMATEX?
				if(ACM_STREAMOPEN(&lolo.hACM, bp08->lpWaveFormatEx, &lolo.waveFormatEx, 0) == 0)
					break;
				lolo.dwDstSize = ACM_STREAMSIZE_SRC2DEST(lolo.hACM, bp08->cbLength);
				if(lolo.dwDstSize == 0)
					break;
				//-- --
				if(bp08->bLooping) {//else 00746025
					lolo.pLoopData = (unsigned char *)mem_malloc(lolo.dwDstSize, __FF7FILE__, 0x4b9);
					if(lolo.pLoopData) {
						ACM_PREPAREHEADER(lolo.hACM, &lolo.acmStreamHeader, lolo.pData, bp08->cbLength, lolo.pLoopData, lolo.dwDstSize);
						ACM_STREAMCONVERT(lolo.hACM, &lolo.acmStreamHeader, 0);
						ACM_UNPREPAREHEADER(lolo.hACM, &lolo.acmStreamHeader);
						ACM_STREAMCLOSE(lolo.hACM);
					}
					lolo.dwLoopSize = bp08->dwLoopEnd;
					lolo.pDSBuffer = DX_SND_CREATEBUFFER(lolo.dwLoopSize, &lolo.waveFormatEx);
					if(lolo.pDSBuffer && DX_SND_LOCK(lolo.pDSBuffer, lolo.dwLoopSize, (void **)&lolo.pLockedBuffer, &lolo.dwLockedSize, 0, 0, 0)) {//else 00746020
						memcpy(lolo.pLockedBuffer, lolo.pLoopData, lolo.dwLoopSize);
						DX_SND_UNLOCK(lolo.pDSBuffer, lolo.pLockedBuffer, lolo.dwLoopSize, 0, 0);
					}
					//goto 007460D8
				} else {
					lolo.pDSBuffer = DX_SND_CREATEBUFFER(lolo.dwDstSize, &lolo.waveFormatEx);
					if(lolo.pDSBuffer && DX_SND_LOCK(lolo.pDSBuffer, lolo.dwDstSize, (void **)&lolo.pLockedBuffer, &lolo.dwLockedSize, 0, 0, 0)) {//else 007460D8
						ACM_PREPAREHEADER(lolo.hACM, &lolo.acmStreamHeader, lolo.pData, bp08->cbLength, lolo.pLockedBuffer, lolo.dwDstSize);
						ACM_STREAMCONVERT(lolo.hACM, &lolo.acmStreamHeader, 0);
						ACM_UNPREPAREHEADER(lolo.hACM, &lolo.acmStreamHeader);
						ACM_STREAMCLOSE(lolo.hACM);
						DX_SND_UNLOCK(lolo.pDSBuffer, lolo.pLockedBuffer, lolo.dwDstSize, 0, 0);
					}
				}
//007460D8
				if(lolo.pData)
					mem_free(lolo.pData, __FF7FILE__, 0x4e0);
				if(lolo.pLoopData)
					mem_free(lolo.pLoopData, __FF7FILE__, 0x4e1);

				return lolo.pDSBuffer;
			}
	}//end switch
	if(lolo.pData)
		mem_free(lolo.pData, __FF7FILE__, 0x4e9);

	return 0;
}

//parse audio.fmt/open audio.dat
int C_00746139() {
	struct {
		struct t_file_18 *local_73;
		WAVEFORMATEX local_72; char _ocal_72[2];
		DECL_unsigned_short(local_67);
		char local_66[128];
		int i;//local_34
		LPWAVEFORMATEX local_33;
		char local_32[128];
	}lolo;

	if(D_00DE0120.f_6338) {//???nonsense
		strcpy(lolo.local_32, D_00DE0120.f_6338);
		strcat(lolo.local_32, "\\audio.fmt");
		strcpy(lolo.local_66, D_00DE0120.f_6338);
		strcat(lolo.local_66, "\\audio.dat");
	} else {
		strcpy(lolo.local_32, "audio.fmt");
		strcpy(lolo.local_66, "audio.dat");
	}
	lolo.local_73 = file_open(0/*READ*/, lolo.local_32);
	if(lolo.local_73 == 0)
		return 0;
	D_00DE0120.f_632c = file_open(0/*READ*/, lolo.local_66);
	if(D_00DE0120.f_632c == 0)
		return 0;
	for(lolo.i = 0; lolo.i < NUM_SOUNDS; lolo.i ++) {
		lolo.local_67 = 0;
		file_read2(0x18, &(D_00DE0120.aSoundInfos[lolo.i]), lolo.local_73);
		file_read2(sizeof(WAVEFORMATEX), &lolo.local_72, lolo.local_73);
		if(lolo.local_72.wFormatTag == WAVE_FORMAT_ADPCM)
			lolo.local_67 = lolo.local_72.cbSize;
		lolo.local_33 = (LPWAVEFORMATEX)mem_malloc(lolo.local_67 + sizeof(WAVEFORMATEX), __FF7FILE__, 0x515);
		if(lolo.local_33 == 0)
			return 0;
		//-- --
		memcpy(lolo.local_33, &lolo.local_72, sizeof(WAVEFORMATEX) - 2);
		lolo.local_33->cbSize = lolo.local_67;
		//-- --
		if(lolo.local_67)
			file_read2(lolo.local_67, lolo.local_33 + 1, lolo.local_73);
		D_00DE0120.aSoundInfos[lolo.i].lpWaveFormatEx = lolo.local_33;
	}//end for
	file_close(lolo.local_73);

	return 1;
}

void CALLBACK C_0074647F(UINT uTimerID, UINT uMsg, DWORD dwUser, DWORD dw1, DWORD dw2);

//set time event(1)
int C_00746404() {
	if(D_00DE65B8)
		return 1;
	D_00DE65B4 = 0;
	D_00DE65B0 = timeSetEvent(80, 5, C_0074647F, 0, TIME_PERIODIC);
	D_00DE65B8 = (D_00DE65B0 != 0);

	return D_00DE65B8;
}

//kill time event(1)
void C_00746451() {
	if(D_00DE65B0) {
		timeKillEvent(D_00DE65B0);
		D_00DE65B0 = 0;
	}
	D_00DE65B8 = 0;
}

int C_00748950(struct tStream *);//sound time event related?

//(a time event)(1)
void CALLBACK C_0074647F(UINT uTimerID, UINT uMsg, DWORD dwUser, DWORD dw1, DWORD dw2) {
	if(InterlockedExchange(&D_00DE65B4, 1) != 0)
		return;
	//-- --
	EnterCriticalSection(&D_00DE0008);
	if(D_00DE0120.f_6274.pDSBuffer) {
		if(C_00748950(&D_00DE0120.f_6274))
			C_00746451();//kill time event(1)
	} else {
		C_00746451();//kill time event(1)
	}
	LeaveCriticalSection(&D_00DE0008);
	//-- --
	InterlockedExchange(&D_00DE65B4, 0);
}

void CALLBACK C_0074656C(UINT uTimerID, UINT uMsg, DWORD dwUser, DWORD dw1, DWORD dw2);

//set time event(2)
int C_007464E2() {
	if(D_00DDFFE0)
		return 1;
	if(timeBeginPeriod(80) == TIMERR_NOCANDO)
		return 0;
	D_00DDFFDC = 0;
	D_00DDFFD8 = timeSetEvent(80, 5, C_0074656C, 0, TIME_PERIODIC);
	D_00DDFFE0 = (D_00DDFFD8 != 0);

	return D_00DDFFE0;
}

//kill time event(2)
void C_00746540() {
	if(D_00DDFFD8) {
		timeKillEvent(D_00DDFFD8);
		timeEndPeriod(0x50);
	}
	D_00DDFFE0 = 0;
}

//(a time event)(2)
void CALLBACK C_0074656C(UINT uTimerID, UINT uMsg, DWORD dwUser, DWORD dw1, DWORD dw2) {
	if(InterlockedExchange(&D_00DDFFDC, 1) != 0)
		return;
	//-- --
	EnterCriticalSection(&D_00DE6568);
	if(D_00DE0120.f_61b8.pDSBuffer) {
		if(C_00748950(&D_00DE0120.f_61b8))
			C_00746540();//kill time event(2)
	} else {
		C_00746540();//kill time event(2)
	}
	LeaveCriticalSection(&D_00DE6568);
	//-- --
	InterlockedExchange(&D_00DDFFDC, 0);
}

void C_00747357(unsigned char *, int, LPDIRECTSOUNDBUFFER, int, int);//write data to sound buffer?

//sound:load/decode sound data?
int C_007465CF(struct tStream *bp08, struct t_file_18 *bp0c) {
	struct {
		int local_16;
		int i;//local_15
		int local_14;
		int local_13;
		int local_12;
		int local_11;
		WAVEFORMATEX waveFormatEx; char _ocal_10[2];//local_10
		int local_5;
		int success;//local_4
		int cbBytesRead;//local_3
		int local_2;
		int dwCount;//local_1
	}lolo;

	lolo.success = 0;
	lolo.dwCount = 3;
	switch(bp08->f_04->lpWaveFormatEx->wFormatTag) {
		case WAVE_FORMAT_PCM:
		break;
		case WAVE_FORMAT_ADPCM:
			C_0074A910(bp08->f_04->cbLength, bp08->f_04->lpWaveFormatEx, &lolo.waveFormatEx);//acm:init WAVEFORMATEX?
			if(ACM_STREAMOPEN(&(bp08->hACM), bp08->f_04->lpWaveFormatEx, &lolo.waveFormatEx, 0) == 0)
				break;
			lolo.local_5 = 22050 / bp08->f_04->lpWaveFormatEx->nBlockAlign;
			if(22050 % bp08->f_04->lpWaveFormatEx->nBlockAlign)
				lolo.local_5 ++;
			bp08->f_10 = lolo.local_5 * bp08->f_04->lpWaveFormatEx->nBlockAlign;
			bp08->dwBufferBytes = bp08->f_10 * 4;
			if(bp08->dwSourceType != 1 && bp08->f_04->bLooping && bp08->f_04->dwLoopStart_2) {//else 0074695D
				lolo.local_12 = bp08->f_04->dwLoopEnd - bp08->f_04->dwLoopStart_2;
				if(lolo.local_12 < bp08->f_10)
					bp08->f_10 = lolo.local_12 * (bp08->f_10 / lolo.local_12);
				else
					bp08->f_10 = lolo.local_12;
				bp08->dwBufferBytes = bp08->f_10 * 2;
				while(bp08->dwBufferBytes < bp08->f_04->dwLoopEnd)
					bp08->dwBufferBytes += bp08->f_10;
				bp08->f_3c = bp08->f_04->cbLength;
				bp08->f_04->dwLoopStart_1 = file_tell(bp0c);
				bp08->f_38 = (unsigned char *)mem_malloc(bp08->f_3c, __FF7FILE__, 0x5d6);
				if(bp08->f_38 == 0)
					break;
				bp08->pWAVData = (unsigned char *)mem_malloc(bp08->dwBufferBytes, __FF7FILE__, 0x5d9);
				if(bp08->pWAVData == 0)
					break;
				bp08->pDSBuffer = DX_SND_CREATEBUFFER(bp08->dwBufferBytes, &lolo.waveFormatEx);
				if(bp08 == 0)//???nonsense
					break;
				lolo.success = 1;
				ACM_PREPAREHEADER(bp08->hACM, &(bp08->acmStreamHeader), bp08->f_38, bp08->f_3c, bp08->pWAVData, bp08->dwBufferBytes);
				lolo.cbBytesRead = file_read2(bp08->f_3c, bp08->f_38, bp0c);
				ACM_STREAMCONVERT(bp08->hACM, &(bp08->acmStreamHeader), 0);
				ACM_UNPREPAREHEADER(bp08->hACM, &(bp08->acmStreamHeader));
				ACM_STREAMCLOSE(bp08->hACM);
				C_00747357(bp08->pWAVData, bp08->f_04->dwLoopEnd, bp08->pDSBuffer, 0, bp08->f_04->dwLoopEnd);//write data to sound buffer?
				bp08->dwWriteCursor = bp08->f_04->dwLoopEnd;
				lolo.local_13 = bp08->dwBufferBytes - bp08->dwWriteCursor;
				bp08->f_20 = bp08->f_04->dwLoopEnd;
				while(lolo.local_13) {
					lolo.local_14 = lolo.local_12;
					if(lolo.local_13 < lolo.local_14) {
						lolo.local_14 = lolo.local_13;
						bp08->f_20 = lolo.local_12 - lolo.local_13;
					}
					C_00747357(bp08->pWAVData + bp08->f_04->dwLoopStart_2, lolo.local_14, bp08->pDSBuffer, bp08->dwWriteCursor, lolo.local_14);//write data to sound buffer?
					lolo.local_13 -= lolo.local_14;
					bp08->dwWriteCursor += lolo.local_14;
				}//end while
				//goto 00746D35
			} else {
				//-- --
				lolo.local_11 = ACM_STREAMSIZE_SRC2DEST(bp08->hACM, bp08->f_04->cbLength);
				if(lolo.local_11 == 0)
					break;
				//-- --
				bp08->f_3c = ACM_STREAMSIZE_DEST2SRC(bp08->hACM, bp08->f_10);
				if(bp08->f_3c == 0)
					break;
				if(bp08->f_3c > (int)bp08->f_04->cbLength) {
					bp08->f_3c = bp08->f_04->cbLength;
					bp08->f_9c = 1;
				}
				bp08->f_38 = (unsigned char *)mem_malloc(bp08->f_3c, __FF7FILE__, 0x61e);
				if(bp08->f_38 == 0)
					break;
				bp08->pWAVData = (unsigned char *)mem_malloc(bp08->f_10, __FF7FILE__, 0x622);
				if(bp08->pWAVData == 0)
					break;
				bp08->pDSBuffer = DX_SND_CREATEBUFFER(bp08->dwBufferBytes, &lolo.waveFormatEx);
				if(bp08) {//???nonsense
					ACM_PREPAREHEADER(bp08->hACM, &(bp08->acmStreamHeader), bp08->f_38, bp08->f_3c, bp08->pWAVData, bp08->f_10);
					if(bp08->f_04->bLooping)
						bp08->f_04->dwLoopStart_1 = 0;
					for(lolo.i = 0; lolo.i < lolo.dwCount; lolo.i ++) {
						lolo.local_2 = bp08->f_3c;
						if(bp08->f_20 < bp08->f_3c) {
							lolo.local_2 = bp08->f_20;
							memset(bp08->f_38 + lolo.local_2, 0, bp08->f_3c - lolo.local_2);
							bp08->f_9c = 1;
						}
						//-- --
						bp08->dwFilePos = file_tell(bp0c);
						lolo.cbBytesRead = file_read2(lolo.local_2, bp08->f_38, bp0c);
						bp08->f_20 -= lolo.cbBytesRead;
						ACM_STREAMCONVERT(bp08->hACM, &(bp08->acmStreamHeader), 0);
						//-- --
						lolo.local_16 = bp08->acmStreamHeader.cbDstLengthUsed;
						C_00747357(bp08->pWAVData, lolo.local_16, bp08->pDSBuffer, bp08->dwWriteCursor, lolo.local_16);//write data to sound buffer?
						bp08->f_a0 += lolo.local_16;
						bp08->dwWriteCursor += lolo.local_16;
						bp08->f_24 += lolo.local_16;
						if(bp08->f_04->bLooping && bp08->f_a0 >= bp08->f_04->dwLoopStart_2 && bp08->f_04->dwLoopStart_1 == 0) {
							bp08->f_04->dwLoopStart_1 = bp08->dwFilePos;
							bp08->dwReadCursor = bp08->f_04->dwLoopStart_2 - (bp08->f_a0 - lolo.local_16);
							bp08->f_b4 = bp08->f_a0 - lolo.local_16;
						}
						if(bp08->f_9c) {
							bp08->f_1c = 1;
							bp08->f_24 = bp08->dwWriteCursor;
							ACM_UNPREPAREHEADER(bp08->hACM, &(bp08->acmStreamHeader));
							ACM_STREAMCLOSE(bp08->hACM);
							break;
						}
					}//end for
					lolo.local_2 = bp08->f_3c;
					if(bp08->f_20 < bp08->f_3c) {
						lolo.local_2 = bp08->f_20;
						memset(bp08->f_38 + lolo.local_2, 0, bp08->f_3c - lolo.local_2);
						bp08->f_9c = 1;
					}
					//-- --
					bp08->dwFilePos = file_tell(bp0c);
					lolo.cbBytesRead = file_read2(lolo.local_2, bp08->f_38, bp0c);
					bp08->f_20 -= lolo.cbBytesRead;
					ACM_STREAMCONVERT(bp08->hACM, &(bp08->acmStreamHeader), 0);
					//-- --
					lolo.success = 1;
				}
			}
		break;
	}//end switch

	return lolo.success;
}

//relase "struct tStream" obj?
void C_00746D3D(struct tStream *bp08) {
	bp08->dwIsPlaying = 0;
	if(bp08->pDSBuffer) {
		DX_SND_RELEASE(bp08->pDSBuffer);
		bp08->pDSBuffer = 0;
	}
	if(bp08->f_38) {
		mem_free(bp08->f_38, __FF7FILE__, 0x692);
		bp08->f_38 = 0;
	}
	if(bp08->pWAVData) {
		mem_free(bp08->pWAVData, __FF7FILE__, 0x698);
		bp08->pWAVData = 0;
	}
}

//sound:load/prepare sound from "audio.dat"?
int C_00746DC3(int nSoundId/*bp08*/, struct tStream *bp0c) {
	int local_1;

	local_1 = 0;
	if(nSoundId > 0 && nSoundId < NUM_SOUNDS) {
		bp0c->pDSBuffer = 0;
		bp0c->f_04 = &(D_00DE0120.aSoundInfos[nSoundId - 1]);
		bp0c->f_1c = 0;
		bp0c->f_20 = bp0c->f_04->cbLength;
		bp0c->dwWriteCursor = 0;
		bp0c->f_2c = 0;
		bp0c->f_9c = 0;
		bp0c->f_24 = 0;
		bp0c->dwSourceType = 0;
		bp0c->f_34 = 0;
		bp0c->f_30 = bp0c->f_04->bLooping;
		bp0c->f_ac = 0;
		bp0c->f_a0 = 0;
		bp0c->f_18 = 0;
		file_lseek(D_00DE0120.f_632c, bp0c->f_04->dwOffset);
		local_1 = C_007465CF(bp0c, D_00DE0120.f_632c);//sound:load/decode sound data?
	}

	return local_1;
}

int C_007474E0(struct tSoundInfo *);//sound:load some wave file?

//sound:load/prepare "wav" music
int C_00746EC4() {
	struct tStream *local_2;
	int local_1;

	local_1 = 0;
	local_2 = &D_00DE0120.f_61b8;
	if(D_00DE0120.f_619c.lpWaveFormatEx)
		mem_free(D_00DE0120.f_619c.lpWaveFormatEx, __FF7FILE__, 0x6c2);
	D_00DE0120.f_619c.lpWaveFormatEx = 0;
	if(D_00DE0120.f_6330) {
		file_close(D_00DE0120.f_6330);
		D_00DE0120.f_6330 = 0;
	}
	D_00DE0120.f_6330 = file_open(0/*READ*/, D_00DE0120.f_60f4);
	if(D_00DE0120.f_6330 == 0)
		return 0;
	local_2->f_04 = &D_00DE0120.f_619c;
	if(C_007474E0(local_2->f_04) == 0) {//sound:load some wave file?
		file_close(D_00DE0120.f_6330);
		return 0;
	}
	local_2->pDSBuffer = 0;
	local_2->f_1c = 0;
	local_2->f_20 = local_2->f_04->cbLength;
	local_2->dwWriteCursor = 0;
	local_2->f_2c = 0;
	local_2->f_9c = 0;
	local_2->f_a0 = 0;
	local_2->f_24 = 0;
	local_2->dwSourceType = 1;
	local_2->f_34 = 0;
	local_2->f_30 = local_2->f_04->bLooping;
	local_2->f_ac = 0;
	local_2->f_a0 = 0;
	local_1 = C_007465CF(local_2, D_00DE0120.f_6330);//sound:load/decode sound data?

	return local_1;
}

//update stream?
int C_00747031(struct tStream *bp08, struct t_file_18 *bp0c) {
	struct {
		unsigned char *pSrc;//local_5
		int cbBytesRead;//local_4
		int local_3;
		int local_2;
		int local_1;
	}lolo;

	switch(bp08->f_04->lpWaveFormatEx->wFormatTag) {
		case WAVE_FORMAT_PCM:
		break;
		case WAVE_FORMAT_ADPCM:
			lolo.pSrc = bp08->pWAVData;
			lolo.local_2 = bp08->acmStreamHeader.cbDstLengthUsed;
			lolo.local_1 = lolo.local_2;
			bp08->f_a0 += lolo.local_2;
			if(bp08->f_04->dwLoopStart_1 == 0 && bp08->f_a0 >= bp08->f_04->dwLoopStart_2) {
				bp08->f_04->dwLoopStart_1 = bp08->dwFilePos;
				bp08->dwReadCursor = bp08->f_04->dwLoopStart_2 - (bp08->f_a0 - lolo.local_2);
				bp08->f_b4 = bp08->f_a0 - lolo.local_2;
			}
			if(bp08->f_30) {//else 00747159
				if(bp08->f_9c)
					lolo.local_1 = bp08->f_04->dwLoopEnd - (bp08->f_a0 - lolo.local_2);
				if(bp08->f_ac) {
					lolo.local_1 = lolo.local_2 - bp08->dwReadCursor;
					lolo.pSrc += bp08->dwReadCursor;
					bp08->f_ac = 0;
				}
			}
			C_00747357(lolo.pSrc, lolo.local_2, bp08->pDSBuffer, bp08->dwWriteCursor, lolo.local_1);//write data to sound buffer?
			bp08->f_24 += lolo.local_1;
			if(bp08->f_9c) {//else 00747272
				ACM_UNPREPAREHEADER(bp08->hACM, &(bp08->acmStreamHeader));
				if(bp08->f_30) {//else 00747254
					file_lseek(bp0c, bp08->f_04->dwLoopStart_1);
					bp08->f_20 = bp08->f_04->cbLength - (bp08->f_04->dwLoopStart_1 - bp08->f_04->dwOffset);
					bp08->f_9c = 0;
					bp08->f_a0 = bp08->f_b4;
					bp08->f_ac = 1;
					ACM_PREPAREHEADER(bp08->hACM, &(bp08->acmStreamHeader), bp08->f_38, bp08->f_3c, bp08->pWAVData, bp08->f_10);
				} else {
					ACM_STREAMCLOSE(bp08->hACM);
					bp08->f_1c = 1;
					break;
				}
			}
			lolo.local_3 = bp08->f_3c;
			if(bp08->f_20 < bp08->f_3c) {
				lolo.local_3 = bp08->f_20;
				memset(bp08->f_38 + lolo.local_3, 0, bp08->f_3c - lolo.local_3);
			}
			//-- --
			bp08->dwFilePos = file_tell(bp0c);
			lolo.cbBytesRead = file_read2(lolo.local_3, bp08->f_38, bp0c);
			bp08->f_20 -= lolo.cbBytesRead;
			if(bp08->f_20 == 0)
				bp08->f_9c = 1;
			ACM_STREAMCONVERT(bp08->hACM, &(bp08->acmStreamHeader), 0);
			//-- --
		break;
	}//end switch
	bp08->dwWriteCursor += lolo.local_1;
	if(bp08->dwWriteCursor >= bp08->dwBufferBytes)
		bp08->dwWriteCursor -= bp08->dwBufferBytes;

	return lolo.local_1;
}

//write data to sound buffer?
void C_00747357(unsigned char *pSrc/*bp08*/, int dwSrcBytes/*bp0c*/, LPDIRECTSOUNDBUFFER pDSBuffer/*bp10*/, int dwWriteCursor/*bp14*/, int dwWriteBytes/*bp18*/) {
	struct {
		unsigned char *lpvAudioPtr2;//local_4
		unsigned char *lpvAudioPtr1;//local_3
		int dwAudioBytes2;//local_2
		int dwAudioBytes1;//local_1
	}lolo;

	if(dwSrcBytes == 0 && dwWriteBytes == 0)
		return;
	if(C_0074AD6D(pDSBuffer->Lock(dwWriteCursor, dwWriteBytes, (LPVOID *)&lolo.lpvAudioPtr1, (LPDWORD)&lolo.dwAudioBytes1, (LPVOID *)&lolo.lpvAudioPtr2, (LPDWORD)&lolo.dwAudioBytes2, 0), __FF7FILE__, 0x773) == 0)
		return;
	if(dwSrcBytes < dwWriteBytes) {//else 00747474
		if(lolo.dwAudioBytes1 >= dwWriteBytes) {//else 00747417
			//-- copy source data --
			memcpy(lolo.lpvAudioPtr1, pSrc, dwSrcBytes);
			//-- fill with 0 --
			memset(lolo.lpvAudioPtr1 + dwSrcBytes, 0, dwWriteBytes - dwSrcBytes);
			if(lolo.lpvAudioPtr2)
				memset(lolo.lpvAudioPtr2, 0, lolo.dwAudioBytes2);
			//goto 00747472
		} else {
			memcpy(lolo.lpvAudioPtr1, pSrc, lolo.dwAudioBytes1);
			if(lolo.lpvAudioPtr2) {//else 00747472
				memcpy(lolo.lpvAudioPtr2, pSrc + lolo.dwAudioBytes1, dwSrcBytes - lolo.dwAudioBytes1);
				memset(lolo.lpvAudioPtr2 + (dwSrcBytes - lolo.dwAudioBytes1), 0, dwWriteBytes - dwSrcBytes);
			}
		}
//00747472	goto 007474AB
	} else {
		memcpy(lolo.lpvAudioPtr1, pSrc, lolo.dwAudioBytes1);
		if(lolo.lpvAudioPtr2)
			memcpy(lolo.lpvAudioPtr2, pSrc + lolo.dwAudioBytes1, lolo.dwAudioBytes2);
	}
	C_0074AD6D(pDSBuffer->Unlock(lolo.lpvAudioPtr1, lolo.dwAudioBytes1, lolo.lpvAudioPtr2, lolo.dwAudioBytes2), __FF7FILE__, 0x791);
}

struct tSomeSoundStruct {//size 0x3c
	int dwManufacturer;//00000000
	int dwProduct;//00000000
	int dwSamplePeriod;//00005893
	int dwMIDIUnityNote;//0000003C
	int dwMIDIPitchFraction;//00000000
	int dwSMPTEFormat;//00000000
	int dwSMPTEOffset;//00000000
	int cSampleLoops;//00000001
	int cbSamplerData;//00000000
	//-- --
	struct {
		int dwIdentifier;//00000000
		int dwType;//00000000
		int dwStart;//f_2c//000B2000
		int dwEnd;//f_30//0014A81F
		int dwFraction;//00000000
		int dwPlayCount;//00000000
	}Loops[1];
};

//sound:load some wave file?
int C_007474E0(struct tSoundInfo *bp08) {
	struct {
		int local_11;
		int dwTotalSize;//local_10
		DECL_unsigned_short(wExtraFmtSize);//local_9
		unsigned dwChunkId;//local_8
		unsigned dwSubChunkId;//local_7
		int dwSubChunkSize;//local_6
		PCMWAVEFORMAT pcmWaveFormat;//local_5
		void *local_1;
	}lolo;

	lolo.wExtraFmtSize = 0;
	lolo.local_1 = 0;
	if(D_00DE0120.f_6330) {
		file_read2(4, &lolo.dwChunkId, D_00DE0120.f_6330);
		if(lolo.dwChunkId != FOURCC_RIFF)
			return 0;
		file_read2(4, &lolo.dwTotalSize, D_00DE0120.f_6330);
		lolo.dwTotalSize += 4;
		file_read2(4, &lolo.dwChunkId, D_00DE0120.f_6330);
		if(lolo.dwChunkId != MAKEFOURCC('W','A','V','E'))
			return 0;
		file_read2(4, &lolo.dwSubChunkId, D_00DE0120.f_6330);
		if(lolo.dwSubChunkId != MAKEFOURCC('f','m','t',' '))
			return 0;
		file_read2(4, &lolo.dwSubChunkSize, D_00DE0120.f_6330);
		file_read2(sizeof(PCMWAVEFORMAT), &lolo.pcmWaveFormat, D_00DE0120.f_6330);
		switch(lolo.pcmWaveFormat.wf.wFormatTag) {
			case WAVE_FORMAT_PCM:
				bp08->lpWaveFormatEx = (LPWAVEFORMATEX)mem_malloc(sizeof(WAVEFORMATEX), __FF7FILE__, 0x7b4);
				if(bp08->lpWaveFormatEx)
					break;
				return 0;
			case WAVE_FORMAT_ADPCM:
				//-- read extra format data --
				file_read2(2, &lolo.wExtraFmtSize, D_00DE0120.f_6330);
				bp08->lpWaveFormatEx = (LPWAVEFORMATEX)mem_malloc(lolo.wExtraFmtSize + sizeof(WAVEFORMATEX), __FF7FILE__, 0x7bb);
				if(bp08->lpWaveFormatEx == 0)
					return 0;
				bp08->lpWaveFormatEx->cbSize = lolo.wExtraFmtSize;
				file_read2(lolo.wExtraFmtSize, bp08->lpWaveFormatEx + 1, D_00DE0120.f_6330);
				//-- ignored chunk --
				file_read2(4, &lolo.dwSubChunkId, D_00DE0120.f_6330);
				//lolo.dwSubChunkId == MAKEFOURCC('f' 'a' 'c' 't')
				file_read2(4, &lolo.dwSubChunkSize, D_00DE0120.f_6330);
				lolo.local_1 = mem_malloc(lolo.dwSubChunkSize, __FF7FILE__, 0x7c2);
				if(lolo.local_1)
					file_read2(lolo.dwSubChunkSize, lolo.local_1, D_00DE0120.f_6330);
				mem_free(lolo.local_1, __FF7FILE__, 0x7c6);
				//-- --
			break;
		}//end switch
		//-- --
		memcpy(bp08->lpWaveFormatEx, &lolo.pcmWaveFormat, sizeof(PCMWAVEFORMAT));
		//-- 'data' chunk --
		file_read2(4, &lolo.dwSubChunkId, D_00DE0120.f_6330);
		if(lolo.dwSubChunkId != MAKEFOURCC('d','a','t','a'))
			return 0;
		file_read2(4, &lolo.dwSubChunkSize, D_00DE0120.f_6330);
		bp08->cbLength = lolo.dwSubChunkSize;
		bp08->dwOffset = file_tell(D_00DE0120.f_6330);
		file_lseek(D_00DE0120.f_6330, bp08->dwOffset + lolo.dwSubChunkSize);
		//-- loop info --
		bp08->bLooping = 0;
		while(file_read2(4, &lolo.dwSubChunkId, D_00DE0120.f_6330)) {
			file_read2(4, &lolo.dwSubChunkSize, D_00DE0120.f_6330);
			lolo.local_1 = mem_malloc(lolo.dwSubChunkSize, __FF7FILE__, 0x7d8);
			file_read2(lolo.dwSubChunkSize, lolo.local_1, D_00DE0120.f_6330);
			if(lolo.dwSubChunkId == MAKEFOURCC('s','m','p','l')) {//else 00747880
				bp08->bLooping = 1;
				bp08->dwLoopStart_1 = ((struct tSomeSoundStruct *)lolo.local_1)->Loops[0].dwStart;
				bp08->dwLoopEnd = ((struct tSomeSoundStruct *)lolo.local_1)->Loops[0].dwEnd;
				switch(bp08->lpWaveFormatEx->wFormatTag) {
					case WAVE_FORMAT_PCM:
						bp08->dwLoopStart_1 = bp08->lpWaveFormatEx->nBlockAlign * bp08->dwLoopStart_1;
					break;
					case WAVE_FORMAT_ADPCM:
						lolo.local_11 = bp08->lpWaveFormatEx->nChannels * 2;
						bp08->dwLoopStart_2 = bp08->dwLoopStart_1 * lolo.local_11;
						bp08->dwLoopEnd *= lolo.local_11;
						bp08->dwLoopStart_1 = 0;
					break;
				}//end switch
			}
			mem_free(lolo.local_1, __FF7FILE__, 0x7f1);
		}//end while
		//-- --
		file_lseek(D_00DE0120.f_6330, bp08->dwOffset);

		return 1;
	}

	return 0;
}

////////////////////////////////////////
//"WAV" music
////////////////////////////////////////

void C_007494EA(void);//release "D_00DE0120.f_61b8"[safe]

//sound:play "wav" music?
void C_007478BD(int nSongId/*bp08*/, int _p0c) {
	int local_1;

	if(D_00DE0120.dwInitialized == 0 || nSongId > NUM_SONGS || nSongId <= 0)
		return;
	//-- --
	switch(nSongId) {
		case 1/*OA*/:
			D_00DDE4F8 = 1;
			if(D_00DE0120.f_61b8.dwIsPlaying && D_00DE0120.nSongId == 2)
				return;
		break;
		case 2:/*OB*/
			if(D_00DE0120.f_61b8.dwIsPlaying && D_00DE0120.nSongId == 1)
				return;
		break;
	}//end switch
	//-- --
	if(D_00DE0120.f_61b8.dwIsPlaying && D_00DE0120.nSongId == nSongId) {
		dx_dbg_puts("song is already playing...\n");
		return;
	}
	C_00746540();//kill time event(2)
	C_007494EA();//release "D_00DE0120.f_61b8"[safe]
	D_00DE0120.nSongId = nSongId;
	if(D_00DE0120.f_5f6c[nSongId - 1] == 0)
		return;
	if(D_00DE0120.f_63b8) {//???nonsense
		strcpy(D_00DE0120.f_60f4, D_00DE0120.f_63b8);
		strcat(D_00DE0120.f_60f4, "\\");
		strcat(D_00DE0120.f_60f4, D_00DE0120.f_5f6c[nSongId - 1]);
	} else {
		strcpy(D_00DE0120.f_60f4, D_00DE0120.f_5f6c[nSongId - 1]);
	}
	strcat(D_00DE0120.f_60f4, ".wav");
	if(C_00746EC4()) {//sound:load/prepare "wav" music
		D_00DE0000 = 0;
		local_1 = (D_00DE0120.dwVolumeMusic * D_00DE6580.cur) / 100; local_1 = local_1;//???because of macro?
		DX_SND_SETVOLUME(D_00DE0120.f_61b8.pDSBuffer, D_00967660[local_1]);
		D_00DE0120.f_61b8.dwIsPlaying = 1;
		if(D_00DE6594) {
			D_00DE6594 = 0;
			C_00748750(0x7f, D_00DDFFE8);//sound:"set music volume trans"
		}
		DX_SND_PLAY(D_00DE0120.f_61b8.pDSBuffer, DSBPLAY_LOOPING/*1*/);
		C_007464E2();//set time event(2)
	} else {
		C_00746D3D(&D_00DE0120.f_61b8);//relase "struct tStream" obj?
	}
}

//sound:stop "wav" music?
void C_00747AED() {
	if(D_00DE0120.dwInitialized == 0)
		return;
	C_00746540();//kill time event(2)
	C_007494EA();//release "D_00DE0120.f_61b8"[safe]
	D_00DE6594 = 0;
	D_00DE0000 = 0;
	if(D_00DE0120.f_6330) {
		file_close(D_00DE0120.f_6330);
		D_00DE0120.f_6330 = 0;
	}
}

//sound:is "wav" music playing?
int C_00747B3C() {
	if(D_00DE0120.dwInitialized == 0)
		return 0;
	return D_00DE0120.f_61b8.dwIsPlaying;
}

//sound:pause "wav" music
void C_00747B53() {
	if(D_00DE0120.dwInitialized == 0)
		return;
	EnterCriticalSection(&D_00DE6568);
	if(D_00DE0120.f_61b8.pDSBuffer) {
		D_00DE0120.f_61b8.f_18 = 1;
		DX_SND_STOP(D_00DE0120.f_61b8.pDSBuffer);
	}
	LeaveCriticalSection(&D_00DE6568);
}

//sound:resume "wav" music
void C_00747B9A() {
	if(D_00DE0120.dwInitialized == 0)
		return;
	EnterCriticalSection(&D_00DE6568);
	if(D_00DE0120.f_61b8.pDSBuffer) {
		DX_SND_PLAY(D_00DE0120.f_61b8.pDSBuffer, DSBPLAY_LOOPING/*1*/);
		D_00DE0120.f_61b8.f_18 = 0;
	}
	LeaveCriticalSection(&D_00DE6568);
}

////////////////////////////////////////

//sound:volume[all channels]
void C_00747BE3(char dwVol/*bp08*/) {
	int i;

	for(i = 1; i <= NUM_CHANNELS; i ++)
		C_00747C4B(dwVol, i);//sound:"SET VOLUME"
}

//sound:volume transition[all channels]
void C_00747C15(char dwVol/*bp08*/, char dwStep/*bp0c*/) {
	int i;

	for(i = 1; i <= NUM_CHANNELS; i ++)
		C_00747DDA(dwVol, i, dwStep);//sound:"SET VOLUME TRANS"
}

//sound:"SET VOLUME"
void C_00747C4B(unsigned char dwVol/*bp08*/, int nChannelId/*bp0c*/) {
	struct {
		int local_33;
		char local_32[128];
	}lolo;

	if(D_00DE0120.dwInitialized == 0)
		return;
	if(dwVol > 0x7f)
		dwVol = 0x7f;
	if(nChannelId < 1 || nChannelId > NUM_CHANNELS)
		return;
	lolo.local_33 = nChannelId - 1;
	dwVol = (D_00DE0120.dwSFXVolume * dwVol) / 100;
	D_00DE0120.aChannels[lolo.local_33].vol.bTrans = 0;
	D_00DE0120.aChannels[lolo.local_33].vol.cur = dwVol;
	D_00DE0120.aChannels[lolo.local_33].vol.dst = dwVol;
	//-- --
	if(lolo.local_33 == 0) {
		EnterCriticalSection(&D_00DE0008);
		if(D_00DE0120.f_6274.pDSBuffer)
			DX_SND_SETVOLUME(D_00DE0120.f_6274.pDSBuffer, D_00967660[dwVol]);
		LeaveCriticalSection(&D_00DE0008);
	}
	//-- --
	if(D_00DE0120.aChannels[lolo.local_33].pDSBuffer_main)
		DX_SND_SETVOLUME(D_00DE0120.aChannels[lolo.local_33].pDSBuffer_main, D_00967660[dwVol]);
	if(D_00DE0120.aChannels[lolo.local_33].pDSBuffer_loop)
		DX_SND_SETVOLUME(D_00DE0120.aChannels[lolo.local_33].pDSBuffer_loop, D_00967660[dwVol]);
	//-- --
	sprintf(lolo.local_32, "SET VOLUME %d: %d\n", nChannelId, dwVol);
	dx_dbg_puts(lolo.local_32);
}

//sound:"SET VOLUME TRANS"
void C_00747DDA(unsigned char dwVol/*bp08*/, int nChannelId/*bp0c*/, unsigned char dwStep/*bp10*/) {
	struct {
		int local_34;
		char local_33[128];
		int local_1;
	}lolo;

	if(D_00DE0120.dwInitialized == 0)
		return;
	if(dwStep == 0) {
		C_00747C4B(dwVol, nChannelId);//sound:"SET VOLUME"
		return;
	}
	if(dwVol > 0x7f)
		dwVol = 0x7f;
	if(nChannelId < 1 || nChannelId > NUM_CHANNELS)
		return;
	lolo.local_34 = nChannelId - 1;
	if(D_00DE0120.aChannels[lolo.local_34].vol.cur != dwVol) {//else 00747EF3
		D_00DE0120.aChannels[lolo.local_34].vol.dst = dwVol;
		D_00DE0120.aChannels[lolo.local_34].vol.step = 0;
		lolo.local_1 = dwVol - D_00DE0120.aChannels[lolo.local_34].vol.cur;
		D_00DE0120.aChannels[lolo.local_34].vol.delta = /*_ftol*/lolo.local_1 / (dwStep / 60.0);
		D_00DE0120.aChannels[lolo.local_34].vol.bTrans = 0;
		D_00DE0120.dwDoTransition = 1;
	}

	sprintf(lolo.local_33, "SET VOLUME TRANS %d: %d, step=%d\n", nChannelId, dwVol, dwStep);
	dx_dbg_puts(lolo.local_33);
}

//sound:PAN[all channels]
void C_00747F31(unsigned char dwPan/*bp08*/) {
	int i;

	for(i = 1; i <= NUM_CHANNELS; i ++)
		C_00747F99(dwPan, i);//sound:PAN
}

//sound:PAN transition[all channels]
void C_00747F63(unsigned char dwPan/*bp08*/, unsigned char dwStep/*bp0c*/) {
	int i;

	for(i = 1; i <= NUM_CHANNELS; i ++)
		C_0074809E(dwPan, i, dwStep);//sound:PAN transition
}

//sound:PAN
void C_00747F99(unsigned char dwPan/*bp08*/, int nChannelId/*bp0c*/) {
	int local_1;

	if(D_00DE0120.dwInitialized == 0)
		return;
	if(dwPan < 0 || dwPan > 0x7f)
		return;
	if(nChannelId < 1 || nChannelId > NUM_CHANNELS)
		return;
	local_1 = nChannelId - 1;
	//-- --
	if(local_1 == 0) {
		EnterCriticalSection(&D_00DE0008);
		DX_SND_SETPAN(D_00DE0120.f_6274.pDSBuffer, D_00967860[dwPan] * D_00DE0120.dwPanReverse);
		LeaveCriticalSection(&D_00DE0008);
	}
	//-- --
	D_00DE0120.aChannels[local_1].pan.cur = dwPan;
	D_00DE0120.aChannels[local_1].pan.dst = dwPan;
	D_00DE0120.aChannels[local_1].pan.bTrans = 0;
	if(D_00DE0120.aChannels[local_1].pDSBuffer_main)
		DX_SND_SETPAN(D_00DE0120.aChannels[local_1].pDSBuffer_main, D_00967860[dwPan] * D_00DE0120.dwPanReverse);
}

//sound:PAN transition
void C_0074809E(unsigned char dwPan/*bp08*/, int nChannelId/*bp0c*/, unsigned char dwStep/*bp10*/) {
	struct {
		int local_2;
		int local_1;
	}lolo;

	if(D_00DE0120.dwInitialized == 0)
		return;
	if(dwStep == 0) {
		C_00747F99(dwPan, nChannelId);//sound:PAN
		return;
	}
	if(dwPan < 0 || dwPan > 0x7f)
		return;
	if(nChannelId < 1 || nChannelId > NUM_CHANNELS)
		return;
	lolo.local_2 = nChannelId - 1;
	if(D_00DE0120.aChannels[lolo.local_2].pan.cur != dwPan) {
		D_00DE0120.aChannels[lolo.local_2].pan.dst = dwPan;
		D_00DE0120.aChannels[lolo.local_2].pan.step = 0;
		lolo.local_1 = dwPan - D_00DE0120.aChannels[lolo.local_2].pan.cur;
		D_00DE0120.aChannels[lolo.local_2].pan.delta = /*_ftol*/lolo.local_1 / (dwStep / 60.0);
		D_00DE0120.aChannels[lolo.local_2].pan.bTrans = 0;
		D_00DE0120.dwDoTransition = 1;
	}
}

//sound:tempo[all channels]
void C_007481AD(char bp08) {
	int i;

	for(i = 1; i <= NUM_CHANNELS; i ++)
		C_00748215(bp08, i);//sound:tempo
}

//sound:tempo transition[all channels]
void C_007481DF(char bp08, unsigned char dwStep/*bp0c*/) {
	int i;

	for(i = 1; i <= NUM_CHANNELS; i ++)
		C_00748309(bp08, i, dwStep);//sound:tempo transition
}

//sound:tempo
void C_00748215(char bp08, int nChannelId/*bp0c*/) {
	struct {
		int local_2;
		int dwFreq;//local_1
	}lolo;

	if(D_00DE0120.dwInitialized == 0)
		return;
	lolo.dwFreq = bp08;
	if(lolo.dwFreq < -128 || lolo.dwFreq > 127)
		return;
	if(nChannelId < 1 || nChannelId > NUM_CHANNELS)
		return;
	lolo.local_2 = nChannelId - 1;
	D_00DE0120.aChannels[lolo.local_2].frq.cur = lolo.dwFreq;
	D_00DE0120.aChannels[lolo.local_2].frq.dst = lolo.dwFreq;
	D_00DE0120.aChannels[lolo.local_2].frq.bTrans = 0;
	lolo.dwFreq = C_007483FA(lolo.dwFreq, D_00DE0120.aChannels[lolo.local_2].nSamplesPerSec);//compute frequency?
	//-- --
	if(lolo.local_2 == 0) {
		EnterCriticalSection(&D_00DE0008);
		if(D_00DE0120.f_6274.pDSBuffer)
			DX_SND_SETFREQUENCY(D_00DE0120.f_6274.pDSBuffer, lolo.dwFreq);
		LeaveCriticalSection(&D_00DE0008);
	}
	//-- --
	if(D_00DE0120.aChannels[lolo.local_2].pDSBuffer_main)
		DX_SND_SETFREQUENCY(D_00DE0120.aChannels[lolo.local_2].pDSBuffer_main, lolo.dwFreq);
}

//sound:tempo transition
void C_00748309(char bp08, int nChannelId/*bp0c*/, unsigned char dwStep/*bp10*/) {
	struct {
		int local_3;
		int local_2;
		int dwFreq;//local_1
	}lolo;

	if(D_00DE0120.dwInitialized == 0)
		return;
	if(dwStep == 0) {
		C_00748215(bp08, nChannelId);//sound:tempo
		return;
	}
	lolo.dwFreq = bp08;
	if(lolo.dwFreq < -128 || lolo.dwFreq > 127)
		return;
	if(nChannelId < 1 || nChannelId > NUM_CHANNELS)
		return;
	lolo.local_3 = nChannelId - 1;
	if(D_00DE0120.aChannels[lolo.local_3].frq.cur != lolo.dwFreq) {
		D_00DE0120.aChannels[lolo.local_3].frq.dst = lolo.dwFreq;
		D_00DE0120.aChannels[lolo.local_3].frq.step = 0;
		lolo.local_2 = lolo.dwFreq - D_00DE0120.aChannels[lolo.local_3].frq.cur;
		D_00DE0120.aChannels[lolo.local_3].frq.delta = /*_ftol*/lolo.local_2 / (dwStep / 60.0);
		D_00DE0120.aChannels[lolo.local_3].frq.bTrans = 0;
		D_00DE0120.dwDoTransition = 1;
	}
}

//compute frequency?
int C_007483FA(int bp08, int bp0c) {
	int local_1;

	if(bp08 < 0)
		local_1 = bp0c + (int)((bp08 / 128.0) * (bp0c / 2.0));
	else
		local_1 = bp0c + (int)((bp08 / 127.0) * bp0c);

	return local_1;
}

//init/reset channel?
void C_00748447(int dwChannelId/*bp08*/, unsigned char cPan/*bp0c*/, int nSamplesPerSec/*bp10*/) {
	struct tChannel *pChannel;

	pChannel = &(D_00DE0120.aChannels[dwChannelId - 1]);
	pChannel->vol.cur = pChannel->vol.dst = 0x7f;
	pChannel->pan.cur = pChannel->pan.dst = cPan;
	pChannel->frq.cur = pChannel->frq.dst = 0;
	pChannel->nSamplesPerSec = nSamplesPerSec;
}

//set some path "audio"
void __007484AB(const char *bp08) {
	if(bp08)
		strcpy(D_00DE0120.f_6338, bp08);
	else
		D_00DE0120.f_6338[0] = 0;
}

//set some path "music"
void __007484E8(const char *bp08) {
	if(bp08)
		strcpy(D_00DE0120.f_63b8, bp08);
	else
		D_00DE0120.f_63b8[0] = 0;
}

//sound:"cross play music"
void C_00748525(int nSongId/*bp08*/, int dwStep/*bp0c*/) {
	char local_32[128];

	if(D_00DE0120.dwInitialized == 0)
		return;

	sprintf(local_32, "cross play music: %d\n", nSongId);
	dx_dbg_puts(local_32);

	if(nSongId > NUM_SONGS)
		return;
	D_00DE6594 = 0;
	D_00DE0000 = 0;
	D_00DDFFE8 = dwStep;
	//-- --
	if(nSongId == 0) {
		D_00DE0000 = 1;
		C_00748750(0, D_00DDFFE8);//sound:"set music volume trans"
		return;
	}
	//-- --
	switch(nSongId) {
		case 1/*OA*/: nSongId = (D_00DE0120.nSongId == 2)?2:1; break;
		case 2/*OB*/: nSongId = (D_00DE0120.nSongId == 1)?1:2; break;
	}//end switch
	//-- --
	if(D_00DE0120.f_61b8.dwIsPlaying && D_00DE0120.nSongId == nSongId) {
		C_00748750(0x7f, D_00DDFFE8);//sound:"set music volume trans"
		return ;
	}
	D_00DE6594 = 1;
	if(D_00DE0120.f_61b8.dwIsPlaying) {
		D_00DDFFEC = nSongId;
		D_00DDFFE8 /= 2;
		C_00748750(0xf, D_00DDFFE8);//sound:"set music volume trans"
		return;
	}
	C_00748669(0);//"set music volume"
	C_007478BD(nSongId, 0);//sound:play "wav" music?
}

//sound:"set music volume"
void C_00748669(unsigned char bp08) {
	char local_32[128];

	if(D_00DE0120.dwInitialized == 0)
		return;
	if(bp08 < 0 || bp08 > 0x7f)
		return;

	sprintf(local_32, "set music volume: %d\n", bp08);
	dx_dbg_puts(local_32);

	D_00DE6580.cur = bp08;
	D_00DE6580.dst = bp08;
	D_00DE6580.bTrans = 0;
	bp08 = (D_00DE0120.dwVolumeMusic * bp08) / 100; bp08 = bp08;//???because of macro?
	EnterCriticalSection(&D_00DE6568);
	if(D_00DE0120.f_61b8.pDSBuffer)
		DX_SND_SETVOLUME(D_00DE0120.f_61b8.pDSBuffer, D_00967660[bp08]);
	LeaveCriticalSection(&D_00DE6568);
}

//sound:"set music volume trans"
void C_00748750(unsigned char vol_stop/*bp08*/, unsigned char vol_step/*bp0c*/) {
	struct {
		int local_33;
		char local_32[128];
	}lolo;

	if(D_00DE0120.dwInitialized == 0)
		return;
	if(vol_step == 0) {
		C_00748669(vol_stop);//sound:"set music volume"
		return;
	}
	if(vol_stop < 0 || vol_stop > 0x7f)
		return;

	sprintf(lolo.local_32, "set music volume trans: %d->%d, step=%d\n", D_00DE6580.cur, vol_stop, vol_step);
	dx_dbg_puts(lolo.local_32);

	if(D_00DE6580.cur != vol_stop) {
		D_00DE6580.dst = vol_stop;
		D_00DE6580.step = 0;
		lolo.local_33 = vol_stop - D_00DE6580.cur;
		D_00DE6580.delta = lolo.local_33 / (vol_step / 60.0);
		D_00DE6580.bTrans = 0;
		D_00DE0120.dwDoTransition = 1;
		C_00744B13();//sound:refresh trans?
	}
}

//sound:"fade music volume"
void C_00748861(unsigned char vol_step/*bp08*/, unsigned char vol_start/*bp0c*/, unsigned char vol_stop/*bp10*/) {
	char local_32[128];

	if(D_00DE0120.dwInitialized == 0)
		return;
	if(vol_step == 0) {
		C_00748669(vol_stop);//sound:"set music volume"
		return;
	}
	if(vol_start < 0 || vol_start > 0x7f)
		return;
	if(vol_stop < 0 || vol_stop > 0x7f)
		return;

	sprintf(local_32, "fade music volume: %d->%d, step=%d\n", vol_start, vol_stop, vol_step);
	dx_dbg_puts(local_32);

	C_00748669(vol_start);//sound:"set music volume"
	C_00748750(vol_stop, vol_step);//sound:"set music volume trans"
}

void __00748928() {
}

void __0074892D() {
}

void __00748932() {
}

void __00748937() {
}

void __0074893C() {
}

void __00748941() {
}

void __00748946() {
}

void __0074894B() {
}

//sound time event related?
int C_00748950(struct tStream *bp08) {
	struct {
		void *local_13;
		void *local_12;
		int local_11;
		int local_10;
		unsigned char *local_9;
		int local_8;
		int local_7;
		int local_6;
		int local_5;
		struct tSoundInfo *local_4;
		int local_3;
		int local_2;
		int local_1;
	}lolo;

	if(bp08->f_18)
		return 0;
	lolo.local_4 = bp08->f_04;
	if(bp08->f_30 && lolo.local_4->dwLoopStart_2 && bp08->f_1c)
		return 0;
	if(bp08->f_34) {
		if(bp08->dwIsPlaying && bp08->f_04->lpWaveFormatEx->wFormatTag == WAVE_FORMAT_ADPCM) {
			ACM_UNPREPAREHEADER(bp08->hACM, &(bp08->acmStreamHeader));
			ACM_STREAMCLOSE(bp08->hACM);
		}
		C_00746D3D(bp08);//relase "struct tStream" obj?

		return 1;
	}
	if(bp08->dwIsPlaying) {//else 00748D62
		bp08->pDSBuffer->GetCurrentPosition((LPDWORD)&lolo.local_1, (LPDWORD)&lolo.local_3);
		lolo.local_5 = (bp08->f_2c < lolo.local_1)?lolo.local_1 - bp08->f_2c:(bp08->dwBufferBytes - bp08->f_2c) + lolo.local_1;
		if(bp08->dwSourceType != 1 && bp08->f_30 && lolo.local_4->dwLoopStart_2) {//else 00748BC2
			if(lolo.local_5 >= lolo.local_4->dwLoopStart_2) {//else 00748BBB
				bp08->f_1c = 1;
				lolo.local_8 = lolo.local_4->dwLoopEnd - lolo.local_4->dwLoopStart_2;
				lolo.local_7 = lolo.local_4->dwLoopStart_2;
				lolo.local_9 = (bp08->pWAVData + lolo.local_4->dwLoopEnd) - bp08->f_20;
				bp08->dwWriteCursor = 0;
				if(lolo.local_7 < bp08->f_20) {
					C_00747357(lolo.local_9, lolo.local_7, bp08->pDSBuffer, bp08->dwWriteCursor, lolo.local_7);//write data to sound buffer?
					lolo.local_7 = 0;
				} else {
					C_00747357(lolo.local_9, bp08->f_20, bp08->pDSBuffer, bp08->dwWriteCursor, bp08->f_20);//write data to sound buffer?
					lolo.local_7 = lolo.local_7 - bp08->f_20;
					bp08->dwWriteCursor += bp08->f_20;
					lolo.local_9 = bp08->pWAVData + lolo.local_4->dwLoopStart_2;
				}
				while(lolo.local_7) {
					if(lolo.local_7 < lolo.local_8) {
						C_00747357(lolo.local_9, lolo.local_7, bp08->pDSBuffer, bp08->dwWriteCursor, lolo.local_7);//write data to sound buffer?
						lolo.local_7 = 0;
					} else {
						C_00747357(lolo.local_9, lolo.local_8, bp08->pDSBuffer, bp08->dwWriteCursor, lolo.local_8);//write data to sound buffer?
						lolo.local_7 -= lolo.local_8;
						bp08->dwWriteCursor += lolo.local_8;
					}
				}//end while
			}

			return 0;
		}
		lolo.local_6 = (bp08->dwWriteCursor < lolo.local_1)?(bp08->dwBufferBytes - lolo.local_1) + bp08->dwWriteCursor:bp08->dwWriteCursor - lolo.local_1;
		bp08->f_2c = lolo.local_1;
		bp08->f_24 -= lolo.local_5;
		while(lolo.local_6 <= bp08->f_10 * 3) {
			if(bp08->f_1c && bp08->f_30 == 0) {//else 00748D10
				//-- reached end of sample?
				if(bp08->f_24 <= 0) {
					C_00746D3D(bp08);//relase "struct tStream" obj?

					return 1;
				}
				//--
				if(DX_SND_LOCK(bp08->pDSBuffer, bp08->f_10, &lolo.local_12, (LPDWORD)&lolo.local_10, &lolo.local_13, (LPDWORD)&lolo.local_11, bp08->dwWriteCursor)) {//else 00748D0C
					memset(lolo.local_12, 0, lolo.local_10);
					if(lolo.local_13)
						memset(lolo.local_13, 0, lolo.local_11);
					DX_SND_UNLOCK(bp08->pDSBuffer, lolo.local_12, lolo.local_10, lolo.local_13, lolo.local_11);
					bp08->dwWriteCursor += bp08->f_10;
					if(bp08->dwWriteCursor >= bp08->dwBufferBytes)
						bp08->dwWriteCursor -= bp08->dwBufferBytes;
				}

				return 0;
			}
			switch(bp08->dwSourceType) {
				case 0: lolo.local_2 = C_00747031(bp08, D_00DE0120.f_632c); break;//update stream?
				case 1: lolo.local_2 = C_00747031(bp08, D_00DE0120.f_6330); break;//update stream?
			}//end switch
			lolo.local_6 += lolo.local_2;
		}//end while
	}

	return 0;
}

//sound:start[submarine]
void C_00748D69(int nSoundId/*bp08*/, unsigned char dwPan/*bp0c*/, unsigned char dwVol/*bp10*/, unsigned char dwFreq/*bp14*/) {
	struct {
		int local_2;
		struct tSoundInfo *local_1;
	}lolo;

	if(D_00DE0120.dwInitialized == 0)
		return;
	lolo.local_2 = nSoundId - 1;
	if(lolo.local_2 < 0 || lolo.local_2 > NUM_SOUNDS)
		return;
	lolo.local_1 = &(D_00DE0120.aSoundInfos[lolo.local_2]);
	if(lolo.local_1->cbLength == 0)
		return;
	if(D_00DE0120.aDSBuffers[lolo.local_2] == 0)
		sound_load(nSoundId, 0);
	if(D_00DE0120.aDSBuffers[lolo.local_2]) {
		DX_SND_SETPOSITION(D_00DE0120.aDSBuffers[lolo.local_2], 0);
		DX_SND_SETPAN(D_00DE0120.aDSBuffers[lolo.local_2], D_00967860[dwPan] * D_00DE0120.dwPanReverse);
		dwVol = (D_00DE0120.dwSFXVolume * dwVol) / 100;
		DX_SND_SETVOLUME(D_00DE0120.aDSBuffers[lolo.local_2], D_00967660[dwVol]);
		DX_SND_SETFREQUENCY(D_00DE0120.aDSBuffers[lolo.local_2], C_007483FA(dwFreq, D_00DE0120.aSoundInfos[lolo.local_2].lpWaveFormatEx->nSamplesPerSec));//compute frequency?
		if(DX_SND_PLAY(D_00DE0120.aDSBuffers[lolo.local_2], lolo.local_1->bLooping) == -1) {
			//failed: try another time
			DX_SND_RELEASE(D_00DE0120.aDSBuffers[lolo.local_2]);
			D_00DE0120.aDSBuffers[lolo.local_2] = 0;
			sound_load(nSoundId, 0);
			DX_SND_SETPAN(D_00DE0120.aDSBuffers[lolo.local_2], D_00967860[dwPan] * D_00DE0120.dwPanReverse);
			DX_SND_SETVOLUME(D_00DE0120.aDSBuffers[lolo.local_2], D_00967660[dwVol]);
			DX_SND_SETFREQUENCY(D_00DE0120.aDSBuffers[lolo.local_2], C_007483FA(dwFreq, D_00DE0120.aSoundInfos[lolo.local_2].lpWaveFormatEx->nSamplesPerSec));//compute frequency?
			DX_SND_PLAY(D_00DE0120.aDSBuffers[lolo.local_2], lolo.local_1->bLooping);
		}
	}
}

//[battle only]
void C_00748F8F(int nSoundId/*bp08*/) {
	struct {
		int local_2;
		struct tSoundInfo *local_1;
	}lolo;

	if(D_00DE0120.dwInitialized == 0)
		return;
	lolo.local_2 = nSoundId - 1;
	if(lolo.local_2 < 0 || lolo.local_2 > NUM_SOUNDS)
		return;
	lolo.local_1 = &(D_00DE0120.aSoundInfos[lolo.local_2]);
	if(lolo.local_1->cbLength == 0)
		return;
	if(D_00DE0120.aDSBuffers[lolo.local_2] == 0)
		sound_load(nSoundId, 0);
	if(D_00DE0120.aDSBuffers[lolo.local_2]) {
		DX_SND_SETPOSITION(D_00DE0120.aDSBuffers[lolo.local_2], 0);
		if(DX_SND_PLAY(D_00DE0120.aDSBuffers[lolo.local_2], lolo.local_1->bLooping) == -1) {
			//failed: try another time
			DX_SND_RELEASE(D_00DE0120.aDSBuffers[lolo.local_2]);
			D_00DE0120.aDSBuffers[lolo.local_2] = 0;
			sound_load(nSoundId, 0);
			DX_SND_PLAY(D_00DE0120.aDSBuffers[lolo.local_2], lolo.local_1->bLooping);
		}
	}
}

//sound:stop[submarine]
void C_0074908D(int nSoundId/*bp08*/) {
	int local_1;

	if(D_00DE0120.dwInitialized == 0)
		return;
	local_1 = nSoundId - 1;
	if(local_1 < 0 || local_1 > NUM_SOUNDS)
		return;
	if(D_00DE0120.aDSBuffers[local_1]) {
		DX_SND_STOP(D_00DE0120.aDSBuffers[local_1]);
		DX_SND_SETPOSITION(D_00DE0120.aDSBuffers[local_1], 0);
	}
}

//sound:pause[submarine]
void C_007490EF(int nSoundId/*bp08*/) {
	int local_1;

	if(D_00DE0120.dwInitialized == 0)
		return;
	local_1 = nSoundId - 1;
	if(local_1 < 0 || local_1 > NUM_SOUNDS)
		return;
	if(D_00DE0120.aDSBuffers[local_1]) {
		DX_SND_STOP(D_00DE0120.aDSBuffers[local_1]);
	}
}

//sound:resume[submarine]
void C_0074913C(int nSoundId/*bp08*/) {
	int local_1;

	if(D_00DE0120.dwInitialized == 0)
		return;
	local_1 = nSoundId - 1;
	if(local_1 < 0 || local_1 > NUM_SOUNDS)
		return;
	if(D_00DE0120.aDSBuffers[local_1]) {
		if(D_00DE0120.aSoundInfos[local_1].bLooping) {
			DX_SND_PLAY(D_00DE0120.aDSBuffers[local_1], DSBPLAY_LOOPING/*1*/);
		} else {
			if(DX_SND_GETPOSITION(D_00DE0120.aDSBuffers[local_1]) != 0)
				DX_SND_PLAY(D_00DE0120.aDSBuffers[local_1], 0);
		}
	}
}

//sound:set volume[submarine]
void C_007491CB(int nSoundId/*bp08*/, unsigned char bp0c) {
	int local_1;

	if(D_00DE0120.dwInitialized == 0)
		return;
	local_1 = nSoundId - 1;
	if(local_1 < 0 || local_1 > NUM_SOUNDS)
		return;
	if(bp0c > 0x7f)
		bp0c = 0x7f;
	if(D_00DE0120.aDSBuffers[local_1]) {
		bp0c = (D_00DE0120.dwSFXVolume * bp0c) / 100;
		DX_SND_SETVOLUME(D_00DE0120.aDSBuffers[local_1], D_00967660[bp0c]);
	}
}

void __00749257(int nSoundId/*bp08*/, unsigned char dwPan/*bp0c*/) {
	int local_1;

	if(D_00DE0120.dwInitialized == 0)
		return;
	local_1 = nSoundId - 1;
	if(local_1 < 0 || local_1 > NUM_SOUNDS)
		return;
	if(dwPan > 0x7f)
		dwPan = 0x7f;
	if(D_00DE0120.aDSBuffers[local_1])
		DX_SND_SETPAN(D_00DE0120.aDSBuffers[local_1], D_00967860[dwPan] * D_00DE0120.dwPanReverse);
}

void __007492CD(int nSoundId/*bp08*/, unsigned char dwFreq/*bp0c*/) {
	int local_1;

	if(D_00DE0120.dwInitialized == 0)
		return;
	local_1 = nSoundId - 1;
	if(local_1 < 0 || local_1 > NUM_SOUNDS)
		return;
	if(D_00DE0120.aDSBuffers[local_1])
		DX_SND_SETFREQUENCY(D_00DE0120.aDSBuffers[local_1], C_007483FA(dwFreq, D_00DE0120.aSoundInfos[local_1].lpWaveFormatEx->nSamplesPerSec));//compute frequency?
}

//sound:set SFX volume?
void C_0074933D(int bp08) {
	D_00DE0120.dwSFXVolume = bp08;
}

//sound:set MUSIC volume?
void C_0074934A(int bp08) {
	D_00DE0120.dwVolumeMusic = bp08;
	C_00748669(D_00DE6580.cur);//sound:"set music volume"
}

//sound:get SFX volume?
int C_00749366() {
	return D_00DE0120.dwSFXVolume;
}

//sound:get MUSIC volume?
int C_00749370() {
	return D_00DE0120.dwVolumeMusic;
}

int __0074937A() {
	return 0;
}

int __00749381() {
	return 0;
}

void __00749388() {
}

//[battle]
/*0074938D*/void sound_group_init(struct t_sound_thread_10 **bp08) {
	int i;

	memset(D_00DE0020, 0, 0x10 * sizeof(struct t_sound_thread_10));
	for(i = 0; i < 0x10; i ++) {
		if(bp08[i] == 0)
			break;
		D_00DE0020[i] = *(bp08[i]);
	}//end for
	C_007499C9(D_00DE0020);//sound_thread:start?
}

//[battle]
/*00749404*/void sound_group_play(unsigned char dwPan/*bp08*/, int dwGroupId/*bp0c*/) {
	int i;

	C_00749C0D(dwGroupId);//sound_thread:wait thread?
	for(i = 0; i < NUM_THREADSOUNDS; i ++) {
		D_00DDFFF0.aSoundId[i] = D_00DE0020[dwGroupId].aSoundId[i];
		C_00748D69(D_00DDFFF0.aSoundId[i], dwPan, 0x7f, 0);//sound:start[submarine]
	}//end for
}

int __00749467(int nSoundId/*bp08*/) {
	struct {
		int dwStatus;//local_2
		int local_1;
	}lolo;

	lolo.local_1 = nSoundId - 1;
	if(lolo.local_1 < 0 || lolo.local_1 > NUM_SOUNDS)
		return 0;
	if(D_00DE0120.aDSBuffers[lolo.local_1]) {
		D_00DE0120.aDSBuffers[lolo.local_1]->GetStatus((LPDWORD)&lolo.dwStatus);
		return lolo.dwStatus & DSBSTATUS_PLAYING;
	}

	return 0;
}

//release "D_00DE0120.f_6274"[safe]
void C_007494C2() {
	EnterCriticalSection(&D_00DE0008);
	C_00746D3D(&D_00DE0120.f_6274);//relase "struct tStream" obj?
	LeaveCriticalSection(&D_00DE0008);
}

//release "D_00DE0120.f_61b8"[safe]
void C_007494EA() {
	EnterCriticalSection(&D_00DE6568);
	C_00746D3D(&D_00DE0120.f_61b8);//relase "struct tStream" obj?
	LeaveCriticalSection(&D_00DE6568);
}

//registry:wave_music ENABLED/DISABLED?
void C_00749512() {
	struct {
		char local_11[20];
		DWORD local_6;
		char local_5[11]; char _ocal_5[1];
		DWORD local_2;
		HKEY hKey;//local_1
	}lolo;

	D_00DDFFE4 = 0;
	if(RegOpenKeyEx(HKEY_LOCAL_MACHINE, D_007B7E70, 0, 0x20019, &lolo.hKey) == 0) {
		lolo.local_2 = 0x100;
		memcpy(lolo.local_5, "wave_music", 11);//char local_5[] = "wave_music";
		if(RegQueryValueEx(lolo.hKey, lolo.local_5, 0, &lolo.local_6, (LPBYTE)&lolo.local_11, &lolo.local_2) == 0) {
			if(strcmp(lolo.local_11, "DISABLED") == 0)
				D_00DDFFE4 = 0;
			if(strcmp(lolo.local_11, "ENABLED") == 0)
				D_00DDFFE4 = 1;
		}
		RegCloseKey(lolo.hKey);
	}
}

int __007495DD() {
	struct {
		int local_2;
		int i;//local_1
	}lolo;
	
	lolo.local_2 = 0;
	if(D_00DE0120.dwInitialized == 0)
		return 0;
	if(D_00DE0120.f_6274.pDSBuffer)
		return 1;
	for(lolo.i = 0; lolo.i < NUM_CHANNELS; lolo.i ++) {
		if(D_00DE0120.aChannels[lolo.i].pDSBuffer_main)
			if(DX_SND_GETPOSITION(D_00DE0120.aChannels[lolo.i].pDSBuffer_main) != 0)
				return 1;
	}//end for

	return 0;
}

void C_00749656(struct tSoundInfo *bp08, struct tChannel *pChannel/*bp0c*/) {
	struct {
		WAVEFORMATEX local_11; char _ocal_11[2];
		int local_6;
		unsigned char *local_5;
		int local_4;
		int local_3;
		struct tSoundInfo *local_2;
		void *local_1;
	}lolo;
	
	lolo.local_2 = bp08;
	if(DX_SND_LOCK(pChannel->pDSBuffer_main, lolo.local_2->cbLength, (LPVOID *)&lolo.local_5, (LPDWORD)&lolo.local_3, 0, 0, 0)) {
		lolo.local_6 = lolo.local_2->dwLoopEnd - lolo.local_2->dwLoopStart_2;
		C_0074A910(lolo.local_2->cbLength, bp08->lpWaveFormatEx, &lolo.local_11);//acm:init WAVEFORMATEX?
		pChannel->pDSBuffer_loop = DX_SND_CREATEBUFFER(lolo.local_6, &lolo.local_11);
		if(pChannel->pDSBuffer_loop) {
			if(DX_SND_LOCK(pChannel->pDSBuffer_loop, lolo.local_6, &lolo.local_1, (LPDWORD)&lolo.local_4, 0, 0, 0)) {
				memcpy(lolo.local_1, lolo.local_5 + lolo.local_2->dwLoopStart_2, lolo.local_6);
				DX_SND_UNLOCK(pChannel->pDSBuffer_loop, lolo.local_1, lolo.local_4, 0, 0);
			}
		}
		DX_SND_UNLOCK(pChannel->pDSBuffer_main, lolo.local_5, lolo.local_3, 0, 0);
	}
}

//(a time event)for DX_SND?
//"loop callback"
void CALLBACK C_00749754(UINT uTimerID, UINT uMsg, DWORD dwUser, DWORD dw1, DWORD dw2) {
	struct tChannel *pChannel;

	pChannel = (struct tChannel *)dwUser;

	EnterCriticalSection(&D_00DE6598);
	if(pChannel->f_4c && pChannel->pDSBuffer_loop) {
		//-- start loop sound --
		DX_SND_PLAY(pChannel->pDSBuffer_loop, DSBPLAY_LOOPING/*1*/);
		DX_SND_STOP(pChannel->pDSBuffer_main);
	}
	LeaveCriticalSection(&D_00DE6598);
}

////////////////////////////////////////
//for battle:backup channels?
////////////////////////////////////////

//sound:(called before battle)
void C_007497AC() {
	int i;

	if(D_00DE0120.dwInitialized == 0)
		return;
	for(i = 0; i < NUM_CHANNELS; i ++) {
		D_00DE0120.aChannels[i].nBackupSoundId = 0;
		if(D_00DE0120.aChannels[i].vol.dst == 0) {
			C_00745160(0x40, 0, i + 1);//sound:play SFX
			continue;
		}
		if(D_00DE0120.aChannels[i].pDSBuffer_main && D_00DE0120.aSoundInfos[i].bLooping) {
			if(DX_SND_GETPOSITION(D_00DE0120.aChannels[i].pDSBuffer_main)) {
				D_00DE0120.aChannels[i].nBackupSoundId = D_00DE0120.aChannels[i].nSoundId;
			} else if(D_00DE0120.aChannels[i].pDSBuffer_loop && DX_SND_GETPOSITION(D_00DE0120.aChannels[i].pDSBuffer_loop)) {
				D_00DE0120.aChannels[i].nBackupSoundId = D_00DE0120.aChannels[i].nSoundId;
			}
		}
	}//end for
}

//sound:(called after battle)
void C_007498AF() {
	int i;

	if(D_00DE0120.dwInitialized == 0)
		return;
	for(i = 0; i < NUM_CHANNELS; i ++)
		C_00745160(0x40, D_00DE0120.aChannels[i].nBackupSoundId, i + 1);//sound:play SFX
}

//sound:(called by field:reset)
void C_007498FA() {
	int i;

	if(D_00DE0120.dwInitialized == 0)
		return;
	for(i = 0; i < NUM_CHANNELS; i ++)
		D_00DE0120.aChannels[i].nBackupSoundId = 0;
}
