/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\render.cpp"

#include "../ff7.h"
////////////////////////////////////////
//bits [0~2](mask & 7) are for blend mode
#define RENDER_FLAG_03 BIT(3)//0x0008:seems related to RSD_25
#define RENDER_FLAG_04 BIT(4)//0x0010:matrix related
#define RENDER_FLAG_05 BIT(5)//0x0020:matrix related too
#define RENDER_FLAG_06 BIT(6)//0x0040:gouraud
#define RENDER_FLAG_07 BIT(7)//0x0080:light related
#define RENDER_FLAG_08 BIT(8)//0x0100:texture for rsd?
#define RENDER_FLAG_09 BIT(9)//0x0200:has spt file
#define RENDER_FLAG_10 BIT(10)//0x0400:triangle(off = quad)
#define RENDER_FLAG_11 BIT(11)//0x0800:tim/tex(off = rsd)?
#define RENDER_FLAG_12 BIT(12)//0x1000:2D(off = 3D)
#define RENDER_FLAG_13 BIT(13)//0x2000:tim/tex is clipped
#define RENDER_FLAG_14 BIT(14)//0x4000:NOCULL
#define RENDER_FLAG_15 BIT(15)//0x8000:color threshold[tim]
////////////////////////////////////////
struct t_render_local_1c {//size 0x1c
	/*00*/struct t_dx_sfx_70 *f_00;
	/*04*/struct t_instance_8 *f_04;
	/*08*/tBGRA f_08;
	/*0c*/struct t_file_10 sLocator;
};
////////////////////////////////////////
struct t_render_24 *D_00DB2C0C;
////////////////////////////////////////
struct t_render_24 *__00689820() {
	struct t_render_24 *local_1;
	
	local_1 = D_00DB2C0C;
	D_00DB2C0C = 0;

	return local_1;
}

//render:release "struct t_render_24 *"
void C_0068983D(struct t_render_24 *bp08) {
	struct {
		int i;//local_4
		struct t_render_14 *local_3;
		struct t_render_0c *local_2;
		struct t_aa0 *local_1;
	}lolo;

	if(bp08) {
		if(bp08->f_0c) {//else 00689937
			lolo.local_1 = C_00676578();
			lolo.local_3 = bp08->f_08;
			lolo.local_2 = bp08->f_0c;
			for(lolo.i = 0; lolo.i < bp08->dwCount; lolo.i ++) {
				if(lolo.local_3->wFlags & RENDER_FLAG_11) {
					C_00671082(&(lolo.local_2->type_1.f_04));//dx_sfx:release "struct t_dx_sfx_e0 **"
					C_006A2E34(&(lolo.local_2->type_1.f_08));//shp:release SPT?
				} else {
					if(lolo.local_3->wFlags & RENDER_FLAG_08)
						C_00670483(lolo.local_2->type_2.f_08);//dx_sfx:clean material?
					C_006746D3(&(lolo.local_2->type_2.f_04), lolo.local_1);//rsd:...
				}
				lolo.local_3 ++;
				lolo.local_2 ++;
			}//end for
			mem_free(bp08->f_0c, __FF7FILE__, 0x3a);
			if(bp08->f_20)
				*bp08->f_20 = 0;
		}
		mem_free(bp08, __FF7FILE__, 0x42);
	}
}

void __0068994E(struct t_render_24 **bp08) {
	if(bp08 && *bp08) {
		C_0068983D(*bp08);//render:release "struct t_render_24 *"
		*bp08 = 0;
	}
}

//[local]create "struct t_render_24 *"
struct t_render_24 *C_00689978(int bp08, int bp0c, const char *szDir/*bp10*/, int dwCount/*bp14*/, struct t_render_14 *bp18, struct t_render_24 **bp1c, struct t_render_local_1c *bp20) {
	struct {
		char local_90[200];
		struct t_rsd_0c *local_40;
		int dwGouraud;//local_39
		int dwClipped;//local_38
		struct t_dx_sfx_70 *local_37;
		int i;//local_36
		struct t_rsd_74 *local_35;
		struct t_render_14 *local_34;
		struct t_render_0c *local_33;
		struct t_rsd_74 local_32;
		struct t_aa0 *local_3;
		int dwError;//local_2
		struct t_render_24 *local_1;
	}lolo;

