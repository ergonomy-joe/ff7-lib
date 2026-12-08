/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\dx_rendi.cpp"

#include "../ff7.h"

//Render States managed by this driver
//== 0x25F77D
#define FLAGS_25F77D \
	BIT(G_DRV_STATE_00)|\
	BIT(G_DRV_STATE_02)|\
	BIT(G_DRV_STATE_03)|\
	BIT(G_DRV_STATE_04)|\
	BIT(G_DRV_STATE_05)|\
	BIT(G_DRV_STATE_06)|\
	BIT(G_DRV_STATE_08)|\
	BIT(G_DRV_STATE_09)|\
	BIT(G_DRV_STATE_0A)|\
	BIT(G_DRV_STATE_0C)|\
	BIT(G_DRV_STATE_0D)|\
	BIT(G_DRV_STATE_0E)|\
	BIT(G_DRV_STATE_0F)|\
	BIT(G_DRV_STATE_10)|\
	BIT(G_DRV_STATE_12)|\
	BIT(G_DRV_STATE_15)
////////////////////////////////////////
extern int D_00DB2D18;
////////////////////////////////////////
D3DMATRIX D_00910798 = {
	1.0f, 0.0f, 0.0f, 0.0f, 
	0.0f, 1.0f, 0.0f, 0.0f, 
	0.0f, 0.0f, 1.0f, 0.0f, 
	0.0f, 0.0f, 0.0f, 1.0f
};
////////////////////////////////////////
//dx_rendi:clean?
void C_0068AAC0(struct t_dx_rendi_e4 *bp08, struct t_aa0 *_p0c) {
	struct {
		struct tPolygonInfo *local_2;
		int i;//local_1
	}lolo;

	if(bp08) {
		for(lolo.i = 0; lolo.i < 0x16; lolo.i ++) {
			//-- for state on --
			lolo.local_2 = bp08->f_2c[lolo.i];
			if(lolo.local_2) {
				C_0067A1B6(lolo.local_2->f_34);//dx_mat:release "struct tRenderState"
				C_0069FCD7(lolo.local_2);//dx_rend:release "struct tPolygonInfo"?
			}
			//-- for state off --
			lolo.local_2 = bp08->f_84[lolo.i];
			if(lolo.local_2) {
				C_0067A1B6(lolo.local_2->f_34);//dx_mat:release "struct tRenderState"
				C_0069FCD7(lolo.local_2);//dx_rend:release "struct tPolygonInfo"?
			}
			//-- --
		}//end for
		C_0067A1B6(bp08->f_dc);//dx_mat:release "struct tRenderState"
		C_0067A1B6(bp08->f_e0);//dx_mat:release "struct tRenderState"
		mem_free(bp08, __FF7FILE__, 0x2d);
	}
}

//dx_rendi:init?
struct t_dx_rendi_e4 *C_0068AB84(struct t_aa0 *bp08) {
	struct {
		struct t_rsd_74 *local_67;
		struct t_rsd_74 local_66;
		struct tRenderState *pStateOn;//local_37
		struct t_rsd_74 local_36;
		struct tPolygonInfo *pPolyInfoOff;//local_7
		struct tRenderState *pStateOff;//local_6
		struct tPolygonInfo *pPolyInfoOn;//local_5
		int i;//local_4
		int dwMask;//local_3
		int dwCurBit;//local_2
		struct t_dx_rendi_e4 *local_1;
	} lolo;

	lolo.dwMask = FLAGS_25F77D;
	lolo.local_1 = (struct t_dx_rendi_e4 *)mem_calloc(1, sizeof(struct t_dx_rendi_e4), __FF7FILE__, 0x3a);
	if(lolo.local_1) {
		C_0067455E(&lolo.local_36);//rsd:init with blend mode 4?
		lolo.pPolyInfoOn = 0;
		lolo.pPolyInfoOff = 0;
		lolo.dwCurBit = 1;
		for(lolo.i = 0; lolo.i < 0x16; lolo.i ++) {
			if(lolo.dwCurBit & lolo.dwMask) {
				lolo.pStateOn = C_0067A1D4();//dx_mat:alloc/init "struct tRenderState"
				lolo.pStateOff = C_0067A1D4();//dx_mat:alloc/init "struct tRenderState"
				lolo.pStateOn->f_08 = lolo.dwCurBit;
				lolo.pStateOn->f_0c = lolo.dwCurBit;
				lolo.pStateOff->f_08 = 0;
				lolo.pStateOff->f_0c = lolo.dwCurBit;
				lolo.pPolyInfoOn = C_006607A3(0, lolo.pStateOn, 0, &lolo.local_36, bp08);//G_DRV_40/44:PolyAllocMemory/PolyLoad
				lolo.pPolyInfoOff = C_006607A3(0, lolo.pStateOff, 0, &lolo.local_36, bp08);//G_DRV_40/44:PolyAllocMemory/PolyLoad
				lolo.local_1->f_2c[lolo.i] = lolo.pPolyInfoOn;
				lolo.local_1->f_84[lolo.i] = lolo.pPolyInfoOff;
			}
			lolo.dwCurBit <<= 1;
		}//end for
		lolo.local_67 = &lolo.local_66;
		C_0067455E(lolo.local_67);//rsd:init with blend mode 4?
		lolo.local_1->f_dc = C_00670350(0, lolo.local_67, bp08);//dx_sfx:create renderstate
		lolo.local_1->f_e0 = C_00670350(1, lolo.local_67, bp08);//dx_sfx:create renderstate
	}

	return lolo.local_1;
}

int __0068AD0A() {
	int local_1;

	local_1 = 0;

	return local_1;
}

void C_0068C978(struct tPolygonInfo *, struct t_aa0 *);//[local]calls GRAPHIC_0_78{D3D2|D3D}

