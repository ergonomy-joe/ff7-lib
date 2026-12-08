/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\dx_graph.cpp"

#include "../ff7.h"
////////////////////////////////////////
struct t_14_bis {
	/*00*/int dwHasFound;
	/*04*/int dwCount;
	/*08*/struct tTextureInfo *f_08;
	/*0c*/struct tTextureInfo *f_0c;
	/*10*/struct tTexHeader *f_10;
};
////////////////////////////////////////
bool D_0090FBB8 = true;
unsigned short D_0090FBBC = 1;
unsigned __0090FBC0 = 0x0000FFFF;
////////////////////////////////////////
bool D_00DB2BF4;
//00DB2BF8
unsigned short D_00DB2BFC;
//00DB2C00
//00DB2C04:""
////////////////////////////////////////
//dx_graph:count bits set in dword?
int C_00685DA0(int dwValue/*bp08*/) {
	struct {
		int dwMask;//local_3;
		int i;//local_2
		int dwResult;//local_1
	}lolo;

	lolo.dwMask = 1;
	lolo.dwResult = 0;
	for(lolo.i = 0; lolo.i < 32; lolo.i ++) {
		if(dwValue & lolo.dwMask)
			lolo.dwResult ++;
		lolo.dwMask <<= 1;
	}//end for

	return lolo.dwResult;
}

//dx_graph:first bit set in dword?
int C_00685DF0(int dwValue/*bp08*/) {
	struct {
		int dwMask;//local_3
		int i;//local_2
		int dwResult;//local_1
	}lolo;

	lolo.dwMask = 1;
	lolo.dwResult = 0;
	for(lolo.i = 0; lolo.i < 32; lolo.i ++) {
		if(dwValue & lolo.dwMask) {
			lolo.dwResult = lolo.i;
			break;
		}
		lolo.dwMask <<= 1;
	}

	return lolo.dwResult;
}

//unused bits?
int C_00685E3F(int dwValue/*bp08*/) {
	int dwResult;

	dwResult = 0;
	if(dwValue > 0)
		dwResult = 8 - dwValue;

	return dwResult;
}

//dx_graph:init "struct tTextureInfo *"
void C_00685E62(int dwRGBBitCount, int dwRBitMask, int dwGBitMask, int dwBBitMask, int dwRGBAlphaBitMask, struct tTextureInfo *bp1c) {
	bp1c->dwBitsPerPixel = dwRGBBitCount;
	bp1c->dwBytesPerPixel = (bp1c->dwBitsPerPixel / 8) + (bp1c->dwBitsPerPixel & 1);
	//-- --
	bp1c->dwRedBitCount = C_00685DA0(dwRBitMask);//dx_graph:count bits set in dword?
	bp1c->dwGreenBitCount = C_00685DA0(dwGBitMask);//dx_graph:count bits set in dword?
	bp1c->dwBlueBitCount = C_00685DA0(dwBBitMask);//dx_graph:count bits set in dword?
	bp1c->dwAlphaBitCount = C_00685DA0(dwRGBAlphaBitMask);//dx_graph:count bits set in dword?
	//-- --
	bp1c->dwRedMask = dwRBitMask;
	bp1c->dwGreenMask = dwGBitMask;
	bp1c->dwBlueMask = dwBBitMask;
	bp1c->dwAlphaMask = dwRGBAlphaBitMask;
	//-- --
	bp1c->dwRedShift = C_00685DF0(dwRBitMask);//dx_graph:first bit set in dword?
	bp1c->dwGreenShift = C_00685DF0(dwGBitMask);//dx_graph:first bit set in dword?
	bp1c->dwBlueShift = C_00685DF0(dwBBitMask);//dx_graph:first bit set in dword?
	bp1c->dwAlphaShift = C_00685DF0(dwRGBAlphaBitMask);//dx_graph:first bit set in dword?
	//-- --
	bp1c->dwRedUnusedBits = C_00685E3F(bp1c->dwRedBitCount);//unused bits?
	bp1c->dwGreenUnusedBits = C_00685E3F(bp1c->dwGreenBitCount);//unused bits?
	bp1c->dwBlueUnusedBits = C_00685E3F(bp1c->dwBlueBitCount);//unused bits?
	bp1c->dwAlphaUnusedBits = C_00685E3F(bp1c->dwAlphaBitCount);//unused bits?
	//-- --
	bp1c->dwRedMax = BIT(bp1c->dwRedBitCount) - 1;
	bp1c->dwGreenMax = BIT(bp1c->dwGreenBitCount) - 1;
	bp1c->dwBlueMax = BIT(bp1c->dwBlueBitCount) - 1;
	bp1c->dwAlphaMax = BIT(bp1c->dwAlphaBitCount) - 1;
}

//dx_graph:init "struct tTextureInfo"?
void C_00685FF0(LPDDPIXELFORMAT bp08, struct tTextureInfo *bp0c) {
	//-- --
	bp0c->dwUsePalette = 0;
	bp0c->dwBitsPerIndex = 0;
	if(bp08->dwFlags & DDPF_PALETTEINDEXED1) {//0x800
		bp0c->dwUsePalette = 1;
		bp0c->dwBitsPerIndex = 1;
	}
	if(bp08->dwFlags & DDPF_PALETTEINDEXED2) {//0x1000
		bp0c->dwUsePalette = 1;
		bp0c->dwBitsPerIndex = 2;
	}
	if(bp08->dwFlags & DDPF_PALETTEINDEXED4) {//8
		bp0c->dwUsePalette = 1;
		bp0c->dwBitsPerIndex = 4;
	}
	if(bp08->dwFlags & DDPF_PALETTEINDEXED8) {//0x20
		bp0c->dwUsePalette = 1;
		bp0c->dwBitsPerIndex = 8;
	}
	//-- --
	bp0c->f_18 = 0;
	if(bp08->dwFlags & DDPF_PALETTEINDEXEDTO8)//0x10
		bp0c->f_18 = 1;
	//-- --
	if(bp08->dwFlags & DDPF_RGB)//0x40
		C_00685E62(bp08->dwRGBBitCount, bp08->dwRBitMask, bp08->dwGBitMask, bp08->dwBBitMask, bp08->dwRGBAlphaBitMask, bp0c);//dx_graph:init "struct tTextureInfo *"
}

//dx_graph:init "struct tTextureInfo *"[2]
void C_006860EF(struct t_dx_graph_18 *bp08, struct tTextureInfo *bp0c) {
	bp0c->dwUsePalette = bp08->f_00;
	if(bp0c->dwUsePalette)
		bp0c->dwBitsPerIndex = bp08->f_04;
	C_00685E62(bp08->f_04, bp08->f_08, bp08->f_0c, bp08->f_10, bp08->f_14, bp0c);//dx_graph:init "struct tTextureInfo *"
}

//dx_graph:...
int C_00686143(unsigned dwRed/*bp08*/, unsigned dwGreen/*bp0c*/, unsigned dwBlue/*bp10*/) {
	struct {
		unsigned dwAlpha;//local_4
		struct tTextureInfo *local_3;
		int dwResult;//local_2
		struct t_aa0 *local_1;
	}lolo;

	lolo.dwResult = 0;
	lolo.local_1 = C_00676578();
	if(lolo.local_1) {
		lolo.local_3 = &(lolo.local_1->f_79c);
		if(lolo.local_3->dwUsePalette) {
			;//
		} else {
			lolo.dwResult = 
				((dwRed >> lolo.local_3->dwRedUnusedBits) << lolo.local_3->dwRedShift) |
				((dwGreen >> lolo.local_3->dwGreenUnusedBits) << lolo.local_3->dwGreenShift) |
				((dwBlue >> lolo.local_3->dwBlueUnusedBits) << lolo.local_3->dwBlueShift)
			;
			if(lolo.local_3->dwAlphaBitCount > 0) {
				lolo.dwAlpha = 0xff;
				lolo.dwResult |= (lolo.dwAlpha >> lolo.local_3->dwAlphaUnusedBits) << lolo.local_3->dwAlphaShift;
			}
		}
	}

	return lolo.dwResult;
}

//dx_graph:BGRA to "system" color?
int C_006861EC(tBGRA bp08, struct tTextureInfo *bp0c) {
	struct {
		unsigned tmp_blu;//local_7
		unsigned tmp_gre;//local_6
		int gre;//local_5
		unsigned tmp_red;//local_4
		int blu;//local_3
		int red;//local_2
		int local_1;
	}lolo;

	if(bp0c->dwUsePalette) {
		bp08.bgra = 0xffffffff;
	} else {
		lolo.tmp_red = bp08.c.r * bp0c->dwRedMax; lolo.red = (lolo.tmp_red / 0xff) + (0x7f < (lolo.tmp_red % 0xff));
		lolo.tmp_gre = bp08.c.g * bp0c->dwGreenMax; lolo.gre = (lolo.tmp_gre / 0xff) + (0x7f < (lolo.tmp_gre % 0xff));
		lolo.tmp_blu = bp08.c.b * bp0c->dwBlueMax; lolo.blu = (lolo.tmp_blu / 0xff) + (0x7f < (lolo.tmp_blu % 0xff));
		lolo.local_1 = (lolo.red << bp0c->dwRedShift) | (lolo.gre << bp0c->dwGreenShift) | (lolo.blu << bp0c->dwBlueShift);
		if(bp0c->dwAlphaBitCount > 0)
			lolo.local_1 |= ((unsigned)(bp08.c.a * bp0c->dwAlphaMax) / 0xff) << bp0c->dwAlphaShift;
	}

	return lolo.local_1;
}

