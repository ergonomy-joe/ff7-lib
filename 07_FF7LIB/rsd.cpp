/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\polygon\\rsd.cpp"

#include "../ff7.h"
////////////////////////////////////////
int D_0090CF38 = 1;//flag:use PSX resources
int D_0090CF3C = RSD_05;

//00D8F670:""
//00D8F674:""
////////////////////////////////////////
//rsd:get "use PSX resources" flag
int C_00674530() {
	return D_0090CF38;
}

//rsd:set "use PSX resources" flag
void C_0067453A(int bp08) {
	D_0090CF38 = bp08;
}

//rsd:get "RSD" flags
int C_00674547() {
	return D_0090CF3C;
}

//rsd:set "RSD" flags
void C_00674551(int dwRSDFlags/*bp08*/) {
	D_0090CF3C = dwRSDFlags;
}

//rsd:init with blend mode 4?
void C_0067455E(struct t_rsd_74 *bp08) {
	if(bp08) {
		C_006600F2(sizeof(struct t_rsd_74), bp08);//mem:ZeroMem
		bp08->dwRSDFlags = C_00674547();//rsd:get "RSD" flags
		bp08->dwActive = 1;
		bp08->dwUsePSXResources = C_00674530();//rsd:get "use PSX resources" flag
		bp08->f_0c = 1;
		bp08->f_10 = 2;//some matrix attribute
		bp08->dwMtxCount = 0;
		bp08->f_1c.dwBlendMode = BLEND_MODE_4;

		bp08->f_34 = 0;
		bp08->fScaling = 1.0f;
		bp08->f_40.f_00 = 0/*READ*/;
		bp08->f_3c = 1;
	}
}

//rsd:init with blend mode?
void C_006745E6(int dwBlendMode/*bp08*/, struct t_rsd_74 *bp0c) {
	if(bp0c) {
		C_006600F2(sizeof(struct t_rsd_74), bp0c);//mem:ZeroMem
		//
		bp0c->dwActive = 1;
		bp0c->dwUsePSXResources = C_00674530();//rsd:get "use PSX resources" flag
		bp0c->f_0c = 1;
		//
		bp0c->dwMtxCount = 1;
		bp0c->f_1c.dwBlendMode = dwBlendMode;
		bp0c->f_1c.f_00 = 1;
		bp0c->f_34 = 0;
		bp0c->fScaling = 1.0f;
		//
		bp0c->f_3c = 1;
	}
}

//rsd:set blend mode?
//(dwBlendMode:0,1,2,3,4,6?)
void C_00674659(int dwBlendMode/*bp08*/, struct t_rsd_74 *bp0c) {
	if(bp0c)
		bp0c->f_1c.dwBlendMode = dwBlendMode;
}

//rsd:release some object
void C_0067466D(struct t_rsd_0c *bp08, struct t_aa0 *bp0c) {
	if(bp08) {
		C_0067C6A6(bp08->f_00);//dx_mat:destroy "struct tMatrixInfo *"
		if(bp08->f_04) {
			C_006A21DF(bp08->f_04, bp0c);//dx_rend:remove element
			C_0069FCD7(bp08->f_04);//dx_rend:release "struct tPolygonInfo"?
		}
		C_00693FB5(bp08->f_08);//plytopd:clean object
		mem_free(bp08, __FF7FILE__, 0x71);
	}
}

//rsd:...
void C_006746D3(struct t_rsd_0c **bp08, struct t_aa0 *bp0c) {
	if(bp08 && *bp08) {
		C_0067466D(*bp08, bp0c);//rsd:release some object
		*bp08 = 0;
	}
}

//rsd:load rsd data?
struct t_rsd_0c *C_00674701(struct t_plytopd_RSD *bp08, struct t_rsd_74 *bp0c, const char *szFile/*bp10*/, struct t_aa0 *bp14) {
	struct {
		LPD3DMATRIX local_113;
		struct tMatrixInfo *local_112;
		struct tRenderState *local_111;
		const char *local_110;
		const char *local_109;
		char local_108[200];
		char local_58[200];
		struct t_rsd_0c *local_8;
		struct t_rsd_08 *local_7;
		int dwActive;//local_6
		int dwUnreadFlag;//local_5
		struct t_plytopd_RSD *local_4;
		int dwMtxCount;//local_3
		float fScaling;//local_2
		struct tPolygonInfo *local_1;
	}lolo;