//GRAPHIC_0_64:setRenderState
void C_0068AD1C(int bp08, int bp0c, struct t_aa0 *bp10) {
	struct {
		struct t_dx_rendi_e4 *bp_18;
		struct tPolygonInfo *bp_14;
		int dwValue;//bp_10
		LPDIRECT3DDEVICE2 lpD3DDevice2;//bp_0c
		int bp_08;
		int bp_04;
	}lolo;

	lolo.bp_04 = BIT(bp08);
	//bug:there should be parenthesis around "FLAGS_25F77D"
	if(lolo.bp_04 & FLAGS_25F77D) {//else 0068B12B
		lolo.lpD3DDevice2 = bp10->lpD3DDevice2;
		if(lolo.lpD3DDevice2) {//else 0068B0E4
			//-- Direct 3D2 --
			switch(bp08) {
				case G_DRV_STATE_00://WIREFRAME
					if(bp0c)
						lolo.dwValue = D3DFILL_WIREFRAME;//2
					else
						lolo.dwValue = D3DFILL_SOLID;//3
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_FILLMODE, lolo.dwValue);
				break;
				case G_DRV_STATE_02://LINEARFILTER
					if(bp0c) {
						if(bp10) {
							if(bp10->f_988)
								//sw[emulation]
								lolo.dwValue = D3DFILTER_NEAREST;//1
							else
								//hw
								lolo.dwValue = D3DFILTER_LINEAR;
						} else {
							lolo.dwValue = D3DFILTER_NEAREST;//1
						}
					} else {
						lolo.dwValue = D3DFILTER_NEAREST;//1
					}
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_TEXTUREMAG, lolo.dwValue);
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_TEXTUREMIN, lolo.dwValue);
				break;
				case G_DRV_STATE_03://PERSPECTIVE
					if(bp0c)
						lolo.bp_08 = 1;
					else
						lolo.bp_08 = 0;
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_TEXTUREPERSPECTIVE, lolo.bp_08);
				break;
				case G_DRV_STATE_05://WRAPU
					if(bp0c)
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_WRAPU, 1);
					else
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_WRAPU, 0);
				break;
				case G_DRV_STATE_06://WRAPV
					if(bp0c)
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_WRAPV, 1);
					else
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_WRAPV, 0);
				break;
				case G_DRV_STATE_08://COLORKEY
					if(bp0c)
						lolo.bp_08 = 1;
					else
						lolo.bp_08 = 0;
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, lolo.bp_08);
				break;
				case G_DRV_STATE_09://DITHER
					if(bp0c)
						lolo.bp_08 = 1;
					else
						lolo.bp_08 = 0;
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_DITHERENABLE, lolo.bp_08);
				break;
				case G_DRV_STATE_0A://ALPHABLEND
					if(bp0c) {
						lolo.bp_08 = 1;
					} else {
						lolo.bp_08 = 0;
						lolo.dwValue = D3DBLEND_ONE;
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_SRCBLEND, lolo.dwValue);
						lolo.dwValue = D3DBLEND_ZERO;
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_DESTBLEND, lolo.dwValue);
					}
					if(bp10->f_94c)
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, lolo.bp_08);
					else
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, lolo.bp_08);
				break;
				case G_DRV_STATE_0C://ANTIALIAS
					if(bp0c)
						lolo.bp_08 = 1;
					else
						lolo.bp_08 = 0;
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ANTIALIAS, lolo.bp_08);
				break;
				case G_DRV_STATE_0D://CULLFACE
					if(bp0c)
						lolo.dwValue = D3DCULL_CW;
					else
						lolo.dwValue = D3DCULL_CCW;
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_CULLMODE, lolo.dwValue);
				break;
				case G_DRV_STATE_0E://NOCULL
					if(bp0c) {
						lolo.dwValue = D3DCULL_NONE;
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_CULLMODE, lolo.dwValue);
					} else {
						lolo.dwValue = D3DCULL_CCW;
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_CULLMODE, lolo.dwValue);
					}
				break;
				case G_DRV_STATE_0F://DEPTHTEST
					if(bp0c)
						lolo.bp_08 = 1;
					else
						lolo.bp_08 = 0;
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ZENABLE, lolo.bp_08);
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);//4
				break;
				case G_DRV_STATE_10://DEPTHMASK
					if(bp0c)
						lolo.bp_08 = 1;
					else
						lolo.bp_08 = 0;
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, lolo.bp_08);
				break;
				case G_DRV_STATE_12://SPECULAR
					if(bp0c)
						lolo.bp_08 = 1;
					else
						lolo.bp_08 = 0;
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_SPECULARENABLE, lolo.bp_08);
				break;
				case G_DRV_STATE_15://TEXTUREADDRESS
					if(bp0c)
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_TEXTUREADDRESS, D3DTADDRESS_WRAP);//1
					else
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_TEXTUREADDRESS, D3DTADDRESS_CLAMP);//3
				break;
			}//end switch
		} else {
			//-- Direct 3D --
			lolo.bp_18 = bp10->f_944;
			if(lolo.bp_18) {
				if(bp0c)
					lolo.bp_14 = lolo.bp_18->f_2c[bp08];
				else
					lolo.bp_14 = lolo.bp_18->f_84[bp08];
				C_0068C978(lolo.bp_14, bp10);//[local]calls GRAPHIC_0_78{D3D2|D3D}
			}
		}
	}
}

//GRAPHIC_0_6C:SetRenderState[b]
void C_0068B187(struct tRenderState *bp08, struct t_aa0 *bp0c) {
	if(bp0c->dwUseD3D2)
		C_00660D46(bp08, bp0c);//G_DRV_68:SetRenderState
}

//GRAPHIC_0_70:SetRenderState[c]
void C_0068B1A8(struct tRenderState *bp08, struct t_aa0 *bp0c) {
	struct {
		HRESULT hResult;//local_2
		struct tTextureObj *local_1;
	}lolo;

	if(bp0c->dwUseD3D2) {
		//-- try restore surface ? --
		if(bp08 && (lolo.local_1 = bp08->f_14) && lolo.local_1->f_08) {
			if((lolo.hResult = lolo.local_1->f_08->IsLost()) == DDERR_SURFACELOST) {//else 0068B225
				if((bp08->f_14 = C_006888B2(lolo.local_1)) == 0) {//dx_graph:restore/reload texture[called after DDERR_SURFACELOST]?
					;//
				} else {
					C_00660D46(bp08, bp0c);//G_DRV_68:SetRenderState
				}
			} else {
				C_00660D46(bp08, bp0c);//G_DRV_68:SetRenderState
			}
		}
		//-- --
	}
}

