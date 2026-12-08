/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#include "../ff7.h"

//palette related 0
void C_006A5A70(int bp08, struct tPalette *bp0c) {
	struct {
		struct fBGRA *local_4;
		tBGRA *local_3;
		tBGRA *local_2;
		int i;//local_1
	}lolo;

	if(bp0c && bp08 < bp0c->dwPaletteCount) {
		lolo.local_2 = &(bp0c->f_18[bp08 * bp0c->f_10]);
		if(bp0c->f_28) {//else 006A5B04
			lolo.local_3 = &(bp0c->f_28[bp08 * bp0c->f_10]);
			for(lolo.i = 0; lolo.i < bp0c->f_10; lolo.i ++) {
				*lolo.local_2 = *lolo.local_3;
				lolo.local_3 ++;
				lolo.local_2 ++;
			}//end for
			//goto 006A5B9C
		} else if(bp0c->f_24) {
			lolo.local_4 = &(bp0c->f_24[bp08 * bp0c->f_10]);
			for(lolo.i = 0; lolo.i < bp0c->f_10; lolo.i ++) {
				lolo.local_2->c.r = (unsigned char)lolo.local_4->r;
				lolo.local_2->c.g = (unsigned char)lolo.local_4->g;
				lolo.local_2->c.b = (unsigned char)lolo.local_4->b;
				lolo.local_2->c.a = (unsigned char)lolo.local_4->a;
				lolo.local_4 ++;
				lolo.local_2 ++;
			}//end for
		}
	}
}

//palette related 1
void C_006A5BA0(float bp08, int bp0c, struct tPalette *bp10) {
	struct {
		tBGRA *local_3;
		int i;//local_2
		struct fBGRA *local_1;
	}lolo;

	if(bp10 && bp0c < bp10->dwPaletteCount && bp10->f_24) {
		lolo.local_1 = &(bp10->f_24[bp0c * bp10->f_10]);
		lolo.local_3 = &(bp10->f_18[bp0c * bp10->f_10]);
		for(lolo.i = 0; lolo.i < bp10->f_10; lolo.i ++) {
			C_0068EFCE(bp08, lolo.local_1, lolo.local_3);//scale color?
			lolo.local_1 ++;
			lolo.local_3 ++;
		}//end for
	}
}

//palette related 2
void C_006A5C3B(float bp08, float bp0c, struct fBGRA *bp10, int bp14, struct tPalette *bp18) {
	struct {
		tBGRA *local_3;
		int i;//local_2
		struct fBGRA *local_1;
	}lolo;

	if(bp18 && bp14 < bp18->dwPaletteCount && bp18->f_24) {
		lolo.local_1 = &(bp18->f_24[bp14 * bp18->f_10]);
		lolo.local_3 = &(bp18->f_18[bp14 * bp18->f_10]);
		for(lolo.i = 0; lolo.i < bp18->f_10; lolo.i ++) {
			C_0068F079(bp08, bp0c, bp10, lolo.local_1, lolo.local_3);//blend:a * color_1 + b * color_2
			lolo.local_1 ++;
			lolo.local_3 ++;
		}//end for
	}
}

//palette related 3
void C_006A5CE2(struct fBGRA *bp08, int bp0c, struct tPalette *bp10) {
	struct {
		tBGRA *local_3;
		int i;//local_2
		struct fBGRA *local_1;
	}lolo;

	if(bp10 && bp0c < bp10->dwPaletteCount && bp10->f_24) {
		lolo.local_1 = &(bp10->f_24[bp0c * bp10->f_10]);
		lolo.local_3 = &(bp10->f_18[bp0c * bp10->f_10]);
		for(lolo.i = 0; lolo.i < bp10->f_10; lolo.i ++) {
			C_0068D947(bp08, lolo.local_1, lolo.local_3);//color_1 * color_2[2]
			lolo.local_1 ++;
			lolo.local_3 ++;
		}//end for
	}
}