//dx_graph:...
//(looks like C_00686351)
int C_0068631E(int *bp08, int *bp0c, int *bp10, tBGRA bp14) {
	return bp08[bp14.c.r] | bp0c[bp14.c.g] | bp10[bp14.c.b];
}

//dx_graph:BGRA to "system" palette?
int C_00686351(tBGRA bp08, struct t_aa0 *bp0c) {
	return bp0c->f_a34[bp08.c.r] | bp0c->f_a38[bp08.c.g] | bp0c->f_a3c[bp08.c.b];
}

//dx_graph:init "system" palette?
void C_00686396(int *pRed/*bp08*/, int *pGre/*bp0c*/, int *pBlu/*bp10*/, struct tTextureInfo *bp14) {
	struct {
		int i;//local_4
		tBGRA blu;//local_3
		tBGRA gre;//local_2
		tBGRA red;//local_1
	}lolo;

	//[0~1] : 0x00/0x00/0x00
	lolo.red.bgra = 0xff000000;
	lolo.gre.bgra = 0xff000000;
	lolo.blu.bgra = 0xff000000;
	for(lolo.i = 0; lolo.i < 2; lolo.i ++) {
		pRed[lolo.i] = C_006861EC(lolo.red, bp14);//dx_graph:BGRA to "system" color?
		pGre[lolo.i] = C_006861EC(lolo.gre, bp14);//dx_graph:BGRA to "system" color?
		pBlu[lolo.i] = C_006861EC(lolo.blu, bp14);//dx_graph:BGRA to "system" color?
	}
	//[2~0x101] : 0x00~0xff/0x00~0xff/0x00~0xff
	for(lolo.i = 0; lolo.i < 0x100; lolo.i ++) {
		lolo.red.c.r = lolo.i;
		lolo.gre.c.g = lolo.i;
		lolo.blu.c.b = lolo.i;
		pRed[lolo.i + 2] = C_006861EC(lolo.red, bp14);//dx_graph:BGRA to "system" color?
		pGre[lolo.i + 2] = C_006861EC(lolo.gre, bp14);//dx_graph:BGRA to "system" color?
		pBlu[lolo.i + 2] = C_006861EC(lolo.blu, bp14);//dx_graph:BGRA to "system" color?
	}
	//[0x102~0x103] : 0xff/0xff/0xff
	for(lolo.i = 0; lolo.i < 2; lolo.i ++) {
		lolo.red.c.r = 0xff;
		lolo.gre.c.g = 0xff;
		lolo.blu.c.b = 0xff;
		pRed[lolo.i + 2 + 0x100] = C_006861EC(lolo.red, bp14);//dx_graph:BGRA to "system" color?
		pGre[lolo.i + 2 + 0x100] = C_006861EC(lolo.gre, bp14);//dx_graph:BGRA to "system" color?
		pBlu[lolo.i + 2 + 0x100] = C_006861EC(lolo.blu, bp14);//dx_graph:BGRA to "system" color?
	}
}

//dx_graph:[16bpp,24bpp,32bpp]
tBGRA C_00686514(unsigned bp08, struct tTextureInfo *bp0c) {
	tBGRA local_1;

	if(bp0c->dwUsePalette) {
		local_1.bgra = 0xffff0000;//red?
		if(bp08 < bp0c->f_1c && bp0c->f_24)
			local_1 = bp0c->f_24[bp08];
	} else {
		local_1.c.r = (((bp08 & bp0c->dwRedMask) >> bp0c->dwRedShift) * 0xff) / bp0c->dwRedMax;
		local_1.c.g = (((bp08 & bp0c->dwGreenMask) >> bp0c->dwGreenShift) * 0xff) / bp0c->dwGreenMax;
		local_1.c.b = (((bp08 & bp0c->dwBlueMask) >> bp0c->dwBlueShift) * 0xff) / bp0c->dwBlueMax;
		if(bp0c->dwAlphaBitCount > 0)
			local_1.c.a = (((bp08 & bp0c->dwAlphaMask) >> bp0c->dwAlphaShift) * 0xff) / bp0c->dwAlphaMax;
		else
			local_1.c.a = 0xff;
	}

	return local_1;
}

//dx_graph:[8bpp]
tBGRA C_006865F0(unsigned bp08, int dwPaletteIndex/*bp0c*/, struct tTextureInfo *bp10) {
	tBGRA local_1;

	if(bp10->dwUsePalette) {
		local_1.bgra = 0xffff0000;//red?
		if(bp10->f_24) {
			bp08 += dwPaletteIndex * bp10->f_20;
			if(bp08 < bp10->f_1c)
				local_1 = bp10->f_24[bp08];
		}
	} else {
		local_1.c.r = (((bp08 & bp10->dwRedMask) >> bp10->dwRedShift) * 0xff) / bp10->dwRedMax;
		local_1.c.g = (((bp08 & bp10->dwGreenMask) >> bp10->dwGreenShift) * 0xff) / bp10->dwGreenMax;
		local_1.c.b = (((bp08 & bp10->dwBlueMask) >> bp10->dwBlueShift) * 0xff) / bp10->dwBlueMax;
		if(bp10->dwAlphaBitCount > 0)
			local_1.c.a = (((bp08 & bp10->dwAlphaMask) >> bp10->dwAlphaShift) * 0xff) / bp10->dwAlphaMax;
		else
			local_1.c.a = 0xff;
	}

	return local_1;
}

int C_00686924(struct tTextureInfo *, struct t_14_bis **);//"TEXTURE FORMAT CALLBACK\n"[lookup #2/try #2](callback)
int C_00686AEC(struct tTextureInfo *, struct t_14_bis **);//"TEXTURE FORMAT CALLBACK 2\n"[lookup #3/try #3](callback)
int C_00686C89(struct tTextureInfo *, struct t_14_bis **);//"TEXTURE FORMAT CALLBACK\n"[try #4](callback)
int C_00686E31(struct tTextureInfo *, struct t_14_bis **);//"TEXTURE FORMAT CALLBACK\n"[lookup #1/try #1](callback)

//dx_graph:"FIND TEXTURE FORMAT\n"
struct tTextureInfo *C_006866DE(struct t_rsd_74 *bp08, struct tTexHeader *bp0c, struct t_aa0 *bp10) {
	struct {
		int local_11;
		struct tTextureInfo *local_10;
		int dwRSDFlags;//local_9
		void *local_8;
		struct t_14_bis *local_7;
		struct t_list_List *local_6;
		struct t_14_bis local_5;
	}lolo;

	//-- --
	lolo.dwRSDFlags = 0;
	if(bp08)
		lolo.dwRSDFlags = bp08->dwRSDFlags;
	//-- --
	lolo.local_10 = 0;
	lolo.local_7 = &lolo.local_5;
	if(0)
		dx_dbg_puts("FIND TEXTURE FORMAT\n");
	if(bp10) {//else 0068690A
		lolo.local_6 = bp10->f_2c8;
		if(lolo.local_6) {//else 0068690A
			C_006600F2(sizeof(struct t_14_bis), lolo.local_7);//mem:ZeroMem
			lolo.local_7->f_10 = bp0c;
			lolo.local_8 = (void *)lolo.local_7;
			//-- lookup #1 --
			if(lolo.dwRSDFlags & RSD_00)
				C_0069B2F7((int (*)(void *, void **))C_00686E31, &lolo.local_8, lolo.local_6);//list:call function on all elements?
			//-- lookup #2 --
			if(lolo.local_7->dwHasFound == 0 && (lolo.dwRSDFlags & RSD_01)) {
				C_006600F2(sizeof(struct t_14_bis), lolo.local_7);//mem:ZeroMem
				lolo.local_7->f_10 = bp0c;
				C_0069B2F7((int (*)(void *, void **))C_00686924, &lolo.local_8, lolo.local_6);//list:call function on all elements?
			}
			//-- lookup #3 --
			if(lolo.local_7->dwHasFound == 0 && (lolo.dwRSDFlags & RSD_02)) {
				C_006600F2(sizeof(struct t_14_bis), lolo.local_7);//mem:ZeroMem
				lolo.local_7->f_10 = bp0c;
				C_0069B2F7((int (*)(void *, void **))C_00686AEC, &lolo.local_8, lolo.local_6);//list:call function on all elements?
			}
			//-- --
			if(lolo.local_7->dwHasFound == 0) {//else 00686901
				lolo.local_11 = 0;
				if(bp0c->dwPaletteCount > 1)
					lolo.local_11 = 1;
				lolo.local_11 = 1;//???
				//-- try #1 --
				if(lolo.local_11)
					C_0069B2F7((int (*)(void *, void **))C_00686E31, &lolo.local_8, lolo.local_6);//list:call function on all elements?
				if(0);
				if(lolo.local_11 && lolo.local_7->dwHasFound) {
					lolo.local_10 = lolo.local_7->f_0c;
					//goto 006868FF
				} else {
					//-- try #2 --
					C_006600F2(sizeof(struct t_14_bis), lolo.local_7);//mem:ZeroMem
					lolo.local_7->f_10 = bp0c;
					C_0069B2F7((int (*)(void *, void **))C_00686924, &lolo.local_8, lolo.local_6);//list:call function on all elements?
					if(lolo.local_7->dwHasFound) {
						lolo.local_10 = lolo.local_7->f_0c;
						//goto 006868FF
					} else {
						//-- try #3 --
						lolo.local_10 = lolo.local_7->f_08;
						C_0069B2F7((int (*)(void *, void **))C_00686AEC, &lolo.local_8, lolo.local_6);//list:call function on all elements?
						if(lolo.local_7->dwHasFound) {
							lolo.local_10 = lolo.local_7->f_0c;
							//goto 006868FF
						} else {
							//-- try #4 --
							C_006600F2(sizeof(struct t_14_bis), lolo.local_7);//mem:ZeroMem
							lolo.local_7->f_10 = bp0c;
							C_0069B2F7((int (*)(void *, void **))C_00686C89, &lolo.local_8, lolo.local_6);//list:call function on all elements?
							if(lolo.local_7->dwHasFound) {
								lolo.local_10 = lolo.local_7->f_0c;
							}
						}
					}
				}
			} else {
				lolo.local_10 = lolo.local_7->f_0c;
			}
		}
	}
	if(0)
		dx_dbg_puts("AFTER FIND TEXTURE FORMAT\n");

