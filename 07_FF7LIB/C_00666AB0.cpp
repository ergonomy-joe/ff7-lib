/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#include "../ff7.h"
#include "sw.h"

//looks like "C:\lib\src\graphics\app.cpp" from ff8

////////////////////////////////////////
struct t_dll_gfx_externals D_0090C930 = {//"dll_gfx_externals"
	/*f_00*/mem_free,
	/*f_04*/mem_malloc,
	/*f_08*/mem_calloc,
	/*f_0c*/C_00677A38,//directx:alloc "struct tD3DTextureInfo"
	/*f_10*/C_00677B11,//directx:add "struct tD3DTextureInfo" to list
	/*f_14*/C_00676578,//directx:get some game object?
	/*f_18*/C_006A6740,//graphics.driver:release "struct t_f0 *"
	/*f_1c*/C_006A675E,//graphics.driver:alloc "struct t_f0 *"
	/*f_20*/C_00685E62,//dx_graph:init "struct tTextureInfo *"
	/*f_24*/C_006860EF,//dx_graph:init "struct tTextureInfo *"[2]
	/*f_28*/C_00686143,//dx_graph:...
	/*f_2c*/C_006861EC,//dx_graph:BGRA to "system" color?
	/*f_30*/C_0068631E,//dx_graph:...
	/*f_34*/C_00686351,//dx_graph:BGRA to "system" palette?
	/*f_38*/C_00686514,//dx_graph:[16bpp,24bpp,32bpp]
	/*f_3c*/C_006865F0,//dx_graph:[8bpp]
	/*f_40*/C_00686F8C,//dx_graph:TextureCleanPalette
	/*f_44*/C_00686FB6,//dx_graph:TextureCreatePalette
	/*f_48*/C_0068702C,//dx_graph:texture conversion?
	/*f_4c*/C_00687AB1,//dx_graph:registry.clean "struct tTextureObj *"
	/*f_50*/C_00687B53,//dx_graph:allocate "struct tTextureObj"
	/*f_54*/C_006A5E8C,//dx_pal:palette copy(1)
	/*f_58*/C_006A5F18,//dx_pal:palette copy(2)
	/*f_5c*/C_006A5FEB,//dx_pal:palette copy(3)
	/*f_60*/C_006A604A,//dx_pal:palette copy(4)
	/*f_64*/C_006A609A,//dx_pal:clean "struct tPalette *"
	/*f_68*/C_006A61AE,//dx_pal:create "struct tPalette *"
	/*f_6c*/C_00660F12,//G_DRV_58:PaletteSetData
	/*f_70*/C_00660F54,//G_DRV_54:TextureSetPalette
	/*f_74*/C_006A5A70,//palette related 0
	/*f_78*/C_006A5BA0,//palette related 1
	/*f_7c*/C_006A5C3B,//palette related 2
	/*f_80*/C_006A5CE2,//palette related 3
	/*f_84*/C_006A2865,//dx_rend:heap alloc
	/*f_88*/C_006A3CCB,//[D3D2]GRAPHIC_0_44:PolyLoad
	/*f_8c*/C_0068E92D //GRAPHIC_0_60:PolyApplyLight
};

void C_00666AB0(int bp08, struct t_extdll_24 *bp0c) {
	C_006600F2(sizeof(struct t_extdll_24), bp0c);
	bp0c->f_00 = bp08;
	bp0c->f_08 = "new_dll_graphics_driver";
}

//load graphic dll?
int C_00666AD5(struct t_extdll_24 *bp08, struct t_aa0 *bp0c) {
	struct {
		FARPROC local_3;
		HMODULE local_2;
		int dwSuccess;//local_1
	} lolo;

	lolo.dwSuccess = 0;
	if(bp0c) {
		bp0c->f_a60 = bp08->f_00;
		bp0c->f_a68 = *bp08;
		if(bp08->f_00 == 2) {//else 00666B75
			lolo.local_2 = LoadLibrary(bp08->f_04);
			if(lolo.local_2) {//else 00666B73
				lolo.local_3 = GetProcAddress(lolo.local_2, bp08->f_08);
				if(lolo.local_3) {//else 00666B73
					bp0c->f_a68.f_18 = 1;
					bp0c->f_a68.f_1c = lolo.local_2;
					bp0c->f_a68.f_20 = lolo.local_3;
					lolo.dwSuccess = 1;
				}
			}
		} else {
			lolo.dwSuccess = 1;
		}
	}

	return lolo.dwSuccess;
}

//set "struct t_aa0:f_930"
void C_00666B85(struct t_54a74 *bp08, struct t_aa0 *bp0c) {
	bp0c->f_930 = bp08;
}

//get "struct t_aa0:f_930"
struct t_54a74 *C_00666B96(struct t_aa0* bp08) {
	struct t_54a74 *local_1;
	
	local_1= bp08->f_930;

	return local_1;
}

//set "struct t_aa0::f_934"[unused]
void __00666BAD(struct t_f0 *bp08, struct t_aa0 *bp0c) {
	bp0c->f_934 = bp08;
}

//get "struct t_aa0::f_934"
struct t_f0 *C_00666BBE(struct t_aa0 *bp08) {
	return bp08->f_934;
}

//get "struct t_aa0:f_838"
int C_00666BCC(struct t_aa0 *bp08) {
	int local_1;
	
	local_1 = 0;
	if(bp08)
		local_1 = bp08->f_838;

	return local_1;
}