	lolo.dwError = 1;
	lolo.local_1 = (struct t_render_24 *)mem_calloc(1, sizeof(struct t_render_24), __FF7FILE__, 0x55);
	if(lolo.local_1) {//else 0068A0EC
		lolo.local_1->f_04 = szDir;//should to an strdup(szDir) here!!!
		lolo.local_1->dwCount = dwCount;
		lolo.local_1->f_08 = bp18;
		lolo.local_1->f_10 = bp08;
		lolo.local_1->f_14 = bp0c;
		lolo.local_1->f_20 = bp1c;
		lolo.local_1->f_0c = (struct t_render_0c *)mem_calloc(lolo.local_1->dwCount, sizeof(struct t_render_0c), __FF7FILE__, 0x61);
		if(lolo.local_1->f_0c) {//else 0068A0EC
			lolo.local_3 = C_00676578();
			lolo.local_35 = &lolo.local_32;
			lolo.local_34 = bp18;
			lolo.local_33 = lolo.local_1->f_0c;
			for(lolo.i = 0; lolo.i < lolo.local_1->dwCount; lolo.i ++) {
				C_0067455E(lolo.local_35);//rsd:init with blend mode 4?
				lolo.local_35->szDir = szDir;//should to an strdup(szDir) here!!!
				lolo.local_35->f_40 = bp20->sLocator;

				lolo.local_35->dwMtxCount = 0;
				if(lolo.local_34->wFlags & RENDER_FLAG_04)
					lolo.local_35->dwMtxCount = 1;

				if(lolo.local_34->wFlags & RENDER_FLAG_05)
					lolo.local_35->f_10 = 1;//some matrix attribute
				//-- color threshold[tim] --
				if(lolo.local_34->wFlags & RENDER_FLAG_15) {
					lolo.local_35->f_50 |= 1;//tim:color "low" threshold?
					if(lolo.local_34->f_0c)
						lolo.local_35->f_54.bgra = lolo.local_34->f_0c;
					else
						lolo.local_35->f_54 = bp20->f_08;
				}
				//-- --
				lolo.local_37 = lolo.local_3->f_910;
				if(bp20) {
					if(bp20->f_04)
						lolo.local_35->f_18 = bp20->f_04;
					if(bp20->f_00)
						lolo.local_37 = bp20->f_00;
				}
				//-- patch for SW renderer --
				if(lolo.local_3->f_a60 == 1) {
					lolo.local_35->f_58 |= 1;//palette related flag
					lolo.local_35->f_58 |= 2;//palette related flag
				}
				//-- blend mode --
				lolo.local_35->fScaling = (float)lolo.local_34->wScaling;
				C_00674659(lolo.local_34->wFlags & 7, lolo.local_35);//rsd:set blend mode?
				//-- --
				if(lolo.local_34->wFlags & RENDER_FLAG_03)
					lolo.local_35->f_1c.f_00 |= 1;
				//-- light related? --
				if(lolo.local_34->wFlags & RENDER_FLAG_07)
					lolo.local_35->dwRSDFlags |= RSD_25;
				//-- --
				if(lolo.local_34->wFlags & RENDER_FLAG_11) {//else 00689F43
					//-- --
					if(lolo.local_34->wFlags & RENDER_FLAG_13)
						lolo.dwClipped = 1;
					else
						lolo.dwClipped = 0;
					//-- --
					if(lolo.local_34->wFlags & RENDER_FLAG_12) {//else 00689DD9
						//-- 2D? --
						lolo.local_33->f_00 = 2;
						if(lolo.local_34->f_04) {//else 00689DD4
							lolo.local_35->f_2c |= 2;//LH/RH related?
							if(lolo.local_34->wFlags & RENDER_FLAG_10) {//else 00689D5C
								//triangle
								if(lolo.local_34->wFlags & RENDER_FLAG_06)
									lolo.local_33->type_1.f_04 = C_006710AC(lolo.dwClipped, DX_SFX_TYPE_06, lolo.local_35, lolo.local_34->f_04, lolo.local_37);//dx_sfx:alloc/create?
								else
									lolo.local_33->type_1.f_04 = C_006710AC(lolo.dwClipped, DX_SFX_TYPE_04, lolo.local_35, lolo.local_34->f_04, lolo.local_37);//dx_sfx:alloc/create?
							} else {
								//quad
								if(lolo.local_34->wFlags & RENDER_FLAG_06)
									lolo.local_33->type_1.f_04 = C_006710AC(lolo.dwClipped, DX_SFX_TYPE_0E, lolo.local_35, lolo.local_34->f_04, lolo.local_37);//dx_sfx:alloc/create?
								else
									lolo.local_33->type_1.f_04 = C_006710AC(lolo.dwClipped, DX_SFX_TYPE_0C, lolo.local_35, lolo.local_34->f_04, lolo.local_37);//dx_sfx:alloc/create?
							}
						}
					} else {
						//-- 3D? --
						lolo.local_33->f_00 = 1;
						if(lolo.local_34->f_04) {//else 00689EFC
							if(lolo.local_34->wFlags & RENDER_FLAG_10) {//else 00689E84
								//triangle
								if(lolo.local_34->wFlags & RENDER_FLAG_06)
									lolo.local_33->type_1.f_04 = C_006710AC(lolo.dwClipped, DX_SFX_TYPE_07, lolo.local_35, lolo.local_34->f_04, lolo.local_37);//dx_sfx:alloc/create?
								else
									lolo.local_33->type_1.f_04 = C_006710AC(lolo.dwClipped, DX_SFX_TYPE_05, lolo.local_35, lolo.local_34->f_04, lolo.local_37);//dx_sfx:alloc/create?
							} else {
								//quad
								if(lolo.local_34->wFlags & RENDER_FLAG_06)
									lolo.local_33->type_1.f_04 = C_006710AC(lolo.dwClipped, DX_SFX_TYPE_0F, lolo.local_35, lolo.local_34->f_04, lolo.local_37);//dx_sfx:alloc/create?
								else
									lolo.local_33->type_1.f_04 = C_006710AC(lolo.dwClipped, DX_SFX_TYPE_0D, lolo.local_35, lolo.local_34->f_04, lolo.local_37);//dx_sfx:alloc/create?
							}
						}
					}
					//-- --
					if((lolo.local_34->wFlags & RENDER_FLAG_09) && lolo.local_34->f_08)
						lolo.local_33->type_1.f_08 = C_006A2E56(lolo.local_34->f_08, lolo.local_35);//shp:open SPT file?
					//-- --
				} else {
					lolo.local_33->f_00 = 0;
					if(lolo.local_34->f_04)
						lolo.local_33->type_2.f_04 = C_00674A0A(lolo.local_35, lolo.local_34->f_04, lolo.local_3);//rsd:load rsd data(2)?
					//-- --
					if(lolo.local_34->f_08 && (lolo.local_34->wFlags & RENDER_FLAG_08)) {//else 0068A087
						lolo.dwGouraud = 0;
						if(lolo.local_35 && lolo.local_35->szDir)
							C_006901DD(&(lolo.local_35->f_40), lolo.local_35->szDir, lolo.local_90);//direct:set some current path?
						lolo.local_33->type_2.f_08 = C_00670496(1, lolo.dwGouraud, lolo.local_34->f_08, lolo.local_35, lolo.local_3);//dx_sfx:init material/texture?
						if(lolo.local_35 && lolo.local_35->szDir)
							C_006901DD(&(lolo.local_35->f_40), lolo.local_90, 0);//direct:set some current path?
						lolo.local_40 = lolo.local_33->type_2.f_04;
						if(lolo.local_40 && lolo.local_40->f_04)
							lolo.local_40->f_04->f_a0[0] = lolo.local_33->type_2.f_08;
					}
					//-- --
				}
				//-- --
				switch(lolo.local_34->wFlags & 7) {
					case BLEND_MODE_0:
					case BLEND_MODE_1:
					case BLEND_MODE_2:
					case BLEND_MODE_3:
						lolo.local_33->f_00 += 4;
					break;
				}//end switch
				//-- --
				lolo.local_34 ++;
				lolo.local_33 ++;
			}//end for
			lolo.dwError = 0;
		}
	}
	if(lolo.dwError) {
		C_0068983D(lolo.local_1);//render:release "struct t_render_24 *"
		lolo.local_1 = 0;
	}
	D_00DB2C0C = lolo.local_1;