	return lolo.local_10;
}

//"TEXTURE FORMAT CALLBACK\n"[lookup #2/try #2](callback)
int C_00686924(struct tTextureInfo *bp08, struct t_14_bis **bp0c) {
	struct {
		char local_53[200];
		struct tTexHeader *local_3;
		struct t_14_bis *local_2;
		int local_1;
	}lolo;

	lolo.local_1 = 0;
	if(bp08) {
		lolo.local_1 = 1;
		lolo.local_2 = *bp0c;
		lolo.local_2->dwCount ++;
		lolo.local_3 = lolo.local_2->f_10;
		if(lolo.local_3) {//else 00686AD8
			//-- --
			if(0) {//else 006869CF
				dx_dbg_puts("TEXTURE FORMAT CALLBACK\n");
				sprintf(lolo.local_53, "PALETTE %d BITS %d RGBA %d:%d:%d:%d \n",
					bp08->dwUsePalette,
					bp08->dwBitsPerPixel,
					bp08->dwRedBitCount,
					bp08->dwGreenBitCount,
					bp08->dwBlueBitCount,
					bp08->dwAlphaBitCount
				);
				dx_dbg_puts(lolo.local_53);
			}
			//-- --
			if(lolo.local_3->f_04) {
				;//goto 00686AD6
			} else {
				if(bp08->dwUsePalette == 0)
					lolo.local_2->f_08 = bp08;
				if(
					bp08->dwBitsPerPixel >= lolo.local_3->f_24 && bp08->dwBitsPerPixel <= lolo.local_3->f_28 &&
					bp08->dwGreenBitCount >= lolo.local_3->f_14 && bp08->dwGreenBitCount <= lolo.local_3->f_18 &&
					bp08->dwAlphaBitCount >= lolo.local_3->f_1c && bp08->dwAlphaBitCount <= lolo.local_3->f_20
				) {//else 00686AD6
					lolo.local_2->dwHasFound = 1;
					lolo.local_2->f_0c = bp08;
					lolo.local_1 = 0;
					if(0)
						dx_dbg_puts("FOUND TEXTURE FORMAT\n");
					if(0) {
						sprintf(lolo.local_53, "PALETTE %d BITS %d RGBA %d:%d:%d:%d\n",
							bp08->dwUsePalette,
							bp08->dwBitsPerPixel,
							bp08->dwRedBitCount,
							bp08->dwGreenBitCount,
							bp08->dwBlueBitCount,
							bp08->dwAlphaBitCount
						);
						dx_dbg_puts(lolo.local_53);
					}
				}
			}
		} else {
			dx_dbg_puts("INVALID TEXTURE DATA POINTER\n");
		}
	}

	return lolo.local_1;
}

