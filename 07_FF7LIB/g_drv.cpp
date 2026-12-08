/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\g_drv.cpp"

#include "../ff7.h"

//G_DRV_08:
/*00660540*/int g_drv_lockSurface(int bp08) {
	struct {
		struct t_f0 *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	lolo.local_2 = C_00666BBE(lolo.local_1);

	return lolo.local_2->f_08(bp08);
}

//G_DRV_0C:
/*0066056E*/int g_drv_unlockSurface(int bp08) {
	struct {
		struct t_f0 *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	lolo.local_2 = C_00666BBE(lolo.local_1);

	return lolo.local_2->f_0c(bp08);
}

//G_DRV_10:
/*0066059C*/void g_drv_flip(struct t_aa0 *bp08) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp08);
	if(bp08->f_a48)
		local_1->f_10(bp08);
}

//g_drv:get some screen ratio?
float C_006605CC(struct t_aa0 *bp08) {
	float fScreenAspect;

	fScreenAspect = 1.0f;
	if(bp08->dwView_width > 0)
		fScreenAspect = bp08->dwView_height / ((float)bp08->dwView_width);
	else if(bp08->dwDisplayWidth > 0)
		fScreenAspect = bp08->dwDisplayHeight / ((float)bp08->dwDisplayWidth);

	return fScreenAspect;
}

//G_DRV_18:
/*00660626*/void g_drv_clearAll(struct t_aa0 *bp08) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp08);
	local_1->f_18(bp08);
}

//G_DRV_14:
/*0066064A*/void g_drv_clear(int bp08, int bp0c, int bp10, struct t_aa0 *bp14) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp14);
	local_1->f_14(bp08, bp0c, bp10, bp14);
}

//G_DRV_1C:
/*0066067A*/void g_drv_viewport(int dwX/*bp08*/, int dwY/*bp0c*/, int dwWidth/*bp10*/, int dwHeight/*bp14*/, struct t_aa0 *bp18) {
	struct t_f0 *local_1;

	bp18->dwView_x0 = dwX;
	bp18->dwView_y0 = dwY;
	bp18->dwView_width = dwWidth;
	bp18->dwView_height = dwHeight;
	bp18->dwView_x1 = dwX + dwWidth - 1;
	bp18->dwView_y1 = dwY + dwHeight - 1;
	local_1 = C_00666BBE(bp18);
	local_1->f_1c(dwX, dwY, dwWidth, dwHeight, bp18);
	C_0067CCDE(bp18->fFOV, bp18->fNear, bp18->fFar, bp18->f_9a8, bp18->f_9ac, (float)bp18->dwView_width, (float)bp18->dwView_height, bp18);//dx_mat:projection matrix related?
}

//G_DRV_20:
/*0066075C*/void g_drv_clearColor(struct fBGRA *bp08, struct t_aa0 *bp0c) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp0c);
	local_1->f_28 = *bp08;
	local_1->f_20(bp08, bp0c);
}

//G_DRV_40/44:PolyAllocMemory/PolyLoad
struct tPolygonInfo *C_006607A3(struct tMatrixInfo *bp08, struct tRenderState *bp0c, struct tPolygonData *bp10, struct t_rsd_74 *bp14, struct t_aa0 *bp18) {
	struct {
		struct t_g_drv_GroupInfo *local_9;
		struct tPolygonData *local_8;
		struct t_g_drv_LockedVertexBuffer *local_7;
		struct t_g_drv_GroupInfo *local_6;
		struct t_f0 *local_5;
		int i;//local_4
		int local_3;
		int dwNoError;//local_2
		struct tPolygonInfo *local_1;
	} lolo;

