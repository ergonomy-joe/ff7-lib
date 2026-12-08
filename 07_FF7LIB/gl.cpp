/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\gl\\gl.cpp"

#include "../ff7.h"

#include <GL/gl.h>

////////////////////////////////////////
struct t_dx_graph_18 D_00919608[2] = {
#if 0	//debug -- get rid of the "paletized textures"
	{0,0x20,0x000000FF,0x0000FF00,0x00FF0000,0xFF000000},
#else
	{1,8,0,0,0,0},
#endif
	{0,0x20,0x000000FF,0x0000FF00,0x00FF0000,0xFF000000}
};

struct tBlendModeInfo D_00919638 = {1, 0, 0, (D3DBLEND)0, 0, (D3DBLEND)0, 0, 0, 0};

D3DMATRIX D_00919660 = {
	1.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 1.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 1.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 1.0f
};
////////////////////////////////////////
//[local]get t_aa0->f_a68.f_14[OpenGl only]?
struct t_gl_code_450 *C_006B3D10(struct t_aa0 *bp08) {
	struct t_gl_code_450 *local_1;

	local_1 = bp08->f_a68.f_14;

	return local_1;
}

//gl:get tPalette->f_3c?
struct t_gl_code_14 *C_006B3D27(struct tPalette *bp08) {
	struct t_gl_code_14 *local_1;

	local_1 = 0;
	if(bp08)
		local_1 = bp08->f_3c;

	return local_1;
}

//[local]get texture group(struct tTextureObj->f_9c)?
struct t_gl_code_08 *C_006B3D48(struct tTextureObj *bp08) {
	struct t_gl_code_08 *local_1;

	local_1 = 0;
	if(bp08)
		local_1 = bp08->f_9c;

	return local_1;
}

int __006B3D6C(int bp08, struct t_aa0 *bp0c) {
	struct {
		int local_2;
		struct t_gl_code_450 *local_1;
	}lolo;

	lolo.local_1 = C_006B3D10(bp0c);//[local]get t_aa0->f_a68.f_14?
	lolo.local_2 = lolo.local_1->f_44c;
	lolo.local_1->f_44c = bp08;

	return lolo.local_2;
}

//gl:some more init?
void C_006B3DA0(struct t_aa0 *bp08) {
	struct {
		struct tD3DTextureInfo *local_8;
		struct tD3DTextureInfo *local_7;
		//
		struct tTextureInfo *local_6;
		struct t_dx_graph_18 *local_5;
		int i;//local_4
		int local_3;
		struct t_gl_code_450 *local_2;
		struct tD3DTextureInfo *local_1;
	}lolo;

	lolo.local_2 = C_006B3D10(bp08);//[local]get t_aa0->f_a68.f_14?
	lolo.local_5 = D_00919608;
	for(lolo.i = 0; lolo.i < 2; lolo.i ++) {
		lolo.local_1 = (lolo.local_7 = C_00677A38());//graphicx.directx:alloc "struct tD3DTextureInfo"
		lolo.local_6 = lolo.local_1;
		if(lolo.local_6) {//else 006B3E3F
			C_006860EF(lolo.local_5, lolo.local_6);//dx_graph:init "struct tTextureInfo *"[2]
			lolo.local_3 = 1;
			if(lolo.i == 0) {
				if(lolo.local_2->f_444)
					lolo.local_3 = 1;
				else
					lolo.local_3 = 0;
			}
			if(lolo.local_3)
				C_00677B11(lolo.local_1, bp08);//graphicx.directx:add "struct tD3DTextureInfo" to list
		}
		lolo.local_5 ++;
	}//end for
	if(0) {
		lolo.local_1 = (lolo.local_8 = C_00677A38());//graphicx.directx:alloc "struct tD3DTextureInfo"
		lolo.local_6 = lolo.local_1;
		if(lolo.local_6) {
			memcpy(lolo.local_1, &(bp08->f_79c), sizeof(struct tTextureInfo));
			C_00677B11(lolo.local_1, bp08);//graphicx.directx:add "struct tD3DTextureInfo" to list
		}
	}
}

//gl:init pixel/texture format?
void C_006B3E96(LPPIXELFORMATDESCRIPTOR bp08, struct tTextureInfo *bp0c) {
	int local_1;

	C_006600F2(sizeof(struct tTextureInfo), bp0c);
	if(bp08->iPixelType == 0) {//else 006B3F74
		local_1 = bp08->cRedBits + bp08->cGreenBits +  bp08->cBlueBits + bp08->cAlphaBits;
		C_00685E62(local_1, 
			(BIT(bp08->cRedBits) - 1) << bp08->cRedShift,
			(BIT(bp08->cGreenBits) - 1) << bp08->cGreenShift,
			(BIT(bp08->cBlueBits) - 1) << bp08->cBlueShift,
			(BIT(bp08->cAlphaBits) - 1) << bp08->cAlphaShift,
			bp0c
		);//dx_graph:"make_pixelformat"?
	} else if(bp08->iPixelType == 1) {
		bp0c->dwUsePalette = 1;
		bp0c->dwBitsPerIndex = bp08->cColorBits;
	}
}

//GRAPHIC_3_04:Stop
void C_006B3F9D(struct t_aa0 *bp08) {
	struct t_gl_code_450 *local_1;

	local_1 = bp08->f_a68.f_14;
	C_006A6C50(local_1);//gl_code:clean?
}

//GRAPHIC_3_00:Start
int C_006B3FBD(struct t_aa0 *bp08) {
	struct {
		int local_5;
		struct t_gl_code_450 *local_4;
		struct t_gl_code_0c local_3;
	}lolo;

	lolo.local_5 = 0;
	lolo.local_4 = bp08->f_a68.f_14;
	if(lolo.local_4 == 0) {
		C_006A6AE6(&lolo.local_3);//gl_code:clean some struct(size 0xc)
		lolo.local_3.f_08 = bp08->dwIsFullScreen;//"full" flag
		lolo.local_4 = C_006A6C9B(&lolo.local_3, bp08);//gl_code:"GL INIT ..."
		if(lolo.local_4)
			bp08->f_a68.f_14 = lolo.local_4;
	}
	if(lolo.local_4) {
		C_006B3E96(&(lolo.local_4->f_01c), &(bp08->f_79c));//gl:init pixel/texture format?
		C_006B3DA0(bp08);//gl:some more init?
		lolo.local_5 = 1;
	}

	return lolo.local_5;
}

//GRAPHIC_3_08:Lock
int C_006B4051(int bp08) {
	struct {
		int local_3;
		int local_2;
		int local_1;
	}lolo;

	lolo.local_1 = 0;
	//
	lolo.local_2 = 0;
	if(bp08 == 4) {//4 means "init buffer 1"?
		bp08 = 1;
		lolo.local_2 = 1;
	}
	//
	lolo.local_3 = bp08;

	return lolo.local_1;
}

//GRAPHIC_3_0C:Unlock
int C_006B4086(int _p08) {
	return 1;
}

//GRAPHIC_3_1C:Viewport
void C_006B4090(int x0, int y0, int width, int height, struct t_aa0 *bp18) {
	struct {
		int dwTop;//local_4
		int dwBottom;//local_3
		int local_2;
		int local_1;
	}lolo;

	glFinish();
	lolo.local_1 = bp18->dwDisplayHeight - (y0 + height);
	glViewport(x0, lolo.local_1, width, height);
#if 1
	//bugged?
	lolo.local_2 = bp18->dwDisplayHeight;
	lolo.dwTop = lolo.local_2 - (bp18->dwView_y0 + bp18->dwView_height);
	lolo.dwBottom = lolo.local_2 - bp18->dwView_y0;
#else
	//more or less correct
	lolo.dwBottom = (bp18->dwView_y0 + bp18->dwView_height);
	lolo.dwTop = (bp18->dwView_y0);
#endif
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(bp18->dwView_x0, bp18->dwView_x0 + bp18->dwView_width, lolo.dwBottom, lolo.dwTop, 1.0, -1.0);
}

