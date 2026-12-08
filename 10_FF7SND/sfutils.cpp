/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\sound\\creative\\sfutils.cpp"

#include "../ff7.h"
////////////////////////////////////////
//found a lot of infos at:
//	https://github.com/kxproject/kx-audio-driver/blob/master/h/sfman/SFMAN.H
#define SFMANCAP_DYNAMIC_MEM_CAP    0x80000000
#define SFMANCAP_SOFTWARE_SYNTH_CAP 0x40000000

enum INTERFACEID {
	ID_SFMANL100API = 0x00010000,
	ID_SFMANL101API = 0x00010001,
};

#pragma pack(2)

typedef struct {//size 4
	/*00*/WORD m_BankIndex;
	/*02*/WORD m_PresetIndex;
} CSFMIDILocation, SFMIDILOCATION, *PSFMIDILOCATION ;

typedef struct {//size 0x66
	/*00*/WORD m_SizeOf;          /* sizeof this structure */
	/*02*/DWORD m_RouterID;       /* SF Device Router ID */
	/*06*/DWORD m_DevCaps;        /* Capabilities */
	/*0a*/DWORD m_MoreDevCaps;    /* More capabilities */
	/*0e*/DWORD m_RomID;          /* ID for a Sound ROM used in a device */
	/*12*/DWORD m_RomVer;         /* Version for a Sound ROM used in a device */
	/*16*/CHAR m_DevName[40];     /* MMSystem name for MIDI Output Device */
	/*3e*/CHAR m_DevMgrName[20];  /* File Name of the Device Manager DLL. */
	/*52*/CHAR m_DevMgrEntry[20]; /* Entry point inside the Device Manager DLL*/
} CSFCapsObject , *PSFCAPSOBJECT ;

struct t_sfutils_418 {//size 0x418
	/*000*/unsigned short f_000;//m_BankIndex
	/*002*/char __002[2];//pad
	/*004*/char f_004[0x80];//m_Buffer
	/*084*/char __084[0x390];
	/*414*/struct t_sfutils_418 *f_414;//next
};

typedef struct {//size 0xe
	/*00*/DWORD m_Size; /* The size of the buffer attached */
	/*04*/LPSTR m_Buffer; /* The pointer to the buffer itself */
	/*08*/DWORD m_SizeUsed; /* The number of buffer characters used by DLL */
	/*0c*/WORD m_Flag; /* Scratch Variable */
} CSFBufferObject, *PSFBUFFEROBJECT;

#pragma pack(1)

typedef struct SFMANL101APITAG {
	/*00*/int (*SF_GetNumDevs)(unsigned short *);
	/*04*/int (*SF_GetDevCaps)(SFDEVINDEX, PSFCAPSOBJECT);
	/*08*/char SF_GetRouterID[4];
	/*0c*/char SF_IsDeviceFree[4];
	/*10*/int (*SF_Open)(SFDEVINDEX);
	/*14*/int (*SF_Close)(SFDEVINDEX);
	/*18*/int (*SF_IsMIDIBankUsed)(SFDEVINDEX, unsigned short *);
	/*1c*/void (*SF_QueryStaticSampleMemorySize)(SFDEVINDEX, unsigned *, int *);
	/*20*/char SF_GetAllSynthEmulations[4];
	/*24*/int (*SF_GetSynthEmulation)(SFDEVINDEX, PSFBUFFEROBJECT);
	/*28*/int (*SF_SelectSynthEmulation)(SFDEVINDEX, unsigned short);
	/*2c*/int (*SF_LoadBank)(SFDEVINDEX, PSFMIDILOCATION, PSFBUFFEROBJECT);
	/*30*/char SF_GetLoadedBankDescriptor[4];
	/*34*/int (*SF_GetLoadedBankPathname)(SFDEVINDEX, PSFMIDILOCATION, PSFBUFFEROBJECT);
	/*38*/int (*SF_ClearLoadedBank)(SFDEVINDEX, PSFMIDILOCATION );
	/*3c*/int (*SF_LoadPreset)(SFDEVINDEX, PSFMIDILOCATION, PSFMIDILOCATION, PSFBUFFEROBJECT);
	/*40*/char SF_GetLoadedPresetDescriptor[4];
	/*44*/int (*SF_ClearLoadedPreset)(SFDEVINDEX, PSFMIDILOCATION);
	/*48*//*SF_LoadWaveform*/
	/*4c*//*SF_ClearLoadedWaveform*/
	/*50*//*SF_DeviceSpecificMessage*/
} SFMANL101API, *PSFMANL101API;

