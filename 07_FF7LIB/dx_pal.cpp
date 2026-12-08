/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\dx_pal.cpp"

#include "../ff7.h"
////////////////////////////////////////
int D_00DB2D1C;//possibly defined in this module?
////////////////////////////////////////
//[local]Create IDirectDrawPalette
int C_006A5D80(int dwBitsPerPixel/*bp08*/, struct tPalette *bp0c) {
	struct {
		int dwSuccess;//local_2
		int dwFlags;//local_1
	} lolo;

	lolo.dwSuccess = 0;
	if(bp0c) {
		lolo.dwFlags = 0;
		switch(dwBitsPerPixel) {
			case 1: lolo.dwFlags |= DDPCAPS_1BIT; break;//0x100
			case 2: lolo.dwFlags |= DDPCAPS_2BIT; break;//0x200
			case 4: lolo.dwFlags |= DDPCAPS_4BIT; break;//1
			default:
				lolo.dwFlags |= DDPCAPS_8BIT;//4
				lolo.dwFlags |= DDPCAPS_ALLOW256;//0x40
		}//end switch
		if(dx_dbg_Try(C_00676578()->lpDD->CreatePalette(lolo.dwFlags, bp0c->f_2c, &(bp0c->f_30), 0), __FF7FILE__, 0x2c))
			lolo.dwSuccess = 1;
		else
			lolo.dwSuccess = 0;
	}

	return lolo.dwSuccess;
}

//dx_pal:calls "IDirectDrawSurface::SetPalette"
int C_006A5E40(struct tPalette *bp08, LPDIRECTDRAWSURFACE bp0c) {
	int local_1;

	local_1 = 0;
	if(bp08 && bp0c) {
		if(dx_dbg_Try(bp0c->SetPalette(bp08->f_30), __FF7FILE__, 0x40))
			local_1 = 1;
	}

	return local_1;
}

//dx_pal:palette copy(1)
void C_006A5E8C(int num/*bp08*/, int src_start/*bp0c*/, tBGRA *pSrc/*bp10*/, int dst_start/*bp14*/, PALETTEENTRY *pDst/*bp18*/) {
	int i;//local_1

	if(pSrc && pDst) {
		for(i = 0; i < num; i ++) {
			pDst[dst_start + i].peRed = pSrc[src_start + i].c.r;
			pDst[dst_start + i].peGreen = pSrc[src_start + i].c.g;
			pDst[dst_start + i].peBlue = pSrc[src_start + i].c.b;
			pDst[dst_start + i].peFlags = 0;
		}
	}
}

//dx_pal:palette copy(2)
void C_006A5F18(int num/*bp08*/, int src_start/*bp0c*/, tBGRA *pSrc/*bp10*/, int dst_start/*bp14*/, struct fBGRA *pDst/*bp18*/) {
	int i;//local_1

	if(pSrc && pDst) {
		for(i = 0; i < num; i ++) {
			pDst[dst_start + i].r = pSrc[src_start + i].c.r;
			pDst[dst_start + i].g = pSrc[src_start + i].c.g;
			pDst[dst_start + i].b = pSrc[src_start + i].c.b;
			pDst[dst_start + i].a = pSrc[src_start + i].c.a;
		}
	}
}

//dx_pal:palette copy(3)
void C_006A5FEB(int num/*bp08*/, int src_start/*bp0c*/, tBGRA *pSrc/*bp10*/, int dst_start/*bp14*/, int *pDst/*bp18*/) {
	int local_2;
	struct t_aa0 *local_1;

	if(pSrc && pDst) {
		local_1 = C_00676578();
		for(local_2 = 0; local_2 < num; local_2 ++)
			pDst[dst_start + local_2] = C_00686351(pSrc[src_start + local_2], local_1);//dx_graph:BGRA to "system" palette?
	}
}

//dx_pal:palette copy(4)
void C_006A604A(int num/*bp08*/, int src_start/*bp0c*/, int dst_start/*bp10*/, int *pSrc_ind/*bp14*/, tBGRA *pSrc_pal/*bp18*/, int *pDst/*bp1c*/) {
	int i;//local_1

	if(pSrc_ind && pDst) {
		for(i = 0; i < num; i ++) {
			pDst[dst_start + i] = pSrc_pal[pSrc_ind[src_start + i]].bgra;
		}
	}
}