	return lolo.local_1;
}

//render:...
//(NOTE:goes to "struct t_battle_temp_test_1::f_00")
struct t_rsd_0c *C_0068A115(int bp08, struct t_render_24 *bp0c) {
	struct t_rsd_0c *local_1;
	
	local_1 = 0;
	if(bp0c && bp0c->f_0c) {
		local_1 = bp0c->f_0c[bp08].type_2.f_04;
		bp0c->f_18 = bp0c->f_1c;//"reset" counter?
	}

	return local_1;
}

//render:...
//(NOTE:goes to "struct t_battle_temp_hitmark::f_04")
struct t_dx_sfx_e0 *C_0068A155(int bp08, struct t_render_24 *bp0c) {
	struct t_dx_sfx_e0 *local_1;

	local_1 = 0;
	if(bp0c && bp0c->f_0c) {
		local_1 = bp0c->f_0c[bp08].type_1.f_04;
		bp0c->f_18 = bp0c->f_1c;//"reset" counter?
	}

	return local_1;
}

//render:...
//(NOTE:goes to "struct t_battle_temp_hitmark::f_00")
struct t_shp_30 *C_0068A195(int bp08, struct t_render_24 *bp0c) {
	struct t_shp_30 *local_1;
	
	local_1 = 0;
	if(bp0c && bp0c->f_0c) {
		local_1 = bp0c->f_0c[bp08].type_1.f_08;
		bp0c->f_18 = bp0c->f_1c;//"reset" counter?
	}