typedef struct SFMANAGERTAG {
	/*00*/LRESULT (CDECL *SF_QueryInterface)(enum INTERFACEID, PSFMANL101API *);
} SFMANAGER, *PSFMANAGER;
////////////////////////////////////////
HMODULE D_00DE6774;
unsigned short D_00DE6778;
unsigned short D_00DE677C;
//00DE6780
PSFMANL101API D_00DE6784;
//00DE6788
PSFMANAGER D_00DE678C;
struct t_sfutils_418 *D_00DE6790;
////////////////////////////////////////

//sfutils:load SFMAN32.DLL
int C_0074ADE0() {
	D_00DE6774 = LoadLibrary("SFMAN32.DLL");
	if(D_00DE6774 == 0)
		return 0;
	D_00DE678C = (PSFMANAGER)GetProcAddress(D_00DE6774, "SFManager");
	if(D_00DE678C == 0) {
		FreeLibrary(D_00DE6774);
		return 0;
	}
	int local_1 = D_00DE678C->SF_QueryInterface(ID_SFMANL101API, &D_00DE6784);
	if(D_00DE6784 == 0) {
		FreeLibrary(D_00DE6774);
		return 0;
	}

	return 1;
}

SFDEVINDEX __0074AE6B(unsigned *bp08, unsigned short *bp0c, unsigned *bp10) {
	SFDEVINDEX local_1;

	if(C_0074ADE0()) {
		local_1 = C_0074AFBA(bp08, bp10);
		if(local_1 == 0xffff)
			return local_1;
		*bp0c = C_0074B746(local_1);
		C_0074AF7D(local_1);
		C_0074B275(local_1);
		C_0074AF09(local_1);//sfutils:SF_GetSynthEmulation
		C_0074B3AF(local_1);//sfutils:SF_ClearLoadedBank
		C_0074AF93(local_1);//sfutils:SF_Close

		return local_1;
	}

	return 0xffff;
}

//sfutils:SF_GetSynthEmulation
int C_0074AF09(SFDEVINDEX bp08) {
	struct {
		CSFBufferObject local_69; char _ocal_69[2];
		char local_65[0x100];
		int local_1;
	}lolo;

	lolo.local_69.m_Size = 0xff;
	lolo.local_69.m_Buffer = lolo.local_65;
	lolo.local_1 = D_00DE6784->SF_GetSynthEmulation(bp08, &lolo.local_69);
	D_00DE677C = lolo.local_69.m_Flag;

	return lolo.local_1;
}

//sfutils:SF_SelectSynthEmulation
int C_0074AF57(SFDEVINDEX bp08) {
	int local_1;
	
	local_1 = D_00DE6784->SF_SelectSynthEmulation(bp08, D_00DE677C);

	return local_1;
}

int C_0074AF7D(SFDEVINDEX bp08) {
	return D_00DE6784->SF_Open(bp08);
}

//sfutils:SF_Close
int C_0074AF93(SFDEVINDEX bp08) {
	return D_00DE6784->SF_Close(bp08);
}

//sfutils:free library
void C_0074AFA9(SFDEVINDEX _p08) {
	FreeLibrary(D_00DE6774);
}