	lolo.local_3 = 0;
	lolo.dwNoError = 0;
	lolo.local_1 = C_0069FEB5();//dx_rend:allocate "struct tPolygonInfo"?
	if(lolo.local_1) {//else 00660BC3
		lolo.local_5 = C_00666BBE(bp18);
		lolo.local_1->f_30 = bp10;
		lolo.local_1->dwSWRenderFlags = bp14->f_70;
		//-- "instance" related --
		C_0068F7A0(&(lolo.local_1->f_14));//instance:reset(2)
		lolo.local_1->f_14.f_14 = bp18->f_300;
		if(bp14->f_18)
			lolo.local_1->f_14.f_14 = bp14->f_18;
		lolo.local_1->f_14.f_08 = bp14->f_10;
		//-- "groups"/# primitives --
		if(bp0c == 0 && bp10 && bp10->dwGroupCount > 0) {//else 0066085B
			lolo.local_1->dwGroupCount = bp10->dwGroupCount;
			lolo.local_6 = bp10->pGroupInfo;
		} else {
			lolo.local_1->dwGroupCount = 1;
			lolo.local_6 = 0;
		}
		//--  --
		if(bp0c == 0 && bp10 && bp10->f_30 > 0) {
			lolo.local_1->f_34 = bp10->f_68;
		} else {
			lolo.local_1->f_34 = bp0c;
		}
		//-- --
		lolo.local_1->f_40 = bp08;
		//-- --
		if((bp14->f_1c.f_00 & 1) || (bp14->dwRSDFlags & RSD_25)) {//else 006608F3
			lolo.local_1->f_5c = (struct t_g_drv_LockedVertexBuffer *)mem_calloc(lolo.local_1->dwGroupCount, sizeof(struct t_g_drv_LockedVertexBuffer), __FF7FILE__, 0xb2);
			if(lolo.local_1->f_5c)
				lolo.local_1->f_44 = bp14->f_30;
		}
		//-- --
		lolo.local_1->f_3c = (struct tRenderState **)mem_calloc(lolo.local_1->dwGroupCount, sizeof(struct tRenderState *), __FF7FILE__, 0xba);
		//-- --
		if(lolo.local_5->f_40(lolo.local_1)) {//PolyAllocMemory//else 00660BC3
			lolo.local_3 = 0;
			bp0c = lolo.local_1->f_34;
			for(lolo.i = 0; lolo.i < lolo.local_1->dwGroupCount; lolo.i ++) {
				//-- --
				if(bp0c) {//else 006609EA
					if(bp14->f_1c.dwBlendMode == BLEND_MODE_4) {
						;//
					} else {
						C_00694C80(1, bp14->f_1c.dwBlendMode, bp0c);//plytopd:init blend mode?
					}
					if(bp0c->f_08 & BIT(G_DRV_STATE_0F)) {
						if(bp18->f_98c) {
							;//
						} else {
							bp0c->f_08 &= ~BIT(G_DRV_STATE_0F);
						}
					}
					if(bp14->dwRSDFlags & RSD_28)
						bp0c->dwUse_3D2D = 1;
					if(bp14->dwRSDFlags & RSD_29) {
						bp0c->f_4c = 1;
						lolo.local_3 = 1;
					}
				}
				//-- --
				if(lolo.local_1->f_5c) {//else 00660B0A
					lolo.local_7 = &(lolo.local_1->f_5c[lolo.i]);
					lolo.local_8 = lolo.local_1->f_30;
					if(lolo.local_8) {//else 00660A80
						if(lolo.local_8->dwGroupCount > 1) {//else 00660A68
							lolo.local_9 = &(lolo.local_8->pGroupInfo[lolo.i]);
							lolo.local_7->f_14 = &(lolo.local_8->pVertex[lolo.local_9->f_0c]);
							if(lolo.local_8->f_74)
								lolo.local_7->f_10 = &(lolo.local_8->f_74[lolo.local_9->f_0c]);
						} else {
							lolo.local_7->f_14 = lolo.local_8->pVertex;
							lolo.local_7->f_10 = lolo.local_8->f_74;
						}
					}
					if(lolo.local_6)
						lolo.local_7->dwVertexCount = lolo.local_6->f_10;
					else if(bp10)
						lolo.local_7->dwVertexCount = bp10->dwVertexCount;
					//-- texture related --
					if(lolo.local_6 && bp10 && lolo.local_6->f_30) {
						lolo.local_7->f_20 = bp0c->f_14;
						lolo.local_7->f_1c = &(bp10->f_4c[lolo.local_6->f_2c]);
					}
					//-- lighting related --
					if((bp14->dwRSDFlags & RSD_25) && lolo.local_1->f_5c)
						lolo.local_7->f_18 = C_0069C41F(lolo.local_6, bp10);//light:create "struct t_light_18_bis"
					//-- --
				}
				//-- --
				if((bp14->dwRSDFlags & RSD_27) && bp0c)
					bp0c->dwD3DShadeMode = D3DSHADE_GOURAUD;
				//-- --
				if(bp10) {//else 00660B6C
					if(lolo.local_5->f_44(lolo.i, bp08, bp0c, lolo.local_6, bp10, lolo.local_1, bp18)) {//PolyLoad
						lolo.dwNoError = 1;
					} else {
						lolo.dwNoError = 0;
						break;
					}
				} else {
					lolo.dwNoError = 1;
				}
				//-- --
				if(lolo.local_6)
					lolo.local_6 ++;
				if(bp0c)
					bp0c ++;
			}//end for
			//-- --
			if(lolo.local_3 && bp10)
				lolo.local_1->f_58 = (struct t_dx_3d2d_14 *)mem_calloc(bp10->dwVertexCount, sizeof(struct t_dx_3d2d_14), __FF7FILE__, 0x15a);
			//-- --
		}
	}
//00660BC3
	if(!lolo.dwNoError) {
		C_0069FCD7(lolo.local_1);//dx_rend:release "struct tPolygonInfo"?
		lolo.local_1 = 0;
	}

