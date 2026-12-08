/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//part of "Hardware Renderer"?

#include "../ff7.h"
////////////////////////////////////////
//for BLEND_MODE_0
struct tBlendModeInfo D_009196C8[2] = {
	{1,1,0x80,D3DBLEND_SRCALPHA,D3DPBLENDCAPS_SRCALPHA,D3DBLEND_INVSRCALPHA,D3DPBLENDCAPS_INVSRCALPHA,0,0},
	{1,1,0x80,D3DBLEND_SRCALPHA,D3DPBLENDCAPS_SRCALPHA,D3DBLEND_SRCALPHA,D3DPBLENDCAPS_SRCALPHA,0,0}
};
//for BLEND_MODE_1
struct tBlendModeInfo D_00919710[3] = {
	{1,0,0xFF,D3DBLEND_ONE,D3DPBLENDCAPS_ONE,D3DBLEND_ONE,D3DPBLENDCAPS_ONE,0,0},
	{1,0,0x80,D3DBLEND_SRCALPHA,D3DPBLENDCAPS_SRCALPHA,D3DBLEND_ONE,D3DPBLENDCAPS_ONE,0,0},
	{1,1,0x80,D3DBLEND_SRCALPHA,D3DPBLENDCAPS_SRCALPHA,D3DBLEND_INVSRCALPHA,D3DPBLENDCAPS_INVSRCALPHA,0,0}
};
//00 00 00 00
//for BLEND_MODE_2
struct tBlendModeInfo D_00919780[1] = {
	{1,0,0xFF,D3DBLEND_INVSRCCOLOR,D3DPBLENDCAPS_INVSRCCOLOR,D3DBLEND_ONE,D3DPBLENDCAPS_ONE,0,0}
};
//00 00 00 00
//for BLEND_MODE_3
struct tBlendModeInfo D_009197A8[1] = {
	{1,0,0x40,D3DBLEND_SRCALPHA,D3DPBLENDCAPS_SRCALPHA,D3DBLEND_ONE,D3DPBLENDCAPS_ONE,0,0}
};
//00 00 00 00
//# of blend modes per array
int D_009197D0[6] = {
	2,//for BLEND_MODE_0
	3,//for BLEND_MODE_1
	1,//for BLEND_MODE_2
	1,//for BLEND_MODE_3
	0,//for BLEND_MODE_4
	0 //for BLEND_MODE_5
};
struct tBlendModeInfo *D_009197E8[6] = {
	D_009196C8,//for BLEND_MODE_0
	D_00919710,//for BLEND_MODE_1
	D_00919780,//for BLEND_MODE_2
	D_009197A8,//for BLEND_MODE_3
	0,//for BLEND_MODE_4
	0 //for BLEND_MODE_5
};
////////////////////////////////////////
//[local]
struct tBlendModeInfo *C_006B76F0(int dwCount/*bp08*/, struct tBlendModeInfo *bp0c, struct t_aa0 *bp10) {
	struct {
		int i;//local_3
		int dwFound;//local_2
		struct tBlendModeInfo *local_1;
	}lolo;

	lolo.dwFound = 0;
	lolo.local_1 = bp0c;
	for(lolo.i = 0; lolo.i < dwCount; lolo.i ++) {
		if(
			(lolo.local_1->dwSrcBlendCaps & bp10->f_324.dpcTriCaps.dwSrcBlendCaps) &&
			(lolo.local_1->dwDestBlendCaps & bp10->f_324.dpcTriCaps.dwDestBlendCaps)
		) {//else 006B7780
			//see module "C_0067DED0.cpp" for flag meaning
			if(lolo.local_1->f_1c) {//else 006B7767
				if(bp10->f_304.f_04 & 4) {//has D3DPSHADECAPS_ALPHAFLATSTIPPLED or D3DPSHADECAPS_ALPHAGOURAUDSTIPPLED
					lolo.dwFound = 1;
					break;
				}
			} else {
				if(bp10->f_304.f_04 & 1) {//has D3DPSHADECAPS_ALPHAFLATBLEND
					lolo.dwFound = 1;
					break;
				}
			}
		}
		lolo.local_1 ++;
	}//end for
	if(lolo.dwFound == 0)
		lolo.local_1 = 0;

	return lolo.local_1;
}

//GRAPHIC_0_5C:get "struct tBlendModeInfo *"?
struct tBlendModeInfo *C_006B779F(int dwBlendMode/*bp08*/, struct t_aa0 *bp0c) {
	struct {
		struct tBlendModeInfo *local_3;
		int dwCount;//local_2
		struct tBlendModeInfo *local_1;
	}lolo;

	lolo.local_1 = 0;
	lolo.dwCount = D_009197D0[dwBlendMode];
	lolo.local_3 = D_009197E8[dwBlendMode];
	if(lolo.local_3)
		lolo.local_1 = C_006B76F0(lolo.dwCount, lolo.local_3, bp0c);//[local]

	return lolo.local_1;
}