	return local_1;
}

//[local]render something
int C_0068A1D5(int bp08, int dwPrimitiveType/*bp0c*/, struct t_render_24 *bp10) {
	struct {
		struct t_aa0 *bp_24;
		int dwFlags;//bp_20
		int dwDoRender;//bp_1c
		int dwFrameDiff;//bp_18
		int bp_14;
		int i;//bp_10
		struct t_render_14 *bp_0c;
		int dwResult;//bp_08
		struct t_render_0c *bp_04;
	}lolo;

	lolo.dwResult = 0;
	if(bp10) {
		//-- --
		lolo.dwDoRender = 0;
		lolo.bp_14 = 0;
		lolo.dwFrameDiff = bp10->f_1c - bp10->f_18;
		if(lolo.dwFrameDiff > 5) {
			lolo.bp_14 = 1;
			lolo.dwResult = 2;
		}
		if(lolo.bp_14) {
			switch(bp10->f_10) {
				case 0:
					if(lolo.dwFrameDiff > bp10->f_14 + 5)
						lolo.dwResult = 1;
				break;
			}//end switch
		} else {
			lolo.dwDoRender = 1;
			lolo.dwResult = 3;
		}
		//-- --
		if(lolo.dwDoRender) {//else 0068A52F
			lolo.bp_24 = C_00676578();
			lolo.bp_0c = bp10->f_08;
			lolo.bp_04 = bp10->f_0c;
			for(lolo.i = 0; lolo.i < bp10->dwCount; lolo.i ++) {
				lolo.dwFlags = lolo.bp_0c->wFlags;
				switch(dwPrimitiveType) {
					case 0://solid?[0/1/2]
						switch(lolo.bp_04->f_00) {
							case 0:
								if(lolo.dwFlags & RENDER_FLAG_14) {
									g_drv_setRenderState(G_DRV_STATE_0E, 1, lolo.bp_24);
									C_0068C9CF(lolo.bp_04->type_2.f_04, lolo.bp_24);//dx_rendi:render RSD(through "G_DRV_78")
									g_drv_setRenderState(G_DRV_STATE_0E, 0, lolo.bp_24);
								} else {
									C_0068C9CF(lolo.bp_04->type_2.f_04, lolo.bp_24);//dx_rendi:render RSD(through "G_DRV_78")
								}
							break;
							case 1:
								if(lolo.dwFlags & RENDER_FLAG_14) {
									g_drv_setRenderState(G_DRV_STATE_0E, 1, lolo.bp_24);
									C_00660E6A(lolo.bp_04->type_1.f_04, lolo.bp_24);//G_DRV_80:render "struct t_dx_sfx_e0 *"(through "G_DRV_78")?
									g_drv_setRenderState(G_DRV_STATE_0E, 0, lolo.bp_24);
								} else {
									C_00660E6A(lolo.bp_04->type_1.f_04, lolo.bp_24);//G_DRV_80:render "struct t_dx_sfx_e0 *"(through "G_DRV_78")?
								}
							break;
							case 2:
								if(lolo.dwFlags & RENDER_FLAG_14) {
									g_drv_setRenderState(G_DRV_STATE_0E, 1, lolo.bp_24);
									dx_spr_Render(lolo.bp_04->type_1.f_04, lolo.bp_24);
									g_drv_setRenderState(G_DRV_STATE_0E, 0, lolo.bp_24);
								} else {
									dx_spr_Render(lolo.bp_04->type_1.f_04, lolo.bp_24);
								}
							break;
						}//end switch
					break;
					case 1://semi-transparent?[4/5/6]
						switch(lolo.bp_04->f_00) {
							case 0:
							break;
							case 4:
								if(lolo.dwFlags & RENDER_FLAG_14) {
									g_drv_setRenderState(G_DRV_STATE_0E, 1, lolo.bp_24);
									C_0068C9CF(lolo.bp_04->type_2.f_04, lolo.bp_24);//dx_rendi:render RSD(through "G_DRV_78")
									g_drv_setRenderState(G_DRV_STATE_0E, 0, lolo.bp_24);
								} else {
									C_0068C9CF(lolo.bp_04->type_2.f_04, lolo.bp_24);//dx_rendi:render RSD(through "G_DRV_78")
								}
							break;
							case 5:
								if(lolo.dwFlags & RENDER_FLAG_14) {
									g_drv_setRenderState(G_DRV_STATE_0E, 1, lolo.bp_24);
									C_00660E6A(lolo.bp_04->type_1.f_04, lolo.bp_24);//G_DRV_80:render "struct t_dx_sfx_e0 *"(through "G_DRV_78")?
									g_drv_setRenderState(G_DRV_STATE_0E, 0, lolo.bp_24);
								} else {
									C_00660E6A(lolo.bp_04->type_1.f_04, lolo.bp_24);//G_DRV_80:render "struct t_dx_sfx_e0 *"(through "G_DRV_78")?
								}
							break;
							case 6:
								if(lolo.dwFlags & RENDER_FLAG_14) {
									g_drv_setRenderState(G_DRV_STATE_0E, 1, lolo.bp_24);
									dx_spr_Render(lolo.bp_04->type_1.f_04, lolo.bp_24);
									g_drv_setRenderState(G_DRV_STATE_0E, 0, lolo.bp_24);
								} else {
									dx_spr_Render(lolo.bp_04->type_1.f_04, lolo.bp_24);
								}
							break;
						}//end switch
					break;
				}//end switch
				lolo.bp_04 ++;
				lolo.bp_0c ++;
			}//end for
		}
		//-- --
		if(bp08)
			bp10->f_1c ++;
		//-- --
	}

	return lolo.dwResult;
}

