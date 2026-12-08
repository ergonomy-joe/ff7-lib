/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\sound\\dx_snd.cpp"

#include "../ff7.h"
////////////////////////////////////////
struct t_dx_snd_0c {//size 0xc
	/*00*/LPGUID lpGuid;
	/*04*/char *lpcstrDescription;
	/*08*/char *lpcstrModule;
};
////////////////////////////////////////
struct t_dx_snd_0c D_00DE6618[0x14];
int D_00DE6708;
//00DE670C
DSCAPS D_00DE6710;//0x60
LPDIRECTSOUND D_00DE6770;
////////////////////////////////////////
BOOL CALLBACK DX_0074A216(LPGUID, LPCSTR, LPCSTR, LPVOID);

/*0074A0F0*/int DX_SND_ENUMERATE(struct t_dx_snd_0c **bp08) {
	*bp08 = D_00DE6618;
	D_00DE6708 = 0;
	C_0074AD6D(DirectSoundEnumerate(DX_0074A216, 0), __FF7FILE__, 0x11);

	return D_00DE6708;
}

//(unused)
void DX_0074A129() {
	int i;

	if(D_00DE6708 == 0)
		return;
	for(i = 0; i < D_00DE6708; i ++) {
		if(D_00DE6618[i].lpGuid) {
			mem_free(D_00DE6618[i].lpGuid, __FF7FILE__, 0x1e);
			D_00DE6618[i].lpGuid = 0;
		}
		if(D_00DE6618[i].lpcstrDescription) {
			mem_free(D_00DE6618[i].lpcstrDescription, __FF7FILE__, 0x23);
			D_00DE6618[i].lpcstrDescription = 0;
		}
		if(D_00DE6618[i].lpcstrModule) {
			mem_free(D_00DE6618[i].lpcstrModule, __FF7FILE__, 0x28);
			D_00DE6618[i].lpcstrModule = 0;
		}
	}
}

//enumerate callback?
BOOL CALLBACK DX_0074A216(LPGUID lpGuid, LPCSTR lpcstrDescription, LPCSTR lpcstrModule, LPVOID lpContext) {
	D_00DE6618[D_00DE6708].lpGuid = 0;
	if(lpGuid) {
		D_00DE6618[D_00DE6708].lpGuid = (LPGUID)mem_malloc(sizeof(GUID), __FF7FILE__, 0x33);
		memcpy(D_00DE6618[D_00DE6708].lpGuid, lpGuid, sizeof(GUID));
	}

	D_00DE6618[D_00DE6708].lpcstrDescription = (char *)mem_malloc(strlen(lpcstrDescription) + 1, __FF7FILE__, 0x36);
	if(D_00DE6618[D_00DE6708].lpcstrDescription)
		strcpy(D_00DE6618[D_00DE6708].lpcstrDescription, lpcstrDescription);

	D_00DE6618[D_00DE6708].lpcstrModule = (char *)mem_malloc(strlen(lpcstrModule) + 1, __FF7FILE__, 0x38);
	if(D_00DE6618[D_00DE6708].lpcstrModule)
		strcpy(D_00DE6618[D_00DE6708].lpcstrModule, lpcstrModule);

	D_00DE6708 ++;

	return TRUE;
}

/*0074A36B*/int DX_SND_INIT(HWND hWnd/*bp08*/, LPGUID lpGuid/*bp0c*/) {
	int dwResult;

	dwResult = 0;
	if(C_0074AD6D(DirectSoundCreate(lpGuid, &D_00DE6770, 0), __FF7FILE__, 0x44)) {//else 0074A3ED
		if(C_0074AD6D(D_00DE6770->SetCooperativeLevel(hWnd, DSSCL_EXCLUSIVE/*3*/), __FF7FILE__, 0x49)) {//else 0074A3CF
			dwResult = 1;
		} else {
			D_00DE6770->Release();
			D_00DE6770 = 0;
		}
	} else {
		D_00DE6770 = 0;
	}

	return dwResult;
}