//dx_pal:clean "struct tPalette *"
void C_006A609A(struct tPalette *bp08) {
	if(bp08) {
		mem_free(bp08->f_24, __FF7FILE__, 0x8a);
		mem_free(bp08->f_28, __FF7FILE__, 0x8b);
		mem_free(bp08->f_34, __FF7FILE__, 0x8c);
		mem_free(bp08->f_38, __FF7FILE__, 0x8d);
		if(bp08->f_14) {
			if(bp08->f_18)
				mem_free(bp08->f_18, __FF7FILE__, 0x91);
		}
		if(bp08->f_2c) {
			RELEASE(bp08->f_30);
			mem_free(bp08->f_2c, __FF7FILE__, 0x9c);
		}
		mem_free(bp08->f_3c, __FF7FILE__, 0x9f);
		mem_free(bp08, __FF7FILE__, 0xa0);
	}
}

//dx_pal:create "struct tPalette *"
struct tPalette *C_006A61AE(int flags/*bp08*/, int bits_per_pixel/*bp0c*/, int colors_per_palette/*bp10*/, int palette_size/*bp14*/, tBGRA *bp18) {
	struct {
		struct t_aa0 *local_5;
		int local_4;
		int has_error;//local_3
		int local_2;
		struct tPalette *local_1;
	} lolo;

	lolo.has_error = 1;
	lolo.local_1 = (struct tPalette *)mem_calloc(1, sizeof(struct tPalette), __FF7FILE__, 0xab);
	if(lolo.local_1) {//else 006A64A0
		lolo.local_1->f_00 = flags;
		lolo.local_1->f_08 = bits_per_pixel;
		lolo.local_1->f_04 = palette_size;
		lolo.local_1->f_10 = colors_per_palette;
		lolo.local_1->dwPaletteCount = palette_size / colors_per_palette;
		if(palette_size % colors_per_palette)
			lolo.local_1->dwPaletteCount ++;
		lolo.local_2 = palette_size;
		if((1 << bits_per_pixel) > lolo.local_2)
			lolo.local_2 = 1 << bits_per_pixel;
		lolo.local_1->f_2c = (PALETTEENTRY *)mem_calloc(lolo.local_2, sizeof(PALETTEENTRY), __FF7FILE__, 0xc0);
		lolo.local_1->f_34 = (int *)mem_calloc(lolo.local_2, sizeof(int), __FF7FILE__, 0xc1);
		lolo.local_1->f_38 = (int *)mem_calloc(lolo.local_2, sizeof(int), __FF7FILE__, 0xc2);
		if(lolo.local_1->f_2c && lolo.local_1->f_34 && lolo.local_1->f_38) {//else 006A64A0
			if(bp18) {
				lolo.local_1->f_18 = bp18;
				lolo.has_error = 0;
				//goto 006A6324
			} else {
				lolo.local_1->f_14 = 1;
				lolo.local_1->f_18 = (tBGRA *)mem_calloc(palette_size, sizeof(tBGRA), __FF7FILE__, 0xcd);
				if(lolo.local_1->f_18)
					lolo.has_error = 0;
				else
					lolo.has_error = 1;
			}
			//-- flag 1 --
			if(!lolo.has_error && (lolo.local_1->f_00 & 1)) {//else 006A638E
				lolo.local_1->f_24 = (struct fBGRA *)mem_calloc(palette_size, sizeof(struct fBGRA), __FF7FILE__, 0xda);
				if(lolo.local_1->f_24) {//else 006A6387
					if(bp18)
						C_006A5F18(palette_size, 0, bp18, 0, lolo.local_1->f_24);//dx_pal:palette copy(2)
					lolo.has_error = 0;
				} else {
					lolo.has_error = 1;
				}
			}
			//-- flag 2 --
			if(!lolo.has_error && (lolo.local_1->f_00 & 2)) {//else 006A640E
				lolo.local_1->f_28 = (tBGRA *)mem_calloc(palette_size, sizeof(tBGRA), __FF7FILE__, 0xec);
				if(lolo.local_1->f_28) {//else 006A6407
					if(bp18) {//else 006A63FE
						for(lolo.local_4 = 0; lolo.local_4 < palette_size; lolo.local_4 ++)
							lolo.local_1->f_28[lolo.local_4] = bp18[lolo.local_4];
					}
					lolo.has_error = 0;
				} else {
					lolo.has_error = 1;
				}
			}
			//-- convert palette --
			if(!lolo.has_error) {//else 006A64A0
				if(bp18) {//else 006A646F
					C_006A5E8C(palette_size, 0, bp18, 0, lolo.local_1->f_2c);//dx_pal:palette copy(1)
					C_006A5FEB(palette_size, 0, bp18, 0, lolo.local_1->f_34);//dx_pal:palette copy(3)
					C_006A5F18(palette_size, 0, bp18, 0, lolo.local_1->f_24);//dx_pal:palette copy(2)
				}
				lolo.local_5 = C_00676578();
				//-- for hw renderer --
				if(lolo.local_5->f_a60 == 0) {
					if(C_006A5D80(bits_per_pixel, lolo.local_1)) {//[local]Create IDirectDrawPalette
						;//
					} else {
						lolo.has_error = 1;
					}
				}
				//-- --
			}
			//-- --
		}
	}
	if(lolo.has_error) {
		C_006A609A(lolo.local_1);//dx_pal:clean "struct tPalette *"
		lolo.local_1 = 0;
	}