SFDEVINDEX C_0074AFBA(unsigned *bp08, unsigned *bp0c) {
	struct {
		CSFCapsObject local_45; char _ocal_45[2];
		unsigned local_19[8];
		SFDEVINDEX local_11; char _ocal_11[2];
		unsigned local_10;
		SFDEVINDEX local_9; char _ocal_9[2];
		int local_8;
		unsigned local_7;
		unsigned local_6;
		unsigned local_5;
		unsigned short local_4; char _ocal_4[2];
		unsigned local_3;
		int local_2;
		int local_1;
	}lolo;

	lolo.local_2 = 0x80;
	lolo.local_3 = 0x40;
	lolo.local_6 = 0x20;
	lolo.local_10 = 0x80000;
	lolo.local_1 = D_00DE6784->SF_GetNumDevs(&D_00DE6778);
	if(D_00DE6778 == 0)
		return 0xffff;
	lolo.local_7 = 0;
	lolo.local_11 = 0xffff;
	for(lolo.local_9 = 0; lolo.local_9 < D_00DE6778; lolo.local_9 ++) {
		lolo.local_19[lolo.local_9] = 0;
		memset(&lolo.local_45, 0, sizeof(CSFCapsObject));
		lolo.local_45.m_SizeOf = sizeof(CSFCapsObject);
		D_00DE6784->SF_GetDevCaps(lolo.local_9, &lolo.local_45);
		if((lolo.local_45.m_DevCaps & SFMANCAP_SOFTWARE_SYNTH_CAP) == 0) {//else 0074B168
			if((lolo.local_45.m_DevCaps & SFMANCAP_DYNAMIC_MEM_CAP) == 0) {//else 0074B151
				if(C_0074AF7D(lolo.local_9))
					continue;
				D_00DE6784->SF_QueryStaticSampleMemorySize(lolo.local_9, &lolo.local_5, &lolo.local_8);
				if(lolo.local_5 > lolo.local_7)
					lolo.local_7 = lolo.local_5;
				lolo.local_19[lolo.local_9] = (lolo.local_5 / lolo.local_10) & 0xff;
				lolo.local_19[lolo.local_9] += lolo.local_3;
				if(lolo.local_19[lolo.local_9] == lolo.local_3)
					lolo.local_19[lolo.local_9] = 0;
				C_0074AF93(lolo.local_9);//sfutils:SF_Close
			} else {
				lolo.local_19[lolo.local_9] = lolo.local_2 & 0xff;
			}
		} else {
			lolo.local_19[lolo.local_9] = 0;
		}
	}//end for
	lolo.local_4 = D_00DE6778;
	while(lolo.local_4 > 0) {
		lolo.local_11 = 0;
		lolo.local_4 --;
		for(lolo.local_9 = 0; lolo.local_9 < D_00DE6778; lolo.local_9 ++) {
			if(lolo.local_19[lolo.local_9] > lolo.local_19[lolo.local_11])
				lolo.local_11 = lolo.local_9;
		}//end for
		if(C_0074AF7D(lolo.local_11))
			lolo.local_19[lolo.local_11] = 0;
		else
			lolo.local_4 = 0;
	}//end while
	if(lolo.local_6 == lolo.local_19[lolo.local_11]) {
		*bp0c = 0;
		*bp08 = 0;
	} else {
		*bp0c = 1;
		*bp08 = lolo.local_7;
	}
	C_0074AF93(lolo.local_11);//sfutils:SF_Close

	return lolo.local_11;
}

int C_0074B679(SFDEVINDEX, unsigned short, char *);

int C_0074B275(SFDEVINDEX bp08) {
	struct {
		struct t_sfutils_418 *local_5;
		unsigned short local_4; char _ocal_4[2];
		unsigned short local_3; char _ocal_3[2];
		struct t_sfutils_418 *local_2;
		char *local_1;
	}lolo;

	lolo.local_2 = 0;
	for(lolo.local_4 = 1; lolo.local_4 < 0x80; lolo.local_4 ++) {
		lolo.local_3 = lolo.local_4;
		if(D_00DE6784->SF_IsMIDIBankUsed(bp08, &lolo.local_3) != -1 && lolo.local_4 == lolo.local_3) {
			lolo.local_5 = (struct t_sfutils_418 *)mem_malloc(sizeof(struct t_sfutils_418), __FF7FILE__, 0x139);
			if(lolo.local_5 == 0) {
				lolo.local_5 = D_00DE6790;
				while(lolo.local_5) {
					mem_free(lolo.local_5, __FF7FILE__, 0x141);
					lolo.local_5 = lolo.local_5->f_414;
				}//end while
				return 0;
			}
			lolo.local_5->f_414 = 0;
			lolo.local_5->f_000 = lolo.local_3;
			lolo.local_1 = lolo.local_5->f_004;
			C_0074B679(bp08, lolo.local_3, lolo.local_1);
			if(D_00DE6790 == 0)
				D_00DE6790 = lolo.local_5;
			if(lolo.local_2)
				lolo.local_2->f_414 = lolo.local_5;
			lolo.local_2 = lolo.local_5;
		}
	}//end for

	return 1;
}