//"TEXTURE FORMAT CALLBACK 2\n"[lookup #3/try #3](callback)
int C_00686AEC(struct tTextureInfo *bp08, struct t_14_bis **bp0c) {
	struct {
		char local_54[200];
		struct tTexHeader *local_4;
		struct t_14_bis *local_3;
		int local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	lolo.local_2 = 0;
	if(lolo.local_1 && bp08) {
		lolo.local_2 = 1;
		lolo.local_3 = *bp0c;
		if(0)
			dx_dbg_puts("TEXTURE FORMAT CALLBACK 2\n");
		lolo.local_3->dwCount ++;
		lolo.local_4 = lolo.local_3->f_10;
		if(lolo.local_4) {//else 00686C75
			//-- --
			if(0) {
				//
				sprintf(lolo.local_54, "2 PALETTE %d BITS %d RGBA %d:%d:%d:%d \n",
					bp08->dwUsePalette,
					bp08->dwBitsPerPixel,
					bp08->dwRedBitCount,
					bp08->dwGreenBitCount,
					bp08->dwBlueBitCount,
					bp08->dwAlphaBitCount
				);
				dx_dbg_puts(lolo.local_54);
			}
			//-- --
			if(lolo.local_4->f_04 == 0 || lolo.local_1->f_a90) {//else 00686C73
				if(0);
				if(bp08->dwBitsPerPixel >= lolo.local_4->f_24 && bp08->dwBitsPerPixel == lolo.local_1->dwDisplayBPP) {//else 00686C73
					lolo.local_3->f_08 = bp08;
					if(
						bp08->dwGreenBitCount >= lolo.local_4->f_14 && bp08->dwGreenBitCount <= lolo.local_4->f_18 &&
						lolo.local_1->f_79c.dwRedBitCount == bp08->dwRedBitCount &&
						lolo.local_1->f_79c.dwGreenBitCount == bp08->dwGreenBitCount &&
						lolo.local_1->f_79c.dwBlueBitCount == bp08->dwBlueBitCount
					) {//else 00686C73
						lolo.local_3->dwHasFound = 1;
						lolo.local_3->f_0c = bp08;
						lolo.local_2 = 0;
						if(0)
							dx_dbg_puts("FOUND TEXTURE FORMAT\n");
					}
				}
			}
		} else {
			dx_dbg_puts("INVALID TEXTURE DATA POINTER\n");
		}
	}

	return lolo.local_2;
}

//"TEXTURE FORMAT CALLBACK\n"[try #4](callback)
int C_00686C89(struct tTextureInfo *bp08, struct t_14_bis **bp0c) {
	struct {
		char local_53[200];
		struct tTexHeader *local_3;
		struct t_14_bis *local_2;
		int local_1;
	}lolo;

	lolo.local_1 = 0;
	if(bp08) {
		lolo.local_1 = 1;
		lolo.local_2 = *bp0c;
		lolo.local_2->dwCount ++;
		lolo.local_3 = lolo.local_2->f_10;
		if(lolo.local_3) {//else 00686E1D
			//-- --
			if(0) {
				dx_dbg_puts("TEXTURE FORMAT CALLBACK\n");
				sprintf(lolo.local_53, "PALETTE %d BITS %d RGBA %d:%d:%d:%d \n",
					bp08->dwUsePalette,
					bp08->dwBitsPerPixel,
					bp08->dwRedBitCount,
					bp08->dwGreenBitCount,
					bp08->dwBlueBitCount,
					bp08->dwAlphaBitCount
				);
				dx_dbg_puts(lolo.local_53);
			}
			//-- --
			//
			//
			//
				//
				//
				if(
					bp08->dwBitsPerPixel >= lolo.local_3->f_24 && bp08->dwBitsPerPixel <= lolo.local_3->f_28 &&
					bp08->dwGreenBitCount >= lolo.local_3->f_14 && bp08->dwGreenBitCount <= lolo.local_3->f_18 &&
					bp08->dwAlphaBitCount >= lolo.local_3->f_1c && bp08->dwAlphaBitCount <= lolo.local_3->f_20
				) {//else 00686E1B
					lolo.local_2->dwHasFound = 1;
					lolo.local_2->f_0c = bp08;
					lolo.local_1 = 0;
					if(0)
						dx_dbg_puts("FOUND TEXTURE FORMAT\n");
					if(0) {
						sprintf(lolo.local_53, "PALETTE %d BITS %d RGBA %d:%d:%d:%d\n",
							bp08->dwUsePalette,
							bp08->dwBitsPerPixel,
							bp08->dwRedBitCount,
							bp08->dwGreenBitCount,
							bp08->dwBlueBitCount,
							bp08->dwAlphaBitCount
						);
						dx_dbg_puts(lolo.local_53);
					}
				}
			//
		} else {
			dx_dbg_puts("INVALID TEXTURE DATA POINTER\n");
		}
	}

	return lolo.local_1;
}

//"TEXTURE FORMAT CALLBACK\n"[lookup #1/try #1](callback)
int C_00686E31(struct tTextureInfo *bp08, struct t_14_bis **bp0c) {
	struct {
		char local_53[200];
		struct tTexHeader *local_3;
		struct t_14_bis *local_2;
		int local_1;
	}lolo;

	lolo.local_1 = 0;
	if(bp08) {
		lolo.local_1 = 1;
		lolo.local_2 = *bp0c;
		lolo.local_2->dwCount ++;
		lolo.local_3 = lolo.local_2->f_10;
		if(lolo.local_3) {//else 00686F78
			//-- --
			if(0) {
				dx_dbg_puts("TEXTURE FORMAT CALLBACK\n");
				sprintf(lolo.local_53, "PALETTE %d BITS %d RGBA %d:%d:%d:%d \n",
					bp08->dwUsePalette,
					bp08->dwBitsPerPixel,
					bp08->dwRedBitCount,
					bp08->dwGreenBitCount,
					bp08->dwBlueBitCount,
					bp08->dwAlphaBitCount
				);
				dx_dbg_puts(lolo.local_53);
			}
			//-- --
			//
			//
			//
				//
				//
				if(
					bp08->dwUsePalette &&
					lolo.local_3->dwBPP <= bp08->dwBitsPerPixel
					//
				) {//else 00686F76
					lolo.local_2->dwHasFound = 1;
					lolo.local_2->f_0c = bp08;
					lolo.local_1 = 0;
					if(0)
						dx_dbg_puts("FOUND TEXTURE FORMAT\n");
					if(0) {
						sprintf(lolo.local_53, "PALETTE %d BITS %d RGBA %d:%d:%d:%d\n",
							bp08->dwUsePalette,
							bp08->dwBitsPerPixel,
							bp08->dwRedBitCount,
							bp08->dwGreenBitCount,
							bp08->dwBlueBitCount,
							bp08->dwAlphaBitCount
						);
						dx_dbg_puts(lolo.local_53);
					}
				}
			//
		} else {
			dx_dbg_puts("INVALID TEXTURE DATA POINTER\n");
		}
	}

	return lolo.local_1;
}

//dx_graph:TextureCleanPalette
void C_00686F8C(struct tTextureObj *bp08) {
	if(bp08) {
		C_006A609A(bp08->f_8c);//dx_pal:clean "struct tPalette *"
		bp08->f_8c = 0;
	}
}

//dx_graph:TextureCreatePalette
struct tPalette *C_00686FB6(int bp08, struct tTexHeader *bp0c, struct tTextureObj *bp10) {
	struct tPalette *local_1;

	local_1 = 0;
	if(bp0c->f_3c.f_1c > 0) {
		local_1 = C_006A61AE(bp0c->f_2c, bp08, bp0c->dwPaletteEntryCount, bp0c->f_3c.f_1c, bp0c->f_3c.f_24);//dx_pal:create "struct tPalette *"
		if(local_1) {
			local_1->f_1c = bp0c->f_bc;
			local_1->f_20 = bp0c->f_c0;
			bp10->f_8c = local_1;
		}
	}

	return local_1;
}

//dx_graph:texture conversion?
//(C_0068702C and C_006B42E5 are very similar)
void C_0068702C(struct tTexHeader *bp08, struct tTextureInfo *bp0c, void *pDst_0/*bp10*/) {
	struct {
		int bp_24;
		unsigned char *pDst;//bp_20
		tBGRA bp_1c;
		int dwColor;//bp_18
		int i,j;//bp_14,bp_10
		unsigned char *pSrc;//bp_0c
		tBGRA bp_08;
		unsigned char *pDst_lineStart;//bp_04
	}lolo;

	if(bp08) {
		//
		//
		//
		//
		//
		//
		//
		//
		//
		//
		//
		//
		lolo.pSrc = bp08->f_d4;
		//
		//
		//
		//
			lolo.pDst_lineStart = (unsigned char *)pDst_0;
		//
		//
		if(bp08->f_3c.f_20 == 0)
			bp08->f_3c.f_20 = bp08->dwPaletteEntryCount;
		//-- --
		for(lolo.i = 0; lolo.i < bp08->f_3c.dwHeight; lolo.i ++) {
			lolo.pDst = lolo.pDst_lineStart;
			//
			//
			//
			//
			//
			//
			//
			//
				//-- color conversion --
				for(lolo.j = 0; lolo.j < bp08->f_3c.dwWidth; lolo.j ++) {
					//-- source pixel --
					switch(bp08->f_3c.dwBytesPerPixel) {
						case 1:
							//
							lolo.bp_08 = C_006865F0(*(unsigned char *)lolo.pSrc, bp08->dwCurrentPaletteIndex, &(bp08->f_3c));//dx_graph:[8bpp]
							//
							//
						break;
						case 2: lolo.bp_08 = C_00686514(*(unsigned short *)lolo.pSrc, &(bp08->f_3c)); break;//dx_graph:[16bpp,24bpp,32bpp]
						case 3:
							lolo.bp_1c.c.b = lolo.pSrc[0];
							lolo.bp_1c.c.g = lolo.pSrc[1];
							lolo.bp_1c.c.r = lolo.pSrc[2];
							lolo.bp_1c.c.a = 0;
							lolo.bp_08 = C_00686514(lolo.bp_1c.bgra, &(bp08->f_3c));//dx_graph:[16bpp,24bpp,32bpp]
						break;
						case 4: lolo.bp_08 = C_00686514(*(unsigned *)lolo.pSrc, &(bp08->f_3c)); break;//dx_graph:[16bpp,24bpp,32bpp]
					}
					//-- manage alpha --
					if(lolo.bp_08.c.a) {//else 006871FE
						lolo.bp_24 = !bp08->f_cc;
						if(lolo.bp_08.c.a == 0xfe && bp08->f_c4 >= 0)
							lolo.bp_08.c.a = bp08->f_c4;
						if(lolo.bp_24) {
							if(0);
							if(
								lolo.bp_08.c.r < 1 &&
								lolo.bp_08.c.g < 1 &&
								lolo.bp_08.c.b < 1
							) {
								lolo.bp_08.c.r = 1;
								lolo.bp_08.c.g = 1;
								lolo.bp_08.c.b = 1;
							}
						}
					}
					//-- convert pixel --
					lolo.dwColor = C_006861EC(lolo.bp_08, bp0c);//dx_graph:BGRA to "system" color?
					//-- to dest buffer --
					switch(bp0c->dwBytesPerPixel) {
						case 1: *lolo.pDst = lolo.dwColor; break;
						case 2: *(unsigned short *)lolo.pDst = lolo.dwColor; break;
						case 3:
							lolo.pDst[0] = lolo.bp_08.c.b;
							lolo.pDst[1] = lolo.bp_08.c.g;
							lolo.pDst[2] = lolo.bp_08.c.r;
						break;
						case 4: *(unsigned *)lolo.pDst = lolo.dwColor; break;
					}
					//-- --
					lolo.pSrc += bp08->f_3c.dwBytesPerPixel;
					lolo.pDst += bp0c->dwBytesPerPixel;
				}//end for
			//
			lolo.pDst_lineStart += bp0c->dwPitch;
		}//end for
	}
}

unsigned char C_006878C3(unsigned short);

//dx_graph:load texture to DD surface
void C_006872BF(struct tTexHeader *bp08, LPDDSURFACEDESC bp0c, LPDIRECTDRAWSURFACE bp10) {
	struct {
		int local_263;
		unsigned char *local_262;
		int local_261;
		int local_260;
		int local_259;
		int local_258;
		unsigned short local_257[256];
		int local_129;
		unsigned char *local_128;
		tBGRA local_127;
		unsigned char *local_126;
		DECL_unsigned_char(local_125);
		DECL_unsigned_short(local_124);
		int dwUsePalette;//local_123
		unsigned char *local_122;
		unsigned char *local_121;
		unsigned char *local_120;
		int local_119;
		DDSURFACEDESC local_118;
		RECT local_91;
		HANDLE local_87;
		int local_86;
		int local_85;
		struct tTextureInfo local_84;
		struct t_aa0 *local_52;
		char local_51[200];
		LPDDSURFACEDESC local_1;
	}lolo;

	lolo.local_119 = 0;
	lolo.local_91.left = 0;
	lolo.local_91.top = 0;
	lolo.local_91.right = bp08->f_3c.dwWidth;
	lolo.local_91.bottom = bp08->f_3c.dwHeight;
	lolo.local_87 = 0;

	lolo.local_1 = &lolo.local_118;
	memset(lolo.local_1, 0, sizeof(DDSURFACEDESC));//0x6c
	lolo.local_1->dwSize = sizeof(DDSURFACEDESC);
	if(dx_dbg_Try(bp10->Lock(&lolo.local_91, lolo.local_1, DDLOCK_WAIT/*1*/, lolo.local_87), __FF7FILE__, 0x468)) {
		C_006600F2(sizeof(struct tTextureInfo), &lolo.local_84);//mem:ZeroMem
		lolo.local_84.dwWidth = bp08->f_3c.dwWidth;
		lolo.local_84.dwHeight = bp08->f_3c.dwHeight;
		lolo.local_84.dwPitch = lolo.local_1->lPitch;
		C_00685FF0(&(bp0c->ddpfPixelFormat), &lolo.local_84);//dx_graph:init "struct tTextureInfo"?
		lolo.local_121 = (unsigned char *)bp08->f_d4;
		lolo.local_120 = (unsigned char *)lolo.local_1->lpSurface;
		//-- --
		if(lolo.local_119) {
			sprintf(lolo.local_51, "TEXTURE WIDTH %d HEIGHT %d\n", lolo.local_84.dwWidth, lolo.local_84.dwHeight);
			dx_dbg_puts(lolo.local_51);
		}
		//-- --
		lolo.local_52 = C_00676578();
		//-- --
		if(lolo.local_52->f_a90)
			//-- nvidia fix --
			lolo.dwUsePalette = 0;
		else
			//-- not nvidia fix --
			lolo.dwUsePalette = lolo.local_84.dwUsePalette;
		//-- --
		if(lolo.dwUsePalette) {//else 006875F1
			//-- palette --
			switch(lolo.local_84.dwBitsPerPixel) {
				case 4://4bpp
					for(lolo.local_86 = 0; lolo.local_86 < lolo.local_84.dwHeight; lolo.local_86 ++) {
						lolo.local_122 = lolo.local_120;
						for(lolo.local_85 = 0; lolo.local_85 < lolo.local_84.dwWidth; lolo.local_85 += 2) {
							lolo.local_124 = *(unsigned short *)lolo.local_121;
							lolo.local_125 = C_006878C3(lolo.local_124);
							*lolo.local_122 = lolo.local_125;
							lolo.local_121 += sizeof(short);
							lolo.local_122 ++;
						}
						lolo.local_120 += lolo.local_84.dwPitch;
					}
				break;
				case 8://8bpp
					for(lolo.local_86 = 0; lolo.local_86 < lolo.local_84.dwHeight; lolo.local_86 ++) {
						lolo.local_122 = lolo.local_120;
						for(lolo.local_85 = 0; lolo.local_85 < lolo.local_84.dwWidth; lolo.local_85 ++) {
							*lolo.local_122 = *lolo.local_121;
							lolo.local_121 += bp08->f_3c.dwBytesPerPixel;
							lolo.local_122 += lolo.local_84.dwBytesPerPixel;
						}
						lolo.local_120 += lolo.local_84.dwPitch;
					}
				break;
			}//end switch
			//goto 00687895
		} else {
			//-- no palette --
			if(lolo.local_52->f_a90 && bp08->f_3c.dwBytesPerPixel == 1) {//else 0068787B
				//-- nvidia fix --
				lolo.local_129 = 0x100;
				lolo.local_261 = 0;
				lolo.local_260 = bp08->dwCurrentPaletteIndex;
				if(bp08) {//else 00687879
					lolo.local_128 = (unsigned char *)bp08->f_d4;
					lolo.local_126 = lolo.local_120;
					lolo.local_261 = bp08->f_08;
					if(bp08->f_bc == 1)
						lolo.local_261 = bp08->f_c0[lolo.local_260];
					if(bp08->f_3c.f_20 == 0)
						bp08->f_3c.f_20 = bp08->dwPaletteEntryCount;
					for(lolo.local_263 = 0; lolo.local_263 < bp08->f_3c.f_20; lolo.local_263 ++) {
						lolo.local_127 = C_006865F0(lolo.local_263, bp08->dwCurrentPaletteIndex, &(bp08->f_3c));//dx_graph:[8bpp]
						if(lolo.local_127.c.a && lolo.local_127.c.a == 0xfe && bp08->f_c4 >= 0)
							lolo.local_127.c.a = bp08->f_c4;
						lolo.local_257[lolo.local_263] = C_006861EC(lolo.local_127, &lolo.local_84);//dx_graph:BGRA to "system" color?
						if(lolo.local_257[lolo.local_263] == D_00DB2BFC && (lolo.local_263 || lolo.local_261 == 0))
							lolo.local_257[lolo.local_263] = D_0090FBBC;
					}//end for
					if(lolo.local_261)
						lolo.local_257[0] = D_00DB2BFC;
					for(lolo.local_259 = 0; lolo.local_259 < bp08->f_3c.dwHeight; lolo.local_259 ++) {
						lolo.local_262 = lolo.local_126;
						for(lolo.local_258 = 0; lolo.local_258 < bp08->f_3c.dwWidth; lolo.local_258 ++) {
							*(unsigned short *)lolo.local_262 = lolo.local_257[*lolo.local_128];
							lolo.local_128 += bp08->f_3c.dwBytesPerPixel;
							lolo.local_262 += lolo.local_84.dwBytesPerPixel;
						}
						lolo.local_126 += lolo.local_84.dwPitch;
					}//end for
				}
			} else {
				//-- not nvidia fix --
				C_0068702C(bp08, &lolo.local_84, lolo.local_120);//dx_graph:texture conversion?
			}
		}
		dx_dbg_Try(bp10->Unlock(lolo.local_1->lpSurface), __FF7FILE__, 0x53a);
	}
}

unsigned char C_006878C3(unsigned short bp08) {
	unsigned char local_1;

	local_1 = (bp08 & 0x0f) | ((bp08 & 0xf00) >> 4);

	return local_1;
}

//[local]release "struct tTextureObj *" + palette?
void C_006878F0(struct tTextureObj *bp08) {
	if(bp08) {
		RELEASE(bp08->f_08);
		//-- --
		if(bp08->f_0c)
			bp08->f_0c->Release();
		bp08->f_0c = 0;
		//-- --
		RELEASE(bp08->f_00);
		RELEASE(bp08->f_04);
		C_00686F8C(bp08);//dx_graph:TextureCleanPalette
	}
}

//GRAPHIC_0_4C:ReleaseTexture
void C_0068799B(struct tTextureObj *bp08) {
	if(bp08) {
		RELEASE(bp08->f_08);
		//-- --
		if(bp08->f_0c)
			bp08->f_0c->Release();
		bp08->f_0c = 0;
		//-- --
		RELEASE(bp08->f_00);
		RELEASE(bp08->f_04);
	}
}

//dx_graph:clean "struct tTextureObj *"
void C_00687A3A(struct tTextureObj *bp08) {
	struct {
		bool local_3;
		struct t_f0 *local_2;
		struct t_aa0 *local_1;
	}lolo;

	if(bp08) {
		lolo.local_1 = C_00676578();
		lolo.local_2 = C_00666BBE(lolo.local_1);
		//-- nvidia fix --
		if(lolo.local_1->f_a90)
			lolo.local_3 = C_0069CE8E(bp08->f_84);//TexCache:release textures?
		//-- --
		(*lolo.local_2->f_4c)(bp08);//ReleaseTexture
		C_00686F8C(bp08);//dx_graph:TextureCleanPalette
		mem_free(bp08, __FF7FILE__, 0x5a8);
	}
}

//dx_graph:registry.clean "struct tTextureObj *"
void C_00687AB1(struct tTextureObj *bp08) {
	struct {
		//
		void *local_4;
		struct t_file_20_bis *local_3;
		void *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(bp08) {
		lolo.local_2 = bp08;
		//
		lolo.local_3 = (struct t_file_20_bis *)(lolo.local_4 = C_006A9132(1, lolo.local_2, C_00682C63, lolo.local_1->f_914));//file.registry:search element(2)?
		if(lolo.local_3) {//else 00687B43
			//-- is in registry --
			lolo.local_3->f_10[1].dwReferenceCounter --;
			if(lolo.local_3->f_10[1].dwReferenceCounter <= 0) {//else 00687B41
				C_00687A3A((struct tTextureObj *)lolo.local_3->f_10[1].pPointer);//dx_graph:clean "struct tTextureObj *"
				if(lolo.local_3->f_10[0].dwReferenceCounter <= 0)
					C_006A91A8(lolo.local_3, lolo.local_1->f_914);//file.registry:remove element?
			}
		} else {
			C_00687A3A(bp08);//dx_graph:clean "struct tTextureObj *"
		}
	}
}

//dx_graph:allocate "struct tTextureObj"
struct tTextureObj *C_00687B53() {
	struct tTextureObj *local_1;

	local_1 = (struct tTextureObj *)mem_calloc(1, sizeof(struct tTextureObj)/*0xa0*/, __FF7FILE__, 0x5d1);

	return local_1;
}

//GRAPHIC_0_50:CreateTexture
struct tTextureObj *C_00687B7A(struct tTextureObj *bp08, struct tTexHeader *bp0c, struct tTextureInfo *bp10) {
	struct {
		int local_135;
		int local_134;
		DDSURFACEDESC local_133;
		DDSURFACEDESC local_106;
		LPDDSURFACEDESC local_79;
		int local_78;
		struct t_aa0 *local_77;
		struct tPalette *local_76;
		LPDDSURFACEDESC local_75;
		int local_74;
		int local_73;
		int local_72;
		int local_71;
		RECT local_70;
		int local_66;
		LPDIRECTDRAWSURFACE local_65;
		DECL_bool(local_64);
		DECL_bool(local_63);
		DDSURFACEDESC local_62;
		DDSURFACEDESC local_35;
		LPDDSURFACEDESC local_8;
		struct tPalette *local_7;
		LPDDSURFACEDESC local_6;
		int local_5;
		unsigned local_4;
		int local_3;
		DECL_bool(local_2);
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_2 = true;
	lolo.local_1 = C_00676578();
	//==== nvidia fix ====
	if(lolo.local_1 && lolo.local_1->f_a90) {//else 00688426
		lolo.local_3 = 0;
		lolo.local_8 = &lolo.local_62;
		lolo.local_6 = &lolo.local_35;
		lolo.local_1 = C_00676578();
		if(lolo.local_1 && bp10) {//else 0068841E
			//=== create a "struct tTextureObj" if necessary ===
			if(bp08 == 0)
				bp08 = C_00687B53();//dx_graph:allocate "struct tTextureObj"
			//===   ===
			lolo.local_63 = false;
			lolo.local_64 = false;
			if(bp08) {//else 0068841E
				bp08->f_84 = bp0c;
				bp08->f_80 = bp10;
				lolo.local_65 = C_0069CD04(bp08->f_84, bp08->f_84->dwCurrentPaletteIndex);//TexCache:GetByKey?
				if(lolo.local_65 && bp08->f_08) {//else 00687D68
					if(bp08->f_08->IsLost() == DDERR_SURFACELOST) {//0x887601C2
						lolo.local_63 = false;
						bp08->f_08->Restore();
						lolo.local_64 = true;
						//goto 00687D68
					} else {
						lolo.local_63 = true;
						if(bp08->f_08 != lolo.local_65) {
							bp08->f_08->Release();
							bp08->f_08 = lolo.local_65;
							lolo.local_65->AddRef();
						}
						if(bp08->f_0c) 
							bp08->f_0c->Release();
						if(dx_dbg_Try(bp08->f_08->QueryInterface(IID_IDirect3DTexture2, (void **)&(bp08->f_0c)), __FF7FILE__, 0x61e)) {
							dx_dbg_Try(bp08->f_0c->GetHandle(lolo.local_1->lpD3DDevice2, &(bp08->dwTextureHandle)), __FF7FILE__, 0x620);
						}
					}
				}
				if(0);
//00687D68
				if(!lolo.local_63) {//else 0068841E
					//-- --
					*lolo.local_6 = *((struct tD3DTextureInfo *)bp10)->f_80;//0x6c
					lolo.local_6->ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);//0x20
					lolo.local_6->dwFlags = DDSD_CAPS|DDSD_HEIGHT|DDSD_WIDTH|DDSD_PIXELFORMAT;//0x1007
					lolo.local_6->ddsCaps.dwCaps = DDSCAPS_SYSTEMMEMORY|DDSCAPS_TEXTURE;//0x1800
					lolo.local_6->dwWidth = bp0c->f_3c.dwWidth;
					lolo.local_6->dwHeight = bp0c->f_3c.dwHeight;
					//-- --
					if(bp08->f_00 == 0) {//else 00687F4B
						lolo.local_5 = 0;
						if(dx_dbg_Try(lolo.local_1->lpDD->CreateSurface(lolo.local_6, &(bp08->f_00), 0), __FF7FILE__, 0x640)) {//else 00687E47
							if(bp08->f_84->dwPaletteCount >= 1) {//else 00687E47
								if(bp08->dwCurrentPaletteIndex == -1)
									bp0c->dwCurrentPaletteIndex = 0;
								else
									bp0c->dwCurrentPaletteIndex = bp08->dwCurrentPaletteIndex;
							}
						}
						lolo.local_66 = bp0c->f_08;
						if(bp0c->f_bc == 1)
							lolo.local_66 = bp0c->f_c0[bp0c->dwCurrentPaletteIndex];
						if(lolo.local_66 && D_00DB2BF4)
							C_00679FE9(lolo.local_1->f_978, bp08->f_00);//directx:calls "IDirectDrawSurface::SetColorKey"
						//-- --
						lolo.local_7 = 0;
						if(bp08->f_84->dwPaletteCount >= 1) {//else 00687EF4
							lolo.local_7 = C_00686FB6(bp10->dwBitsPerPixel, bp0c, bp08);//dx_graph:TextureCreatePalette
							if(lolo.local_7)
								bp08->f_8c = lolo.local_7;
							else
								lolo.local_5 = 1;
						}
						//-- --
						if(bp08->f_04)
							bp08->f_04->Release();
						if(lolo.local_5 == 0 && bp08->f_00)//else 00687F4B
							dx_dbg_Try(bp08->f_00->QueryInterface(IID_IDirect3DTexture2, (void **)&(bp08->f_04)), __FF7FILE__, 0x674);
					}
//00687F4B
					C_006872BF(bp0c, lolo.local_6, bp08->f_00);//dx_graph:load texture to DD surface
					if(lolo.local_64 == true) {//else 00688018
						lolo.local_70.left = 0;
						lolo.local_70.top = 0;
						lolo.local_70.right = bp0c->f_3c.dwWidth;
						lolo.local_70.bottom = bp0c->f_3c.dwHeight;
						dx_dbg_Try(bp08->f_08->BltFast(0, 0, bp08->f_00, &lolo.local_70, 0x10), __FF7FILE__, 0x68c);
						if(bp08->f_00 && bp08->f_84->dwPaletteCount <= 1) {
							lolo.local_71 = bp08->f_00->Release();
							bp08->f_00 = 0;
						}
						return bp08;
					}
//00688018
					//-- --
					*lolo.local_8 = *((struct tD3DTextureInfo *)bp10)->f_80;//0x6c
					lolo.local_8->ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);//0x20
					lolo.local_8->dwFlags = DDSD_CAPS|DDSD_HEIGHT|DDSD_WIDTH|DDSD_PIXELFORMAT;//0x1007
					lolo.local_8->ddsCaps.dwCaps = DDSCAPS_TEXTURE|DDSCAPS_VIDEOMEMORY|DDSCAPS_ALLOCONLOAD;//0x04005000
					lolo.local_8->dwWidth = bp0c->f_3c.dwWidth;
					lolo.local_8->dwHeight = bp0c->f_3c.dwHeight;
					//-- --
					if(bp08->f_08)
						bp08->f_08->Release();
					if(!dx_dbg_Try(lolo.local_1->lpDD->CreateSurface(lolo.local_8, &(bp08->f_08), 0), __FF7FILE__, 0x6ac)) {//else 006881AA
						lolo.local_4 = (bp0c->f_3c.dwWidth * bp0c->f_3c.dwHeight) * 2;
						if(C_0069D279(lolo.local_4) == true) {//else 00688162
							if(!dx_dbg_Try(lolo.local_1->lpDD->CreateSurface(lolo.local_8, &(bp08->f_08), 0), __FF7FILE__, 0x6b2)) {//else 00688160
								lolo.local_8->ddsCaps.dwCaps = DDSCAPS_TEXTURE|DDSCAPS_ALLOCONLOAD;//0x04001000
								if(!dx_dbg_Try(lolo.local_1->lpDD->CreateSurface(lolo.local_8, &(bp08->f_08), 0), __FF7FILE__, 0x6b6))//else 00688160
									return bp08;
							}
//00688160	goto 006881AA
						} else {
							lolo.local_8->ddsCaps.dwCaps = DDSCAPS_TEXTURE|DDSCAPS_ALLOCONLOAD;//0x04001000
							if(!dx_dbg_Try(lolo.local_1->lpDD->CreateSurface(lolo.local_8, &(bp08->f_08), 0), __FF7FILE__, 0x6c0))
								return bp08;
						}
					}
//006881AA
					if(lolo.local_2 == true) {//else 006883A2
						if(0);
						if(0);
						lolo.local_72 = bp0c->f_08;
						if(bp0c->f_bc == 1)
							lolo.local_72 = bp0c->f_c0[bp0c->dwCurrentPaletteIndex];
						if(lolo.local_72 && D_0090FBB8)
							C_00679FE9(lolo.local_1->f_978, bp08->f_08);//directx:calls "IDirectDrawSurface::SetColorKey"
						if(bp08->f_0c)
							bp08->f_0c->Release();
						//-- --
						if(bp08->f_08) {//else 006883A0
							if(dx_dbg_Try(bp08->f_08->QueryInterface(IID_IDirect3DTexture2, (void **)&(bp08->f_0c)), __FF7FILE__, 0x6e7)) {//else 006883A0
								if(dx_dbg_Try(bp08->f_0c->Load(bp08->f_04), __FF7FILE__, 0x6ea)) {//else 00688398
									lolo.local_73 = 0;
									//-- Direct3D2 --
									if(lolo.local_1->dwUseD3D2) {//else 00688317
										lolo.local_73 = 0;
										if(dx_dbg_Try(bp08->f_0c->GetHandle(lolo.local_1->lpD3DDevice2, &(bp08->dwTextureHandle)), __FF7FILE__, 0x6f3))
											lolo.local_73 = 1;
									}
									//-- --
									if(lolo.local_73) {//else 00688396
										bp08->f_10.dwSize = sizeof(DDSURFACEDESC);//0x6c
										if(dx_dbg_Try(bp08->f_08->GetSurfaceDesc(&(bp08->f_10)), __FF7FILE__, 0x6fc)) {//else 00688396
											if(1) {
												if(bp08->f_10.ddsCaps.dwCaps & DDSCAPS_VIDEOMEMORY)//0x4000
													dx_dbg_puts("TEXTURE LOADED INTO VIDEO MEMORY\n");
												else
													dx_dbg_puts("TEXTURE LOADED INTO SYSTEM MEMORY\n");
											}
											lolo.local_3 = 1;
										}
									}
//00688396	goto 006883A0
								} else {
									return bp08;
								}
							}
						}
//006883A0	goto 006883AA
					} else {
						return bp08;
					}
//006883AA
					if(bp08->f_00 && bp08->f_84->dwPaletteCount <= 1) {
						lolo.local_74 = bp08->f_00->Release();
						bp08->f_00 = 0;
					}
					bp08->f_08->AddRef();
					lolo.local_2 = C_0069CDD4(bp08->f_84, bp08->f_84->dwCurrentPaletteIndex, bp08->f_08);//TexCache:SetWithKey?
				}
			}
		}
//0068841E
		return bp08;
	}
//00688426
	//==== not nvidia fix ====
	lolo.local_78 = 0;
	lolo.local_79 = &lolo.local_133;
	lolo.local_75 = &lolo.local_106;
	lolo.local_77 = C_00676578();
	if(lolo.local_77 && bp10) {//else 0068888D
		//=== create a "struct tTextureObj" if necessary ===
		if(bp08 == 0)
			bp08 = C_00687B53();//dx_graph:allocate "struct tTextureObj"
		//===   ===
		if(bp08) {//else 0068888D
			bp08->f_84 = bp0c;
			bp08->f_80 = bp10;
			//-- --
			*lolo.local_75 = *((struct tD3DTextureInfo *)bp10)->f_80;//0x6c
			lolo.local_75->ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);//0x20
			lolo.local_75->dwFlags = DDSD_CAPS|DDSD_HEIGHT|DDSD_WIDTH|DDSD_PIXELFORMAT;//0x1007
			lolo.local_75->ddsCaps.dwCaps = DDSCAPS_SYSTEMMEMORY|DDSCAPS_TEXTURE;//0x1800
			lolo.local_75->dwWidth = bp0c->f_3c.dwWidth;
			lolo.local_75->dwHeight = bp0c->f_3c.dwHeight;
			//-- --
			*lolo.local_79 = *((struct tD3DTextureInfo *)bp10)->f_80;//0x6c
			lolo.local_79->ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);//0x20
			lolo.local_79->dwFlags = DDSD_CAPS|DDSD_HEIGHT|DDSD_WIDTH|DDSD_PIXELFORMAT;//0x1007
			lolo.local_79->ddsCaps.dwCaps = DDSCAPS_TEXTURE|DDSCAPS_ALLOCONLOAD;//0x04001000
			lolo.local_79->dwWidth = bp0c->f_3c.dwWidth;
			lolo.local_79->dwHeight = bp0c->f_3c.dwHeight;
			//-- --
			lolo.local_134 = 0;
			if(dx_dbg_Try(lolo.local_77->lpDD->CreateSurface(lolo.local_75, &(bp08->f_00), 0), __FF7FILE__, 0x765)) {//else 0068888D
				C_006872BF(bp0c, lolo.local_75, bp08->f_00);//dx_graph:load texture to DD surface
				//-- color_key  --
				if(bp0c->f_08)
					C_00679FE9(lolo.local_77->f_978, bp08->f_00);//directx:calls "IDirectDrawSurface::SetColorKey"
				//-- palette(if used) --
				lolo.local_76 = 0;
				if(bp10->dwUsePalette) {//else 0068862B
					lolo.local_76 = C_00686FB6(bp10->dwBitsPerPixel, bp0c, bp08);//dx_graph:TextureCreatePalette
					if(lolo.local_76)
						bp08->f_8c = lolo.local_76;
					else
						lolo.local_134 = 1;
				}
				//-- --
				if(lolo.local_134 == 0 && bp08->f_00) {//else 0068886C
					if(dx_dbg_Try(bp08->f_00->QueryInterface(IID_IDirect3DTexture2, (void **)&(bp08->f_04)), __FF7FILE__, 0x784)) {//else 0068886C
						if(dx_dbg_Try(lolo.local_77->lpDD->CreateSurface(lolo.local_79, &(bp08->f_08), 0), __FF7FILE__, 0x787)) {//else 0068886C
							//-- use_palette on --
							if(bp10->dwUsePalette && lolo.local_76)
								C_006A5E40(lolo.local_76, bp08->f_08);//dx_pal:calls "IDirectDrawSurface::SetPalette"
							//-- color_key --
							if(bp0c->f_08)
								C_00679FE9(lolo.local_77->f_978, bp08->f_08);//directx:calls "IDirectDrawSurface::SetColorKey"
							//-- --
							if(bp08->f_08) {//else 0068886C
								if(dx_dbg_Try(bp08->f_08->QueryInterface(IID_IDirect3DTexture2, (void **)&(bp08->f_0c)), __FF7FILE__, 0x79f)) {//else 0068886C
									if(dx_dbg_Try(bp08->f_0c->Load(bp08->f_04), __FF7FILE__, 0x7a2)) {//else 0068886C
										lolo.local_135 = 0;//should be 1?
										//-- Direct3D2 --
										if(lolo.local_77->dwUseD3D2) {//else 006887ED
											lolo.local_135 = 0;
											if(dx_dbg_Try(bp08->f_0c->GetHandle(lolo.local_77->lpD3DDevice2, &(bp08->dwTextureHandle)), __FF7FILE__, 0x7b2))
												lolo.local_135 = 1;
										}
										//-- --
										if(lolo.local_135) {//else 0068886C
											bp08->f_10.dwSize = sizeof(DDSURFACEDESC);//0x6c
											if(dx_dbg_Try(bp08->f_08->GetSurfaceDesc(&(bp08->f_10)), __FF7FILE__, 0x7bb)) {//else 0068886C
												if(0) {
													if(bp08->f_10.ddsCaps.dwCaps & DDSCAPS_VIDEOMEMORY)//0x4000
														dx_dbg_puts("TEXTURE LOADED INTO VIDEO MEMORY\n");
													else
														dx_dbg_puts("TEXTURE LOADED INTO SYSTEM MEMORY\n");
												}
												lolo.local_78 = 1;
											}
										}
									}
								}
							}
						}
					}
				}
//0068886C
				//==   ==
				RELEASE(bp08->f_00);
			}
		}
	}