	lolo.dwActive = 1;
	lolo.dwUnreadFlag = C_00674530();//rsd:get "use PSX resources" flag
	lolo.fScaling = 1.0f;
	lolo.dwMtxCount = 1;
	lolo.local_7 = 0;
	if(bp0c) {
		lolo.dwActive = bp0c->dwActive;
		lolo.dwUnreadFlag = bp0c->dwUsePSXResources;
		lolo.fScaling = bp0c->fScaling;
		lolo.dwMtxCount = bp0c->dwMtxCount;
		lolo.local_7 = &(bp0c->f_1c);
		if(bp0c->szDir)
			C_006901DD(&(bp0c->f_40), bp0c->szDir, lolo.local_58);//direct:set some current path?
	}
	lolo.local_1 = 0;
	lolo.local_8 = (struct t_rsd_0c *)mem_calloc(1, sizeof(struct t_rsd_0c), __FF7FILE__, 0xa2);
	if(lolo.local_8) {//006749DC
		if(bp08) {
			lolo.local_4 = bp08;
			//goto 0067488A
		} else {
			lolo.local_4 = C_00694156(&(bp0c->f_40), szFile);//plytopd:parse "RSD" file?
			if(lolo.local_4) {//else 0067488A
				if(C_00694942(bp0c, lolo.fScaling, lolo.local_4)) {//plytopd:load TIM & PLY
					;//goto 0067488A
				} else {
					C_00693FB5(lolo.local_4);//plytopd:clean object
					lolo.local_4 = 0;
					lolo.local_109 = "";//00D8F670
					lolo.local_110 = "";//00D8F674
					if(bp0c->szDir) {
						lolo.local_109 = "\\";//D_0090CF78;
						lolo.local_110 = bp0c->szDir;
					}
					sprintf(lolo.local_108, "ERROR: COULD NOT LOAD RSD DATA %s%s%s\n", lolo.local_110, lolo.local_109, szFile);
					dx_dbg_puts(lolo.local_108);
					C_006746D3(&lolo.local_8, bp14);//rsd:...
				}
			}
		}
//0067488A
		if(lolo.local_4) {//else 006749DC
			lolo.local_8->f_08 = lolo.local_4;
			if(lolo.local_4) {//else 006749DC
				lolo.local_112 = 0;
				lolo.local_111 = 0;
				if(bp0c->f_0c) {//else 0067490F
					lolo.local_112 = C_0067C77C(lolo.dwMtxCount);//dx_mat:create "struct tMatrixInfo *"
					if(lolo.local_112) {//else 0067490F
						lolo.local_113 = dx_mat_D3DMATRIX_alloc();
						if(lolo.local_113)//else 0067490F
							C_00660BE3(0/*world?*/, lolo.local_113, lolo.local_112, bp14);//G_DRV_48:SetMatrix
					}
				}
//0067490F
				lolo.local_8->f_00 = lolo.local_112;
				if(lolo.local_4->f_1c > 0) {//else 006749DC
					C_00696C96(lolo.local_4->f_20[0]);//plytopd:init blend modes?
					C_006937CD(lolo.local_7, lolo.local_4->f_20[0], bp14);//plytopd:init blend modes(2)?
					C_0069385D(bp0c, lolo.local_4->dw_NTEX, lolo.local_4->f_18, lolo.local_4->f_20[0], bp14);//plytopd:texture related?
					lolo.local_1 = C_006607A3(lolo.local_112, lolo.local_111, lolo.local_4->f_20[0], bp0c, bp14);//G_DRV_40/44:PolyAllocMemory/PolyLoad
					if(lolo.local_1) {//else 006749DC
						lolo.local_8->f_04 = lolo.local_1;
						C_006A21B5(lolo.local_8->f_04, bp14);//dx_rend:add element?
						lolo.local_1->dwActive = lolo.dwActive;
						if(lolo.dwMtxCount > 0)//else 006749DC
							lolo.local_1->f_14.dwActive = 1;
					}
				}
			}
		}
	}
//006749DC
	if(bp0c && bp0c->szDir)
		C_006901DD(&(bp0c->f_40), lolo.local_58, 0);//direct:set some current path?

	return lolo.local_8;
}

//rsd:load rsd data(2)?
struct t_rsd_0c *C_00674A0A(struct t_rsd_74 *bp08, const char *szFile/*bp0c*/, struct t_aa0 *bp10) {
	return C_00674701(0, bp08, szFile, bp10);//rsd:load rsd data?
}

//[local]polygon set active?
void C_00674A25(int dwActive/*bp08*/, struct t_rsd_0c *bp0c) {
	if(bp0c && bp0c->f_04)
		bp0c->f_04->dwActive = dwActive;
}

//[local]refresh some matrix?[unused stuff]
void C_00674A44(struct t_rsd_0c *bp08, struct t_aa0 *bp0c) {
	struct tMatrixInfo *local_1;

	if(bp08) {
		local_1 = bp08->f_00;//->f_00;
		if(local_1) {
			if(local_1->dwHasStack) {
				;
			} else {
				C_00660BE3(0/*world?*/, bp0c->f_2fc, local_1, bp0c);//G_DRV_48:SetMatrix
			}
		}
	}
}