//sfutils:SF_ClearLoadedBank
int C_0074B3AF(SFDEVINDEX bp08) {
	struct {
		unsigned short local_3; char _ocal_3[2];
		int local_2;
		SFMIDILOCATION local_1;
	}lolo;

	memset(&lolo.local_1, 0, sizeof(SFMIDILOCATION));
	lolo.local_1.m_BankIndex = 0;
	lolo.local_2 = D_00DE6784->SF_ClearLoadedBank(bp08, &lolo.local_1);
	if(lolo.local_2)
		return lolo.local_2;
	lolo.local_3 = 1;
	while(lolo.local_3 < 0x80) {
		lolo.local_1.m_BankIndex = lolo.local_3;
		lolo.local_3 ++;
		lolo.local_2 = D_00DE6784->SF_ClearLoadedBank(bp08, &lolo.local_1);
		if(lolo.local_2)
			return lolo.local_2;
	}//end while

	return lolo.local_2;
}

//sfutils:SF_LoadBank(2)
int C_0074B438(SFDEVINDEX bp08) {
	struct {
		struct t_sfutils_418 *local_2;
		struct t_sfutils_418 *local_1;
	}lolo;

	if(D_00DE6790 == 0)
		return 0;
	lolo.local_2 = D_00DE6790;
	while(lolo.local_2) {
		if(C_0074B4B4(bp08, lolo.local_2->f_000, lolo.local_2->f_004))//sfutils:SF_LoadBank
			return 0;
		lolo.local_1 = lolo.local_2->f_414;
		mem_free(lolo.local_2, __FF7FILE__, 0x195);
		lolo.local_2 = lolo.local_1;
	}//end while

	return 1;
}

//sfutils:SF_LoadBank
int C_0074B4B4(unsigned/*?!?*/ bp08, unsigned short bp0c, char *bp10) {
	struct {
		CSFBufferObject local_5; char _ocal_5_[2];
		SFMIDILOCATION local_1;
	}lolo;

	lolo.local_5.m_Size = 0x80;
	lolo.local_5.m_Flag = 0;
	lolo.local_5.m_Buffer = bp10;
	memset(&lolo.local_1, 0, sizeof(SFMIDILOCATION));
	lolo.local_1.m_BankIndex = bp0c;

	return D_00DE6784->SF_LoadBank(bp08, &lolo.local_1, &lolo.local_5);
}

//sfutils:SF_LoadPreset
int C_0074B4F6(SFDEVINDEX bp08, unsigned short bp0c, unsigned short bp10, unsigned short bp14, unsigned short bp18, const char *bp1c) {
	struct {
		SFMIDILOCATION local_136;
		SFMIDILOCATION local_135;
		CSFBufferObject local_134; char _ocal_134[2];
		char local_130[512 + 4];
		int local_1;
	}lolo;

	lolo.local_136.m_BankIndex = bp0c;
	lolo.local_136.m_PresetIndex = bp10;
	lolo.local_135.m_BankIndex = bp14;
	lolo.local_135.m_PresetIndex = bp18;
	lolo.local_134.m_Size = 512 + 4;
	lolo.local_134.m_Flag = 0;
	lolo.local_134.m_Buffer = lolo.local_130;
	strcpy(lolo.local_134.m_Buffer, bp1c);
	lolo.local_1 = D_00DE6784->SF_LoadPreset(bp08, &lolo.local_136, &lolo.local_135, &lolo.local_134);

	return lolo.local_1;
}