//GRAPHIC_3_18:ClearAll
void C_006B4174(struct t_aa0 *bp08) {
	C_006B418B(1, 1, 1, bp08);//GRAPHIC_3_14:Clear
}

//GRAPHIC_3_14:Clear
void C_006B418B(int bp08, int bp0c, int _p10, struct t_aa0 *bp14) {
	struct {
		HDC hDC;//local_2
		struct t_gl_code_450 *local_1;
	}lolo;

	lolo.local_1 = C_006B3D10(bp14);//[local]get t_aa0->f_a68.f_14?
	if(1) {
		lolo.hDC = GetDC(bp14->hWnd);
		if(lolo.hDC) {
			if(wglMakeCurrent(lolo.hDC, lolo.local_1->f_018))
				ReleaseDC(bp14->hWnd, lolo.hDC);
		}
	}
	C_006A71FF(lolo.local_1->f_008.r, lolo.local_1->f_008.g, lolo.local_1->f_008.b, lolo.local_1->f_008.a, bp08, bp0c);//gl_code: clear?
}

//GRAPHIC_3_20:ClearColor
void C_006B4215(struct fBGRA *bp08, struct t_aa0 *bp0c) {
	struct t_gl_code_450 *local_1;

	local_1 = C_006B3D10(bp0c);//[local]get t_aa0->f_a68.f_14?
	local_1->f_008 = *bp08;
}

//GRAPHIC_3_4C:ReleaseTexture
void C_006B424B(struct tTextureObj *bp08) {
	struct {
		struct t_gl_code_14 *local_2;
		struct tPalette *local_1;
	}lolo;

	if(bp08) {
		if(C_006B3D48(bp08) == 0) {//[local]get texture group(struct tTextureObj->f_9c)?
			if(bp08->dwTextureHandle)
				C_006A74E8(bp08->dwTextureHandle);//gl_code:deleteTexture
		} else {
			C_006A7AC9(C_006B3D48(bp08));//gl_code:free texture group?
		}
		bp08->dwTextureHandle = 0;
		//
		lolo.local_1 = bp08->f_8c;
		if(lolo.local_1) {
			lolo.local_2 = C_006B3D27(lolo.local_1);//gl:get tPalette->f_3c?
			if(lolo.local_2) {
				C_006A768E(lolo.local_2);//gl_code:free something?
				lolo.local_1->f_3c = 0;
			}
		}
	}
}

//gl:convert texture buffer?
//(C_0068702C and C_006B42E5 are very similar)
void C_006B42E5(int dwFlipY/*bp08*/, int bp0c/*by color copy*/, struct tTexHeader *bp10, struct tTextureInfo *bp14, unsigned char *pDst_0/*bp18*/) {
	struct {
		int bp_34;
		unsigned char *pDst;//bp_30
		int bp_2c;
		tBGRA bp_28;
		unsigned dwColor;//bp_24
		int i;//bp_20
		int j;//bp_1c
		int bp_18;
		unsigned char *pSrc;//bp_14
		int dwPitch;//bp_10
		tBGRA bp_0c;
		int bp_08;
		unsigned char *pDst_lineStart;//bp_04
	}lolo;

	if(bp10) {
		if(bp0c && bp10->f_3c.dwBytesPerPixel != 1)
			bp0c = 0;
		lolo.bp_08 = 0;
		lolo.bp_18 = 0;
		if(bp10->f_3c.dwBytesPerPixel == 1) {//else 006B435C
			if(bp10->f_bc)
				lolo.bp_08 = bp10->f_c0[bp10->dwCurrentPaletteIndex];
			else if(bp10->f_08)
				lolo.bp_08 = 1;
		} else if(bp10->f_08) {
			lolo.bp_08 = 1;
		}
		lolo.pSrc = bp10->f_d4;
		if(dwFlipY) {
			lolo.pDst_lineStart = pDst_0 + (bp10->f_3c.dwHeight - 1) * bp14->dwPitch;
			lolo.dwPitch = -bp14->dwPitch;
		} else {
			lolo.pDst_lineStart = pDst_0;
			lolo.dwPitch = bp14->dwPitch;
		}
		//
		//
		//-- --
		for(lolo.i = 0; lolo.i < bp10->f_3c.dwHeight; lolo.i ++) {
			lolo.pDst = lolo.pDst_lineStart;
			if(bp0c) {
				//-- byte copy --
				for(lolo.j = 0; lolo.j < bp10->f_3c.dwWidth; lolo.j ++) {
					*lolo.pDst = *lolo.pSrc;
					lolo.pSrc += bp10->f_3c.dwBytesPerPixel;
					lolo.pDst += bp14->dwBytesPerPixel;
				}//end for
			} else {
				//-- color conversion --
				for(lolo.j = 0; lolo.j < bp10->f_3c.dwWidth; lolo.j ++) {
					//-- source pixel --
					switch(bp10->f_3c.dwBytesPerPixel) {
						case 1:
							lolo.bp_2c = *lolo.pSrc;
							lolo.bp_0c = C_006865F0(lolo.bp_2c, bp10->dwCurrentPaletteIndex, &(bp10->f_3c));//dx_graph:[8bpp]
							if(lolo.bp_2c == lolo.bp_18 && lolo.bp_08)
								lolo.bp_0c.c.a = 0;
						break;
						case 2: lolo.bp_0c = C_00686514(*(unsigned short *)lolo.pSrc, &(bp10->f_3c)); break;//dx_graph:[16bpp,24bpp,32bpp]
						case 3:
							lolo.bp_28.c.b = lolo.pSrc[0];
							lolo.bp_28.c.g = lolo.pSrc[1];
							lolo.bp_28.c.r = lolo.pSrc[2];
							lolo.bp_28.c.a = 0;
							lolo.bp_0c = C_00686514(lolo.bp_28.bgra, &(bp10->f_3c));//dx_graph:[16bpp,24bpp,32bpp]
						break;
						case 4: lolo.bp_0c = C_00686514(*(unsigned *)lolo.pSrc, &(bp10->f_3c)); break;//dx_graph:[16bpp,24bpp,32bpp]
					}
					//-- manage alpha --//006B452D
					if(lolo.bp_0c.c.a) {//else 006B45B1
						lolo.bp_34 = !bp10->f_cc;
						if(lolo.bp_0c.c.a == 0xfe && bp10->f_c4 >= 0)
							lolo.bp_0c.c.a = bp10->f_c4;
						if(lolo.bp_34) {
							if(0);
							if(
								lolo.bp_0c.c.r < 1 &&
								lolo.bp_0c.c.g < 1 &&
								lolo.bp_0c.c.b < 1
							) {
								lolo.bp_0c.c.r = 1;
								lolo.bp_0c.c.g = 1;
								lolo.bp_0c.c.b = 1;
							}
						}
					}
					//-- convert pixel --//006B45B1
					lolo.dwColor = C_006861EC(lolo.bp_0c, bp14);//dx_graph:BGRA to "system" color?
					//-- to dest buffer --
					switch(bp14->dwBytesPerPixel) {
						case 1: *lolo.pDst = lolo.dwColor; break;
						case 2: *(unsigned short *)lolo.pDst = lolo.dwColor; break;
						case 3:
							lolo.pDst[0] = lolo.bp_0c.c.b;
							lolo.pDst[1] = lolo.bp_0c.c.g;
							lolo.pDst[2] = lolo.bp_0c.c.r;
						break;
						case 4: *(unsigned *)lolo.pDst = lolo.dwColor; break;
					}
					//-- --
					lolo.pSrc += bp10->f_3c.dwBytesPerPixel;
					lolo.pDst += bp14->dwBytesPerPixel;
				}//end for
			}//end else
			lolo.pDst_lineStart += lolo.dwPitch;
		}//end for
	}
}