//rsd:SetMatrix to "struct t_rsd_0c"
void C_00674A86(LPD3DMATRIX bp08, struct t_rsd_0c *bp0c, struct t_aa0 *bp10) {
	struct tMatrixInfo *local_1;

	if(bp0c) {
		local_1 = bp0c->f_00;
		if(local_1)
			C_00660BE3(0/*world?*/, bp08, local_1, bp10);//G_DRV_48:SetMatrix
	}
}

void __00674AB8(int dwSomeValue/*bp08*/, int dwIndex/*bp0c*/, LPD3DMATRIX bp10, struct t_rsd_0c *bp14) {
	if(bp14)
		C_0067CA3E(dwSomeValue, dwIndex, bp10, bp14->f_00);
}

//rsd: calls "polygon/vertex buffer:set bgra"[for condor]
void C_00674ADD(unsigned dwBGRA/*bp08*/, struct t_rsd_0c *bp0c) {
	C_0068E4E3(dwBGRA, bp0c->f_04);//polygon/vertex buffer:set bgra
}

//rsd: calls "polygon/vertex buffer:apply restore color"[for condor]
void C_00674AF5(struct t_rsd_0c *bp08) {
	C_0068E735(bp08->f_04);//polygon/vertex buffer:apply restore color
}

////////////////////////////////////////
//
////////////////////////////////////////

//rsd:create "struct tInfoListOfRSD"[for condor]
struct tInfoListOfRSD *C_00674B09(struct tInfoListOfRSD *bp08) {
	if(bp08)
		C_006600F2(sizeof(struct tInfoListOfRSD), bp08);//mem:ZeroMem
	else
		bp08 = (struct tInfoListOfRSD *)mem_calloc(1, sizeof(struct tInfoListOfRSD), __FF7FILE__, 0x179);
	if(bp08)
		bp08->f_00 = 1;

	return bp08;
}

//rsd:clean "struct tListOfRSD"
void C_00674B4F(struct tListOfRSD *bp08, struct t_aa0 *bp0c) {
	int i;

	if(bp08) {
		if(bp08->f_04) {
			for(i = 0; i < bp08->dwRSDCount; i ++)
				C_0067466D(bp08->f_04[i], bp0c);//rsd:release some object
			mem_free(bp08->f_04, __FF7FILE__, 0x192);
		}
		mem_free(bp08, __FF7FILE__, 0x195);
	}
}

//rsd:allocate "struct tListOfRSD *"
struct tListOfRSD *C_00674BCC(int dwRSDCount/*bp08*/, struct t_aa0 *bp0c) {
	struct tListOfRSD *local_1;
	
	local_1 = (struct tListOfRSD *)mem_calloc(1, sizeof(struct tListOfRSD), __FF7FILE__, 0x19d);
	if(local_1) {
		local_1->f_04 = (struct t_rsd_0c **)mem_calloc(dwRSDCount, sizeof(struct t_rsd_0c *), __FF7FILE__, 0x1a0);
		if(local_1->f_04) {
			local_1->dwRSDCount = dwRSDCount;
		} else {
			C_00674B4F(local_1, bp0c);//rsd:clean "struct tListOfRSD"
			local_1 = 0;
		}
	}

	return local_1;
}

//rsd:load "struct tListOfRSD"[for condor]
struct tListOfRSD *C_00674C3E(struct tInfoListOfRSD *bp08, struct t_rsd_74 *bp0c, struct t_aa0 *bp10) {
	struct {
		char *drive;//local_62
		char *dir;//local_61
		char *new_path;//local_60
		char *ext;//local_59
		const char *path;//local_58
		char *fname;//local_57
		struct t_rsd_0c *local_56;
		int dwRSDCount;//local_55
		struct t_direct_FileList *local_54;
		char local_53[200];
		int i;//local_3
		const char **pPathArray;//local_2
		struct tListOfRSD *local_1;
	}lolo;

