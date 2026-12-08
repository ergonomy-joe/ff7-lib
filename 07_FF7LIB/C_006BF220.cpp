/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" -- 2D clipping for aligned quads?

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
//2D clipping for aligned quads[sw]?
int C_006BF220(int left/*bp08*/, int top/*bp0c*/, int width/*bp10*/, int height/*bp14*/, struct t_SW_ClipInfo *bp18, struct t_aa0 *bp1c) {
	struct {
		int bottom;//local_7
		int delta_right;//local_6
		int clip;//local_5
		int delta_top;//local_4
		int delta_bottom;//local_3
		int right;//local_2
		int delta_left;//local_1
	}lolo;

	lolo.right = left + width - 1;
	lolo.bottom = top + height - 1;
	if(left >= bp1c->dwView_x0 && lolo.right <= bp1c->dwView_x1) {//else 006BF31D
		//-- H ok --
		if(top >= bp1c->dwView_y0 && lolo.bottom <= bp1c->dwView_y1) {//else 006BF28C
			//-- V ok --
			lolo.clip = 0;//not clipped
			//goto 006BF318
		} else {
			//-- V not ok --
			lolo.clip = 4;//totally clipped
			if(top <= bp1c->dwView_y1 && lolo.bottom >= bp1c->dwView_y0) {//else 006BF318
				lolo.delta_top = bp1c->dwView_y0 - top;
				if(lolo.delta_top > 0) {
					;//
				} else {
					lolo.delta_top = 0;
				}
				lolo.delta_bottom = lolo.bottom - bp1c->dwView_y1;
				if(lolo.delta_bottom > 0) {
					;//
				} else {
					lolo.delta_bottom = 0;
				}
				lolo.clip = 2;
				bp18->dwLeftIncr = 0;
				bp18->dwRightDecr = 0;
				bp18->dwTopIncr = lolo.delta_top;
				bp18->dwBottomDecr = lolo.delta_bottom;
			}
		}
		//goto 006BF4C4
	} else {
		//-- H not ok --
		if(top >= bp1c->dwView_y0 && lolo.bottom <= bp1c->dwView_y1) {//else 006BF3D2
			//-- V ok --
			lolo.clip = 4;//totally clipped
			if(left <= bp1c->dwView_x1 && lolo.right >= bp1c->dwView_x0) {//else 006BF3CD
				lolo.delta_left = bp1c->dwView_x0 - left;
				if(lolo.delta_left > 0) {
					;//
				} else {
					lolo.delta_left = 0;
				}
				lolo.delta_right = lolo.right - bp1c->dwView_x1;
				if(lolo.delta_right > 0) {
					;//
				} else {
					lolo.delta_right = 0;
				}
				lolo.clip = 1;
				bp18->dwLeftIncr = lolo.delta_left;
				bp18->dwRightDecr = lolo.delta_right;
				bp18->dwTopIncr = 0;
				bp18->dwBottomDecr = 0;
			}
			//goto 006BF4C4
		} else {
			//-- V not ok --
			lolo.clip = 4;//totally clipped
			if(
				top <= bp1c->dwView_y1 && lolo.bottom >= bp1c->dwView_y0 &&
				left <= bp1c->dwView_x1 && lolo.right >= bp1c->dwView_x0
			) {//else 006BF4C4
				lolo.delta_top = bp1c->dwView_y0 - top;
				if(lolo.delta_top > 0) {
					;//
				} else {
					lolo.delta_top = 0;
				}
				lolo.delta_bottom = lolo.bottom - bp1c->dwView_y1;
				if(lolo.delta_bottom > 0) {
					;//
				} else {
					lolo.delta_bottom = 0;
				}
				lolo.delta_left = bp1c->dwView_x0 - left;
				if(lolo.delta_left > 0) {
					;//
				} else {
					lolo.delta_left = 0;
				}
				lolo.delta_right = lolo.right - bp1c->dwView_x1;
				if(lolo.delta_right > 0) {
					;//
				} else {
					lolo.delta_right = 0;
				}
				lolo.clip = 3;
				bp18->dwLeftIncr = lolo.delta_left;
				bp18->dwRightDecr = lolo.delta_right;
				bp18->dwTopIncr = lolo.delta_top;
				bp18->dwBottomDecr = lolo.delta_bottom;
			}
		}
	}
	bp18->dwType = lolo.clip;

	return lolo.clip;
}
