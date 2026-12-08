/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\trans\\trans.cpp"

#include "../ff7.h"

//trans:scale?
void *C_0069F910(double fRatio/*bp08*/, int dwBPP/*bp10*/, struct tTextureInfo *bp14) {
	struct {
		int *local_4;
		tBGRA local_3;
		unsigned i;//local_2
		unsigned dwCount;//local_1
	}lolo;

	lolo.dwCount = BIT(dwBPP);
	if(fRatio >= 0.0 && fRatio < 1.0) {
		if(lolo.local_4 = (int *)mem_calloc(lolo.dwCount, sizeof(int), __FF7FILE__, 0x28)) {
			for(lolo.i = 0; lolo.i < lolo.dwCount; lolo.i ++) {
				lolo.local_3 = C_00686514(lolo.i, bp14);//dx_graph:[16bpp,24bpp,32bpp]
				lolo.local_3.c.b *= fRatio;
				lolo.local_3.c.g *= fRatio;
				lolo.local_3.c.r *= fRatio;
				if(bp14->dwAlphaBitCount > 0)
					lolo.local_3.c.a *= fRatio;
				else
					lolo.local_3.c.a = 0xff;
				lolo.local_4[lolo.i] = C_006861EC(lolo.local_3, bp14);//dx_graph:BGRA to "system" color?
			}//end for
			return lolo.local_4;
		}
	}

	return 0;
}

//trans:double?
void *C_0069FA43(int dwBPP/*bp08*/, struct tTextureInfo *bp0c) {
	struct {
		tBGRA local_4;
		unsigned i;//local_3
		int *local_2;
		unsigned dwCount;//local_1
	}lolo;

	lolo.dwCount = BIT(dwBPP);
	if(lolo.local_2 = (int *)mem_calloc(lolo.dwCount, sizeof(int), __FF7FILE__, 0x5b)) {
		for(lolo.i = 0; lolo.i < lolo.dwCount; lolo.i ++) {
			lolo.local_4 = C_00686514(lolo.i, bp0c);//dx_graph:[16bpp,24bpp,32bpp]
			if(lolo.local_4.c.b & 0x80)
				lolo.local_4.c.b = 0xff;
			else
				lolo.local_4.c.b <<= 1;
			if(lolo.local_4.c.g & 0x80)
				lolo.local_4.c.g = 0xff;
			else
				lolo.local_4.c.g <<= 1;
			if(lolo.local_4.c.r & 0x80)
				lolo.local_4.c.r = 0xff;
			else
				lolo.local_4.c.r <<= 1;
			if(bp0c->dwAlphaBitCount > 0 && (lolo.local_4.c.a & 0x80))
				lolo.local_4.c.a = 0xff;
			else if(bp0c->dwAlphaBitCount > 0)
				lolo.local_4.c.a <<= 1;
			lolo.local_2[lolo.i] = C_006861EC(lolo.local_4, bp0c);//dx_graph:BGRA to "system" color?
		}//end for
		return lolo.local_2;
	}

	return 0;
}

//trans:double[cycle]?
int *C_0069FB6C(int dwBPP/*bp08*/, struct tTextureInfo *bp0c) {
	struct {
		tBGRA local_4;
		unsigned i;//local_3
		int *local_2;
		unsigned dwCount;//local_1
	}lolo;

	lolo.dwCount = BIT(dwBPP);
	if(lolo.local_2 = (int *)mem_calloc(lolo.dwCount, sizeof(int), __FF7FILE__, 0xa6)) {
		for(lolo.i = 0; lolo.i < lolo.dwCount; lolo.i ++) {
			lolo.local_4 = C_00686514(lolo.i, bp0c);//dx_graph:[16bpp,24bpp,32bpp]
			if(lolo.local_4.c.b & 0x80)
				lolo.local_4.c.b = 0;
			else
				lolo.local_4.c.b <<= 1;
			if(lolo.local_4.c.g & 0x80)
				lolo.local_4.c.g = 0;
			else
				lolo.local_4.c.g <<= 1;
			if(lolo.local_4.c.r & 0x80)
				lolo.local_4.c.r = 0;
			else
				lolo.local_4.c.r <<= 1;
			if(bp0c->dwAlphaBitCount > 0 && (lolo.local_4.c.a & 0x80))
				lolo.local_4.c.a = 0xff;
			else if(bp0c->dwAlphaBitCount > 0)
				lolo.local_4.c.a <<= 1;
			lolo.local_2[lolo.i] = C_006861EC(lolo.local_4, bp0c);//dx_graph:BGRA to "system" color?
		}//end for
		return lolo.local_2;
	}

	return 0;
}