//GRAPHIC_3_50:CreateTexture
struct tTextureObj *C_006B466F(struct tTextureObj *bp08, struct tTexHeader *bp0c, struct tTextureInfo *bp10) {
	struct {
		int local_12;
		int local_11;//color copy
		unsigned char *local_10;//dest buffer
		struct t_gl_code_450 *local_9;
		struct t_gl_code_14 *local_8;
		struct tPalette *local_7;
		struct tTextureInfo *local_6;
		struct tTextureInfo *local_5;
		int local_4;
		int local_3;//y mirror
		int local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_4 = 1;
	lolo.local_3 = 0;
	lolo.local_1 = C_00676578();
	if(lolo.local_1 && bp10) {
		//=== create a "struct tTextureObj" if necessary ===
		if(bp08 == 0) {
			bp08 = C_00687B53();//dx_graph:allocate "struct tTextureObj"
			if(bp08 && bp0c->dwPaletteCount > 0)
				bp08->f_9c = C_006A7B47(bp0c->dwPaletteCount);//gl_code:alloc texture group?
		}
		//===   ===
		if(bp08) {
			bp08->f_84 = bp0c;
			bp08->f_80 = bp10;
			//===========================
			//== check compatibility ? ==
			lolo.local_6 = &(bp0c->f_3c);
			lolo.local_5 = bp10;
			if(
				lolo.local_6->dwUsePalette == lolo.local_5->dwUsePalette &&
				lolo.local_6->dwBitsPerIndex == lolo.local_5->dwBitsPerIndex &&
				lolo.local_6->f_18 == lolo.local_5->f_18 &&//indexed_to_8bit?
				lolo.local_6->dwBitsPerPixel == lolo.local_5->dwBitsPerPixel &&
				lolo.local_6->dwBytesPerPixel == lolo.local_5->dwBytesPerPixel &&
				lolo.local_6->dwRedMask == lolo.local_5->dwRedMask &&
				lolo.local_6->dwGreenMask == lolo.local_5->dwGreenMask &&
				lolo.local_6->dwBlueMask == lolo.local_5->dwBlueMask &&
				lolo.local_6->dwAlphaMask == lolo.local_5->dwAlphaMask
			)
				lolo.local_2 = 0;
			else
				lolo.local_2 = 1;
			//==                       ==
			//===========================

			//=================================
			//== create palette if necessary ==
			if(bp10->dwUsePalette) {//else006B482E
				//== use_palette on ==
				lolo.local_7 = C_00686FB6(bp10->dwBitsPerPixel, bp0c, bp08);//dx_graph:TextureCreatePalette
				if(lolo.local_7) {//else 006B4825
					bp08->f_8c = lolo.local_7;
					lolo.local_9 = C_006B3D10(lolo.local_1);//[local]get t_aa0->f_a68.f_14?
					lolo.local_8 = C_006A772F(bp0c->f_3c.f_1c);
					if(lolo.local_8) {//else 006B4823
						C_006A77F7(bp0c->f_3c.f_1c, 0, bp0c->f_3c.f_24, lolo.local_8, lolo.local_9);//gl_code:write palette?
						lolo.local_7->f_3c = lolo.local_8;
						lolo.local_4 = 0;
					}
				} else {
					lolo.local_4 = 1;
				}
			} else {
				//== use_palette off ==
				lolo.local_4 = 0;
			}
			//==   ==
			if(lolo.local_4 == 0) {//else 006B4905
				//*** dest buffer ***
				if(bp0c->f_d8)
					lolo.local_10 = (unsigned char *)bp0c->f_d8;
				else
					lolo.local_10 = (unsigned char *)mem_calloc(lolo.local_6->dwWidth * lolo.local_6->dwHeight * lolo.local_5->dwBytesPerPixel, 1, __FF7FILE__, 0x29f);
				if(lolo.local_10) {//else 006B48FE
					lolo.local_5->dwPitch = lolo.local_6->dwWidth * lolo.local_5->dwBytesPerPixel;
					//*** copy strategy ***
					if(lolo.local_2 == 0 && lolo.local_6->dwUsePalette)
						lolo.local_11 = 1;
					else
						lolo.local_11 = 0;
					//*** y mirror ***
					if(bp0c->f_cd & 1)
						lolo.local_3 = 1;
					//*** ***
					C_006B42E5(lolo.local_3, lolo.local_11, bp0c, lolo.local_5, lolo.local_10);//gl:convert texture buffer?
					bp0c->f_d8 = lolo.local_10;
				} else {
					lolo.local_4 = 1;
				}
			}
			//==   ==
			if(lolo.local_4 == 0 && bp0c->f_d8) {//else 006B4976
				lolo.local_12 = bp10->dwUsePalette;
				bp08->dwTextureHandle = C_006A753A(lolo.local_12, lolo.local_5->dwBytesPerPixel, lolo.local_6->dwWidth, lolo.local_6->dwHeight, bp0c->f_d8);//gl_code:createTexture
				C_006A7BCB(bp08->dwTextureHandle, bp0c->dwCurrentPaletteIndex, C_006B3D48(bp08));//gl_code:set texture name?
			}
			//==   ==
			if(lolo.local_4) {
				C_00687AB1(bp08);//dx_graph:registry.clean "struct tTextureObj *"
				bp08 = 0;
			}
		}
	}

	return bp08;
}

//GRAPHIC_3_5C:get "struct tBlendModeInfo *"?
struct tBlendModeInfo *C_006B4996(int dwBlendMode/*bp08*/, struct t_aa0 *_p0c) {
	struct tBlendModeInfo *bp_04;

	bp_04 = &D_00919638;
	switch(dwBlendMode) {
		case BLEND_MODE_0: bp_04->dwBlendAlpha = 0x80; break;
		case BLEND_MODE_1: bp_04->dwBlendAlpha = 0xff; break;
		case BLEND_MODE_2: bp_04->dwBlendAlpha = 0xff; break;
		case BLEND_MODE_3: bp_04->dwBlendAlpha = 0x40; break;
		default:
			bp_04->dwBlendAlpha = 0xff;
	}//end switch