	lolo.local_1 = 0;
	if(bp08) {
		//-- set new path --
		if(bp0c && bp0c->szDir)
			C_006901DD(&(bp0c->f_40), bp0c->szDir, lolo.local_53);//direct:set some current path?
		//-- --
		lolo.dwRSDCount = 0;
		lolo.pPathArray = 0;
		if(bp08->f_00) {
			lolo.local_54 = C_0068FBDC(0/*current dir*/, "*.RSD");//direct:get folder content?
			if(lolo.local_54) {
				lolo.dwRSDCount = lolo.local_54->dwCount;
				lolo.pPathArray = (const char **)C_0068FE97(lolo.local_54);//direct:get file list content
			}
		} else {
			lolo.dwRSDCount = bp08->dwRSDCount;
			lolo.pPathArray = bp08->f_0c;
		}
		//-- backup path --
		if(bp0c && bp0c->szDir)
			C_006901DD(&(bp0c->f_40), lolo.local_53, 0);//direct:set some current path?
		//-- --
		if(lolo.dwRSDCount > 0) {//else 00674F89
			lolo.local_1 = C_00674BCC(lolo.dwRSDCount, bp10);//rsd:allocate "struct tListOfRSD *"
			if(lolo.local_1) {//else 00674F89
				for(lolo.i = 0; lolo.i < lolo.dwRSDCount; lolo.i ++) {
					if(bp08->f_04) {//else 00674F49
						lolo.new_path = (char *)mem_malloc(_MAX_PATH, __FF7FILE__, 0x1ea);
						lolo.drive = (char *)mem_malloc(_MAX_DRIVE, __FF7FILE__, 0x1eb);
						lolo.dir = (char *)mem_malloc(_MAX_DIR, __FF7FILE__, 0x1ec);
						lolo.fname = (char *)mem_malloc(_MAX_FNAME, __FF7FILE__, 0x1ed);
						lolo.ext = (char *)mem_malloc(_MAX_EXT, __FF7FILE__, 0x1ee);
						lolo.path = lolo.pPathArray[lolo.i];
						_splitpath(lolo.path, lolo.drive, lolo.dir, lolo.fname, lolo.ext);
						_makepath(lolo.new_path, 0, 0, lolo.fname, lolo.ext);
						C_006901DD(&(bp0c->f_40), lolo.dir, lolo.local_53);//direct:set some current path?
						//-- --
						lolo.local_56 = C_00674A0A(bp0c, lolo.new_path, bp10);//rsd:load rsd data(2)?
						if(lolo.local_56)
							lolo.local_1->f_04[lolo.i] = lolo.local_56;
						//-- --
						C_006901DD(&(bp0c->f_40), lolo.local_53, 0);//direct:set some current path?
						mem_free(lolo.new_path, __FF7FILE__, 0x207);
						mem_free(lolo.drive, __FF7FILE__, 0x208);
						mem_free(lolo.dir, __FF7FILE__, 0x209);
						mem_free(lolo.fname, __FF7FILE__, 0x20a);
						mem_free(lolo.ext, __FF7FILE__, 0x20b);
						//goto 00674F84
					} else {
						lolo.local_56 = C_00674A0A(bp0c, lolo.pPathArray[lolo.i], bp10);//rsd:load rsd data(2)?
						if(lolo.local_56)
							lolo.local_1->f_04[lolo.i] = lolo.local_56;
					}
				}//end for
			}
		}
//00674F89
		if(bp08->f_00) {
			C_0068F9AA(lolo.local_54);//direct:release "struct t_direct_FileList"
			mem_free(lolo.pPathArray, __FF7FILE__, 0x21d);
		}
	}

	return lolo.local_1;
}

void __00674FBD(int dwActive/*bp08*/, struct tListOfRSD *bp0c) {
	struct {
		int i;//local_2
		struct t_rsd_0c *local_1;
	}lolo;

	if(bp0c) {
		for(lolo.i = 0; lolo.i < bp0c->dwRSDCount; lolo.i ++) {
			lolo.local_1 = bp0c->f_04[lolo.i];
			C_00674A25(dwActive, lolo.local_1);//[local]polygon set active?
		}
	}
}

void __0067500A(struct tListOfRSD *bp08, struct t_aa0 *bp0c) {
	int i;

	if(bp08) {
		for(i = 0; i < bp08->dwRSDCount; i ++)
			C_00674A44(bp08->f_04[i], bp0c);//[local]refresh some matrix?
	}
}

//rsd:set matrix to "struct tListOfRSD"[for condor]
void C_0067504F(LPD3DMATRIX bp08, struct tListOfRSD *bp0c, struct t_aa0 *bp10) {
	int i;

	if(bp0c) {
		for(i = 0; i < bp0c->dwRSDCount; i ++)
			C_00674A86(bp08, bp0c->f_04[i], bp10);//rsd:SetMatrix to "struct t_rsd_0c"
	}
}

//rsd:{re}set state related(sw only)[called by unused]
void C_00675098(int bp08, void (*bp0c)(int, struct tPolygonInfo *), struct tListOfRSD *bp10) {
	int i;

	if(bp10) {
		for(i = 0; i < bp10->dwRSDCount; i ++)
			bp0c(bp08, bp10->f_04[i]->f_04);
	}
}
