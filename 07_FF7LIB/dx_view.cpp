/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\dx_view.cpp"

#include "../ff7.h"

//dx_view:clean(1)?
void C_006A91F0(struct t_aa0 *bp08) {
	if(bp08 && bp08->lpD3DViewport) {
		if(bp08->lpD3DDevice)
			dx_dbg_Try(bp08->lpD3DDevice->DeleteViewport(bp08->lpD3DViewport), __FF7FILE__, 0x12);
		bp08->lpD3DViewport = 0;
	}
}

//dx_view:init(1)?
void C_006A9252(struct t_aa0 *bp08) {
	LPDIRECT3DVIEWPORT lpD3DViewport;

	if(bp08 && bp08->lpD3D && bp08->lpD3DDevice) {
		lpD3DViewport = 0;
		C_006A91F0(bp08);//dx_view:clean(1)?
		if(
			dx_dbg_Try(bp08->lpD3D->CreateViewport(&lpD3DViewport, 0), __FF7FILE__, 0x25) &&
			dx_dbg_Try(bp08->lpD3DDevice->AddViewport(lpD3DViewport), __FF7FILE__, 0x27)
		) bp08->lpD3DViewport = lpD3DViewport;
	}
}

//dx_view:set values(1)
void C_006A9305(int dwX/*bp08*/, int dwY/*bp0c*/, int dwWidth/*bp10*/, int dwHeight/*bp14*/, LPD3DVIEWPORT bp18) {
	float fAspect;

	C_006600F2(sizeof(D3DVIEWPORT), bp18);//mem:ZeroMem
	bp18->dwSize = sizeof(D3DVIEWPORT);//0x2c
	bp18->dwX = dwX;
	bp18->dwY = dwY;
	bp18->dwWidth = dwWidth;
	bp18->dwHeight = dwHeight;

	bp18->dvScaleX = bp18->dwWidth / 2.0f;
	if(C_00676578()->f_860 != 0)
		bp18->dvScaleY = C_00676578()->f_860 / 2.0f;
	else
		bp18->dvScaleY = bp18->dwHeight / 2.0f;
	bp18->dvMaxX = 1.0f;
	bp18->dvMaxY = 1.0f;
	if(C_00676578()->f_860 != 0) {
		fAspect = dwHeight / (float)dwWidth;
		bp18->dvMaxY = fAspect / 0.75f;
	}
	bp18->dvMinZ = 0.0f;
	bp18->dvMaxZ = 1.0f;
}

//dx_view:viewport reset(1)?
void C_006A93FA(LPD3DVIEWPORT bp08, struct t_aa0 *bp0c) {
	C_006A9305(0, 0, bp0c->dwDisplayWidth, bp0c->dwDisplayHeight, bp08);//dx_view:set values(1)
}

//dx_view:set something(1)?
void C_006A9423(LPD3DVIEWPORT bp08, struct t_aa0 *bp0c) {
	if(bp0c && bp0c->lpD3DViewport) {
		dx_dbg_Try(bp0c->lpD3DViewport->SetViewport(bp08), __FF7FILE__, 0x6c);
	}
}

//dx_view:calls "g_drv_viewport"
void C_006A9466(struct t_aa0 *bp08) {
	if(bp08 && bp08->lpD3DViewport) {
		g_drv_viewport(0, 0, bp08->dwDisplayWidth, bp08->dwDisplayHeight, bp08);
	}
}

//dx_view:clean(2)?
void C_006A94A1(struct t_aa0 *bp08) {
	if(bp08 && bp08->lpD3DViewport2) {
		if(bp08->lpD3DDevice2)
			dx_dbg_Try(bp08->lpD3DDevice2->DeleteViewport(bp08->lpD3DViewport2), __FF7FILE__, 0x82);
		bp08->lpD3DViewport2 = 0;
	}
}