	return bp_04;
}

//GRAPHIC_3_64? [joe:set state flag?]
void C_006B4A0A(int bp08, int bp0c, struct t_aa0 *bp10) {
	struct t_dx_rendi_e4 *local_1;
	
	local_1 = bp10->f_944;
	if(local_1)
		local_1->f_00[bp08] = bp0c;
}

//GRAPHIC_3_6C:SetRenderState[b]
void C_006B4A2F(struct tRenderState *bp08, struct t_aa0 *bp0c) {
	C_006B4AF2(bp08, bp0c);//GRAPHIC_3_68:SetRenderState
}

//GRAPHIC_3_70:SetRenderState[c]
void C_006B4A44(struct tRenderState *bp08, struct t_aa0 *bp0c) {
	C_006B4AF2(bp08, bp0c);//GRAPHIC_3_68:SetRenderState
}

//gl:set blend mode
void C_006B4A59(int dwBlendMode/*bp08*/, struct t_aa0 *bp0c) {
	switch(dwBlendMode) {
		case BLEND_MODE_0: C_006A72C1(); break;//gl_code:blend mode 0
		case BLEND_MODE_1: C_006A72F6(); break;//gl_code:blend mode 1
		case BLEND_MODE_2: C_006A7325(C_006B3D10(bp0c)); break;//gl_code:blend mode 2
		case BLEND_MODE_3: C_006A736C(); break;//gl_code:blend mode 3
		case BLEND_MODE_4: C_006A739B(); break;//gl_code:blend mode 4
	}//end switch
}

//GRAPHIC_3_74:SetBlendMode
void C_006B4ABC(int dwBlendMode/*bp08*/, struct t_aa0 *bp0c) {
	struct t_dx_rendi_e4 *local_1;

	local_1 = bp0c->f_944;
	if(local_1) {
		local_1->dwBlendMode = dwBlendMode;
		C_006B4A59(local_1->dwBlendMode, bp0c);//gl:set blend mode
	}
}

//GRAPHIC_3_68:SetRenderState
void C_006B4AF2(struct tRenderState *bp08, struct t_aa0 *bp0c) {
	struct {
		struct tTextureObj *local_9;
		struct tTexHeader *local_8;
		struct tPalette *local_7;

		struct tTextureObj *local_6;
		struct tTexHeader *local_5;
		struct tPalette *local_4;

		int local_3;
		struct t_dx_rendi_e4 *local_2;
		int local_1;
	}lolo;

	if(bp08) {
		lolo.local_1 = bp08->f_0c;
		lolo.local_2 = bp0c->f_944;

		if(lolo.local_1 & ~(BIT(G_DRV_STATE_11)|BIT(G_DRV_STATE_0A)|BIT(G_DRV_STATE_01))) {//0xFFFDFBFD
			//-- TEXTURE --
			if(lolo.local_1 & BIT(G_DRV_STATE_01)) {
				lolo.local_6 = bp08->f_14;
				lolo.local_2->f_28 = lolo.local_6;
				if(lolo.local_6 && (bp08->f_08 & BIT(G_DRV_STATE_01))) {
					lolo.local_5 = lolo.local_6->f_84;
					lolo.local_4 = lolo.local_6->f_8c;
					if(lolo.local_4) {//else 006B4BD2
						if(lolo.local_4->f_1c) {//else 006B4BB7
							if(lolo.local_4->f_20[lolo.local_6->dwCurrentPaletteIndex] & 1)
								lolo.local_3 = 1;
							else
								lolo.local_3 = 0;
						} else {
							if(lolo.local_5->f_08)
								lolo.local_3 = 1;
							else
								lolo.local_3 = 0;
						}
					} else {
						if(lolo.local_5->f_08)
							lolo.local_3 = 1;
						else
							lolo.local_3 = 0;
					}
					lolo.local_2->f_00[G_DRV_STATE_08] = lolo.local_3;
				}
			}
			//-- DITHER --
			if(lolo.local_1 & BIT(G_DRV_STATE_09)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_09))
					lolo.local_3 = 1;
				else
					lolo.local_3 = 0;
				lolo.local_2->f_00[G_DRV_STATE_09] = lolo.local_3;
				C_006A7267(lolo.local_3);//gl_code:set dither on off
			}
			//-- LINEARFILTER --
			if(lolo.local_1 & BIT(G_DRV_STATE_02)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_02))
					C_006A73F6(1);//gl_code:choose texture filter (linear/nearest)
				else
					C_006A73F6(0);//gl_code:choose texture filter (linear/nearest)
			}
			//-- PERSPECTIVE --
			if(lolo.local_1 & BIT(G_DRV_STATE_03)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_03))
					lolo.local_3 = 1;
				else
					lolo.local_3 = 0;
				lolo.local_2->f_00[G_DRV_STATE_03] = lolo.local_3;
				C_006A7457(lolo.local_3);//gl_code:GL_PERSPECTIVE_CORRECTION_HINT GL_NICEST/GL_FASTEST
			}
			//-- NOCULL --
			if(lolo.local_1 & BIT(G_DRV_STATE_0E)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_0E)) {
					lolo.local_2->f_00[G_DRV_STATE_0E] = 1;
					C_006A6BC8();//gl_code:CULL FACE/OFF
				} else if(lolo.local_1 & BIT(G_DRV_STATE_0D)) {//CULLFACE
					if(bp08->f_08 & BIT(G_DRV_STATE_0D)) {
						lolo.local_2->f_00[G_DRV_STATE_0D] = 1;
						C_006A6BAD();//gl_code:CULL FACE/FRONT
					} else {
						lolo.local_2->f_00[G_DRV_STATE_0D] = 0;
						C_006A6B92();//gl_code:CULL FACE/BACK
					}
				}
			} else if(lolo.local_1 & BIT(G_DRV_STATE_0D)) {//CULLFACE
				if(bp08->f_08 & BIT(G_DRV_STATE_0D)) {
					lolo.local_2->f_00[G_DRV_STATE_0D] = 1;
					C_006A6BAD();//gl_code:CULL FACE/FRONT
				} else {
					lolo.local_2->f_00[G_DRV_STATE_0D] = 0;
					C_006A6B92();//gl_code:CULL FACE/BACK
				}
			}
			//-- DEPTHTEST --
			if(lolo.local_1 & BIT(G_DRV_STATE_0F)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_0F))
					lolo.local_3 = 1;
				else
					lolo.local_3 = 0;
				lolo.local_2->f_00[G_DRV_STATE_0F] = lolo.local_3;
				C_006A728A(lolo.local_3);//gl_code:set depth test on/off
			}
			//-- DEPTHMASK --
			if(lolo.local_1 & BIT(G_DRV_STATE_10)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_10))
					lolo.local_3 = 1;
				else
					lolo.local_3 = 0;
				lolo.local_2->f_00[G_DRV_STATE_10] = lolo.local_3;
				C_006A72AD(lolo.local_3);//gl_code:set depth mask
			}
			//-- COLORKEY --
			if(lolo.local_1 & BIT(G_DRV_STATE_08)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_08))
					lolo.local_3 = 1;
				else
					lolo.local_3 = 0;
				lolo.local_2->f_00[G_DRV_STATE_08] = lolo.local_3;
			}
			//-- ALPHABLEND --
			if(lolo.local_1 & BIT(G_DRV_STATE_0A)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_0A))
					lolo.local_3 = 1;
				else
					lolo.local_3 = 0;
				if(lolo.local_3) {
					if(bp0c->f_93c)
						lolo.local_2->dwBlendMode = bp0c->f_940->dwBlendMode;
					else
						lolo.local_2->dwBlendMode = bp08->dwBlendMode;
				} else {
					lolo.local_2->dwBlendMode = BLEND_MODE_4;
				}
				C_006B4A59(lolo.local_2->dwBlendMode, bp0c);//gl:set blend mode
			}
			//-- SHADEMODE --
			if(lolo.local_1 & BIT(G_DRV_STATE_11)) {
				if((bp08->f_08 & BIT(G_DRV_STATE_11)) && !bp0c->f_92c) {
					if(bp08->dwD3DShadeMode == D3DSHADE_FLAT) {
						lolo.local_2->dwGouraud = 0;
						C_006A71DF();//gl_code:shade model:GL_FLAT
					} else {
						lolo.local_2->dwGouraud = 1;
						C_006A71EF();//gl_code:shade model:GL_SMOOTH
					}
				} else {
					lolo.local_2->dwGouraud = 0;
					C_006A71DF();//gl_code:shade model:GL_FLAT
				}
			}
			//-- --
			if(0);
			//-- WRAPU --
			if(lolo.local_1 & BIT(G_DRV_STATE_05)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_05))
					lolo.local_2->f_00[G_DRV_STATE_05] = 1;
				else
					lolo.local_2->f_00[G_DRV_STATE_06] = 0;//6 is error?
				C_006A7484(lolo.local_2->f_00[G_DRV_STATE_06]);//6 is error?
			}
			//-- WRAPV --
			if(lolo.local_1 & BIT(G_DRV_STATE_06)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_06))
					lolo.local_2->f_00[G_DRV_STATE_06] = 1;
				else
					lolo.local_2->f_00[G_DRV_STATE_06] = 0;
				C_006A74B6(lolo.local_2->f_00[G_DRV_STATE_06]);
			}
		} else {
			if(lolo.local_1 & ~(BIT(G_DRV_STATE_11)|BIT(G_DRV_STATE_01))) {//0xfffdfffd//else 006B4FF0
				//-- ALPHABLEND --
				if(lolo.local_1 & BIT(G_DRV_STATE_0A)) {
					if(bp08->f_08 & BIT(G_DRV_STATE_0A))
						lolo.local_3 = 1;
					else
						lolo.local_3 = 0;
					if(lolo.local_3) {
						if(bp0c->f_93c)
							lolo.local_2->dwBlendMode = bp0c->f_940->dwBlendMode;
						else
							lolo.local_2->dwBlendMode = bp08->dwBlendMode;
					} else {
						lolo.local_2->dwBlendMode = BLEND_MODE_4;
					}
					C_006B4A59(lolo.local_2->dwBlendMode, bp0c);//gl:set blend mode
				} else {
					lolo.local_2->dwBlendMode = BLEND_MODE_4;
					C_006B4A59(lolo.local_2->dwBlendMode, bp0c);//gl:set blend mode
				}
			}
			//-- TEXTURE --
			if(lolo.local_1 & BIT(G_DRV_STATE_01)) {
				lolo.local_9 = bp08->f_14;
				lolo.local_2->f_28 = lolo.local_9;
				if(lolo.local_9 && (bp08->f_08 & BIT(G_DRV_STATE_01))) {
					lolo.local_8 = lolo.local_9->f_84;
					lolo.local_7 = lolo.local_9->f_8c;
					if(lolo.local_7) {//else 006B509A
						if(lolo.local_7->f_1c) {//else 006B507F
							if(lolo.local_7->f_20[lolo.local_9->dwCurrentPaletteIndex] & 1)
								lolo.local_3 = 1;
							else
								lolo.local_3 = 0;
						} else {
							if(lolo.local_8->f_08)
								lolo.local_3 = 1;
							else
								lolo.local_3 = 0;
						}
					} else {
						if(lolo.local_8->f_08)
							lolo.local_3 = 1;
						else
							lolo.local_3 = 0;
					}
					lolo.local_2->f_00[G_DRV_STATE_08] = lolo.local_3;
				}
			}
			//-- SHADEMODE --
			if(lolo.local_1 & BIT(G_DRV_STATE_11)) {
				if((bp08->f_08 & BIT(G_DRV_STATE_11)) && !bp0c->f_92c) {
					if(bp08->dwD3DShadeMode == D3DSHADE_FLAT) {
						lolo.local_2->dwGouraud = 0;
						C_006A71DF();//gl_code:shade model:GL_FLAT
					} else {
						lolo.local_2->dwGouraud = 1;
						C_006A71EF();//gl_code:shade model:GL_SMOOTH
					}
				} else {
					lolo.local_2->dwGouraud = 0;
					C_006A71DF();//gl_code:shade model:GL_FLAT
				}
			}
			//-- --
		}
	}
}