//dx_rendi:change palette?
void C_0068B239(int dwPaletteIndex/*bp08*/, struct tRenderState *bp0c) {
	struct {
		int dwTextureIndex;//local_11
		int dwNewPaletteIndex_2;//local_10
		struct t_f0 *local_9;
		int dwNewPaletteIndex_1;//local_8
		struct tTexHeader *local_7;
		struct t_f0 *local_6;
		int dwNewPaletteIndex_0;//local_5
		int local_4;
		struct tTextureObj *local_3;
		struct t_aa0 *local_2;
		struct tPalette *local_1;
	}lolo;

	if(bp0c) {
		lolo.local_2 = C_00676578();
		lolo.local_3 = bp0c->f_14;
		if(lolo.local_3) {
			lolo.local_1 = lolo.local_3->f_8c;
			if(lolo.local_1) {//else 0068B39B
				//-- palette --
				if(lolo.local_3->dwCurrentPaletteIndex != dwPaletteIndex) {//else 0068B311
					lolo.local_3->dwCurrentPaletteIndex = dwPaletteIndex;
					lolo.local_6 = C_00666BBE(lolo.local_2);
					lolo.dwNewPaletteIndex_0 = dwPaletteIndex;
					if(lolo.dwNewPaletteIndex_0 >= lolo.local_1->dwPaletteCount) {
						lolo.dwNewPaletteIndex_0 = 0;
						lolo.local_3->dwCurrentPaletteIndex = lolo.dwNewPaletteIndex_0;
					}
					//-- nvidia fix --
					if(lolo.local_2->f_a90)
						lolo.local_3->f_84->dwCurrentPaletteIndex = lolo.dwNewPaletteIndex_0;
					//-- --
					lolo.local_4 = lolo.local_1->f_10;
					lolo.local_6->f_54(lolo.dwNewPaletteIndex_0 * lolo.local_4, lolo.local_4, 0, lolo.local_1, lolo.local_3);//PaletteChanged
				}
				if(lolo.local_3->dwCurrentPaletteIndex >= 0) {//else 0068B396
					if(lolo.local_1->f_1c) {//else 0068B365
						if(lolo.local_1->f_20[lolo.local_3->dwCurrentPaletteIndex] & 1)
							g_drv_setRenderState(G_DRV_STATE_08, 1, lolo.local_2);
						else
							g_drv_setRenderState(G_DRV_STATE_08, 0, lolo.local_2);
						//goto 0068B396
					} else {
						if(lolo.local_3->f_84->f_08)
							g_drv_setRenderState(G_DRV_STATE_08, 1, lolo.local_2);
						else
							g_drv_setRenderState(G_DRV_STATE_08, 0, lolo.local_2);
					}
				}
//0068B396 goto 0068B4C3
			} else {
				//-- no palette --
				if(lolo.local_3->dwCurrentPaletteIndex != dwPaletteIndex) {
					lolo.local_3->dwCurrentPaletteIndex = dwPaletteIndex;
					lolo.local_7 = lolo.local_3->f_84;
					lolo.local_9 = C_00666BBE(lolo.local_2);
					lolo.dwNewPaletteIndex_1 = dwPaletteIndex;
					if(lolo.dwNewPaletteIndex_1 >= lolo.local_7->dwPaletteCount) {
						lolo.dwNewPaletteIndex_1 = 0;
						lolo.local_3->dwCurrentPaletteIndex = lolo.dwNewPaletteIndex_1;
					}
					lolo.local_9->f_54(0, 0, 0, lolo.local_1, lolo.local_3);//PaletteChanged
				}
				//-- commented out --
				if(0) {
					if(lolo.local_2->dwUseD3D2) {
						lolo.local_3->dwCurrentPaletteIndex = dwPaletteIndex;
						lolo.dwNewPaletteIndex_2 = dwPaletteIndex;
						if(lolo.dwNewPaletteIndex_2 >= lolo.local_1->dwPaletteCount) {
							lolo.dwNewPaletteIndex_2 = 0;
							lolo.local_3->dwCurrentPaletteIndex = lolo.dwNewPaletteIndex_2;
						}
						if(bp0c->f_50) {
							lolo.dwTextureIndex = 0;
							lolo.dwTextureIndex = lolo.local_3->f_98[lolo.dwNewPaletteIndex_2];
							if(lolo.local_2->dwUseD3D2) {
								if(lolo.local_2->lpD3DDevice2)
									lolo.local_2->lpD3DDevice2->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, lolo.dwTextureIndex);
							} else {
								if(bp0c->f_58)
									*bp0c->f_58 = lolo.dwTextureIndex;
							}
						}
					}
				}
				//-- --
			}
		}
	}
}

//dx_rendi:destroy global 5 "struct tRenderState" objects?
void C_0068B4C7(struct t_aa0 *bp08) {
	struct {
		int i;//local_2
		struct tRenderState *local_1;
	}lolo;

	for(lolo.i = 0; lolo.i < 5; lolo.i ++) {
		lolo.local_1 = bp08->f_820[lolo.i];
		C_0067A1B6(lolo.local_1);//dx_mat:release "struct tRenderState"
		bp08->f_820[lolo.i] = 0;
	}//end for
}

//dx_rendi:create global 5 "struct tRenderState" objects?
void C_0068B518(struct t_aa0 *bp08) {
	struct {
		int i;//local_2
		struct tRenderState *local_1;
	}lolo;

	for(lolo.i = 0; lolo.i < 5; lolo.i ++) {
		lolo.local_1 = C_0067A1D4();//dx_mat:alloc/init "struct tRenderState"
		if(lolo.local_1) {
			lolo.local_1->f_0c = 0;
			lolo.local_1->f_08 = 0;
			C_00694C80(1, lolo.i, lolo.local_1);//plytopd:init blend mode?
			if(lolo.i == BLEND_MODE_4) {
				lolo.local_1->f_0c |= BIT(G_DRV_STATE_0A);
				lolo.local_1->f_08 &= ~BIT(G_DRV_STATE_0A);
			}
			bp08->f_820[lolo.i] = lolo.local_1;
		}
	}//end for
}


//GRAPHIC_0_74:SetBlendMode
void C_0068B5A4(int dwBlendMode/*bp08*/, struct t_aa0 *bp0c) {
	struct tRenderState *local_1;

	if(bp0c->dwUseD3D2) {
		if(dwBlendMode < 5) {
			local_1 = bp0c->f_820[dwBlendMode];
			C_00660D46(local_1, bp0c);//G_DRV_68:SetRenderState
		}
	}
}