//0068888D
	if(lolo.local_78 == 0) {
		C_00687AB1(bp08);//dx_graph:registry.clean "struct tTextureObj *"
		bp08 = 0;
	}

	return bp08;
}

//dx_graph:restore/reload texture[called after DDERR_SURFACELOST]?
struct tTextureObj *C_006888B2(struct tTextureObj *bp08) {
	int local_2;
	struct t_aa0 *local_1;

	local_1 = C_00676578();
	if(bp08 && local_1) {
		if(local_1->f_a90) {//else 0068896A
			//-- nvidia fix --
			local_2 = bp08->dwCurrentPaletteIndex;
			dx_dbg_Try(bp08->f_08->Restore(), __FF7FILE__, 0x7f7);
			C_006878F0(bp08);//[local]release "struct tTextureObj *" + palette?
			C_0069CE8E(bp08->f_84);//TexCache:release textures?
			bp08 = C_00687B7A(bp08, bp08->f_84, bp08->f_80);//GRAPHIC_0_50:CreateTexture
			if(bp08)
				bp08->dwCurrentPaletteIndex = local_2;
		} else {
			//-- not nvidia fix --
			dx_dbg_Try(bp08->f_08->Restore(), __FF7FILE__, 0x80c);
			C_006878F0(bp08);//[local]release "struct tTextureObj *" + palette?
			//
			bp08 = C_00687B7A(bp08, bp08->f_84, bp08->f_80);//GRAPHIC_0_50:CreateTexture
			if(bp08)
				bp08->dwCurrentPaletteIndex = 0;
		}
	}