//dx_view:init(2)?
void C_006A9506(struct t_aa0 *bp08) {
	LPDIRECT3DVIEWPORT2 lpD3DViewport2;

	if(bp08 && bp08->lpD3D2 && bp08->lpD3DDevice2) {
		lpD3DViewport2 = 0;
		C_006A94A1(bp08);
		if(
			dx_dbg_Try(bp08->lpD3D2->CreateViewport(&lpD3DViewport2, 0), __FF7FILE__, 0x95) &&
			dx_dbg_Try(bp08->lpD3DDevice2->AddViewport(lpD3DViewport2), __FF7FILE__, 0x97)
		) bp08->lpD3DViewport2 = lpD3DViewport2;
	}
}

//dx_view:set values(2)
void C_006A95BF(int dwX/*bp08*/, int dwY/*bp0c*/, int dwWidth/*bp10*/, int dwHeight/*bp14*/, LPD3DVIEWPORT2 lpD3DViewport2/*bp18*/) {
	float fAspect;

	C_006600F2(sizeof(D3DVIEWPORT2), lpD3DViewport2);//mem:ZeroMem
	lpD3DViewport2->dwSize = sizeof(D3DVIEWPORT2);//0x2c
	lpD3DViewport2->dwX = dwX;
	lpD3DViewport2->dwY = dwY;
	lpD3DViewport2->dwWidth = dwWidth;
	lpD3DViewport2->dwHeight = dwHeight;

	lpD3DViewport2->dvClipX = -1.0f;
	lpD3DViewport2->dvClipWidth = 2.0f;
	if(C_00676578()->f_860 != 0) {
		fAspect = (D3DVALUE)dwHeight / (D3DVALUE)dwWidth;
		lpD3DViewport2->dvClipHeight = (fAspect / 0.75f) * 2.0f;
		lpD3DViewport2->dvClipY = lpD3DViewport2->dvClipHeight / 2.0f;
	} else {
		lpD3DViewport2->dvClipHeight = 2.0f;
		lpD3DViewport2->dvClipY = lpD3DViewport2->dvClipHeight / 2.0f;
	}
	lpD3DViewport2->dvMinZ = 0.0f;
	lpD3DViewport2->dvMaxZ = 1.0f;
}

//dx_view:viewport reset(2)?
void C_006A9683(LPD3DVIEWPORT2 lpD3DViewport2/*bp08*/, struct t_aa0 *bp0c) {
	C_006A95BF(0, 0, bp0c->dwDisplayWidth, bp0c->dwDisplayHeight, lpD3DViewport2);//dx_view:set values(2)
}

//dx_view:set something(2)?
void C_006A96AC(LPD3DVIEWPORT2 lpD3DViewport2/*bp08*/, struct t_aa0 *bp0c) {
	if(bp0c && bp0c->lpD3DViewport2)
		dx_dbg_Try(bp0c->lpD3DViewport2->SetViewport2(lpD3DViewport2), __FF7FILE__, 0xd2);
}

//GRAPHIC_0_14:Clear
void C_006A96F2(int bp08, int bp0c, int _p10, struct t_aa0 *bp14) {
	struct {
		int dwCount;//local_6
		D3DRECT local_5;
		int dwFlags;//local_1
	} lolo;

	if(bp08 || bp0c) {
		if(bp14->dwUseD3D2) {
			if(bp14 && bp14->lpD3DViewport2 && bp14->f_2d4) {
				lolo.dwFlags = 0;
				if(bp08)
					lolo.dwFlags = D3DCLEAR_TARGET;//1
				if(bp14->f_98c && bp14->f_1cc && bp0c)
					lolo.dwFlags |= D3DCLEAR_ZBUFFER;//2
				if(lolo.dwFlags) {
					lolo.dwCount = 1;
					lolo.local_5.x1 = 0;
					lolo.local_5.y1 = 0;
					lolo.local_5.x2 = bp14->dwDisplayWidth;
					lolo.local_5.y2 = bp14->dwDisplayHeight;
					dx_dbg_Try(bp14->lpD3DViewport2->Clear(lolo.dwCount, &lolo.local_5, lolo.dwFlags), __FF7FILE__, 0x106);
				}
			}
		} else {
			if(bp14 && bp14->lpD3DViewport && bp14->f_2d4) {
				lolo.dwFlags = 0;
				if(bp08)
					lolo.dwFlags = D3DCLEAR_TARGET;//1
				if(bp14->f_98c && bp14->f_1cc && bp0c)
					lolo.dwFlags |= D3DCLEAR_ZBUFFER;//2
				if(lolo.dwFlags) {
					lolo.dwCount = 1;
					lolo.local_5.x1 = 0;
					lolo.local_5.y1 = 0;
					lolo.local_5.x2 = bp14->dwDisplayWidth;
					lolo.local_5.y2 = bp14->dwDisplayHeight;
					dx_dbg_Try(bp14->lpD3DViewport->Clear(lolo.dwCount, &lolo.local_5, lolo.dwFlags), __FF7FILE__, 0x13d);
				}
			}
		}
	}
}