	return lolo.local_1;
}

//G_DRV_48:SetMatrix
void C_00660BE3(int bp08, LPD3DMATRIX bp0c, struct tMatrixInfo *bp10, struct t_aa0 *bp14) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp14);
	local_1->f_48(bp08, bp0c, bp10, bp14);
}

//G_DRV_EC:"render polygons in list struct t_aa0::f_2e8"?
void __00660C13(struct t_aa0 *bp08) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp08);
	local_1->f_ec(bp08);
}

//G_DRV_64:
/*00660C3A*/void g_drv_setRenderState(int bp08, int bp0c, struct t_aa0 *bp10) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp10);
	local_1->f_64(bp08, bp0c, bp10);
}

//G_DRV_6C(0):SetRenderState[b] "flat"
void __00660C66(struct t_aa0 *bp08) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp08);
	local_1->f_6c(bp08->f_944->f_dc, bp08);
}

//G_DRV_6C(1):SetRenderState[b] "gouraud"
void C_00660C9A(struct t_aa0 *bp08) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp08);
	local_1->f_6c(bp08->f_944->f_e0, bp08);
}

//G_DRV_6C(2):SetRenderState[b]
void C_00660CCE(struct tRenderState *bp08, struct t_aa0 *bp0c) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp0c);
	local_1->f_6c(bp08, bp0c);
}

//G_DRV_70:SetRenderState[c]
void C_00660CF6(struct tRenderState *bp08, struct t_aa0 *bp0c) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp0c);
	local_1->f_70(bp08, bp0c);
}

//G_DRV_74:SetBlendMode
void C_00660D1E(int dwBlendMode/*bp08*/, struct t_aa0 *bp0c) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp0c);
	local_1->f_74(dwBlendMode, bp0c);
}

//G_DRV_68:SetRenderState
void C_00660D46(struct tRenderState *bp08, struct t_aa0 *bp0c) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp0c);
	local_1->f_68(bp08, bp0c);
}

//G_DRV_78:render "struct tPolygonInfo *"?
void C_00660D6E(struct tPolygonInfo *bp08, struct t_aa0 *bp0c) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp0c);
	local_1->f_78(bp08, bp0c);
}