//GRAPHIC_0_78 for Direct3D?
void C_0068B5DE(struct tPolygonInfo *bp08, struct t_aa0 *bp0c) {
	struct {
		int dwFlags_4;//local_24
		LPD3DMATRIX local_23;
		struct tTransparentElement *local_22;
		int dwFlags_3;//local_21
		LPD3DMATRIX local_20;
		int dwFlags_1;//local_19
		LPD3DMATRIX local_18;
		struct tTransparentElement *local_17;
		struct t_instance_90 *local_16;
		int local_15;
		struct tTextureObj *local_14;
		int dwIsTransparent;//local_13
		int dwRenderNow;//local_12
		struct t_g_drv_GroupInfo *local_11;
		int i;//local_10
		struct t_instance_18 *local_9;
		int dwIsSync;//local_8
		struct tRenderState *pRenderState;//local_7
		int dwIsActive;//local_6
		struct tMatrixInfo *local_5;
		//
		LPDIRECT3DVIEWPORT lpD3DViewport;//local_4
		LPDIRECT3DEXECUTEBUFFER local_3;
		LPDIRECT3DDEVICE lpD3DDevice;//local_2
		int local_1;
	}lolo;

	lolo.local_1 = 0;
	lolo.lpD3DDevice = bp0c->lpD3DDevice;
	lolo.lpD3DViewport = bp0c->lpD3DViewport;
	if(lolo.lpD3DDevice && lolo.lpD3DViewport && bp08 && bp08->dwActive) {
		lolo.local_5 = bp08->f_40;
		lolo.local_9 = &(bp08->f_14);
		//-- is sync? --
		lolo.dwIsActive = 0;
		if(lolo.local_9->dwActive) {//==was allocated with C_0068F860?
			lolo.dwIsActive = 1;
			if(lolo.local_9->f_14->dwFrameCounter == lolo.local_9->dwFrameCounter)
				lolo.dwIsSync = 1;
			else
				lolo.dwIsSync = 0;
		}
		//-- global renderState --
		//
		//
			lolo.pRenderState = bp08->f_34;
		//-- --
		lolo.local_11 = 0;
		if(bp08->f_30)
			lolo.local_11 = bp08->f_30->pGroupInfo;
		//-- --
		for(lolo.i = 0; lolo.i < bp08->dwGroupCount; lolo.i ++) {
			lolo.dwIsTransparent = 0;
			//-- --
			//
			//
			//-- --
			//
			//
			//
			//
			//-- check if transparent --
			if(lolo.pRenderState) {
				switch(bp0c->f_928) {//"layer"
					case 0:
						lolo.dwRenderNow = !(lolo.pRenderState->f_08 & (BIT(G_DRV_STATE_0A)|BIT(G_DRV_STATE_04)));
						//
							//
							//
							lolo.dwIsTransparent = !lolo.dwRenderNow;
						//
						lolo.dwRenderNow = 1;
					break;
					case 1: lolo.dwRenderNow = 1; break;
					case 3: lolo.dwRenderNow = 1; break;
					default:
						lolo.dwRenderNow = 0;
				}//end switch
			} else {
				lolo.dwRenderNow = 1;
			}
			//-- --
			if(lolo.dwRenderNow) {//else 0068BBBA
				//-- check some surface is not lost --
				//-- try restore surface ? --
				if(lolo.pRenderState && (lolo.local_14 = lolo.pRenderState->f_14) && lolo.local_14->f_08) {//else 0068B79B
					if((lolo.local_15 = lolo.local_14->f_08->IsLost()) == DDERR_SURFACELOST) {//else 0068B79B
						if((lolo.pRenderState->f_14 = C_006888B2(lolo.local_14)) == 0)//dx_graph:restore/reload texture[called after DDERR_SURFACELOST]?
							return;
					}
				}
				//-- --
				//
				//
				//
				//
				//
				//-- --
				//
				//
				//
				//
				//
				//
				//-- --
				if(lolo.dwIsActive) {//else 0068BACE
					//****************************
					//*** lolo.dwIsActive true ***
					//****************************
					if(lolo.dwIsSync && (lolo.local_16 = lolo.local_9->f_10)) {//else 0068BAC9
						switch(lolo.local_16->f_04) {
							case 0://[unused]?
								do {
									if(lolo.dwIsTransparent) {//else 0068B8D7
										if(lolo.local_17 = C_006A2865(bp0c->f_938)) {//dx_rend:"transparent" heap alloc//else 0068B8D2
											lolo.local_17->dwGroupIndex = lolo.i;
											lolo.local_17->f_08 = bp08;
											lolo.local_17->f_0c = lolo.pRenderState;
											//
											//
											//-- --
											switch(lolo.local_9->f_08) {
												case 0://2D?
													lolo.local_17->f_10 = 0;
													lolo.local_17->f_54 = 0;
												break;
												case 1://3D?
													lolo.local_17->f_10 = 0;
													lolo.local_17->f_54 = 1;
													lolo.local_17->f_58 = &lolo.local_16->f_0c;
												break;
												case 2:
													lolo.local_17->f_10 = 1;
													fast_MatrixMultiplicationRotTrans(&(lolo.local_16->f_0c), bp0c->f_2fc, &(lolo.local_17->f_14));
													C_0067BC5B(&(lolo.local_17->f_14));//dx_mat:last column to {0,0,0,1}
													lolo.local_17->f_54 = 0;
												break;
												default:
													lolo.local_17->f_10 = 0;
													lolo.local_17->f_54 = 0;
											}//end switch
										}
//0068B8D2	goto 0068B9B1
									} else {
										switch(lolo.local_9->f_08) {
											case 0: lolo.local_18 = 0; break;//2D?
											case 1: lolo.local_18 = &(lolo.local_16->f_0c); break;//3D?
											case 2:
												fast_MatrixMultiplicationRotTrans(&(lolo.local_16->f_0c), bp0c->f_2fc, &D_00910798);
												lolo.local_18 = &D_00910798;
											break;
											default:
												lolo.local_18 = 0;
										}//end switch
										//-- --
										if(lolo.local_18 && lolo.local_5)
											C_00660BE3(0/*world?*/, lolo.local_18, lolo.local_5, bp0c);//G_DRV_48:SetMatrix
										//
										//
										//-- --
										if(lolo.local_3 = bp08->f_4c[lolo.i]) {//else 0068B9B1
											if(bp08->dwClipped)
												lolo.dwFlags_1 = D3DEXECUTE_CLIPPED;//1
											else
												lolo.dwFlags_1 = D3DEXECUTE_UNCLIPPED;//2
											dx_dbg_Try(lolo.lpD3DDevice->Execute(lolo.local_3, lolo.lpD3DViewport, lolo.dwFlags_1), __FF7FILE__, 0x3db);
										}
									}//if(lolo.dwIsTransparent) ...
									lolo.local_16 = lolo.local_16->pNext;
								} while(lolo.local_16);
							break;
							//case 1://render special meshes[combat]?
							//not implemented?
							//break;
							case 2://render special triangles/quads(dx_sfx)?
								do {
									C_00671742(0, lolo.pRenderState, lolo.local_16->f_08);//dx_sfx:convert to vertices?
									switch(lolo.local_9->f_08) {
										case 0: lolo.local_20 = 0; break;//2D?
										case 1: lolo.local_20 = &(lolo.local_16->f_0c); break;//3D?
										case 2:
											fast_MatrixMultiplicationRotTrans(&(lolo.local_16->f_0c), bp0c->f_2fc, &D_00910798);
											lolo.local_20 = &D_00910798;
										break;
										default:
											lolo.local_20 = 0;
									}//end switch
									//-- --
									if(lolo.local_20 && lolo.local_5)
										C_00660BE3(0/*world?*/, lolo.local_20, lolo.local_5, bp0c);//G_DRV_48:SetMatrix
									//
									//
									//-- --
									if(lolo.local_3 = bp08->f_4c[lolo.i]) {
										if(bp08->dwClipped)
											lolo.dwFlags_3 = D3DEXECUTE_CLIPPED;//1
										else
											lolo.dwFlags_3 = D3DEXECUTE_UNCLIPPED;//2
										dx_dbg_Try(lolo.lpD3DDevice->Execute(lolo.local_3, lolo.lpD3DViewport, lolo.dwFlags_3), __FF7FILE__, 0x436);
									}
									lolo.local_16 = lolo.local_16->pNext;
								} while(lolo.local_16);
							break;
						}//end switch
					}//if(lolo.dwIsSync && ...) ...
//0068BAC9	goto 0068BBBA
				} else {
					//*****************************
					//*** lolo.dwIsActive false ***
					//*****************************
					if(lolo.dwIsTransparent) {//else 0068BB61
						if(lolo.local_22 = C_006A2865(bp0c->f_938)) {//dx_rend:"transparent" heap alloc//else 0068BB5F
							lolo.local_22->dwGroupIndex = lolo.i;
							lolo.local_22->f_08 = bp08;
							lolo.local_22->f_0c = lolo.pRenderState;
							//
							//
							//-- --
							lolo.local_23 = C_0067C9BE(0/*world?*/, lolo.local_5);//dx_mat:get "global" matrix
							if(lolo.local_23) {
								lolo.local_22->f_10 = 1;
								lolo.local_22->f_14 = *lolo.local_23;//0x40
								lolo.local_22->f_54 = 0;
							} else {
								lolo.local_22->f_10 = 0;
								lolo.local_22->f_54 = 0;
							}
						}
//0068BB5F	goto 0068BBBA
					} else {
						if(lolo.local_3 = bp08->f_4c[lolo.i]) {//else 0068BBBA
							if(bp08->dwClipped)
								lolo.dwFlags_4 = D3DEXECUTE_CLIPPED;//1
							else
								lolo.dwFlags_4 = D3DEXECUTE_UNCLIPPED;//2
							dx_dbg_Try(lolo.lpD3DDevice->Execute(lolo.local_3, lolo.lpD3DViewport, lolo.dwFlags_4), __FF7FILE__, 0x4a3);
						}
					}//if(lolo.dwIsTransparent) ...
				}//if(lolo.dwIsActive) ...
			}//if(lolo.dwRenderNow) ...
//0068BBBA
			if(lolo.pRenderState)
				lolo.pRenderState ++;
			if(lolo.local_11)
				lolo.local_11 ++;
		}//end for
	}
}