//render:destroy render system list
void C_0068A567(struct t_render_local_2c *bp08) {
	struct {
		int i;//local_2
		struct t_render_24 *local_1;
	}lolo;

	if(bp08) {
		for(lolo.i = 0; lolo.i < bp08->dwCount; lolo.i ++) {
			lolo.local_1 = bp08->f_08[lolo.i];
			C_0068983D(lolo.local_1);//render:release "struct t_render_24 *"
			lolo.local_1 ++;
		}//end for
		C_00670C97(bp08->f_14);
		bp08->f_14 = 0;
		C_0068F7BD(bp08->f_18);//instance:clean
		bp08->f_18 = 0;
		mem_free(bp08->f_10, __FF7FILE__, 0x264);
		mem_free(bp08->f_08, __FF7FILE__, 0x265);
		mem_free(bp08, __FF7FILE__, 0x267);
	}
}

//render:"CREATE RENDER SYSTEM LIST"
struct t_render_local_2c *C_0068A638(int dwCount/*bp08*/, struct t_render_for_combat_2c *bp0c) {
	struct {
		int has_error;
		struct t_render_local_2c *local_1;
	}lolo;

	lolo.local_1 = (struct t_render_local_2c *)mem_calloc(1, sizeof(struct t_render_local_2c), __FF7FILE__, 0x270);
	if(lolo.local_1) {
		lolo.has_error = 0;
		lolo.local_1->dwCount = dwCount;
		lolo.local_1->f_10 = (int *)mem_calloc(dwCount, sizeof(int), __FF7FILE__, 0x276);
		lolo.local_1->f_08 = (struct t_render_24 **)mem_calloc(dwCount, sizeof(struct t_render_24 *), __FF7FILE__, 0x277);
		lolo.local_1->sLocator.f_00 = 0/*READ*/;
		if(lolo.local_1->f_10 == 0)
			lolo.has_error = 1;
		if(lolo.local_1->f_08 == 0)
			lolo.has_error = 1;
		if(bp0c) {//else 0068A76B
			if(bp0c->f_00)
				lolo.local_1->f_14 = C_00670DA4(bp0c->f_04, bp0c->f_08, bp0c->f_0c, bp0c->f_10, C_00676578());//dx_sfx:alloc "struct t_dx_sfx_70 *"
			else
				lolo.has_error = 1;
			if(bp0c->f_14)
				lolo.local_1->f_18 = C_0068F7EA(bp0c->f_18);//instance:init
			else
				lolo.has_error = 1;
			lolo.local_1->sLocator = bp0c->sLocator;
		}
		if(lolo.has_error) {
			C_0068A567(lolo.local_1);//render:destroy render system list
			lolo.local_1 = 0;
		}
	}