//GRAPHIC_3_80?
void C_006B5122(struct t_dx_sfx_e0 *bp08, struct t_aa0 *bp0c) {
	if(bp08)
		C_006B57B8(bp08->f_14, bp0c);//GRAPHIC_3_78?
}

//GRAPHIC_3_84?change_layer
void C_006B5140(int dwLayer/*bp08*/, struct t_aa0 *bp0c) {
	bp0c->f_928 = dwLayer;
	switch(dwLayer) {
		case 0:
			bp0c->f_2ec->dwActive = 1;
			bp0c->f_2f0->dwActive = 0;
			C_00660D6E(bp0c->f_2ec, bp0c);//G_DRV_78:render "struct tPolygonInfo *"?
		break;
		case 1:
			bp0c->f_2ec->dwActive = 0;
			bp0c->f_2f0->dwActive = 1;
			C_00660D6E(bp0c->f_2f0, bp0c);//G_DRV_78:render "struct tPolygonInfo *"?
		break;
	}//end switch
}

//GRAPHIC_3_88:BeginScene
int C_006B51D2(int dwLayer/*bp08*/, struct t_aa0 *bp0c) {
	struct {
		HDC hDC;//local_3
		struct t_gl_code_450 *local_2;
		int dwSuccess;//local_1
	}lolo;

	lolo.dwSuccess = 0;
	if(bp0c->f_81c == 0) {
		lolo.dwSuccess = 1;
		bp0c->f_81c = 1;
		//-- --
		bp0c->f_81c = 0;
		lolo.local_2 = C_006B3D10(bp0c);//[local]get t_aa0->f_a68.f_14?
		if(1) {
			lolo.hDC = GetDC(bp0c->hWnd);
			if(lolo.hDC) {
				if(wglMakeCurrent(lolo.hDC, lolo.local_2->f_018))
					ReleaseDC(bp0c->hWnd, lolo.hDC);
				else
					lolo.dwSuccess = 0;
			}
		}
		//-- --
		if(lolo.dwSuccess) {
			bp0c->f_81c = 1;
			C_00660E95(dwLayer, bp0c);//G_DRV_84:change_layer?
		}
	}

	return lolo.dwSuccess;
}

//GRAPHIC_3_8C:EndScene
void C_006B5297(struct t_aa0 *bp08) {
	if(bp08->f_81c) {
		glFlush();
		bp08->f_81c = 0;
	}
}

//GRAPHIC_3_54:TextureSetPalette
int C_006B52BB(int _p08, int _p0c, int _p10, struct tPalette *bp14, struct tTextureObj *bp18) {
	struct {
		int dwTextureHandle;//local_2
		struct t_gl_code_08 *local_1;
	}lolo;

	if(1) {
		if(bp14 == 0) {
			if(bp18->dwCurrentPaletteIndex < 0)
				bp18->dwCurrentPaletteIndex = 0;
			bp18->f_84->dwCurrentPaletteIndex = bp18->dwCurrentPaletteIndex;
			lolo.local_1 = C_006B3D48(bp18);//[local]get texture group(struct tTextureObj->f_9c)?
			if(lolo.local_1) {//else 006B5368
				lolo.dwTextureHandle = C_006A7B97(bp18->dwCurrentPaletteIndex, lolo.local_1);//gl_code:get texture name?
				if(lolo.dwTextureHandle)
					bp18->dwTextureHandle = lolo.dwTextureHandle;
				else
					C_006B466F(bp18, bp18->f_84, bp18->f_80);//GRAPHIC_3_50:CreateTexture
			}
			C_006A74F9(bp18->dwTextureHandle);//gl_code:bindTexture
		}
	}

	return 1;
}

