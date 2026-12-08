/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//blend mode related for plytopd

#include "../ff7.h"
////////////////////////////////////////
//convert "struct tBlendModeInfo *"? to "struct tRenderState *"
void C_006B3CA0(struct tBlendModeInfo *bp08, struct tRenderState *bp0c) {
	if(bp08) {
		bp0c->f_60_unused = bp08->f_20_unused;
		bp0c->dwBlendAlpha = bp08->dwBlendAlpha;
		bp0c->dwSrcBlend = bp08->dwSrcBlend;
		bp0c->dwDstBlend = bp08->dwDstBlend;
		bp0c->dwUse_3D2D = bp08->dwUse_3D2D;
	}
}

//get "struct tBlendModeInfo *"[g driver_5c]
struct tBlendModeInfo *C_006B3CE7(int dwBlendMode/*bp08*/, struct t_aa0 *bp0c) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp0c);

	return local_1->f_5c(dwBlendMode, bp0c);
}