	return bp08;
}

//dx_graph:registry.getTexture
struct tTextureObj *C_006889D8(struct t_rsd_74 *bp08, struct tTexHeader *bp0c, struct tTextureInfo *bp10) {
	struct {
		void *local_6;
		struct tTextureObj *local_5;
		struct t_file_20_bis *local_4;
		struct t_f0 *local_3;
		void *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_5 = 0;
	lolo.local_1 = C_00676578();
	if(bp0c) {
		lolo.local_3 = C_00666BBE(lolo.local_1);
		lolo.local_2 = bp0c;
		lolo.local_4 = (struct t_file_20_bis *)(lolo.local_6 = C_006A9132(0, lolo.local_2, C_00682C63, lolo.local_1->f_914));//file.registry:search element(2)?
		if(lolo.local_4) {//else 00688A8C
			//-- is in registry --
			if(lolo.local_4->f_10[1].dwReferenceCounter <= 0) {//else 00688A72
				//-- release already
				lolo.local_4->f_10[1].dwReferenceCounter = 1;
				lolo.local_5 = lolo.local_3->f_50(0, bp0c, bp10);//CreateTexture
				if(lolo.local_5)
					lolo.local_4->f_10[1].pPointer = lolo.local_5;
			} else {
				//-- usable
				lolo.local_4->f_10[1].dwReferenceCounter ++;
				lolo.local_5 = (struct tTextureObj *)lolo.local_4->f_10[1].pPointer;
			}
		} else {
			//-- not in registry --
			//PSX format calls from here?
			lolo.local_5 = lolo.local_3->f_50(0, bp0c, bp10);
		}
	}