//GRAPHIC_0_78 for Direct3D2?
void C_0068BBE3(struct tPolygonInfo *bp08, struct t_aa0 *bp0c) {
	struct {
		char bp_13c[200];
		HRESULT hResult_4;//bp_74
		LPD3DMATRIX bp_70;
		struct tTransparentElement *bp_6c;
		HRESULT hResult_3;//bp_68
		struct t_dx_sfx_84 *pPoly;//bp_64
		LPD3DMATRIX bp_60;
		void *lpvVertices;//bp_5c
		HRESULT hResult_2;//bp_58
		LPD3DMATRIX bp_54;
		struct tTransparentElement *bp_50;
		HRESULT hResult_1;//bp_4c
		LPD3DMATRIX bp_48;
		struct tTransparentElement *bp_44;
		struct t_instance_90 *bp_40;
		int bp_3c;
		struct tTextureObj *bp_38;
		int dwUse_3D2D;//bp_34
		int dwIsTransparent;//bp_30
		int dwRenderNow;//bp_2c
		struct t_g_drv_GroupInfo *bp_28;
		int i;//bp_24
		struct t_instance_18 *bp_20;
		int dwIsSync;//bp_1c
		struct tRenderState *pRenderState;//bp_18
		int dwIsActive;//bp_14
		struct tMatrixInfo *bp_10;
		LPDIRECT3DDEVICE2 lpD3DDevice2;//bp_0c
		struct tIndexedPrimitives *pIndexedPrimitives;//bp_08
		int bp_04;
	}lolo;

	lolo.bp_04 = 0;
	//
	lolo.lpD3DDevice2 = bp0c->lpD3DDevice2;
	if(lolo.lpD3DDevice2 && bp08 && bp08->dwActive) {//else 0068C8F3
		lolo.bp_10 = bp08->f_40;
		lolo.bp_20 = &(bp08->f_14);
		//-- is sync? --
		lolo.dwIsActive = 0;
		if(lolo.bp_20->dwActive) {//==was allocated with C_0068F860?
			lolo.dwIsActive = 1;
			if(lolo.bp_20->f_14->dwFrameCounter == lolo.bp_20->dwFrameCounter)
				lolo.dwIsSync = 1;
			else
				lolo.dwIsSync = 0;
		}
		//-- global renderState --
		lolo.pRenderState = 0;
		if(bp08->f_2c)
			lolo.pRenderState = bp08->f_34;
		//-- --
		lolo.bp_28 = 0;
		if(bp08->f_30)
			lolo.bp_28 = bp08->f_30->pGroupInfo;
		//-- --
		for(lolo.i = 0; lolo.i < bp08->dwGroupCount; lolo.i ++) {
			lolo.dwIsTransparent = 0;
			//-- individual renderState --
			if(bp08->f_38)
				lolo.pRenderState = bp08->f_3c[lolo.i];
			//-- set some other flag --
			if(bp0c->dwUse_3D2D && lolo.pRenderState && lolo.pRenderState->dwUse_3D2D)
				lolo.dwUse_3D2D = 1;
			else
				lolo.dwUse_3D2D = 0;
			//-- check if transparent --
			if(lolo.pRenderState) {
				switch(bp0c->f_928) {//"layer"
					case 0:
						lolo.dwRenderNow = !(lolo.pRenderState->f_08 & (BIT(G_DRV_STATE_0A)|BIT(G_DRV_STATE_04)));
						if(lolo.dwUse_3D2D) {
							;//
						} else {
							lolo.dwIsTransparent = !lolo.dwRenderNow;
						}
						lolo.dwRenderNow = 1;
					break;
					case 1: lolo.dwRenderNow = 1; break;
					case 3: lolo.dwRenderNow = 1; break;
					default:
						lolo.dwRenderNow = 0;
				}//end switch
			} else {
				lolo.dwRenderNow = 1;
			}
			//-- --
			if(lolo.dwRenderNow) {//else 0068C8D0
				//-- check some surface is not lost --
				//-- try restore surface ? --
				if(lolo.pRenderState && (lolo.bp_38 = lolo.pRenderState->f_14) && lolo.bp_38->f_08) {//else 0068BDF4
					if((lolo.bp_3c = lolo.bp_38->f_08->IsLost()) == DDERR_SURFACELOST) {
						if((lolo.pRenderState->f_14 = C_006888B2(lolo.bp_38)) == 0)//dx_graph:restore/reload texture[called after DDERR_SURFACELOST]?
							break;
					}
				}
				//-- --
				if(lolo.dwIsTransparent) {
					;//
				} else {
					C_00660D46(lolo.pRenderState, bp0c);//G_DRV_68:SetRenderState
				}
				//-- --
				if(lolo.bp_10) {
					if(lolo.bp_10->f_24)
						lolo.lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_VIEW, lolo.bp_10->f_18);
					if(lolo.bp_10->f_28)
						lolo.lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_PROJECTION, lolo.bp_10->f_1c);
				}
				//-- --
				if(lolo.dwIsActive) {//else 0068C6D8
					//****************************
					//*** lolo.dwIsActive true ***
					//****************************
					if(lolo.dwIsSync && (lolo.bp_40 = lolo.bp_20->f_10)) {//else 0068C6D3
						switch(lolo.bp_40->f_04) {
							case 0://[unused]?
								do {
									if(lolo.dwIsTransparent) {//else 0068BFCE
										if(lolo.bp_44 = C_006A2865(bp0c->f_938)) {//dx_rend:"transparent" heap alloc//else 0068BFC9
											lolo.bp_44->dwGroupIndex = lolo.i;
											lolo.bp_44->f_08 = bp08;
											lolo.bp_44->f_0c = lolo.pRenderState;
											if(bp08->f_94)
												lolo.bp_44->f_5c = *(bp08->f_9c);
											//-- --
											switch(lolo.bp_20->f_08) {
												case 0://2D?
													lolo.bp_44->f_10 = 0;
													lolo.bp_44->f_54 = 0;
												break;
												case 1://3D?
													lolo.bp_44->f_10 = 0;
													lolo.bp_44->f_54 = 1;
													lolo.bp_44->f_58 = &(lolo.bp_40->f_0c);
												break;
												case 2:
													lolo.bp_44->f_10 = 1;
													fast_MatrixMultiplicationRotTrans(&(lolo.bp_40->f_0c), bp0c->f_2fc, &(lolo.bp_44->f_14));
													C_0067BC5B(&(lolo.bp_44->f_14));//dx_mat:last column to {0,0,0,1}
													lolo.bp_44->f_54 = 0;
												break;
												default:
													lolo.bp_44->f_10 = 0;
													lolo.bp_44->f_54 = 0;
											}//end switch
										}
//0068BFC9	goto 0068C173
									} else {
										switch(lolo.bp_20->f_08) {
											case 0: lolo.bp_48 = 0; break;//2D?
											case 1: lolo.bp_48 = &(lolo.bp_40->f_0c); break;//3D?
											case 2:
												fast_MatrixMultiplicationRotTrans(&(lolo.bp_40->f_0c), bp0c->f_2fc, &D_00910798);
												lolo.bp_48 = &D_00910798;
											break;
											default:
												lolo.bp_48 = 0;
										}//end switch
										//-- --
										if(bp08->f_50 && (lolo.pIndexedPrimitives = bp08->f_50[lolo.i])) {//else 0068C173
											//
												//
												//
											if(lolo.dwUse_3D2D) {
												C_00665793(lolo.bp_48, 0, lolo.pIndexedPrimitives, bp08, lolo.pRenderState, lolo.bp_28, bp0c);//dx_3d2d:...
											} else {
												//
												if(lolo.bp_48 && lolo.bp_10 && lolo.bp_10->f_20)
													lolo.lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, lolo.bp_48);
												//-- --
												if(bp08->dwClipped == 0)
													lolo.pIndexedPrimitives->dwFlags |= D3DDP_DONOTCLIP;//4
												else
													lolo.pIndexedPrimitives->dwFlags &= ~D3DDP_DONOTCLIP;//4
												//-- --
#if (_MSC_VER < 1500)
#line 0x629 __FF7FILE__	//0x634
#endif
												DX_DRAWINDEXEDPRIMITIVE(
													lolo.hResult_1, lolo.lpD3DDevice2,
													lolo.pIndexedPrimitives->d3dptPrimitiveType,
													lolo.pIndexedPrimitives->dwVertexTypeDesc,
													lolo.pIndexedPrimitives->lpvVertices,
													lolo.pIndexedPrimitives->dwVertexCount,
													lolo.pIndexedPrimitives->lpwIndices,
													lolo.pIndexedPrimitives->dwIndexCount,
													lolo.pIndexedPrimitives->dwFlags,
													bp0c
												);
											}
										}//if(bp08->f_50 && ...) ...
									}//if(lolo.dwIsTransparent) ...
									lolo.bp_40 = lolo.bp_40->pNext;
								} while(lolo.bp_40);
							break;
							case 1://render special meshes[combat]?
								do {
									if(lolo.dwIsTransparent) {//else 0068C2AF
										if(lolo.bp_50 = C_006A2865(bp0c->f_938)) {//dx_rend:"transparent" heap alloc//else 0068C2AA
											lolo.bp_50->dwGroupIndex = lolo.i;
											lolo.bp_50->f_08 = bp08;
											lolo.bp_50->f_0c = lolo.pRenderState;
											if(bp08->f_94)
												lolo.bp_50->f_5c = *(bp08->f_9c);
											//-- --
											switch(lolo.bp_20->f_08) {
												case 0://2D?
													lolo.bp_50->f_10 = 0;
													lolo.bp_50->f_54 = 0;
												break;
												case 1://3D?
													lolo.bp_50->f_10 = 0;
													lolo.bp_50->f_54 = 1;
													lolo.bp_50->f_58 = &(lolo.bp_40->f_0c);
												break;
												case 2:
													lolo.bp_50->f_10 = 1;
													fast_MatrixMultiplicationRotTrans(&(lolo.bp_40->f_0c), bp0c->f_2fc, &(lolo.bp_50->f_14));
													C_0067BC5B(&(lolo.bp_50->f_14));//dx_mat:last column to {0,0,0,1}
													lolo.bp_50->f_54 = 0;
												break;
												default:
													lolo.bp_50->f_10 = 0;
													lolo.bp_50->f_54 = 0;
											}//end switch
										}
//0068C2AA	goto 0068C4C8
									} else {
										switch(lolo.bp_20->f_08) {
											case 0: lolo.bp_54 = 0; break;//2D?
											case 1: lolo.bp_54 = &(lolo.bp_40->f_0c); break;//3D?
											case 2:
												fast_MatrixMultiplicationRotTrans(&(lolo.bp_40->f_0c), bp0c->f_2fc, &D_00910798);
												lolo.bp_54 = &D_00910798;
											break;
											default:
												lolo.bp_54 = 0;
										}//end switch
										//-- --
										if(bp08->f_50 && (lolo.pIndexedPrimitives = bp08->f_50[lolo.i])) {//else 0068C4C8
											if(lolo.bp_40->f_4c.f_00[6] || lolo.bp_40->f_4c.f_00[7]) {
												C_0068D2B8(lolo.i, bp08, &(lolo.bp_40->f_4c));//vertex buffer:complex blend?
												C_006B27A9(lolo.bp_54, lolo.pIndexedPrimitives, bp08, lolo.pRenderState, lolo.bp_28, &(lolo.bp_40->f_4c), bp0c);//dx_mesh:...
											} else if(lolo.dwUse_3D2D) {
												C_00665793(lolo.bp_54, 0, lolo.pIndexedPrimitives, bp08, lolo.pRenderState, lolo.bp_28, bp0c);//dx_3d2d:...
											} else {
												C_0068D2B8(lolo.i, bp08, &(lolo.bp_40->f_4c));//vertex buffer:complex blend?
												if(lolo.bp_54 && lolo.bp_10 && lolo.bp_10->f_20)
													lolo.lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, lolo.bp_54);
												//-- --
												if(bp08->dwClipped == 0)
													lolo.pIndexedPrimitives->dwFlags |= D3DDP_DONOTCLIP;//4
												else
													lolo.pIndexedPrimitives->dwFlags &= ~D3DDP_DONOTCLIP;//4
												//-- --
#if (_MSC_VER < 1500)
#line 0x6e7 __FF7FILE__	//0x6f2
#endif
												DX_DRAWINDEXEDPRIMITIVE(
													lolo.hResult_2, lolo.lpD3DDevice2,
													lolo.pIndexedPrimitives->d3dptPrimitiveType,
													lolo.pIndexedPrimitives->dwVertexTypeDesc,
													lolo.pIndexedPrimitives->lpvVertices,
													lolo.pIndexedPrimitives->dwVertexCount,
													lolo.pIndexedPrimitives->lpwIndices,
													lolo.pIndexedPrimitives->dwIndexCount,
													lolo.pIndexedPrimitives->dwFlags,
													bp0c
												);
											}
										}//if(bp08->f_50 && ...) ...
									}//if(lolo.dwIsTransparent) ...
									lolo.bp_40 = lolo.bp_40->pNext;
								} while(lolo.bp_40);
							break;
							case 2://render special triangles/quads(dx_sfx)?
								if(bp08->f_50 && (lolo.pIndexedPrimitives = bp08->f_50[lolo.i])) {//else 0068C6D3
									lolo.lpvVertices = lolo.pIndexedPrimitives->lpvVertices;
									//-- --
									if(bp08->dwClipped == 0)
										lolo.pIndexedPrimitives->dwFlags |= D3DDP_DONOTCLIP;//4
									else
										lolo.pIndexedPrimitives->dwFlags &= ~D3DDP_DONOTCLIP;//4
									//-- --
									do {
										switch(lolo.bp_20->f_08) {
											case 0: lolo.bp_60 = 0; break;//2D?
											case 1: lolo.bp_60 = &(lolo.bp_40->f_0c); break;//3D?
											case 2:
												fast_MatrixMultiplicationRotTrans(&(lolo.bp_40->f_0c), bp0c->f_2fc, &D_00910798);
												lolo.bp_60 = &D_00910798;
											break;
											default:
												lolo.bp_60 = 0;
										}//end switch
										//-- --
										if(lolo.bp_60 && lolo.bp_10 && lolo.bp_10->f_20) {
											if(lolo.dwUse_3D2D == 0)
												lolo.lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, lolo.bp_60);
										}
										//-- --
										lolo.pPoly = lolo.bp_40->f_08;
										if(lolo.pPoly->dwPolygonType == DX_SFX_TYPE_11)
											lolo.lpvVertices = lolo.pPoly->f_7c;
										else
											C_00671742(lolo.dwUse_3D2D, lolo.pRenderState, lolo.pPoly);//dx_sfx:convert to vertices?
										if(lolo.dwUse_3D2D) {
											C_00665D9A(lolo.bp_60, lolo.lpvVertices, lolo.pIndexedPrimitives, lolo.pRenderState, lolo.pPoly, bp0c);//dx_3d2d:...
										} else {
											//
											//
											//
											//-- --
											//
											//
											//
											//
											//-- --
#if (_MSC_VER < 1500)
#line 0x778 __FF7FILE__	//0x783
#endif
											DX_DRAWINDEXEDPRIMITIVE(
												lolo.hResult_3, lolo.lpD3DDevice2,
												lolo.pIndexedPrimitives->d3dptPrimitiveType,
												lolo.pIndexedPrimitives->dwVertexTypeDesc,
												lolo.lpvVertices,
												lolo.pIndexedPrimitives->dwVertexCount,
												lolo.pIndexedPrimitives->lpwIndices,
												lolo.pIndexedPrimitives->dwIndexCount,
												lolo.pIndexedPrimitives->dwFlags,
												bp0c
											);
										}
										lolo.bp_40 = lolo.bp_40->pNext;
									} while(lolo.bp_40);
								}//if(bp08->f_50 && ...) ...
							break;
						}//end switch
					}//if(lolo.dwIsSync && ...)