int __0074B5A4(SFDEVINDEX bp08, int bp0c, char *bp10) {
	struct {
		CSFBufferObject local_7; char _ocal_7[2];
		SFMIDILOCATION local_3;
		SFMIDILOCATION local_2;
		int local_1;
	}lolo;

	lolo.local_7.m_Size = 0x80;
	lolo.local_7.m_Flag = 0;
	lolo.local_7.m_Buffer = bp10;
	memset(&lolo.local_3, 0, sizeof(SFMIDILOCATION));
	memset(&lolo.local_2, 0, sizeof(SFMIDILOCATION));
	lolo.local_3.m_BankIndex = 0x8000;
	lolo.local_2.m_BankIndex = 0x8000;
	for(lolo.local_3.m_PresetIndex = 0; lolo.local_3.m_PresetIndex < 10; lolo.local_3.m_PresetIndex ++) {
		lolo.local_2.m_PresetIndex = lolo.local_3.m_PresetIndex;
		lolo.local_1 = D_00DE6784->SF_LoadPreset(bp08, &lolo.local_3, &lolo.local_2, &lolo.local_7);
		if(lolo.local_1 == 0)
			return lolo.local_1;
	}//end for

	return lolo.local_1;
}

int __0074B631(SFDEVINDEX bp08, char *bp0c, int bp10, unsigned short bp14) {
	struct {
		CSFBufferObject local_6; char _ocal_6[2];
		SFMIDILOCATION local_2;
		int local_1;
	}lolo;

	lolo.local_6.m_Size = 0x80;
	lolo.local_6.m_Flag = 0;
	lolo.local_6.m_Buffer = bp0c;
	memset(&lolo.local_2, 0, sizeof(SFMIDILOCATION));
	lolo.local_2.m_BankIndex = bp14;
	lolo.local_1 = D_00DE6784->SF_LoadBank(bp08, &lolo.local_2, &lolo.local_6);

	return lolo.local_1;
}

int C_0074B679(SFDEVINDEX bp08, unsigned short bp0c, char *bp10) {
	struct {
		CSFBufferObject local_6; char _ocal_6[2];
		int local_2;
		SFMIDILOCATION local_1;
	}lolo;

	if(bp0c == 0)
		return 0;
	memset(&lolo.local_6, 0, sizeof(CSFBufferObject));
	memset(&lolo.local_1, 0, sizeof(SFMIDILOCATION));
	lolo.local_6.m_Buffer = bp10;
	lolo.local_6.m_Size = 0x80;
	lolo.local_1.m_BankIndex = bp0c;
	lolo.local_2 = D_00DE6784->SF_GetLoadedBankPathname(bp08, &lolo.local_1, &lolo.local_6);
	OutputDebugString(C_0074B96C(lolo.local_2));

	return lolo.local_2;
}

//sfutils:SF_QueryStaticSampleMemorySize
int C_0074B6EE(SFDEVINDEX bp08, unsigned *bp0c, unsigned *bp10) {
	CSFCapsObject local_26;

	memset(&local_26, 0, sizeof(CSFCapsObject));
	if(local_26.m_DevCaps & SFMANCAP_DYNAMIC_MEM_CAP)
		return 0;
	D_00DE6784->SF_QueryStaticSampleMemorySize(bp08, bp0c, (int *)bp10);
	if(*bp10 == *bp0c)
		return 1;

	return 0;
}

int C_0074B746(SFDEVINDEX bp08) {
	struct {
		MIDIOUTCAPS local_41;
		CSFCapsObject local_28; char _ocal_28[2];
		unsigned local_2;
		unsigned local_1;
	}lolo;

	if(D_00DE6784->SF_GetDevCaps(bp08, &lolo.local_28))
		return 0xffff;
	lolo.local_2 = midiOutGetNumDevs();
	for(lolo.local_1 = 0; lolo.local_1 < lolo.local_2; lolo.local_1 ++) {
		if(midiOutGetDevCaps(lolo.local_1, &lolo.local_41, sizeof(MIDIOUTCAPS)))
			return 0xffff;
		if(strcmp(lolo.local_41.szPname, lolo.local_28.m_DevName) == 0)
			return lolo.local_1;

	}//end for

	return 0xffff;
}

int C_0074B860() {
	unsigned short local_1;

	D_00DE6784->SF_GetNumDevs(&local_1);

	return local_1;
}

//sfutils:SF_ClearLoadedPreset
int C_0074B87F(SFDEVINDEX bp08) {
	SFMIDILOCATION local_2;

	memset(&local_2, 0, sizeof(SFMIDILOCATION));
	local_2.m_BankIndex = 0x8000;
	local_2.m_PresetIndex = 0;
	int local_1 = D_00DE6784->SF_ClearLoadedPreset(bp08, &local_2);

	return local_1;
}