/*0074A3FE*/void DX_SND_CLEAN() {
	RELEASE(D_00DE6770);
}

//(unused)
/*0074A427*/LPDSCAPS DX_SND_GETCAPS() {
	D_00DE6710.dwSize = sizeof(DSCAPS);
	if(D_00DE6770) {
		if(C_0074AD6D(D_00DE6770->GetCaps(&D_00DE6710), __FF7FILE__, 0x6c) == 0)
			return 0;
	}

	return &D_00DE6710;
}

/*0074A472*/LPDIRECTSOUNDBUFFER DX_SND_CREATEPRIMARYBUFFER(LPWAVEFORMATEX bp08) {
	struct {
		DSBUFFERDESC local_6;
		LPDIRECTSOUNDBUFFER lpDSBuffer;
	}lolo;

	lolo.lpDSBuffer = 0;
	if(D_00DE6770) {
		lolo.local_6.dwSize = sizeof(DSBUFFERDESC);//0x14
		lolo.local_6.dwFlags = DSBCAPS_PRIMARYBUFFER;//1
#if (_MSC_VER < 1500)
		//
#else
		lolo.local_6.dwFlags |= DSBCAPS_CTRLVOLUME;
#endif
		lolo.local_6.dwBufferBytes = 0;
		lolo.local_6.lpwfxFormat = 0;
		lolo.local_6.dwReserved = 0;
		if(C_0074AD6D(D_00DE6770->CreateSoundBuffer(&lolo.local_6, &lolo.lpDSBuffer, 0), __FF7FILE__, 0x83)) {
			if(bp08)
				C_0074AD6D(lolo.lpDSBuffer->SetFormat(bp08), __FF7FILE__, 0x87);
			C_0074AD6D(lolo.lpDSBuffer->Play(0, 0, DSBPLAY_LOOPING/*1*/), __FF7FILE__, 0x8b);
		} else {
			lolo.lpDSBuffer = 0;
		}
	}

	return lolo.lpDSBuffer;
}

/*0074A540*/LPDIRECTSOUNDBUFFER DX_SND_CREATEBUFFER(int bp08, LPWAVEFORMATEX bp0c) {
	struct {
		DSBUFFERDESC local_6;
		LPDIRECTSOUNDBUFFER lpDSBuffer;
	}lolo;

	lolo.lpDSBuffer = 0;
	if(D_00DE6770) {
		lolo.local_6.dwSize = sizeof(DSBUFFERDESC);//0x14
		lolo.local_6.dwFlags = DSBCAPS_GETCURRENTPOSITION2|DSBCAPS_CTRLVOLUME|DSBCAPS_CTRLPAN|DSBCAPS_CTRLFREQUENCY|DSBCAPS_LOCSOFTWARE|DSBCAPS_STATIC;//0x100ea
		lolo.local_6.dwBufferBytes = bp08;
		lolo.local_6.lpwfxFormat = bp0c;
		lolo.local_6.dwReserved = 0;
		if(C_0074AD6D(D_00DE6770->CreateSoundBuffer(&lolo.local_6, &lolo.lpDSBuffer, 0), __FF7FILE__, 0xa5) == 0)
			lolo.lpDSBuffer = 0;
	}

	return lolo.lpDSBuffer;
}

/*0074A5B7*/LPDIRECTSOUNDBUFFER DX_SND_DUPLICATE(LPDIRECTSOUNDBUFFER bp08) {
	LPDIRECTSOUNDBUFFER lpDSBuffer;

	if(bp08 && D_00DE6770) {
		if(C_0074AD6D(D_00DE6770->DuplicateSoundBuffer(bp08, &lpDSBuffer), __FF7FILE__, 0xb6))
			return lpDSBuffer;
	}

	return 0;
}