	return lolo.local_1;
}

struct t_render_24 *C_0068A78B(struct t_render_24 *bp08, struct t_render_local_2c *bp0c) {
	struct t_render_24 *local_1;

	local_1 = bp08;
	if(bp08 && bp0c) {
		if(bp0c->f_00 < bp0c->dwCount) {//else 0068A802
			int local_2;
			if(bp0c->f_0c > 0) {
				bp0c->f_0c --;
				local_2 = bp0c->f_10[bp0c->f_0c];
			} else {
				local_2 = bp0c->f_00;
			}
			bp0c->f_08[local_2] = bp08;
			bp0c->f_00 ++;
		} else {
			C_0068983D(bp08);//render:release "struct t_render_24 *"
			local_1 = 0;
		}
	}
	return local_1;
}

//[local]remove/release element from "RENDER SYSTEM LIST"
void C_0068A81C(int bp08, struct t_render_24 *bp0c, struct t_render_local_2c *bp10) {
	if(bp10) {
		C_0068983D(bp0c);//render:release "struct t_render_24 *"
		bp10->f_08[bp08] = 0;
		bp10->f_10[bp10->f_0c] = bp08;
		bp10->f_0c ++;
		bp10->f_00 --;
	}
}

//render:reset something?
void C_0068A871(struct t_render_local_2c *bp08) {
	if(bp08) {
		C_00670F4F(bp08->f_14);//dx_sfx:reset heaps
		C_0068F839(bp08->f_18);//instance:reset
	}
}