//GRAPHIC_0_18:ClearAll
void C_006A98BF(struct t_aa0 *bp08) {
	g_drv_clear(1, 1, 1, bp08);
}

//GRAPHIC_0_1C:Viewport
void C_006A98D6(int dwX/*bp08*/, int dwY/*bp0c*/, int dwWidth/*bp10*/, int dwHeight/*bp14*/, struct t_aa0 *bp18) {
	if(bp18->dwUseD3D2) {
		D3DVIEWPORT2 local_11;
		C_006A95BF(dwX, dwY, dwWidth, dwHeight, &local_11);//dx_view:set values(2)
		if(bp18->lpD3DViewport2 == 0)
			C_006A9506(bp18);//dx_view:init(2)?
		C_006A96AC(&local_11, bp18);//dx_view:set something(2)?
		C_006A33BA(0, 1, C_006778C8(1), bp18->lpD3DViewport2, bp18);//dx_rend5:set rendertarget/currentViewport
	} else {
		D3DVIEWPORT local_22;
		C_006A9305(dwX, dwY, dwWidth, dwHeight, &local_22);//dx_view:set values(1)
		C_006A9252(bp18);//dx_view:init(1)?
		C_006A9423(&local_22, bp18);//dx_view:set something(1)?
	}
	bp18->dwView_x0 = dwX;
	bp18->dwView_y0 = dwY;
	bp18->dwView_width = dwWidth;
	bp18->dwView_height = dwHeight;
	C_0067CCDE(bp18->fFOV, bp18->fNear, bp18->fFar, bp18->f_9a8, bp18->f_9ac, (float)bp18->dwView_width, (float)bp18->dwView_height, bp18);//dx_mat:projection matrix related?
}

//GRAPHIC_0_20:ClearColor
void C_006A9A17(struct fBGRA *bp08, struct t_aa0 *bp0c) {
	struct {
		D3DMATERIALHANDLE local_22;
		LPD3DMATERIAL local_21;
		D3DMATERIAL local_20;
	}lolo;

	if(bp0c && bp0c->lpD3DViewport) {
		//-- init struct D3DMATERIAL --
		lolo.local_21 = &lolo.local_20;
		memset(lolo.local_21, 0, sizeof(D3DMATERIAL));
		lolo.local_21->dwSize = sizeof(D3DMATERIAL);//0x50
		lolo.local_21->dwRampSize = 1;
		if(lolo.local_21) {
			//-- set material's diffuse component
			C_0067A11B(1, bp08, lolo.local_21);//dx_mat:set some D3DMATERIAL content?
			//-- set it --
			if(dx_dbg_Try(bp0c->f_2d4->SetMaterial(lolo.local_21), __FF7FILE__, 0x197)) {
				if(dx_dbg_Try(bp0c->f_2d4->GetHandle(bp0c->lpD3DDevice, &lolo.local_22), __FF7FILE__, 0x199)) {
					if(bp0c->dwUseD3D2)
						dx_dbg_Try(bp0c->lpD3DViewport2->SetBackground(lolo.local_22), __FF7FILE__, 0x19d);
					else
						dx_dbg_Try(bp0c->lpD3DViewport->SetBackground(lolo.local_22), __FF7FILE__, 0x1a4);
				}
			}
		}
	}
}