//GRAPHIC_3_58:SetPaletteData
int C_006B5380(int src_index/*bp08*/, int num/*bp0c*/, tBGRA *pSrc/*bp10*/, int dst_start/*bp14*/, struct tPalette *bp18, struct tTextureObj *bp1c) {
	struct {
		int local_6;
		int local_5;
		struct t_gl_code_08 *local_4;
		struct t_gl_code_14 *local_3;
		struct t_gl_code_450 *local_2;
		int local_1;
	}lolo;

	lolo.local_1 = 0;
	lolo.local_3 = C_006B3D27(bp18);//gl:get tPalette->f_3c?
	if(lolo.local_3) {//006B53DE
		lolo.local_2 = C_006B3D10(C_00676578());//[local]get t_aa0->f_a68.f_14?
		C_006A77F7(num, dst_start, &(pSrc[src_index]), lolo.local_3, lolo.local_2);//gl_code:write palette?
		lolo.local_1 = 1;
	} else if(1) {
		if(bp18 == 0) {
			lolo.local_4 = C_006B3D48(bp1c);//[local]get texture group(struct tTextureObj->f_9c)?
			if(lolo.local_4) {
				lolo.local_6 = dst_start / bp1c->f_84->dwPaletteEntryCount;
				lolo.local_5 = C_006A7B97(lolo.local_6, lolo.local_4);//gl_code:get texture name?
				if(lolo.local_5)
					C_006A74E8(lolo.local_5);//gl_code:deleteTexture
				C_006A7BCB(0, lolo.local_6, lolo.local_4);//gl_code:set texture name?
			}
		}
	}

	return lolo.local_1;
}

//GRAPHIC_3_90?callback for "sort"
void C_006B5453(int bp08, int _p0c) {
	void *local_1;
	
	local_1 = (void *)bp08;//possibly "struct t_dx_3d2d_f0 *"
	switch(FKMB(int, local_1, 0x00)) {
		case 0: break;//just for the build
	}
}

//GRAPHIC_3_48:SetMatrix
void C_006B546B(int bp08, LPD3DMATRIX bp0c, struct tMatrixInfo *bp10, struct t_aa0 *bp14) {
	if(bp10) {
		switch(bp08) {
			case 0://world
				if(bp10->f_14)
					*bp10->f_14 = *bp0c;
				else
					bp10->f_14 = bp0c;
			break;
			case 1://view
				if(bp10->f_18)
					*bp10->f_18 = *bp0c;
				else
					bp10->f_18 = bp0c;
			break;
			case 2://projection
				if(bp10->f_1c)
					*bp10->f_1c = *bp0c;
				else
					bp10->f_1c = bp0c;
			break;
		}//end switch
	}
}

//gl:draw triangles[+transform]?
void C_006B550B(LPD3DMATRIX bp08, struct tIndexedPrimitives *bp0c, struct tRenderState *bp10, struct t_aa0 *bp14) {
	struct {
		struct tTextureObj *local_19;
		int local_18;
		D3DMATRIX local_17;
		struct t_dx_rendi_e4 *local_1;
	}lolo;

	lolo.local_1 = bp14->f_944;
	fast_MatrixMultiplication4x4_transpose(bp08, &bp14->f_8d0, &lolo.local_17);
	if(lolo.local_1->f_28) {
		if(bp10)
			lolo.local_19 = bp10->f_14;
		else
			lolo.local_19 = lolo.local_1->f_28;
		C_006A74F9(lolo.local_19->dwTextureHandle);//gl_code:bindTexture
		if(lolo.local_19->f_8c) {
			lolo.local_18 = lolo.local_1->f_00[G_DRV_STATE_08];//color key flat on?
			C_006A7928(lolo.local_18, 0, lolo.local_19->f_8c->f_10, lolo.local_19->dwCurrentPaletteIndex, lolo.local_19->f_8c->f_18, C_006B3D27(lolo.local_19->f_8c), lolo.local_19);//gl_code:changeTexturePalette
		}
		if(!lolo.local_1->dwGouraud)
			C_006A8558(bp0c->dwIndexCount, bp0c->lpwIndices, bp0c->lpvVertices, &lolo.local_17);//gl_code:draw triangles(TEXTURED FLAT+TRANSFORM)?
		else
			C_006A87AC(bp0c->dwIndexCount, bp0c->lpwIndices, bp0c->lpvVertices, &lolo.local_17);//gl_code:draw triangles(TEXTURED GOURAUD+TRANSFORM)?
	} else {
		C_006A73D3(0);//gl_code:setTextureEnabled
		if(!lolo.local_1->dwGouraud)
			C_006A7DEE(bp0c->dwIndexCount, bp0c->lpwIndices, bp0c->lpvVertices, &lolo.local_17);//gl_code:draw triangles(FLAT+TRANSFORM)?
		else
			C_006A8002(bp0c->dwIndexCount, bp0c->lpwIndices, bp0c->lpvVertices, &lolo.local_17);//gl_code:draw triangles(GOURAUD+TRANSFORM)?
	}
}

//gl:draw triangles[no transform]?
void C_006B5676(struct tIndexedPrimitives *bp08, struct tRenderState *bp0c, struct t_aa0 *bp10) {
	struct {
		struct tTextureObj *local_3;
		int local_2;

		struct t_dx_rendi_e4 *local_1;
	}lolo;

	lolo.local_1 = bp10->f_944;
	//
	if(lolo.local_1->f_28) {
		if(bp0c)
			lolo.local_3 = bp0c->f_14;
		else
			lolo.local_3 = lolo.local_1->f_28;
		C_006A74F9(lolo.local_3->dwTextureHandle);//gl_code:bindTexture
		if(lolo.local_3->f_8c) {
			lolo.local_2 = lolo.local_1->f_00[G_DRV_STATE_08];//color key flat on?
			C_006A7928(lolo.local_2, 0, lolo.local_3->f_8c->f_10, lolo.local_3->dwCurrentPaletteIndex, lolo.local_3->f_8c->f_18, C_006B3D27(lolo.local_3->f_8c), lolo.local_3);//gl_code:changeTexturePalette
		}
		if(!lolo.local_1->dwGouraud)
			C_006A8A3E(bp08->dwIndexCount, bp08->lpwIndices, bp08->lpvVertices);//gl_code:draw triangles(TEXTURED FLAT)?
		else
			C_006A8BFC(bp08->dwIndexCount, bp08->lpwIndices, bp08->lpvVertices);//gl_code:draw triangles(TEXTURED GOURAUD)?
	} else {
		C_006A73D3(0);//gl_code:setTextureEnabled
		if(!lolo.local_1->dwGouraud)
			C_006A8242(bp08->dwIndexCount, bp08->lpwIndices, bp08->lpvVertices);//gl_code:draw triangles(FLAT)?
		else
			C_006A83AE(bp08->dwIndexCount, bp08->lpwIndices, bp08->lpvVertices);//gl_code:draw triangles(GOURAUD)?
	}
}

