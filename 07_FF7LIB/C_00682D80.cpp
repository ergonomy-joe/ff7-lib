/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//used by SWIRL/BATTLE

#include "../ff7.h"

//buffer capture related:init/reset?
void C_00682D80(struct t_swirl_118 *bp08) {
	C_006600F2(sizeof(struct t_swirl_118), bp08);//mem:ZeroMem
	C_00695945(&(bp08->f_014));//plytopd:reset struct
	bp08->f_108 = 1;
}

//[local]
struct t_dx_sfx_e0 *C_00682DB2(struct t_swirl_118 *bp08, struct t_aa0 *bp0c) {
	struct {
		int local_70;//bp_118
		struct t_ComplexBlendInfo local_69;//bp_114
		struct t_ComplexBlendInfo *local_52;//bp_d0
		struct t_dx_sfx_e0 *bp_cc;
		struct t_dx_sfx_b8 sCaptureInfo;//bp_c8
		struct fBGRA local_4;
	}lolo;

	lolo.bp_cc = 0;
	if(bp08) {
		//-- render something before capture? --
		if(bp08->f_000 != 0) {//else 0068305A
			g_drv_viewport(0, 0, bp0c->dwDisplayWidth, bp0c->dwDisplayHeight, bp0c);
			lolo.local_4.r = 0;
			lolo.local_4.g = 0;
			lolo.local_4.b = 0;
			lolo.local_4.a = 1.0f;
			g_drv_clearColor(&lolo.local_4, bp0c);
			g_drv_clear(1, 1, 1, bp0c);
			psx_SetGeomOffset_0(bp08->f_0ec, bp08->f_0f0);
			bp0c->f_860 = bp08->f_104;
			if(bp08->f_0f4 == 0 && bp08->f_0f8 == 0 && bp08->f_0fc == 0 && bp08->f_100 == 0)
				g_drv_viewport(bp08->f_0dc, bp08->f_0e0, bp08->f_0e4, bp08->f_0e8, bp0c);
			else
				g_drv_viewport(bp08->f_0f4, bp08->f_0f8, bp08->f_0fc, bp08->f_100, bp0c);
			C_006656A4(bp0c);//dx_3d2d:reset[sort related]?
			C_00666DDD(bp0c);//reset "transparent heap"
			if(g_drv_beginScene(0, bp0c)) {
				//-- --
				switch(bp08->f_000) {
					case 0: break;//!!!already tested as not null above
					case 1://render stage model
						C_00674A86(&(bp08->f_088), bp08->f_004, bp0c);//rsd:SetMatrix to "struct t_rsd_0c"
						C_0068C9CF(bp08->f_004, bp0c);//dx_rendi:render RSD(through "G_DRV_78")
					break;
					case 2://render chara model[used by odin2]
						lolo.local_52 = &lolo.local_69;
						C_0068CF75(0xf, lolo.local_52);//init/reset object struct t_ComplexBlendInfo *
						C_00684F73(lolo.local_52, bp08->f_010);//anm: apply complex blend to skeleton?
						C_0067CBF1(&(bp08->f_088), bp0c);//dx_mat:set "struct t_aa0::f_2fc"
						lolo.local_70 = bp08->f_010->f_04;
						bp08->f_010->f_04 = 1;
						C_006840DA(bp08->f_008, bp08->f_00c, &(bp08->f_014), bp08->f_010, bp0c);//anm:...
						bp08->f_010->f_04 = lolo.local_70;
					break;
				}//end switch
				//-- --
				C_00660E95(1, bp0c);//G_DRV_84:change_layer?
				C_00666DF4(bp0c);//render "transparent heap"
				//-- --
				g_drv_endScene(bp0c);
			}
		}
		//-- actual capture? --
		C_00674402(&lolo.sCaptureInfo);//dx_sfx:reset "struct t_dx_sfx_b8"?
		lolo.sCaptureInfo.f_00 = bp08->f_108;
		lolo.sCaptureInfo.f_04 = bp08->f_0dc;
		lolo.sCaptureInfo.f_08 = bp08->f_0e0;
		lolo.sCaptureInfo.f_0c = bp08->f_0e4;
		if(C_00690240(lolo.sCaptureInfo.f_0c)) {//plytopd:is power of 2?
			;//
		} else {
			lolo.sCaptureInfo.f_0c = C_00690270(lolo.sCaptureInfo.f_0c);//plytopd:next power of 2?
		}
		lolo.sCaptureInfo.f_10 = bp08->f_0e8;
		if(C_00690240(lolo.sCaptureInfo.f_10)) {//plytopd:is power of 2?
			;//
		} else {
			lolo.sCaptureInfo.f_10 = C_00690270(lolo.sCaptureInfo.f_10);//plytopd:next power of 2?
		}
		lolo.sCaptureInfo.f_14 = bp08->f_10c;
		lolo.sCaptureInfo.f_18 = bp08->f_110;
		lolo.sCaptureInfo.f_1c = bp08->f_0c8;
		lolo.bp_cc = C_00674418(bp08->f_0cc, bp08->dwBlendMode, 1, &lolo.sCaptureInfo, bp08->f_0d4, bp08->f_0d8);//dx_sfx:capture framebuffer content?
	}