	return lolo.local_1;
}

//dx_pal:"IDirectDrawPalette::SetEntries"
int C_006A64C0(int src_start/*bp08*/, int dwCount/*bp0c*/, int dwStartingEntry/*bp10*/, struct tPalette *bp14) {
	int local_2;
	int dwFlags;//local_1

	local_2 = 0;
	if(bp14) {
		dwFlags = 0;
		if(dx_dbg_Try(bp14->f_30->SetEntries(dwFlags, dwStartingEntry, dwCount, &(bp14->f_2c[src_start])), __FF7FILE__, 0x133))
			local_2 = 1;
	}

	return local_2;
}

//GRAPHIC_0_54:TextureSetPalette
int C_006A652A(int src_start/*bp08*/, int count/*bp0c*/, int start/*bp10*/, struct tPalette *bp14, struct tTextureObj *bp18) {
	struct {
		int local_3;
		struct t_aa0 *local_2;
		int local_1;
	} lolo;

	lolo.local_1 = 0;
	if(bp14 && bp18 && bp18->f_0c) {
		lolo.local_2 = C_00676578();
		//-- Direct3D2 --
		if(lolo.local_2->dwUseD3D2) {
			if(lolo.local_2->lpD3DDevice2)// else 006A6594
				lolo.local_2->lpD3DDevice2->SetRenderState(D3DRENDERSTATE_FLUSHBATCH/*0x32*/, 0);
		}
		//-- try restore surface ? --
		if(bp18 && bp18->f_08) {//else 006A6658
			lolo.local_3 = bp18->f_08->IsLost();
			if(lolo.local_3 == DDERR_SURFACELOST) {//0x887601C2
				bp18 = C_006888B2(bp18);//dx_graph:restore/reload texture[called after DDERR_SURFACELOST]?
				//goto 006A663D
			} else if(lolo.local_2->f_a90) {
				bp18 = lolo.local_2->f_934->f_50(bp18, bp18->f_84, bp18->f_80);//CreateTexture
				//-- Direct3D2 --
				if(lolo.local_2->dwUseD3D2)
					lolo.local_2->lpD3DDevice2->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, bp18->dwTextureHandle);
				//-- --
			}
			//-- (should be outstide the current "if" block?) --
			if(bp18)
				bp14 = bp18->f_8c;
			else
				bp14 = 0;
		}
		//-- --
		if(C_006A64C0(src_start, count, start, bp14)) {//dx_pal:"IDirectDrawPalette::SetEntries"//else 006A66EE
			if(!lolo.local_2->f_a90) {//else 006A66EE
				if(dx_dbg_Try(bp18->f_0c->PaletteChanged(start, count), __FF7FILE__, 0x174)) {//else 006A66EE
					//-- Direct3D2 --
					if(D_00DB2D1C && lolo.local_2->dwUseD3D2)
						lolo.local_2->lpD3DDevice2->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, bp18->dwTextureHandle);
					//-- --
					lolo.local_1 = 1;
				}
			}
		}
		//-- --
	}

	return lolo.local_1;
}

//GRAPHIC_0_58:SetPaletteData
int C_006A66F5(int src_start/*bp08*/, int num/*bp0c*/, tBGRA *pSrc/*bp10*/, int dst_start/*bp14*/, struct tPalette *bp18, struct tTextureObj *_p1c) {
	int local_1;

	local_1 = 0;
	if(bp18) {
		C_006A5E8C(num, src_start, pSrc, dst_start, bp18->f_2c);//dx_pal:palette copy(1)
		local_1 = 1;
	}

	return local_1;
}