//GRAPHIC_3_78?
void C_006B57B8(struct tPolygonInfo *bp08, struct t_aa0 *bp0c) {
	struct {
		//
		LPD3DMATRIX local_22;
		struct tTransparentElement *local_21;
		struct t_dx_sfx_84 *pPoly;//local_20
		LPD3DMATRIX local_19;
		void *lpvVertices;//local_18
		LPD3DMATRIX local_17;
		struct tTransparentElement *local_16;
		LPD3DMATRIX local_15;
		struct tTransparentElement *local_14;
		struct t_instance_90 *local_13;
		int dwUse_3D2D;//local_12
		int dwIsTransparent;//local_11
		int dwRenderNow;//local_10
		struct t_g_drv_GroupInfo *local_9;
		int i;//local_8
		struct t_instance_18 *local_7;
		int dwIsSync;//local_6
		struct tRenderState *pRenderState;//local_5
		int dwIsActive;//local_4
		struct tMatrixInfo *local_3;
		struct tIndexedPrimitives *pIndexedPrimitives;//local_2
		//
		//
		//
		int local_1;
	}lolo;

	lolo.local_1 = 0;
	//
	//
	if(bp08 && bp08->dwActive) {
		lolo.local_3 = bp08->f_40;
		lolo.local_7 = &(bp08->f_14);
		//-- is sync? --
		lolo.dwIsActive = 0;
		if(lolo.local_7->dwActive) {//==was allocated with C_0068F860?
			lolo.dwIsActive = 1;
			if(lolo.local_7->f_14->dwFrameCounter == lolo.local_7->dwFrameCounter)
				lolo.dwIsSync = 1;
			else
				lolo.dwIsSync = 0;
		}
		//-- global renderState --
		lolo.pRenderState = 0;
		if(bp08->f_2c)
			lolo.pRenderState = bp08->f_34;
		//-- --
		lolo.local_9 = 0;
		if(bp08->f_30)
			lolo.local_9 = bp08->f_30->pGroupInfo;
		//-- --
		for(lolo.i = 0; lolo.i < bp08->dwGroupCount; lolo.i ++) {
			lolo.dwIsTransparent = 0;
			//-- individual renderState --
			if(bp08->f_38)
				lolo.pRenderState = bp08->f_3c[lolo.i];
			//-- set some other flag --
			if(bp0c->dwUse_3D2D && lolo.pRenderState && lolo.pRenderState->dwUse_3D2D)
				lolo.dwUse_3D2D = 1;
			else
				lolo.dwUse_3D2D = 0;
			//-- check if transparent --
			if(lolo.pRenderState) {
				switch(bp0c->f_928) {//"layer"
					case 0:
						lolo.dwRenderNow = !(lolo.pRenderState->f_08 & (BIT(G_DRV_STATE_0A)|BIT(G_DRV_STATE_04)));
						if(lolo.dwUse_3D2D) {
							;//
						} else {
							lolo.dwIsTransparent = !lolo.dwRenderNow;
						}
						lolo.dwRenderNow = 1;
					break;
					case 1: lolo.dwRenderNow = 1; break;
					case 3: lolo.dwRenderNow = 1; break;
					default:
						lolo.dwRenderNow = 0;
				}//end switch
			} else {
				lolo.dwRenderNow = 1;
			}
			//-- --
			if(lolo.dwRenderNow) {//else 006B6067
				//-- --
				//-- --
				//
				//
				//
				//
				//
				//
				//-- --
				if(lolo.dwIsTransparent) {
					;//
				} else {
					C_006B4AF2(lolo.pRenderState, bp0c);//GRAPHIC_3_68:SetRenderState
				}
				//-- --
				//
				//
				//
				//
				//
				//
				//-- --
				if(lolo.dwIsActive) {//else 006B5F36
					//****************************
					//*** lolo.dwIsActive true ***
					//****************************
					if(lolo.dwIsSync && (lolo.local_13 = lolo.local_7->f_10)) {//else 006B5F31
						switch(lolo.local_13->f_04) {
							case 0://[unused]?
								do {
									if(lolo.dwIsTransparent) {//else 006B5AC8
										if(lolo.local_14 = C_006A2865(bp0c->f_938)) {//dx_rend:"transparent" heap alloc//else 006B5AC3
											lolo.local_14->dwGroupIndex = lolo.i;
											lolo.local_14->f_08 = bp08;
											lolo.local_14->f_0c = lolo.pRenderState;
											if(bp08->f_94)
												lolo.local_14->f_5c = *(bp08->f_9c);
											//-- --
											switch(lolo.local_7->f_08) {
												case 0://2D?
													lolo.local_14->f_10 = 0;
													lolo.local_14->f_54 = 0;
												break;
												case 1://3D?
													lolo.local_14->f_10 = 0;
													lolo.local_14->f_54 = 1;
													lolo.local_14->f_58 = &(lolo.local_13->f_0c);
												break;
												case 2:
													lolo.local_14->f_10 = 1;
													fast_MatrixMultiplicationRotTrans(&(lolo.local_13->f_0c), bp0c->f_2fc, &lolo.local_14->f_14);
													C_0067BC5B(&(lolo.local_14->f_14));//dx_mat:last column to {0,0,0,1}
													lolo.local_14->f_54 = 0;
												break;
												default:
													lolo.local_14->f_10 = 0;
													lolo.local_14->f_54 = 0;
											}//end switch
										}
//goto 006B5B96
									} else {
										switch(lolo.local_7->f_08) {
											case 0: lolo.local_15 = 0; break;//2D?
											case 1: lolo.local_15 = &(lolo.local_13->f_0c); break;//3D?
											case 2:
												fast_MatrixMultiplicationRotTrans(&(lolo.local_13->f_0c), bp0c->f_2fc, &D_00919660);
												lolo.local_15 = &D_00919660;
											break;
											default:
												lolo.local_15 = 0;
										}//end switch
										//-- --
										if(bp08->f_50 && (lolo.pIndexedPrimitives = bp08->f_50[lolo.i])) {//else 006B5B96
											if(lolo.dwUse_3D2D)
												C_00665793(lolo.local_15, 0, lolo.pIndexedPrimitives, bp08, lolo.pRenderState, lolo.local_9, bp0c);//dx_3d2d:...
											else if(bp08->dwClipped && lolo.local_15)
												C_006B550B(lolo.local_15, lolo.pIndexedPrimitives, lolo.pRenderState, bp0c);//gl:draw triangles[+transform]?
										}//if(bp08->f_50 && ...) ...
									}//if(lolo.dwIsTransparent) ...
									lolo.local_13 = lolo.local_13->pNext;
								} while(lolo.local_13);
							break;
							case 1://render special meshes[combat]?
								do {
									if(lolo.dwIsTransparent) {//else 006B5CC6
										if(lolo.local_16 = C_006A2865(bp0c->f_938)) {//dx_rend:"transparent" heap alloc//else 006B5CC1
											lolo.local_16->dwGroupIndex = lolo.i;
											lolo.local_16->f_08 = bp08;
											lolo.local_16->f_0c = lolo.pRenderState;
											if(bp08->f_94)
												lolo.local_16->f_5c = *(bp08->f_9c);
											//-- --
											switch(lolo.local_7->f_08) {
												case 0://2D?
													lolo.local_16->f_10 = 0;
													lolo.local_16->f_54 = 0;
												break;
												case 1://3D?
													lolo.local_16->f_10 = 0;
													lolo.local_16->f_54 = 1;
													lolo.local_16->f_58 = &(lolo.local_13->f_0c);
												break;
												case 2:
													lolo.local_16->f_10 = 1;
													fast_MatrixMultiplicationRotTrans(&(lolo.local_13->f_0c), bp0c->f_2fc, &lolo.local_16->f_14);
													C_0067BC5B(&(lolo.local_16->f_14));//dx_mat:last column to {0,0,0,1}
													lolo.local_16->f_54 = 0;
												break;
												default:
													lolo.local_16->f_10 = 0;
													lolo.local_16->f_54 = 0;
											}//end switch
										}
//goto 006B5DE4
									} else {
										switch(lolo.local_7->f_08) {
											case 0: lolo.local_17 = 0; break;//2D?
											case 1: lolo.local_17 = &(lolo.local_13->f_0c); break;//3D?
											case 2:
												fast_MatrixMultiplicationRotTrans(&(lolo.local_13->f_0c), bp0c->f_2fc, &D_00919660);
												lolo.local_17 = &D_00919660;
											break;
											default:
												lolo.local_17 = 0;
										}//end switch
										//-- --
										if(bp08->f_50 && (lolo.pIndexedPrimitives = bp08->f_50[lolo.i])) {//else 006B5DE4
											if(lolo.local_13->f_4c.f_00[6] || lolo.local_13->f_4c.f_00[7]) {//else 006B5D7C
												C_0068D2B8(lolo.i, bp08, &(lolo.local_13->f_4c));//vertex buffer:complex blend?
												//
											} else if(lolo.dwUse_3D2D) {//else 006B5DA6
												C_00665793(lolo.local_17, 0, lolo.pIndexedPrimitives, bp08, lolo.pRenderState, lolo.local_9, bp0c);//dx_3d2d:...
											} else {
												C_0068D2B8(lolo.i, bp08, &(lolo.local_13->f_4c));//vertex buffer:complex blend?
												if(bp08->dwClipped && lolo.local_17)
													C_006B550B(lolo.local_17, lolo.pIndexedPrimitives, lolo.pRenderState, bp0c);//gl:draw triangles[+transform]?
											}
										}//if(bp08->f_50 && ...) ...
									}//if(lolo.dwIsTransparent) ...
									lolo.local_13 = lolo.local_13->pNext;
								} while(lolo.local_13);
							break;
							case 2://render special triangles/quads(dx_sfx)?
								if(bp08->f_50 && (lolo.pIndexedPrimitives = bp08->f_50[lolo.i])) {
									lolo.lpvVertices = lolo.pIndexedPrimitives->lpvVertices;
									//-- --
									//
									//
									//
									//
									//-- --
									do {
										switch(lolo.local_7->f_08) {
											case 0: lolo.local_19 = 0; break;//2D?
											case 1: lolo.local_19 = &(lolo.local_13->f_0c); break;//3D?
											case 2:
												fast_MatrixMultiplicationRotTrans(&(lolo.local_13->f_0c), bp0c->f_2fc, &D_00919660);
												lolo.local_19 = &D_00919660;
											break;
											default:
												lolo.local_19 = 0;
										}//end switch
										//-- --
										//
										//
										//
										//
										//-- --
										lolo.pPoly = lolo.local_13->f_08;
										if(lolo.pPoly->dwPolygonType == DX_SFX_TYPE_11)
											lolo.lpvVertices = lolo.pPoly->f_7c;
										else
											C_00671742(lolo.dwUse_3D2D, lolo.pRenderState, lolo.pPoly);//dx_sfx:convert to vertices?
										if(lolo.dwUse_3D2D) {
											C_00665D9A(lolo.local_19, lolo.lpvVertices, lolo.pIndexedPrimitives, lolo.pRenderState, lolo.pPoly, bp0c);//dx_3d2d:...
										} else if(bp08->dwClipped) {
											if(lolo.local_19)
												C_006B550B(lolo.local_19, lolo.pIndexedPrimitives, lolo.pRenderState, bp0c);//gl:draw triangles[+transform]?
											else
												C_006B5676(lolo.pIndexedPrimitives, lolo.pRenderState, bp0c);//gl:draw triangles[no transform]?
										}
										lolo.local_13 = lolo.local_13->pNext;
									} while(lolo.local_13);
								}//if(bp08->f_50 && ...) ...
							break;
						}//end switch
					}//if(lolo.dwIsSync && ...) ...
//006B5F31	goto 006B6067
				} else {
					//*****************************
					//*** lolo.dwIsActive false ***
					//*****************************
					if(lolo.dwIsTransparent) {//else 006B5FEF
						if(lolo.local_21 = C_006A2865(bp0c->f_938)) {//dx_rend:"transparent" heap alloc//else 006B5FED
							lolo.local_21->dwGroupIndex = lolo.i;
							lolo.local_21->f_08 = bp08;
							lolo.local_21->f_0c = lolo.pRenderState;
							if(bp08->f_94)
								lolo.local_21->f_5c = *(bp08->f_9c);
							//-- --
							lolo.local_22 = C_0067C9BE(0/*world?*/, lolo.local_3);//dx_mat:get "global" matrix
							if(lolo.local_22) {//else 006B5FD9
								lolo.local_21->f_10 = 1;
								lolo.local_21->f_14 = *lolo.local_22;
								lolo.local_21->f_54 = 0;
							} else {
								lolo.local_21->f_10 = 0;
								lolo.local_21->f_54 = 0;
							}
						}
//006B5FED	goto 006B6067
					} else {
						if(bp08->f_50 && (lolo.pIndexedPrimitives = bp08->f_50[lolo.i])) {//else 006B6067
							if(lolo.dwUse_3D2D)
								C_00665793(lolo.local_3->f_14, 0, lolo.pIndexedPrimitives, bp08, lolo.pRenderState, lolo.local_9, bp0c);//dx_3d2d:...
							else if(bp08->dwClipped && lolo.local_3->f_14)
								C_006B550B(lolo.local_3->f_14, lolo.pIndexedPrimitives, lolo.pRenderState, bp0c);//gl:draw triangles[+transform]?
						}//if(bp08->f_50 && ...) ...
					}//if(lolo.dwIsTransparent) ...
				}//if(lolo.dwIsActive) ...
			}//if(lolo.dwRenderNow) ...
//006B6067
			if(lolo.pRenderState)
				lolo.pRenderState ++;
			if(lolo.local_9)
				lolo.local_9 ++;
		}//end for
	}
}