/*0074A606*/void DX_SND_RELEASE(LPDIRECTSOUNDBUFFER bp08) {
	if(bp08)
		C_0074AD6D(bp08->Release(), __FF7FILE__, 0xc4);
}

/*0074A630*/int DX_SND_LOCK(LPDIRECTSOUNDBUFFER bp08, int bp0c, void **bp10, unsigned long *bp14, void **bp18, unsigned long *bp1c, int bp20) {
	HRESULT hResult;

	if(bp08) {
		hResult = bp08->Lock(bp20, bp0c, bp10, bp14, bp18, bp1c, 0);
		switch(hResult) {
			case DSERR_BUFFERLOST:
				if(C_0074AD6D(bp08->Restore(), __FF7FILE__, 0xd3)) {
					C_0074AD6D(bp08->Lock(bp20, bp0c, bp10, bp14, bp18, bp1c, 0), __FF7FILE__, 0xd6);
					return 1;
				}
			//break;
			case DS_OK:
				return 1;
		}
	}

	return 0;
}

/*0074A6F0*/void DX_SND_UNLOCK(LPDIRECTSOUNDBUFFER bp08, void *bp0c, unsigned long bp10, void *bp14, int bp18) {
	if(bp08)
		C_0074AD6D(bp08->Unlock(bp0c, bp10, bp14, bp18), __FF7FILE__, 0xe8);
}


/*0074A72A*/void DX_SND_SETPOSITION(LPDIRECTSOUNDBUFFER bp08, int dwPosition/*bp0c*/) {
	if(bp08)
		C_0074AD6D(bp08->SetCurrentPosition(dwPosition), __FF7FILE__, 0xf3);
}

/*0074A758*/int DX_SND_GETPOSITION(LPDIRECTSOUNDBUFFER bp08) {
	DWORD dwPosition;

	dwPosition = 0;
	if(bp08)
		C_0074AD6D(bp08->GetCurrentPosition(&dwPosition, 0), __FF7FILE__, 0xfd);

	return dwPosition;
}

/*0074A795*/int DX_SND_PLAY(LPDIRECTSOUNDBUFFER bp08, int bp0c) {
	HRESULT hResult;

	if(bp08) {
		hResult = bp08->Play(0, 0, bp0c);
		switch(hResult) {
			case DSERR_BUFFERLOST:
				C_0074AD6D(bp08->Restore(), __FF7FILE__, 0x10e);
				return -1;
			case DS_OK:
				return 1;
		}
	}

	return 0;
}

/*0074A800*/void DX_SND_STOP(LPDIRECTSOUNDBUFFER bp08) {
	if(bp08)
		C_0074AD6D(bp08->Stop(), __FF7FILE__, 0x11d);
}

/*0074A82A*/int DX_SND_SETPAN(LPDIRECTSOUNDBUFFER bp08, int dwPan/*bp0c*/) {
	if(dwPan < DSBPAN_LEFT || dwPan > DSBPAN_RIGHT)
		return 0;
	if(bp08)
		return C_0074AD6D(bp08->SetPan(dwPan), __FF7FILE__, 0x128);

	return 0;
}

/*0074A872*/int DX_SND_SETVOLUME(LPDIRECTSOUNDBUFFER bp08, int dwVolume/*bp0c*/) {
	if(dwVolume < DSBVOLUME_MIN || dwVolume > DSBVOLUME_MAX)
		return 0;
	if(bp08)
		return C_0074AD6D(bp08->SetVolume(dwVolume), __FF7FILE__, 0x135);

	return 0;
}

/*0074A8B7*/int DX_SND_SETFREQUENCY(LPDIRECTSOUNDBUFFER bp08, unsigned dwFrequency/*bp0c*/) {
	if(dwFrequency < DSBFREQUENCY_MIN || dwFrequency > DSBFREQUENCY_MAX)
		return 0;
	if(bp08)
		return C_0074AD6D(bp08->SetFrequency(dwFrequency), __FF7FILE__, 0x142);

	return 0;
}