	return lolo.local_5;
}

//dx_graph:allocate "struct tTextureObj"(2)
struct tTextureObj *C_00688AA9(struct t_rsd_74 *bp08, struct tTexHeader *bp0c, struct t_aa0 *bp10) {
	struct {
		struct tTextureObj *local_2;
		struct tTextureInfo *local_1;
	}lolo;

	lolo.local_2 = 0;
	if(bp0c && bp10) {
		bp0c->f_2c = bp08->f_58;
		lolo.local_1 = C_006866DE(bp08, bp0c, bp10);//dx_graph:"FIND TEXTURE FORMAT\n"
		lolo.local_2 = C_006889D8(bp08, bp0c, lolo.local_1);//dx_graph:registry.getTexture
	}

	return lolo.local_2;
}

//dx_graph:clean "struct tTexHeader *"
void C_00688B03(struct tTexHeader *bp08) {
	if(bp08) {
		mem_free(bp08->f_d8, __FF7FILE__, 0x872);
		mem_free(bp08->f_c0, __FF7FILE__, 0x873);
		mem_free(bp08->f_3c.f_24, __FF7FILE__, 0x874);
		mem_free(bp08->f_d4, __FF7FILE__, 0x875);

		mem_free(bp08, __FF7FILE__, 0x877);
	}
}

//dx_graph:registry.clean "struct tTexHeader *"
void C_00688B95(struct tTexHeader *bp08) {
	struct {
		void *local_5;
		bool local_4;
		struct t_file_20_bis *local_3;
		void *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(bp08) {
		lolo.local_2 = bp08;
		lolo.local_4 = C_0069CE8E(bp08);//TexCache:release textures?
		lolo.local_3 = (struct t_file_20_bis *)(lolo.local_5 = C_006A9132(0, lolo.local_2, C_00682C63, lolo.local_1->f_914));//file.registry:search element(2)?
		if(lolo.local_3) {//else 00688C36
			//-- is in registry --
			lolo.local_3->f_10[0].dwReferenceCounter --;
			if(lolo.local_3->f_10[0].dwReferenceCounter <= 0) {//else 00688C34
				C_00688B03((struct tTexHeader *)lolo.local_3->f_10[0].pPointer);//dx_graph:clean "struct tTexHeader *"
				if(lolo.local_3->f_10[1].dwReferenceCounter <= 0)
					C_006A91A8(lolo.local_3, lolo.local_1->f_914);//file.registry:remove element?
			}
		} else {
			C_00688B03(bp08);//dx_graph:clean "struct tTexHeader *"
		}
	}
}

//dx_graph:alloc "struct tTexHeader *"
struct tTexHeader *C_00688C46() {
	struct tTexHeader *local_1;

	local_1 = (struct tTexHeader *)mem_calloc(1, sizeof(struct tTexHeader), __FF7FILE__, 0x8a3);
	if(local_1) {
		local_1->dwVersion = 1;
		local_1->f_c4 = 0xff;
		local_1->dwBlendMode = 4;
	}

	return local_1;
}

//dx_graph:create "struct tTexHeader *" from file
struct tTexHeader *C_00688C96(struct t_file_10 *pLocator/*bp08*/, const char *bp0c) {
	struct {
		struct t_file_18 *local_3;
		int failed;//local_2
		struct tTexHeader *local_1;
	}lolo;

	lolo.failed = 1;
	lolo.local_1 = C_00688C46();//dx_graph:alloc "struct tTexHeader *"
	if(lolo.local_1) {//else 00688DF9
		lolo.local_3 = file_open0(pLocator, bp0c);
		if(lolo.local_3) {//else 00688DF9
			if(file_read(sizeof(struct tTexHeader), lolo.local_1, lolo.local_3)) {//else 00688DED
				lolo.local_1->f_d4 = 0;
				lolo.local_1->f_d8 = 0;
				lolo.local_1->f_c0 = 0;
				lolo.local_1->f_3c.f_24 = 0;
				//-- first field must be "1"
				if(lolo.local_1->dwVersion == 1) {//else 00688DED
					lolo.failed = 0;
					//-- read palette(if flag on) --
					if(lolo.local_1->f_3c.dwUsePalette) {
						lolo.local_1->f_3c.f_24 = (tBGRA *)file_allocRead(sizeof(tBGRA), lolo.local_1->f_3c.f_1c, lolo.local_3);
						if(lolo.local_1->f_3c.f_24 == 0)
							lolo.failed = 1;
					}
					//-- read image data --
					if(!lolo.failed) {
						lolo.local_1->f_d4 = (unsigned char *)file_allocRead(lolo.local_1->f_3c.dwBytesPerPixel, lolo.local_1->f_3c.dwWidth * lolo.local_1->f_3c.dwHeight, lolo.local_3);
						if(lolo.local_1->f_d4 == 0)
							lolo.failed = 1;
					}
					//-- read some optional stuff[color key array] --
					if(!lolo.failed) {//else 00688DED
						if(lolo.local_1->f_bc) {//else 00688DED
							lolo.local_1->f_c0 = (unsigned char *)file_allocRead(sizeof(unsigned char), lolo.local_1->dwPaletteCount, lolo.local_3);
							if(lolo.local_1->f_c0 == 0)
								lolo.failed = 1;
						}
					}
				}
			}
//00688DED
			file_close(lolo.local_3);
//00688DF9
		}
	}
	if(lolo.failed) {
		C_00688B95(lolo.local_1);//dx_graph:registry.clean "struct tTexHeader *"
		lolo.local_1 = 0;
	}

	return lolo.local_1;
}

//dx_graph:load TEX?
struct tTexHeader *C_00688E19(struct t_file_10 *pLocator/*bp08*/, const char *bp0c) {
	struct {
		int local_105;
		char local_104[200];
		struct t_file_20_bis *local_54;
		struct tTexHeader *local_53;
		struct t_file_20_bis *local_52;
		struct t_aa0 *local_51;
		char local_50[200];
	}lolo;

	lolo.local_53 = 0;
	lolo.local_51 = C_00676578();
	lolo.local_52 = C_00682B29(0, bp0c, 0);//file:create registry entry
	if(lolo.local_52) {//else 00688F6A
		lolo.local_54 = (struct t_file_20_bis *)(lolo.local_105 = C_006A90F5(lolo.local_52, C_00682C4E, lolo.local_51->f_914));//file.registry:search element(1)?
		if(lolo.local_54) {//else 00688F02
			//-- texture is in registry --
			C_00682A86(lolo.local_52);//file:release registry entry
			lolo.local_54->f_10[0].dwReferenceCounter ++;
			lolo.local_53 = (struct tTexHeader *)lolo.local_54->f_10[0].pPointer;
			if(0) {
				sprintf(lolo.local_104, "TEXTURE DATA %s USAGE %d\n", bp0c, lolo.local_54->f_10[0].dwReferenceCounter);
				dx_dbg_puts(lolo.local_104);
			}
			//goto 00688F6A
		} else {
			//-- texture not in registry --
			//load from file system and add in registry
			lolo.local_53 = C_00688C96(pLocator, bp0c);//dx_graph:create "struct tTexHeader *" from file
			if(lolo.local_53) {
				C_006A918B(lolo.local_52, lolo.local_51->f_914);//file.registry:add element?
				lolo.local_52->f_10[0].dwReferenceCounter = 1;
				lolo.local_52->f_10[0].pPointer = lolo.local_53;
			} else {
				C_00682A86(lolo.local_52);//file:release registry entry
			}
		}
	}
//00688F6A
	if(lolo.local_53 == 0) {
		sprintf(lolo.local_50, "ERROR: COULD NOT LOAD TEXTURE DATA FILE %s\n", bp0c);
		dx_dbg_puts(lolo.local_50);
	}

	return lolo.local_53;
}

//dx_graph:save texture data to file
int C_00688FA4(const char *bp08, struct tTexHeader *bp0c) {
	struct {
		struct t_file_18 *pFile;//local_53
		int dwError;//local_52
		char local_51[200];
		char *pErrorText;//local_1
	}lolo;

	lolo.dwError = 1;
	lolo.pErrorText = "";//00DB2C04
	if(bp0c && bp0c->f_d4) {//else 0068911C
		lolo.pFile = file_open(3/*CREATE*/, bp08);
		if(lolo.pFile) {//else 0068911C
			if(file_write(sizeof(struct tTexHeader), bp0c, lolo.pFile)) {//else 0068910D
				lolo.dwError = 0;
				//-- palette(if any) --
				if(bp0c->f_3c.dwUsePalette && bp0c->f_3c.f_24) {//else 00689081
					if(bp0c->f_3c.f_1c <= 0) {
						lolo.pErrorText = " NO PALETTE.";
						lolo.dwError = 1;
						//goto 00689081
					} else {
						if(file_write(bp0c->f_3c.f_1c * 4, bp0c->f_3c.f_24, lolo.pFile)) {
							;//ok
						} else {
							lolo.dwError = 1;
						}
					}
				}
//00689081
				//-- image data --
				if(lolo.dwError == 0) {
					if(file_write(bp0c->f_3c.dwBytesPerPixel * bp0c->f_3c.dwWidth * bp0c->f_3c.dwHeight, bp0c->f_d4, lolo.pFile)) {
						;//ok
					} else {
						lolo.dwError = 1;
					}
				}
				//-- color key array --
				if(lolo.dwError == 0 && bp0c->f_bc) {//else 0068910D
					if(file_write(bp0c->dwPaletteCount, bp0c->f_c0, lolo.pFile)) {
						;//ok
					} else {
						lolo.dwError = 1;
					}
				}
			}
//0068910D
			file_close(lolo.pFile);
		}
	}
//0068911C
	if(lolo.dwError) {
		sprintf(lolo.local_51, "ERROR: COULD NOT SAVE TEXTURE DATA TO FILE %s%s\n", bp08, lolo.pErrorText);
		dx_dbg_puts(lolo.local_51);
	}

	return !lolo.dwError;
}


//(callback)
int C_00689160(struct t_file_20_bis *bp08, int *bp0c) {
	struct {
		struct tTexHeader *local_51;
		char local_50[200];
	}lolo;

	lolo.local_51 = (struct tTexHeader *)bp08->f_10[0].pPointer;
	if(lolo.local_51) {
		sprintf(lolo.local_50, "REGISTRY TEXTURE DATA FILE: %s  USAGE: %d %d W:%d H:%d \n", bp08->pFileName, bp08->f_10[0].dwReferenceCounter, bp08->f_10[1].dwReferenceCounter, lolo.local_51->f_3c.dwWidth, lolo.local_51->f_3c.dwHeight);
		dx_dbg_puts(lolo.local_50);
		*bp0c += lolo.local_51->f_3c.dwWidth * lolo.local_51->f_3c.dwHeight;
	}

	return 1;
}

//dx_graph:compute registry size?
void __006891F2(struct t_registry_04 *bp08) {
	struct {
		int local_51;
		char local_50[200];
	}lolo;

	lolo.local_51 = 0;
	C_006A91C5((int (*)(void *, void **))C_00689160, &lolo.local_51, bp08);//file.registry:call function on each element?
	sprintf(lolo.local_50, "REGISTRY TEXTURE DATA TOTAL PIXEL SIZE: %d\n", lolo.local_51);
	dx_dbg_puts(lolo.local_50);
}

//dx_graph:PaletteSetData
int C_0068924B(int src_start/*bp08*/, int num/*bp0c*/, tBGRA *pSrc/*bp10*/, int dst_start/*bp14*/, struct tTextureObj *bp18) {
	int local_1;
	
	local_1 = 0;
	if(bp18 && bp18->f_8c) {
		local_1 = C_00660F12(src_start, num, pSrc, dst_start, bp18->f_8c, bp18);//G_DRV_58:PaletteSetData
		bp18->dwCurrentPaletteIndex = -1;
	}

	return local_1;
}