//set "struct t_aa0:f_838/f_834"
void C_00666BF0(int bp08, struct t_aa0 *bp0c) {
	if(bp0c) {
		bp0c->f_838 = bp08;
		bp0c->f_834 = bp08;
	}
}

////////////////////////////////////////

//[local]apply "new" main loop callbacks?
void C_00666C13(struct t_aa0 *bp08) {
	if(bp08) {
		bp08->f_9f0.f_08 = bp08->f_a0c.f_08;
		bp08->f_9f0.f_0c = bp08->f_a0c.f_0c;
		bp08->f_9f0.f_10 = bp08->f_a0c.f_10;
		bp08->f_9f0.f_14 = bp08->f_a0c.f_14;
		bp08->f_9f0.f_18 = bp08->f_a0c.f_18;
	}
}

//refresh main loop callbacks?
void C_00666C78(struct t_aa0 *bp08) {
	if(bp08 && bp08->f_924) {
		//-- "end/stop" callback --
		if(bp08->f_9f0.f_0c)
			bp08->f_9f0.f_0c(bp08);
		//-- --
		C_00666C13(bp08);//[local]apply "new" main loop callbacks?
		C_00670F9B(bp08->f_910);//dx_sfx:destroy+reset heaps
		//-- "begin/start" callback --
		if(bp08->f_9f0.f_08)
			bp08->f_9f0.f_08(bp08);
		//-- --
		bp08->f_924 = 0;
	}
}

//set main loop callbacks?
int C_00666CF2(struct tMainCallbacks *bp08, struct t_aa0 *bp0c) {
	int dwSuccess;
	
	dwSuccess = 0;
	if(bp08 && bp0c && !bp0c->f_924) {
		bp0c->f_a0c = *bp08;
		bp0c->f_924 = 1;
		dwSuccess = 1;
	}

	return dwSuccess;
}

//get main loop callbacks?
void C_00666D47(struct tMainCallbacks *bp08, struct t_aa0 *bp0c) {
	if(bp08 && bp0c) {
		bp08->f_08 = bp0c->f_9f0.f_08;
		bp08->f_0c = bp0c->f_9f0.f_0c;
		bp08->f_10 = bp0c->f_9f0.f_10;
		bp08->f_14 = bp0c->f_9f0.f_14;
		bp08->f_18 = bp0c->f_9f0.f_18;
	}
}

////////////////////////////////////////

//calls "instance:reset"
void C_00666DA3(struct t_aa0 *bp08) {
	if(bp08)
		C_0068F839(bp08->f_300);//instance:reset
}

//calls "dx_sfx:reset heaps"
void C_00666DC0(struct t_aa0 *bp08) {
	if(bp08)
		C_00670F4F(bp08->f_910);//dx_sfx:reset heaps
}

//reset "transparent heap"
void C_00666DDD(struct t_aa0 *bp08) {
	C_006A28C0(bp08->f_938);//dx_rend:"transparent" heap reset
}

//render "transparent heap"
void C_00666DF4(struct t_aa0 *bp08) {
	C_00660D96(bp08->f_938, bp08);//G_DRV_7C:RenderTransparent
}

//blend mode related:set?
void C_00666E0F(int dwBlendMode/*bp08*/, struct t_aa0 *bp0c) {
	//BLEND_MODE_0~BLEND_MODE_4
	if(dwBlendMode >= 0 && dwBlendMode < 5) {
		bp0c->f_93c = 1;
		bp0c->f_940 = bp0c->f_820[dwBlendMode];
	}
}

//blend mode related:reset?
void C_00666E43(struct t_aa0 *bp08) {
	bp08->f_93c = 0;
}

//[unused feature]
void __00666E55(int bp08, struct t_aa0 *bp0c) {
	bp0c->f_864 = bp08;
}

//set some blit info[unused feature]
void C_00666E66(int bp08, int dwX/*bp0c*/, int dwY/*bp10*/, int dwWidth/*bp14*/,int dwHeight/*bp18*/, struct t_aa0 *bp1c) {
	struct t_drv_14 *local_1;

	if(bp08 >= 0 && bp08 < 2) {
		local_1 = &(bp1c->f_868[bp08]);
		local_1->f_04 = dwX;
		local_1->f_08 = dwY;
		local_1->f_0c = dwWidth;
		local_1->f_10 = dwHeight;
	}
}

//reset sw driver pixel count for stats?
void C_00666EB1(struct t_aa0 *bp08) {
	if(bp08->f_930)
		bp08->f_930->f_54a60->pixel_total = 0;
}

//get sw driver pixel count for stats?
int C_00666ED7(struct t_aa0 *bp08) {
	int dwPixelCount;
	
	dwPixelCount = 0;
	if(bp08->f_930)
		dwPixelCount = bp08->f_930->f_54a60->pixel_total;

	return dwPixelCount;
}

//patch vertex [u,v] "tnt_fix"
void C_00666F09(float fPatchU/*bp08*/, float fPatchV/*bp0c*/, int dwCount/*bp10*/, struct t_dx_rend_vertex_20 *bp14) {
	struct {
		int i;//local_2
		struct t_dx_rend_vertex_20 *pVertex;//local_1
	}lolo;

	lolo.pVertex = bp14;
	for(lolo.i = 0; lolo.i < dwCount; lolo.i ++) {
		lolo.pVertex->tu += fPatchU;
		lolo.pVertex->tv += fPatchV;
		lolo.pVertex ++;
	}//end for
}