//render:render "RENDER SYSTEM LIST"
void C_0068A89A(int bp08, int dwPrimitiveType/*bp0c*/, struct t_render_local_2c *bp10) {
	struct {
		int i;//local_5
		int local_4;
		int local_3;
		struct t_render_24 *local_2;
		int dwResult;//local_1
	}lolo;

	if(bp10) {
		lolo.local_4 = 0;
		lolo.local_3 = bp10->f_00;
		for(lolo.i = 0; lolo.i < bp10->dwCount; lolo.i ++) {
			lolo.local_2 = bp10->f_08[lolo.i];
			if(lolo.local_2) {//else 0068A935
				lolo.dwResult = C_0068A1D5(bp08, dwPrimitiveType, lolo.local_2);//[local]render something
				switch(lolo.dwResult) {
					case 0: break;
					case 1: C_0068A81C(lolo.i, lolo.local_2, bp10); break;//[local]remove/release element from "RENDER SYSTEM LIST"
				}//end switch
				lolo.local_4 ++;
			}
			if(lolo.local_4 >= lolo.local_3)
				break;
			lolo.local_2 ++;
		}//end for
	}
}

//render:reset render list?
void C_0068A951(int bp08, struct t_render_local_2c *bp0c) {
	struct {
		int i;//local_2
		struct t_render_24 *local_1;
	}lolo;

	if(bp0c) {
		for(lolo.i = 0; lolo.i < bp0c->dwCount; lolo.i ++) {
			lolo.local_1 = bp0c->f_08[lolo.i];
			if(lolo.local_1 && lolo.local_1->f_10 == bp08)
				C_0068A81C(lolo.i, lolo.local_1, bp0c);//[local]remove/release element from "RENDER SYSTEM LIST"
			lolo.local_1 ++;
		}//end for
	}
}

//[local]
void C_0068A9BD(struct t_render_local_1c *bp08) {
	if(bp08) {
		C_006600F2(sizeof(struct t_render_local_1c), bp08);//mem:ZeroMem
		bp08->f_08.bgra = 0xff242424;
	}
}

//render:...
void C_0068A9E0(struct t_render_forcombat_0c *bp08) {
	C_006600F2(sizeof(struct t_render_forcombat_0c), bp08);//mem:ZeroMem
	bp08->f_00 = 0;//allow release?
	bp08->f_04 = 1500;//max frames without rendering
}

//render:...[for battle]
void C_0068AA06(int dwCount/*bp08*/, struct t_render_14 *bp0c, struct t_render_forcombat_0c *bp10, struct t_render_24 **bp14, struct t_render_local_2c *bp18) {
	struct {
		struct t_render_local_1c local_9;
		struct t_render_24 *local_2;
		struct t_render_local_1c *local_1;
	}lolo;

	if(*bp14 == 0 && bp18) {
		lolo.local_1 = &lolo.local_9;
		C_0068A9BD(lolo.local_1);
		lolo.local_1->f_00 = bp18->f_14;
		lolo.local_1->f_04 = bp18->f_18;
		lolo.local_1->sLocator = bp18->sLocator;
		lolo.local_2 = C_00689978(bp10->f_00, bp10->f_04, bp10->f_08, dwCount, bp0c, bp14, lolo.local_1);//[local]create "struct t_render_24 *"
		*bp14 = C_0068A78B(lolo.local_2, bp18);
	}
}