//G_DRV_7C:RenderTransparent
void C_00660D96(struct tTransparentHeap *bp08, struct t_aa0 *bp0c) {
	struct {
		struct t_ComplexBlendInfo *local_4;
		struct tTransparentElement *local_3;
		struct tPolygonInfo *local_2;
		struct t_f0 *local_1;
	} lolo;

	lolo.local_1 = C_00666BBE(bp0c);
	if(bp08) {
		lolo.local_3 = bp08->pHead;
		while(lolo.local_3) {
			lolo.local_2 = lolo.local_3->f_08;
			//-- some special fx? --
			if(lolo.local_2->f_94) {//else 00660E48
				lolo.local_4 = &(lolo.local_3->f_5c);
				switch(lolo.local_4->f_00[1]) {
					case 0: break;
					case 1:
						if(lolo.local_3->f_10)
							lolo.local_4->f_0c(&(lolo.local_3->f_14));//set transform matrix?
						if(lolo.local_3->f_54)
							lolo.local_4->f_0c(lolo.local_3->f_58);//set transform matrix?
					break;
				}//end switch
				C_0068D2B8(lolo.local_3->dwGroupIndex, lolo.local_2, lolo.local_4);//vertex buffer:complex blend?
			}
			//-- actual rendering --
			lolo.local_1->f_7c(lolo.local_3, bp0c);
			//-- next element --
			lolo.local_3 = lolo.local_3->pNext;
		}
	}
}

//G_DRV_80:render "struct t_dx_sfx_e0 *"(through "G_DRV_78")?
void C_00660E6A(struct t_dx_sfx_e0 *bp08, struct t_aa0 *bp0c) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp0c);
	local_1->f_80(bp08, bp0c);
}

//G_DRV_84:change_layer?
void C_00660E95(int dwLayer/*bp08*/, struct t_aa0 *bp0c) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp0c);
	local_1->f_84(dwLayer, bp0c);
}

//G_DRV_88:
/*00660EC0*/int g_drv_beginScene(int dwLayer/*bp08*/, struct t_aa0 *bp0c) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp0c);

	return local_1->f_88(dwLayer, bp0c);
}

//G_DRV_8C:
/*00660EEB*/void g_drv_endScene(struct t_aa0 *bp08) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp08);
	local_1->f_8c(bp08);
}

//G_DRV_58:PaletteSetData
int C_00660F12(int src_start/*bp08*/, int num/*bp0c*/, tBGRA *pSrc/*bp10*/, int dst_start/*bp14*/, struct tPalette *bp18, struct tTextureObj *bp1c) {
	struct {
		struct t_f0 *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	lolo.local_2 = C_00666BBE(lolo.local_1);

	return lolo.local_2->f_58(src_start, num, pSrc, dst_start, bp18, bp1c);
}

//G_DRV_54:TextureSetPalette
int C_00660F54(int palette_index/*bp08*/, struct tTextureObj *bp0c) {
	struct {
		struct t_f0 *local_5;
		int local_4;
		struct t_aa0 *local_3;
		struct tPalette *local_2;
		int start;//local_1
	} lolo;

	lolo.local_3 = C_00676578();
	lolo.local_5 = C_00666BBE(lolo.local_3);
	lolo.local_4 = 0;
	lolo.local_2 = bp0c->f_8c;
	if(lolo.local_2) {
		lolo.start = palette_index * lolo.local_2->f_10;
		lolo.local_4 = lolo.local_5->f_54(0, lolo.local_2->f_10, lolo.start, lolo.local_2, bp0c);
	}

	return lolo.local_4;
}

//G_DRV_60:PolyApplyLight
void C_00660FBF(struct tPolygonInfo *bp08, struct t_light_5ac *bp0c) {
	struct {
		struct t_f0 *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	lolo.local_2 = C_00666BBE(lolo.local_1);
	lolo.local_2->f_60(bp08, bp0c);
}