//0068C6D3	goto 0068C8D0
				} else {
					//*****************************
					//*** lolo.dwIsActive false ***
					//*****************************
					if(lolo.dwIsTransparent) {//else 0068C794
						if(lolo.bp_6c = C_006A2865(bp0c->f_938)) {//dx_rend:"transparent" heap alloc//else 0068C78F
							lolo.bp_6c->dwGroupIndex = lolo.i;
							lolo.bp_6c->f_08 = bp08;
							lolo.bp_6c->f_0c = lolo.pRenderState;
							if(bp08->f_94)
								lolo.bp_6c->f_5c = *(bp08->f_9c);
							//-- --
							lolo.bp_70 = C_0067C9BE(0/*world?*/, lolo.bp_10);//dx_mat:get "global" matrix
							if(lolo.bp_70) {
								lolo.bp_6c->f_10 = 1;
								lolo.bp_6c->f_14 = *lolo.bp_70;
								lolo.bp_6c->f_54 = 0;
							} else {
								lolo.bp_6c->f_10 = 0;
								lolo.bp_6c->f_54 = 0;
							}
						}
//0068C78F	goto 0068C8D0
					} else {
						if(bp08->f_50 && (lolo.pIndexedPrimitives = bp08->f_50[lolo.i])) {//else 0068C8D0
							if(lolo.dwUse_3D2D) {
								C_00665793(lolo.bp_10->f_14, 0, lolo.pIndexedPrimitives, bp08, lolo.pRenderState, lolo.bp_28, bp0c);//dx_3d2d:...
							} else {
								//
								if(lolo.bp_10 && lolo.bp_10->f_20)
									lolo.lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, lolo.bp_10->f_14);
								//-- --
								if(bp08->dwClipped == 0)
									lolo.pIndexedPrimitives->dwFlags |= D3DDP_DONOTCLIP;//4
								else
									lolo.pIndexedPrimitives->dwFlags &= ~D3DDP_DONOTCLIP;//4
								//-- --
#if (_MSC_VER < 1500)
#line 0x821 __FF7FILE__	//0x82c
#endif
								DX_DRAWINDEXEDPRIMITIVE(
									lolo.hResult_4, lolo.lpD3DDevice2,
									lolo.pIndexedPrimitives->d3dptPrimitiveType,
									lolo.pIndexedPrimitives->dwVertexTypeDesc,
									lolo.pIndexedPrimitives->lpvVertices,
									lolo.pIndexedPrimitives->dwVertexCount,
									lolo.pIndexedPrimitives->lpwIndices,
									lolo.pIndexedPrimitives->dwIndexCount,
									lolo.pIndexedPrimitives->dwFlags,
									bp0c
								);
							}
						}//if(bp08->f_50 && ...) ...
					}//if(lolo.dwIsTransparent) ...
				}//if(lolo.dwIsActive) ...
			}//if(lolo.dwRenderNow) ...
