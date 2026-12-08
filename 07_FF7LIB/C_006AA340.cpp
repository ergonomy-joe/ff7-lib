/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" -- line clipper

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
//[local](bp08 * bp0c) / bp10
int C_006AA340(int bp08, int bp0c, int bp10) {
	int local_1;

	__asm {
		MOV EAX,bp08
		MOV EDX,bp0c
		MOV ECX,bp10

		IMUL EDX
		IDIV ECX
		MOV local_1,EAX
	}

	return local_1;
}

//sw:clip line?
void C_006AA361(int dwX1/*bp08*/, int dwY1/*bp0c*/, int dwX2/*bp10*/, int dwY2/*bp14*/, struct t_SW_ClipLineInfo *bp18, struct t_aa0 *bp1c) {
	struct {
		int local_10;
		int local_9;
		int local_8;
		int local_7;
		int delta_x;//local_6
		int delta_y;//local_5
		int abs_delta_y;//local_4
		int local_3;
		int local_2;
		int local_1;
	}lolo;

	bp18->f_00 = 1;
	//-- --
	if(0) {
		if(
			dwX1 > 0x10000 || dwX1 < -0x10000 || dwX2 > 0x10000 || dwX2 < -0x10000 ||
			dwY1 > 0x10000 || dwY1 < -0x10000 || dwY2 > 0x10000 || dwY2 < -0x10000
		) return;
	}
	//-- --
	lolo.delta_y = dwY2 - dwY1;
	bp18->f_1c = lolo.delta_y;
	if(lolo.delta_y) {//else 006AA89D
		if(lolo.delta_y < 0) {//else 006AA413
			SWAP(dwX1, dwX2, lolo.local_9);
			SWAP(dwY1, dwY2, lolo.local_9);
			lolo.abs_delta_y = -lolo.delta_y;
		} else {
			lolo.abs_delta_y = lolo.delta_y;
		}
		bp18->f_20 = lolo.abs_delta_y;
		if(dwY1 <= bp1c->dwView_y1 && dwY2 >= bp1c->dwView_y0) {//else 006AA898
			lolo.delta_x = dwX2 - dwX1;
			bp18->f_18 = lolo.delta_x;
			if(lolo.delta_x) {//else 006AA7D6
				if(lolo.delta_x < 0) {//else 006AA621
					if(dwX1 >= bp1c->dwView_x0 && dwX2 <= bp1c->dwView_x1) {//else 006AA61C
						lolo.local_8 = bp1c->dwView_y0 - dwY1;
						if(lolo.local_8 > 0) {//else 006AA4E4
							dwY1 = bp1c->dwView_y0;
							lolo.local_3 = C_006AA340(lolo.local_8, lolo.delta_x, lolo.abs_delta_y);//(dwX1 * dwY1) / dwX2
							dwX1 += lolo.local_3;
							if(dwX1 < bp1c->dwView_x0)
								return;
						}
						lolo.local_7 = dwY2 - bp1c->dwView_y1;
						if(lolo.local_7 > 0) {//else 006AA538
							dwY2 = bp1c->dwView_y1;
							lolo.local_3 = C_006AA340(lolo.local_7, lolo.delta_x, lolo.abs_delta_y);//(dwX1 * dwY1) / dwX2
							dwX2 -= lolo.local_3;
							if(dwX2 > bp1c->dwView_x1)
								return;
						}
						lolo.local_1 = bp1c->dwView_x0 - dwX2;
						if(lolo.local_1 > 0) {//else 006AA58C
							dwX2 = bp1c->dwView_x0;
							lolo.local_2 = C_006AA340(lolo.local_1, lolo.abs_delta_y, lolo.delta_x);//(dwX1 * dwY1) / dwX2
							dwY2 += lolo.local_2;
							if(dwY2 < bp1c->dwView_y0)
								return;
						}
						lolo.local_10 = dwX1 - bp1c->dwView_x1;
						if(lolo.local_10 > 0) {//else 006AA5E0
							dwX1 = bp1c->dwView_x1;
							lolo.local_2 = C_006AA340(lolo.local_10, lolo.abs_delta_y, lolo.delta_x);//(dwX1 * dwY1) / dwX2
							dwY1 -= lolo.local_2;
							if(dwY1 > bp1c->dwView_y1)
								return;
						}
						bp18->f_24 = dwY2 - dwY1 + 1;
						bp18->clipped_x1 = dwX1;
						bp18->clipped_y1 = dwY1;
						bp18->clipped_x2 = dwX2;
						bp18->clipped_y2 = dwY2;
						bp18->f_00 = 0;
					}
//006AA61C	goto 006AA7D1
				} else if(dwX2 >= bp1c->dwView_x0 && dwX1 <= bp1c->dwView_x1) {//else 006AA7D1
					lolo.local_8 = bp1c->dwView_y0 - dwY1;
					if(lolo.local_8 > 0) {//else 006AA699
						dwY1 = bp1c->dwView_y0;
						lolo.local_3 = C_006AA340(lolo.local_8, lolo.delta_x, lolo.abs_delta_y);//(dwX1 * dwY1) / dwX2
						dwX1 += lolo.local_3;
						if(dwX1 > bp1c->dwView_x1)
							return;
					}
					lolo.local_7 = dwY2 - bp1c->dwView_y1;
					if(lolo.local_7 > 0) {
						dwY2 = bp1c->dwView_y1;
						lolo.local_3 = C_006AA340(lolo.local_7, lolo.delta_x, lolo.abs_delta_y);//(dwX1 * dwY1) / dwX2
						dwX2 -= lolo.local_3;
						if(dwX2 < bp1c->dwView_x0)
							return;
					}
					lolo.local_1 = bp1c->dwView_x0 - dwX1;
					if(lolo.local_1 > 0) {
						dwX1 = bp1c->dwView_x0;
						lolo.local_2 = C_006AA340(lolo.local_1, lolo.abs_delta_y, lolo.delta_x);//(dwX1 * dwY1) / dwX2
						dwY1 += lolo.local_2;
						if(dwY1 > bp1c->dwView_y1)
							return;
					}
					lolo.local_10 = dwX2 - bp1c->dwView_x1;
					if(lolo.local_10 > 0) {
						dwX2 = bp1c->dwView_x1;
						lolo.local_2 = C_006AA340(lolo.local_10, lolo.abs_delta_y, lolo.delta_x);//(dwX1 * dwY1) / dwX2
						dwY2 -= lolo.local_2;
						if(dwY2 < bp1c->dwView_y0)
							return;
					}
					bp18->f_24 = dwY2 - dwY1 + 1;
					bp18->clipped_x1 = dwX1;
					bp18->clipped_y1 = dwY1;
					bp18->clipped_x2 = dwX2;
					bp18->clipped_y2 = dwY2;
					bp18->f_00 = 0;
				}
//006AA7D1	goto 006AA898
			} else if(dwX1 >= bp1c->dwView_x0 && dwX2 <= bp1c->dwView_x1 && dwY1 <= bp1c->dwView_y1 && dwY2 >= bp1c->dwView_y0) {//else 006AA898
				lolo.local_8 = bp1c->dwView_y0 - dwY1;
				if(lolo.local_8 > 0)
					dwY1 = bp1c->dwView_y0;
				lolo.local_7 = dwY2 - bp1c->dwView_y1;
				if(lolo.local_7 > 0)
					dwY2 = bp1c->dwView_y1;
				bp18->f_24 = dwY2 - dwY1 + 1;
				bp18->clipped_x1 = dwX1;
				bp18->clipped_y1 = dwY1;
				bp18->clipped_x2 = dwX2;
				bp18->clipped_y2 = dwY2;
				bp18->f_00 = 0;
			}
		}
//006AA898	goto 006AAA82
	} else {
		bp18->f_20 = 0;
		if(dwY1 <= bp1c->dwView_y1 && dwY1 >= bp1c->dwView_y0) {//else 006AAA82
			lolo.delta_x = dwX2 - dwX1;
			bp18->f_18 = lolo.delta_x;
			if(lolo.delta_x) {//else 006AAA2F
				if(lolo.delta_x < 0) {//else 006AA994
					if(dwX1 >= bp1c->dwView_x0 && dwX2 <= bp1c->dwView_x1) {//else 006AA98F
						lolo.local_1 = bp1c->dwView_x0 - dwX2;
						if(lolo.local_1 > 0)
							dwX2 = bp1c->dwView_x0;
						lolo.local_10 = dwX1 - bp1c->dwView_x1;
						if(lolo.local_10 > 0)
							dwX1 = bp1c->dwView_x1;
						bp18->f_24 = dwY2 - dwY1 + 1;
						bp18->clipped_x1 = dwX1;
						bp18->clipped_y1 = dwY1;
						bp18->clipped_x2 = dwX2;
						bp18->clipped_y2 = dwY2;
						bp18->f_00 = 0;
					}
//006AA98F	goto 006AAA2D
				} else if(dwX2 >= bp1c->dwView_x0 && dwX1 <= bp1c->dwView_x1) {//else 006AAA2D
					lolo.local_1 = bp1c->dwView_x0 - dwX1;
					if(lolo.local_1 > 0)
						dwX1 = bp1c->dwView_x0;
					lolo.local_10 = dwX2 - bp1c->dwView_x1;
					if(lolo.local_10 > 0)
						dwX2 = bp1c->dwView_x1;
					bp18->f_24 = 1;
					bp18->clipped_x1 = dwX1;
					bp18->clipped_y1 = dwY1;
					bp18->clipped_x2 = dwX2;
					bp18->clipped_y2 = dwY2;
					bp18->f_00 = 0;
				}
//006AAA2D	goto 006AAA82
			} else if(dwX1 >= bp1c->dwView_x0 && dwX2 <= bp1c->dwView_x1) {//else 006AAA82
				bp18->f_24 = 1;
				bp18->clipped_x1 = dwX1;
				bp18->clipped_y1 = dwY1;
				bp18->clipped_x2 = dwX2;
				bp18->clipped_y2 = dwY2;
				bp18->f_00 = 0;
			}
		}
	}
}

//fast line clipped[debug]
void C_006AAA86(int dwX1/*bp08*/, int dwY1/*bp0c*/, int dwX2/*bp10*/, int dwY2/*bp14*/, int bp18, struct t_aa0 *bp1c) {
	struct t_SW_ClipLineInfo local_10;

	C_006AA361(dwX1, dwY1, dwX2, dwY2, &local_10, bp1c);//sw:clip line?
	if(local_10.f_00 == 0)
		C_006AAD17(local_10.clipped_x1, local_10.clipped_y1, local_10.clipped_x2, local_10.clipped_y2, bp18, bp1c);//fast line[debug]
}