//GRAPHIC_3_7C:RenderTransparent
void C_006B6090(struct tTransparentElement *bp08, struct t_aa0 *bp0c) {
	struct {
		struct t_g_drv_GroupInfo *local_5;
		struct tIndexedPrimitives *pIndexedPrimitives;//local_4
		struct tRenderState *local_3;
		LPD3DMATRIX local_2;
		struct tPolygonInfo *local_1;
	}lolo;

	//
	lolo.local_1 = bp08->f_08;
	lolo.local_3 = bp08->f_0c;
	if(lolo.local_1->f_50 && (lolo.pIndexedPrimitives = lolo.local_1->f_50[bp08->dwGroupIndex])) {//else 006B6152
		if(lolo.local_1->f_30->pGroupInfo)
			lolo.local_5 = &(lolo.local_1->f_30->pGroupInfo[bp08->dwGroupIndex]);
		else
			lolo.local_5 = 0;
		C_006B4AF2(lolo.local_3, bp0c);//GRAPHIC_3_68:SetRenderState
		if(bp08->f_10)
			lolo.local_2 = &(bp08->f_14);
		if(bp08->f_54)
			lolo.local_2 = bp08->f_58;
		//-- --
		if(lolo.local_1->dwClipped)
			C_006B550B(lolo.local_2, lolo.pIndexedPrimitives, lolo.local_3, bp0c);//gl:draw triangles[+transform]?
	}
}

//GRAPHIC_3_10:Flip
void C_006B6156(struct t_aa0 *bp08) {
	C_006A7157(C_006B3D10(bp08));//gl_code:flush & swap buffers?
}

//GRAPHIC_3_EC:"render polygons in list struct t_aa0::f_2e8"?
void C_006B6170(struct t_aa0 *) {
}