//0068C8D0
			if(lolo.pRenderState)
				lolo.pRenderState ++;
			if(lolo.bp_28)
				lolo.bp_28 ++;
		}//end for
	}
//0068C8F3
	if(0) {
		sprintf(lolo.bp_13c, "ASYNC COUNT %d \n", D_00DB2D18);
		dx_dbg_puts(lolo.bp_13c);
		D_00DB2D18 = 0;
	}
}

//GRAPHIC_0_78:render "struct tPolygonInfo *"??
void C_0068C933(struct tPolygonInfo *bp08, struct t_aa0 *bp0c) {
	if(bp08 && bp0c->f_81c) {
		if(bp0c->dwUseD3D2)
			C_0068BBE3(bp08, bp0c);//GRAPHIC_0_78 for Direct3D2?
		else
			C_0068B5DE(bp08, bp0c);//GRAPHIC_0_78 for Direct3D?
	}
}

//[local]calls GRAPHIC_0_78{D3D2|D3D}
void C_0068C978(struct tPolygonInfo *bp08, struct t_aa0 *bp0c) {
	if(bp08) {
		if(bp0c->dwUseD3D2)
			C_0068BBE3(bp08, bp0c);//GRAPHIC_0_78 for Direct3D2?
		else
			C_0068B5DE(bp08, bp0c);//GRAPHIC_0_78 for Direct3D?
	}
}

//GRAPHIC_0_80:render "struct t_dx_sfx_e0 *"(through "G_DRV_78")?
void C_0068C9B1(struct t_dx_sfx_e0 *bp08, struct t_aa0 *bp0c) {
	if(bp08)
		C_00660D6E(bp08->f_14, bp0c);//G_DRV_78:render "struct tPolygonInfo *"?
}

//dx_rendi:render RSD(through "G_DRV_78")
void C_0068C9CF(struct t_rsd_0c *bp08, struct t_aa0 *bp0c) {
	if(bp08)
		C_00660D6E(bp08->f_04, bp0c);//G_DRV_78:render "struct tPolygonInfo *"?
}

void __0068C9ED(/*maybe*/struct tListOfRSD *bp08, struct t_aa0 *bp0c) {
	int i;

	if(bp08) {
		for(i = 0; i < bp08->dwRSDCount; i ++)
			C_00660D6E(bp08->f_04[i]->f_04, bp0c);//G_DRV_78:render "struct tPolygonInfo *"?
	}
}