	return lolo.bp_cc;
}

//buffer capture related:release?
void C_0068317E(struct t_swirl_124 *bp08) {
	if(bp08) {
		bp08->dwState = 0;
		C_00670FD3(bp08->f_08);//dx_sfx:release "struct t_dx_sfx_e0 *"
		bp08->f_08 = 0;
	}
}

//buffer capture related:release n?
void C_006831AB(int dwCount/*bp08*/, struct t_swirl_124 *bp0c) {
	struct {
		int i;//local_2
		struct t_swirl_124 *local_1;
	}lolo;
	
	lolo.local_1 = bp0c;
	for(lolo.i = 0; lolo.i < dwCount; lolo.i ++) {
		C_0068317E(lolo.local_1);//buffer capture related:release?
		lolo.local_1 ++;
	}//end for
}

//buffer capture related:allocate?
struct t_swirl_124 *C_006831EF(int dwCount/*bp08*/, struct t_swirl_124 *bp0c) {
	struct {
		int i;//local_3
		struct t_swirl_124 *local_2;
		struct t_swirl_124 *local_1;
	}lolo;

	lolo.local_2 = 0;
	lolo.local_1 = bp0c;
	for(lolo.i = 0; lolo.i < dwCount; lolo.i ++) {
		if(lolo.local_1->dwState == 0) {
			lolo.local_2 = lolo.local_1;
			C_006600F2(sizeof(struct t_swirl_124), lolo.local_2);//mem:ZeroMem
			lolo.local_2->dwState = 1;
			lolo.local_2->dwIndex = lolo.i;
			break;
		}
		lolo.local_1 ++;
	}//end for

	return lolo.local_2;
}

//buffer capture related:perform capture?
void C_00683263(int dwCount/*bp08*/, struct t_swirl_124 *bp0c) {
	struct {
		int i;//local_4
		struct t_swirl_118 *local_3;
		struct t_swirl_124 *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	lolo.local_2 = bp0c;
	for(lolo.i = 0; lolo.i < dwCount; lolo.i ++) {
		switch(lolo.local_2->dwState) {
			case 0: break;
			case 1:
				lolo.local_3 = &(lolo.local_2->f_0c);
				lolo.local_2->f_08 = C_00682DB2(lolo.local_3, lolo.local_1);//[local]
				if(lolo.local_2->f_08)
					lolo.local_2->dwState = 2;
				else
					C_0068317E(lolo.local_2);//buffer capture related:release?
			break;
			case 3:
				C_0068317E(lolo.local_2);//buffer capture related:release?
			break;
		}//end switch
		lolo.local_2 ++;
	}//end for
}

//buffer capture related:render n?
void C_00683311(int dwSolid/*bp08*/, int dwCount/*bp0c*/, struct t_swirl_124 *bp10) {
	struct {
		int i;//local_4
		int dwDoRender;//local_3
		struct t_swirl_124 *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	lolo.local_2 = bp10;
	for(lolo.i = 0; lolo.i < dwCount; lolo.i ++) {
		switch(lolo.local_2->dwState) {
			case 0: break;
			case 2:
			case 3:
				if(lolo.local_2->f_0c.dwBlendMode == BLEND_MODE_4) {
					if(dwSolid)
						lolo.dwDoRender = 0;
					else
						lolo.dwDoRender = 1;
				} else {
					if(dwSolid)
						lolo.dwDoRender = 1;
					else
						lolo.dwDoRender = 0;
				}
				if(lolo.dwDoRender)
					dx_spr_Render(lolo.local_2->f_08, lolo.local_1);
			break;
		}//end switch
		lolo.local_2 ++;
	}//end for
}