//GRAPHIC_0_84?change_layer
void C_0068CA35(int dwLayer/*bp08*/, struct t_aa0 *bp0c) {
	if(bp0c && bp0c->f_81c) {
		bp0c->f_928 = dwLayer;
		switch(dwLayer) {
			case 0:
				bp0c->f_2ec->dwActive = 1;
				bp0c->f_2f0->dwActive = 0;
				C_00660D6E(bp0c->f_2ec, bp0c);//G_DRV_78:render "struct tPolygonInfo *"?
			break;
			case 1:
				bp0c->f_2ec->dwActive = 0;
				bp0c->f_2f0->dwActive = 1;
				C_00660D6E(bp0c->f_2f0, bp0c);//G_DRV_78:render "struct tPolygonInfo *"?
			break;
		}//end switch
	}
}

//GRAPHIC_0_88:BeginScene
int C_0068CAE1(int dwLayer/*bp08*/, struct t_aa0 *bp0c) {
	int dwSuccess;

	dwSuccess = 0;
	if(bp0c && bp0c->f_81c == 0) {
		if(bp0c->dwUseD3D2) {
			if(C_006A33BA(0, 1, C_006778C8(1), bp0c->lpD3DViewport2, bp0c)) {//dx_rend5:set rendertarget/currentViewport
				LPDIRECT3DDEVICE2 lpD3DDevice2 = bp0c->lpD3DDevice2;//local_2
				if(lpD3DDevice2) {
					if(dx_dbg_Try(lpD3DDevice2->BeginScene(), __FF7FILE__, 0x8d3))
						dwSuccess = 1;
				}
			}
		} else {
			LPDIRECT3DDEVICE lpD3DDevice = bp0c->lpD3DDevice;//local_3
			if(lpD3DDevice) {
				if(dx_dbg_Try(lpD3DDevice->BeginScene(), __FF7FILE__, 0x8de))
					dwSuccess = 1;
			}
		}
		bp0c->f_81c = dwSuccess;
		C_00660E95(dwLayer, bp0c);//G_DRV_84:change_layer?
	}
	bp0c->f_81c = dwSuccess;

	return dwSuccess;
}

//GRAPHIC_0_8C:EndScene
void C_0068CBE6(struct t_aa0 *bp08) {
	if(bp08 && bp08->f_81c) {
		if(bp08->dwUseD3D2) {
			LPDIRECT3DDEVICE2 lpD3DDevice2 = bp08->lpD3DDevice2;//local_1
			if(lpD3DDevice2) {
				if(dx_dbg_Try(lpD3DDevice2->EndScene(), __FF7FILE__, 0x8f7))
					bp08->f_81c = 0;
			}
		} else {
			LPDIRECT3DDEVICE lpD3DDevice = bp08->lpD3DDevice;//local_2
			if(lpD3DDevice) {
				if(dx_dbg_Try(lpD3DDevice->EndScene(), __FF7FILE__, 0x901))
					bp08->f_81c = 0;
			}
		}
	}
}

//[D3D]GRAPHIC_0_7C:RenderTransparent
void C_0068CC9C(struct tTransparentElement *bp08, struct t_aa0 *bp0c) {
	struct {
		int dwFlags;//local_9
		int local_8;
		struct tTextureObj *local_7;
		int local_6;
		struct t_g_drv_GroupInfo *local_5;
		LPDIRECT3DEXECUTEBUFFER local_4;
		LPDIRECT3DDEVICE lpD3DDevice;//local_3
		struct tRenderState *local_2;
		struct tPolygonInfo *local_1;
	}lolo;

	lolo.local_6 = 0;
	lolo.lpD3DDevice = bp0c->lpD3DDevice;
	lolo.local_1 = bp08->f_08;
	lolo.local_2 = &(lolo.local_1->f_34[bp08->dwGroupIndex]);
	if(bp08->f_10)
		C_00660BE3(0/*world?*/, &(bp08->f_14), lolo.local_1->f_40, bp0c);//G_DRV_48:SetMatrix
	if(bp08->f_54)
		C_00660BE3(0/*world?*/, bp08->f_58, lolo.local_1->f_40, bp0c);//G_DRV_48:SetMatrix
	lolo.local_5 = 0;
	if(lolo.local_1->f_30)
		lolo.local_5 = &(lolo.local_1->f_30->pGroupInfo[bp08->dwGroupIndex]);
	//-- try restore surface ? --
	if(lolo.local_2 && (lolo.local_7 = lolo.local_2->f_14) && lolo.local_7->f_08) {
		if((lolo.local_8 = lolo.local_7->f_08->IsLost()) == DDERR_SURFACELOST) {
			if((lolo.local_2->f_14 = C_006888B2(lolo.local_7)) == 0)//dx_graph:restore/reload texture[called after DDERR_SURFACELOST]?
				lolo.local_6 = 1;
		}
	}
	//-- --
	if(lolo.local_6 == 0) {
		lolo.local_4 = lolo.local_1->f_4c[bp08->dwGroupIndex];
		if(lolo.local_4) {
			if(lolo.local_1->dwClipped)
				lolo.dwFlags = D3DEXECUTE_CLIPPED;//1
			else
				lolo.dwFlags = D3DEXECUTE_UNCLIPPED;//2
			dx_dbg_Try(lolo.lpD3DDevice->Execute(lolo.local_4, bp0c->lpD3DViewport, lolo.dwFlags), __FF7FILE__, 0x96c);
		}
	}
}

//[D3D2]GRAPHIC_0_7C:RenderTransparent
void C_0068CE0D(struct tTransparentElement *bp08, struct t_aa0 *bp0c) {
	struct {
		HRESULT hResult;//local_5
		LPDIRECT3DDEVICE2 lpD3DDevice2;//local_4
		struct tIndexedPrimitives *pIndexedPrimitives;//local_3
		struct tRenderState *local_2;
		struct tPolygonInfo *local_1;
	}lolo;

	lolo.lpD3DDevice2 = bp0c->lpD3DDevice2;
	lolo.local_1 = bp08->f_08;
	lolo.local_2 = bp08->f_0c;
	if(lolo.local_1->f_50 && (lolo.pIndexedPrimitives = lolo.local_1->f_50[bp08->dwGroupIndex])) {
		//
		//
		//
		//
		C_00660D46(lolo.local_2, bp0c);//G_DRV_68:SetRenderState
		if(bp08->f_10)
			lolo.lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, &(bp08->f_14));
		if(bp08->f_54)
			lolo.lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, bp08->f_58);
		//-- --
		if(lolo.local_1->dwClipped == 0)
			lolo.pIndexedPrimitives->dwFlags |= D3DDP_DONOTCLIP;//4
		else
			lolo.pIndexedPrimitives->dwFlags &= ~D3DDP_DONOTCLIP;//4
		//-- --
#if (_MSC_VER < 1500)
#line 0x9c2 __FF7FILE__	//0x9cd
#endif
		DX_DRAWINDEXEDPRIMITIVE(
			lolo.hResult, lolo.lpD3DDevice2,
			lolo.pIndexedPrimitives->d3dptPrimitiveType,
			lolo.pIndexedPrimitives->dwVertexTypeDesc,
			lolo.pIndexedPrimitives->lpvVertices,
			lolo.pIndexedPrimitives->dwVertexCount,
			lolo.pIndexedPrimitives->lpwIndices,
			lolo.pIndexedPrimitives->dwIndexCount,
			lolo.pIndexedPrimitives->dwFlags,
			bp0c
		);
	}
}
