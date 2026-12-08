/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\dx_spr.cpp"

#include "../ff7.h"
////////////////////////////////////////
//HW implementation
////////////////////////////////////////

//GRAPHIC_0_94:state(polygon type 0/8)//GRAPHIC_0_98:state(polygon type 2/0xa)
void C_0066D060(struct tPolygonInfo *bp08, struct tIndexedVertices *_p0c, struct t_aa0 *bp10) {
	struct tRenderState *local_1;

	if(bp08->f_2c) {
		local_1 = bp08->f_34;
		C_00660CCE(local_1, bp10);//G_DRV_6C(2):SetRenderState[b]
	}
}

//GRAPHIC_0_9C:state(polygon type 4/6/0xc/0xe/0x11)[ter]
void C_0066D08A(struct tPolygonInfo *bp08, struct tIndexedVertices *_p0c, struct t_aa0 *bp10) {
	struct tRenderState *local_1;

	if(bp08->f_2c) {
		local_1 = bp08->f_34;
		C_00660CF6(local_1, bp10);//G_DRV_70:SetRenderState[c]
	}
}

//GRAPHIC_0_A0:state(polygon type 4/6/0xc/0xe/0x11)
void C_0066D0B4(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct tRenderState *local_1;

	if(bp08->f_2c) {
		local_1 = bp08->f_34;
		C_00660CF6(local_1, bp10);//G_DRV_70:SetRenderState[c]
		if(bp0c->f_30->dwLastPalette != -1)
			C_0068B239(bp0c->f_30->dwLastPalette, local_1);//dx_rendi:change palette?
	}
}

//GRAPHIC_0_A4:state(polygon type 4/6/0xc/0xe/0x11)[bis]
void C_0066D100(struct tPolygonInfo *bp08, struct tIndexedVertices *_p0c, struct t_aa0 *bp10) {
	struct tRenderState *local_1;

	if(bp08->f_2c) {
		local_1 = bp08->f_34;
		C_00660CF6(local_1, bp10);//G_DRV_70:SetRenderState[c]
	}
}

//GRAPHIC_0_B8:state(polygon type 1/9)//GRAPHIC_0_BC:state(polygon type 3/0xb)
void C_0066D12A(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct tRenderState *local_1;

	if(bp08->f_2c) {
		local_1 = bp08->f_34;
		C_00660CCE(local_1, bp10);//G_DRV_6C(2):SetRenderState[b]


		if(bp0c->f_30->f_98)
			bp10->lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, bp0c->f_30->f_9c);
		else
			bp10->lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, &(bp0c->f_30->f_a0));
	}
}

//GRAPHIC_0_C0:state(polygon type 5/7/0xd/0xf)[ter]
void C_0066D1B3(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct tRenderState *local_1;

	if(bp08->f_2c) {
		local_1 = bp08->f_34;
		C_00660CF6(local_1, bp10);//G_DRV_70:SetRenderState[c]


		if(bp0c->f_30->f_98)
			bp10->lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, bp0c->f_30->f_9c);
		else
			bp10->lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, &(bp0c->f_30->f_a0));
	}
}

//GRAPHIC_0_C4:state(polygon type 5/7/0xd/0xf)
void C_0066D23C(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct tRenderState *local_1;

	if(bp08->f_2c) {
		local_1 = bp08->f_34;
		C_00660CF6(local_1, bp10);//G_DRV_70:SetRenderState[c]
		if(bp0c->f_30->dwLastPalette != -1)
			C_0068B239(bp0c->f_30->dwLastPalette, local_1);//dx_rendi:change palette?
		if(bp0c->f_30->f_98)
			bp10->lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, bp0c->f_30->f_9c);
		else
			bp10->lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, &(bp0c->f_30->f_a0));
	}
}

//GRAPHIC_0_C8:state(polygon type 5/7/0xd/0xf)[bis]
void C_0066D2EB(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct tRenderState *local_1;

	if(bp08->f_2c) {
		local_1 = bp08->f_34;
		C_00660CF6(local_1, bp10);//G_DRV_70:SetRenderState[c]


		if(bp0c->f_30->f_98)
			bp10->lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, bp0c->f_30->f_9c);
		else
			bp10->lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, &(bp0c->f_30->f_a0));
	}
}

//GRAPHIC_0_DC:state(polygon type 0x12)//GRAPHIC_0_E0:state(polygon type 0x13)
void C_0066D374(struct tPolygonInfo *bp08, struct tIndexedVertices *_p0c, struct t_aa0 *bp10) {
	struct tRenderState *local_1;

	if(bp08->f_2c) {
		local_1 = bp08->f_34;
		C_00660CCE(local_1, bp10);//G_DRV_6C(2):SetRenderState[b]
	}
}

//GRAPHIC_0_A8:render(polygon type 0/8)//GRAPHIC_0_AC:render(polygon type 2/0xa)//GRAPHIC_0_B0:render(polygon type 4/6/0xc/0xe/0x11)[ter]
void C_0066D39E(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct {
		HRESULT hResult;//local_6
		struct t_dx_sfx_e0 *local_5;
		float fPatchU;//local_4
		float fPatchV;//local_3
		LPDIRECT3DDEVICE2 lpD3DDevice2;//local_2
		int dwFlags;//local_1
	}lolo;

	//-- --
	if(bp08->dwClipped)
		lolo.dwFlags = D3DDP_DONOTUPDATEEXTENTS;//8
	else
		lolo.dwFlags = D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTCLIP;//0xc
	//-- --
	lolo.lpD3DDevice2 = bp10->lpD3DDevice2;
	//== "tnt fix" ==
	if(bp10->f_a94) {
		lolo.local_5 = bp0c->f_30;
		if(lolo.local_5->f_0c->f_14) {
			lolo.fPatchU = -(lolo.local_5->f_24 * -0.5f);
			lolo.fPatchV = -(lolo.local_5->f_28 * -0.5f);
			C_00666F09(lolo.fPatchU, lolo.fPatchV, bp0c->dwVertexCount, bp0c->lpvVertices);//patch vertex [u,v] "tnt_fix"
		}
	}
	//==   ==
#if (_MSC_VER < 1500)
#line 0xf4 __FF7FILE__	//0xff
#endif
	DX_DRAWINDEXEDPRIMITIVE_BIS(
		lolo.hResult, lolo.lpD3DDevice2,
		D3DPT_TRIANGLELIST,
		D3DVT_TLVERTEX,
		bp0c->lpvVertices,
		bp0c->dwVertexCount,
		bp0c->lpwIndices,
		bp0c->dwIndexCount,
		lolo.dwFlags,
		bp10
	);
}

//GRAPHIC_0_B4:render(polygon type 4/6/0xc/0xe/0x11)
void C_0066D4A5(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct {
		HRESULT hResult;//local_15
		struct t_dx_rend_vertex_20 *local_14;
		int local_13;
		int local_12;
		struct t_dx_sfx_e0 *local_11;
		int dwPalette;//local_10
		int local_9;
		struct tRenderState *local_8;
		struct t_dx_rend_vertex_20 *local_7;
		float fPatchU;//local_6
		unsigned char *lpbPalette;//local_5
		float fPatchV;//local_4
		int dwPolygonCount;//local_3
		LPDIRECT3DDEVICE2 lpD3DDevice2;//local_2
		int dwFlags;//local_1
	}lolo;

	//-- --
	if(bp08->dwClipped)
		lolo.dwFlags = D3DDP_DONOTUPDATEEXTENTS;//8
	else
		lolo.dwFlags = D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTCLIP;//0xc
	//-- --
	lolo.lpD3DDevice2 = bp10->lpD3DDevice2;
	lolo.local_11 = bp0c->f_30;
	lolo.fPatchU = - (lolo.local_11->f_24 * -0.5f);
	lolo.fPatchV = - (lolo.local_11->f_28 * -0.5f);
	if(bp08->f_2c) {
		lolo.local_8 = bp08->f_34;
		lolo.lpbPalette = bp0c->lpbPalette;
		lolo.local_7 = bp0c->lpvVertices;
		lolo.dwPolygonCount = bp0c->dwPolygonCount;
		while(lolo.dwPolygonCount > 0) {
			lolo.local_12 = 0;
			lolo.local_14 = lolo.local_7;
			lolo.local_13 = lolo.local_11->f_38;
			lolo.local_9 = lolo.local_11->f_3c;
			lolo.dwPalette = *lolo.lpbPalette;
			C_0068B239(lolo.dwPalette, lolo.local_8);//dx_rendi:change palette?
			lolo.lpbPalette ++;
			lolo.local_12 ++;
			while(lolo.local_12 < lolo.dwPolygonCount) {
				if(lolo.dwPalette == *lolo.lpbPalette) {
					lolo.local_13 += lolo.local_11->f_38;
					lolo.local_9 += lolo.local_11->f_3c;
					lolo.lpbPalette ++;
					lolo.local_12 ++;
				} else {
					break;
				}
			}//end while
			lolo.local_7 += lolo.local_11->f_38 * lolo.local_12;
			lolo.dwPolygonCount -= lolo.local_12;
			//== "tnt fix" ==
			if(bp10->f_a94)
				C_00666F09(lolo.fPatchU, lolo.fPatchV, lolo.local_13, lolo.local_14);//patch vertex [u,v] "tnt_fix"
			//==   ==
#if (_MSC_VER < 1500)
#line 0x176 __FF7FILE__	//0x181
#endif
			DX_DRAWINDEXEDPRIMITIVE_BIS(
				lolo.hResult, lolo.lpD3DDevice2,
				D3DPT_TRIANGLELIST,
				D3DVT_TLVERTEX,
				lolo.local_14,
				lolo.local_13,
				bp0c->lpwIndices,
				lolo.local_9,
				lolo.dwFlags,
				bp10
			);
		}//end while
	}
}

//GRAPHIC_0_E4:render(polygon type 0x12)//GRAPHIC_0_E8:render(polygon type 0x13)
void C_0066D67E(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct {
		HRESULT hResult;//local_3
		LPDIRECT3DDEVICE2 lpD3DDevice2;//local_2
		int dwFlags;//local_1
	}lolo;

	//-- --
	if(bp08->dwClipped)
		lolo.dwFlags = D3DDP_DONOTUPDATEEXTENTS;//8
	else
		lolo.dwFlags = D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTCLIP;//0xc
	//-- --
	lolo.lpD3DDevice2 = bp10->lpD3DDevice2;
#if (_MSC_VER < 1500)
#line 0x1b3 __FF7FILE__	//0x1be
#endif
	DX_DRAWINDEXEDPRIMITIVE_BIS(
		lolo.hResult, lolo.lpD3DDevice2,
		D3DPT_LINELIST,
		D3DVT_TLVERTEX,
		bp0c->lpvVertices,
		bp0c->dwVertexCount,
		bp0c->lpwIndices,
		bp0c->dwIndexCount,
		lolo.dwFlags,
		bp10
	);
}

//GRAPHIC_0_CC:render(polygon type 1/9)//GRAPHIC_0_D0:render(polygon type 3/0xb)//GRAPHIC_0_D4:render(polygon type 5/7/0xd/0xf)[ter]
void C_0066D724(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct {
		HRESULT hResult;//local_3
		LPDIRECT3DDEVICE2 lpD3DDevice2;//local_2
		int dwFlags;//local_1
	}lolo;

	//-- --
	if(bp08->dwClipped)
		lolo.dwFlags = D3DDP_DONOTUPDATEEXTENTS;//8
	else
		lolo.dwFlags = D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTCLIP;//0xc
	//-- --
	lolo.lpD3DDevice2 = bp10->lpD3DDevice2;
#if (_MSC_VER < 1500)
#line 0x1f1 __FF7FILE__	//0x1fc
#endif
	DX_DRAWINDEXEDPRIMITIVE_BIS(
		lolo.hResult, lolo.lpD3DDevice2,
		D3DPT_TRIANGLELIST,
		D3DVT_LVERTEX,
		bp0c->lpvVertices,
		bp0c->dwVertexCount,
		bp0c->lpwIndices,
		bp0c->dwIndexCount,
		lolo.dwFlags,
		bp10
	);
}

//GRAPHIC_0_D8:render(polygon type 5/7/0xd/0xf)
void C_0066D7CA(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct {
		HRESULT hResult;//local_13
		struct t_dx_rend_vertex_20 *local_12;
		int local_11;
		int local_10;
		struct t_dx_sfx_e0 *local_9;
		int dwPalette;//local_8
		int local_7;
		struct tRenderState *local_6;
		struct t_dx_rend_vertex_20 *local_5;
		//
		unsigned char *lpbPalette;//local_4
		//
		int dwPolygonCount;//local_3
		LPDIRECT3DDEVICE2 lpD3DDevice2;//local_2
		int dwFlags;//local_1
	}lolo;

	//-- --
	if(bp08->dwClipped)
		lolo.dwFlags = D3DDP_DONOTUPDATEEXTENTS;//8
	else
		lolo.dwFlags = D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTCLIP;//0xc
	//-- --
	lolo.lpD3DDevice2 = bp10->lpD3DDevice2;
	lolo.local_9 = bp0c->f_30;
	//
	//
	if(bp08->f_2c) {
		lolo.local_6 = bp08->f_34;
		lolo.lpbPalette = bp0c->lpbPalette;
		lolo.local_5 = bp0c->lpvVertices;
		lolo.dwPolygonCount = bp0c->dwPolygonCount;
		while(lolo.dwPolygonCount > 0) {
			lolo.local_10 = 0;
			lolo.local_12 = lolo.local_5;
			lolo.local_11 = lolo.local_9->f_38;
			lolo.local_7 = lolo.local_9->f_3c;
			lolo.dwPalette = *lolo.lpbPalette;
			C_0068B239(lolo.dwPalette, lolo.local_6);//dx_rendi:change palette?
			lolo.lpbPalette ++;
			lolo.local_10 ++;
			while(lolo.local_10 < lolo.dwPolygonCount) {
				if(lolo.dwPalette == *lolo.lpbPalette) {
					lolo.local_11 += lolo.local_9->f_38;
					lolo.local_7 += lolo.local_9->f_3c;
					lolo.lpbPalette ++;
					lolo.local_10 ++;
				} else {
					break;
				}
			}//end while
			lolo.local_5 += lolo.local_9->f_38 * lolo.local_10;
			lolo.dwPolygonCount -= lolo.local_10;
			//
			//
			//
			//
#if (_MSC_VER < 1500)
#line 0x265 __FF7FILE__	//0x270
#endif
			DX_DRAWINDEXEDPRIMITIVE_BIS(
				lolo.hResult, lolo.lpD3DDevice2,
				D3DPT_TRIANGLELIST,
				D3DVT_LVERTEX,
				lolo.local_12,
				lolo.local_11,
				bp0c->lpwIndices,
				lolo.local_7,
				lolo.dwFlags,
				bp10
			);
		}//end while
	}
}

////////////////////////////////////////
//
////////////////////////////////////////

//dx_spr:prepare some render state?
void C_0066D95D(unsigned bp08, struct t_dx_sfx_e0 *bp0c) {
	struct {
		struct tTextureObj *bp_28;
		struct tRenderState *bp_24;
		struct tPalette *bp_20;
		struct tTextureObj *bp_1c;
		struct tRenderState *bp_18;
		struct tPalette *bp_14;
		void *bp_10;
		struct tPolygonInfo *bp_0c;
		struct t_f0 *bp_08;
		struct t_aa0 *bp_04;
	}lolo;

	lolo.bp_04 = C_00676578();
	lolo.bp_08 = C_00666BBE(lolo.bp_04);
	if(bp0c) {
		bp0c->f_34 = bp08;
		bp0c->f_90 = 0;
		bp0c->f_94 = 0;
		//-- --
		if(bp0c->dwPolygonType >= 0x12 && bp0c->dwPolygonType < 0x14) {//else 0066D9F3
			//-- line --
			bp0c->f_5c = 2;
			bp0c->f_60 = 2;
			bp0c->f_64 = 0x40;
			bp0c->f_68 = 4;
			bp0c->f_6c = bp0c->f_2c->f_68;//line
			//goto 0066DAA3
		} else {
			//-- triangle or quad --
			//-- indices list --
			if(bp0c->dwPolygonType <= 7) {//else 0066DA24
				if(bp0c->f_34 & BIT(1))//LH/RH related?
					lolo.bp_10 = bp0c->f_2c->f_58;//triangle[flag 1]
				else
					lolo.bp_10 = bp0c->f_2c->f_60;//triangle[flag 0]
				//goto 0066DA4B
			} else {
				if(bp0c->f_34 & BIT(1))//LH/RH related?
					lolo.bp_10 = bp0c->f_2c->f_5c;//quad[flag 1]
				else
					lolo.bp_10 = bp0c->f_2c->f_64;//quad[flag 0]
			}
			bp0c->f_58 = lolo.bp_10;
			//-- --
			if(bp0c->dwPolygonType <= 7) {
				//triangles
				bp0c->f_38 = 3;
				bp0c->f_3c = 3;
			} else {
				//quads
				bp0c->f_38 = 4;
				bp0c->f_3c = 6;
			}
			bp0c->f_40 = bp0c->f_38 * 0x20;//0x20 = sizeof(vertex)
			bp0c->f_44 = bp0c->f_3c * 2;//2 = sizeof(short)?
		}
		//-- --
		bp0c->f_48 = 0;
		switch(bp0c->dwPolygonType) {
			case DX_SFX_TYPE_08:
				bp0c->f_90 = lolo.bp_08->f_94;//state(sprite type 0/8)
				bp0c->f_94 = lolo.bp_08->f_a8;//render(sprite type 0/8)
			break;
			case DX_SFX_TYPE_0A:
				bp0c->f_90 = lolo.bp_08->f_98;//state(sprite type 2/0xa)
				bp0c->f_94 = lolo.bp_08->f_ac;//render(sprite type 2/0xa)
			break;
			case DX_SFX_TYPE_00:
				bp0c->f_90 = lolo.bp_08->f_94;//state(sprite type 0/8)
				bp0c->f_94 = lolo.bp_08->f_a8;//render(sprite type 0/8)
			break;
			case DX_SFX_TYPE_02:
				bp0c->f_90 = lolo.bp_08->f_98;//state(sprite type 2/0xa)
				bp0c->f_94 = lolo.bp_08->f_ac;//render(sprite type 2/0xa)
			break;
			case DX_SFX_TYPE_04: case DX_SFX_TYPE_06: case DX_SFX_TYPE_0C: case DX_SFX_TYPE_0E:
			case DX_SFX_TYPE_11:
				lolo.bp_0c = bp0c->f_14;
				if(lolo.bp_0c && lolo.bp_0c->f_34) {//else 0066DC6B
					lolo.bp_18 = lolo.bp_0c->f_34;
					lolo.bp_1c = lolo.bp_18->f_14;
					if(lolo.bp_1c) {//else 0066DC6B
						lolo.bp_14 = lolo.bp_1c->f_8c;
						if(lolo.bp_14) {//else 0066DC47
							if(
								(lolo.bp_14->dwPaletteCount == 1 || (bp0c->f_34 & BIT(15))) &&
								!(bp0c->f_34 & BIT(16))
							) {//else 0066DC17
								bp0c->f_90 = lolo.bp_08->f_a0;//state(sprite type 4/6/0xc/0xe/0x11)
								bp0c->f_94 = lolo.bp_08->f_b4;//render(sprite type 4/6/0xc/0xe/0x11)
								bp0c->f_48 = 1;
							} else {
								bp0c->f_90 = lolo.bp_08->f_a4;//state(sprite type 4/6/0xc/0xe/0x11)[bis]
								bp0c->f_94 = lolo.bp_08->f_b4;//render(sprite type 4/6/0xc/0xe/0x11)
								bp0c->f_48 = 2;
							}
						} else {
							bp0c->f_90 = lolo.bp_08->f_9c;//state(sprite type 4/6/0xc/0xe/0x11)[ter]
							bp0c->f_94 = lolo.bp_08->f_b0;//render(sprite type 4/6/0xc/0xe/0x11)[ter]
						}
					}
				}
			break;
			case DX_SFX_TYPE_09:
				bp0c->f_90 = lolo.bp_08->f_b8;//state(sprite type 1/9)
				bp0c->f_94 = lolo.bp_08->f_cc;//render(sprite type 1/9)
			break;
			case DX_SFX_TYPE_0B:
				bp0c->f_90 = lolo.bp_08->f_bc;//state(sprite type 3/0xb)
				bp0c->f_94 = lolo.bp_08->f_d0;//render(sprite type 3/0xb)
			break;
			case DX_SFX_TYPE_01:
				bp0c->f_90 = lolo.bp_08->f_b8;//state(sprite type 1/9)
				bp0c->f_94 = lolo.bp_08->f_cc;//render(sprite type 1/9)
			break;
			case DX_SFX_TYPE_03:
				bp0c->f_90 = lolo.bp_08->f_bc;//state(sprite type 3/0xb)
				bp0c->f_94 = lolo.bp_08->f_d0;//render(sprite type 3/0xb)
			break;
			case DX_SFX_TYPE_05: case DX_SFX_TYPE_07: case DX_SFX_TYPE_0D: case DX_SFX_TYPE_0F:
				lolo.bp_0c = bp0c->f_14;
				if(lolo.bp_0c && lolo.bp_0c->f_34) {//else 0066DE12
					lolo.bp_24 = lolo.bp_0c->f_34;
					lolo.bp_28 = lolo.bp_24->f_14;
					if(lolo.bp_28) {//else 0066DE12
						lolo.bp_20 = lolo.bp_28->f_8c;
						if(lolo.bp_20) {//else 0066DDEE
							if(
								(lolo.bp_20->dwPaletteCount == 1 || (bp0c->f_34 & BIT(15))) &&
								!(bp0c->f_34 & BIT(16))
							) {//else 0066DDBE
								bp0c->f_90 = lolo.bp_08->f_c4;//state(sprite type 5/7/0xd/0xf)
								bp0c->f_94 = lolo.bp_08->f_d8;//render(sprite type 5/7/0xd/0xf)
								bp0c->f_48 = 1;
							} else {
								bp0c->f_90 = lolo.bp_08->f_c8;//state(sprite type 5/7/0xd/0xf)[bis]
								bp0c->f_94 = lolo.bp_08->f_d8;//render(sprite type 5/7/0xd/0xf)
								bp0c->f_48 = 2;
							}
						} else {
							bp0c->f_90 = lolo.bp_08->f_c0;//state(sprite type 5/7/0xd/0xf)[ter]
							bp0c->f_94 = lolo.bp_08->f_d4;//render(sprite type 5/7/0xd/0xf)[ter]
						}
					}
				}
			break;
			case DX_SFX_TYPE_12://line flat
				bp0c->f_90 = lolo.bp_08->f_dc;//state(sprite type 0x12)
				bp0c->f_94 = lolo.bp_08->f_e4;//render(sprite type 0x12)
			break;
			case DX_SFX_TYPE_13://line gouraud
				bp0c->f_90 = lolo.bp_08->f_e0;//state(sprite type 0x13)
				bp0c->f_94 = lolo.bp_08->f_e8;//render(sprite type 0x13)
			break;
		}//end switch
	}
}

//[local]make polygon indices?
void C_0066DEB2(int bp08/*lh/rh flag?*/, int vertPerPoly/*bp0c*/, int indPerPoly/*bp10*/, int numPoly/*bp14*/, int firstVertex/*bp18*/, unsigned short *pInd/*bp1c*/) {
	int i;//local_1

	if(vertPerPoly == 3) {
		//-- triangle --
		if(bp08) {
			for(i = numPoly; i > 0; i --) {
				pInd[0] = firstVertex;
				pInd[1] = firstVertex + 1;
				pInd[2] = firstVertex + 2;
				//-- --
				pInd += indPerPoly;
				firstVertex += vertPerPoly;
			}
		} else {
			for(i = numPoly; i > 0; i --) {
				pInd[0] = firstVertex + 2;
				pInd[1] = firstVertex + 1;
				pInd[2] = firstVertex;
				//-- --
				pInd += indPerPoly;
				firstVertex += vertPerPoly;
			}
		}
	} else {
		//-- quad(2 triangles) --
		if(bp08) {
			for(i = numPoly; i > 0; i --) {
				pInd[0] = firstVertex;
				pInd[1] = firstVertex + 1;
				pInd[2] = firstVertex + 2;

				pInd[3] = firstVertex + 3;
				pInd[4] = firstVertex + 2;
				pInd[5] = firstVertex + 1;
				//-- --
				pInd += indPerPoly;
				firstVertex += vertPerPoly;
			}
		} else {
			for(i = numPoly; i > 0; i --) {
				pInd[0] = firstVertex + 2;
				pInd[1] = firstVertex + 1;
				pInd[2] = firstVertex + 0;

				pInd[3] = firstVertex + 3;
				pInd[4] = firstVertex + 1;
				pInd[5] = firstVertex + 2;
				//-- --
				pInd += indPerPoly;
				firstVertex += vertPerPoly;
			}
		}
	}
}

//[local]make polygon indices(2)?
void C_0066E06F(int numPoly/*bp08*/, unsigned short *pInd/*bp0c*/, struct t_dx_sfx_e0 *bp10) {
	int firstVertex;//local_1

	if(bp10) {
		firstVertex = bp10->f_8c->dwIndexCount;
		C_0066DEB2((bp10->f_34 & 2)?1:0, bp10->f_38, bp10->f_3c, numPoly, firstVertex, pInd);//[local]make polygon indices?
	}
}

//[local]make line indices?
void C_0066E0BE(int dwCount/*bp08*/, unsigned short *pInd/*bp0c*/) {
	int i;//local_1

	for(i = 0; i < dwCount; i ++) {
		pInd[0] = i * 2;
		pInd[1] = i * 2 + 1;
		pInd += 2;
	}//end for
}

//dx_spr:create lists of indices
void C_0066E104(int dwCount/*bp08*/,  struct t_dx_sfx_70 *bp0c) {
	struct {
		unsigned short *pInd;//local_2
		int indPerPoly;//local_1
	}lolo;

	if(bp0c) {
		//-- triangle[flag 1] --
		lolo.indPerPoly = 3;
		lolo.pInd = (unsigned short *)mem_calloc(dwCount * lolo.indPerPoly, sizeof(unsigned short), __FF7FILE__, 0x3c4);
		bp0c->f_58 = lolo.pInd;
		C_0066DEB2(1, 3, lolo.indPerPoly, dwCount, 0, lolo.pInd);//[local]make polygon indices?
		//-- quad[flag 1] --
		lolo.indPerPoly = 6;
		lolo.pInd = (unsigned short *)mem_calloc(dwCount * lolo.indPerPoly, sizeof(unsigned short), __FF7FILE__, 0x3c9);
		bp0c->f_5c = lolo.pInd;
		C_0066DEB2(1, 4, lolo.indPerPoly, dwCount, 0, lolo.pInd);//[local]make polygon indices?
		//-- triangle[flag 0] --
		lolo.indPerPoly = 3;
		lolo.pInd = (unsigned short *)mem_calloc(dwCount * lolo.indPerPoly, sizeof(unsigned short), __FF7FILE__, 0x3ce);
		bp0c->f_60 = lolo.pInd;
		C_0066DEB2(0, 3, lolo.indPerPoly, dwCount, 0, lolo.pInd);//[local]make polygon indices?
		//-- quad[flag 0] --
		lolo.indPerPoly = 6;
		lolo.pInd = (unsigned short *)mem_calloc(dwCount * lolo.indPerPoly, sizeof(unsigned short), __FF7FILE__, 0x3d3);
		bp0c->f_64 = lolo.pInd;
		C_0066DEB2(0, 4, lolo.indPerPoly, dwCount, 0, lolo.pInd);//[local]make polygon indices?
		//-- line --
		lolo.pInd = (unsigned short *)mem_calloc(dwCount * 2, sizeof(unsigned short), __FF7FILE__, 0x3d7);
		bp0c->f_68 = lolo.pInd;
		C_0066E0BE(dwCount, lolo.pInd);//[local]make line indices?
	}
}

/*0066E272*/int dx_spr_StartPolygon(int dwCount/*bp08*/, struct t_dx_sfx_e0 *bp0c) {
	struct {
		void *local_9;
		void *local_8;
		void *local_7;
		unsigned short *local_6;
		unsigned char *local_5;
		int dwCapacity;//local_4
		struct t_instance_8 *local_3;
		struct tIndexedVertices *local_2;
		int dwNoError;//local_1
	}lolo;

	lolo.dwNoError = 0;
	if(bp0c) {
		//-- out of sync? --
		lolo.local_3 = bp0c->f_30;
		if(bp0c->dwFrameCounter < lolo.local_3->dwFrameCounter) {
			bp0c->f_4c = 0;
			bp0c->dwCapacity = 0;
			bp0c->f_8c = 0;
			bp0c->dwLastPalette = -1;
			bp0c->dwFrameCounter = lolo.local_3->dwFrameCounter;
		}
		//-- alloc if necessary --
		if(dwCount > bp0c->dwCapacity) {//else 0066E479
			lolo.local_2 = (struct tIndexedVertices *)(lolo.local_7 = C_006A56F5(bp0c->f_2c->f_08));//heap:new element[recursive]
			lolo.local_2->f_30 = bp0c;
			lolo.local_2->pNext = bp0c->f_8c;
			bp0c->f_8c = lolo.local_2;
			lolo.local_2->dwPolygonCount = 0;
			lolo.local_2->dwVertexCount = 0;
			lolo.local_2->dwIndexCount = 0;
			if(dwCount > 0x20) {//else 0066E39B
				lolo.dwCapacity = dwCount;
				lolo.local_5 = (unsigned char *)(lolo.local_8 = C_006A594D(lolo.dwCapacity, bp0c->f_2c->f_0c));//heap:new elements[recursive]
				lolo.local_2->lpvVertices = (struct t_dx_rend_vertex_20 *)lolo.local_5;
				lolo.local_2->lpwIndices = (unsigned short *)(lolo.local_5 + lolo.dwCapacity * 0x80);//0x80==4 * sizeof(struct t_dx_rend_vertex_20)?
				lolo.local_2->lpbPalette = (unsigned char *)lolo.local_2->lpwIndices + lolo.dwCapacity * (8 * sizeof(unsigned short));
			} else {
				lolo.dwCapacity = 0x20;
				lolo.local_5 = (unsigned char *)(lolo.local_9 = C_006A594D(lolo.dwCapacity, bp0c->f_2c->f_0c));//heap:new elements[recursive]
				lolo.local_2->lpvVertices = (struct t_dx_rend_vertex_20 *)lolo.local_5;
				lolo.local_2->lpwIndices = (unsigned short *)(lolo.local_5 + 0x20 * 0x80);//0x80==4 * sizeof(struct t_dx_rend_vertex_20)?
				lolo.local_2->lpbPalette = (unsigned char *)lolo.local_2->lpwIndices + 0x20 * (8 * sizeof(unsigned short));
			}
			if(dwCount > 0x200) {
				lolo.local_6 = (unsigned short *)lolo.local_2->lpwIndices;
				C_0066E06F(lolo.dwCapacity, lolo.local_6, bp0c);//[local]make polygon indices(2)?
			} else {
				lolo.local_2->lpwIndices = (unsigned short *)bp0c->f_58;
			}
//0066E41F
			STUPID(lolo.local_2->f_10, lolo.local_2->lpvVertices);
			STUPID(lolo.local_2->f_1c, lolo.local_2->lpwIndices);
//0066E437
			lolo.local_2->f_24 = lolo.local_2->lpbPalette;
//0066E443
			STUPID(bp0c->f_80, lolo.local_2->f_10);
			STUPID(bp0c->f_84, lolo.local_2->f_1c);
//0066E461
			bp0c->lpbNextPalette = lolo.local_2->f_24;
			bp0c->dwCapacity = lolo.dwCapacity;
		}
		//-- --
		lolo.local_2 = bp0c->f_8c;
		lolo.local_2->dwPolygonCount += dwCount;
		bp0c->f_4c += dwCount;
		bp0c->dwCapacity -= dwCount;
//0066E4B2
		STUPID(bp0c->f_70, bp0c->f_80);
		STUPID(bp0c->f_74, bp0c->f_84);
//0066E4D0
		bp0c->lpbCurPalette = bp0c->lpbNextPalette;
		if(dwCount > 1) {
			bp0c->f_80 += bp0c->f_40 * dwCount;
			bp0c->f_84 += bp0c->f_44 * dwCount;
			bp0c->lpbNextPalette += dwCount;
			lolo.local_2->dwVertexCount += bp0c->f_38 * dwCount;
			lolo.local_2->dwIndexCount += bp0c->f_3c * dwCount;
		} else {
			bp0c->f_80 += bp0c->f_40;
			bp0c->f_84 += bp0c->f_44;
			bp0c->lpbNextPalette ++;
			lolo.local_2->dwVertexCount += bp0c->f_38;
			lolo.local_2->dwIndexCount += bp0c->f_3c;
		}
		lolo.dwNoError = 1;
	}

	return lolo.dwNoError;
}

void __0066E5E3(struct t_dx_sfx_e0 *bp08) {
	if(bp08)
		NEXT_POLYGON(bp08);
}

void __0066E600(struct t_dx_sfx_e0 *bp08) {
	if(bp08) {
		NEXT_POLYGON_PAL(bp08);
	}
}

/*0066E62C*/void dx_spr_Reset(struct t_dx_sfx_e0 *bp08) {
	if(bp08)
		bp08->dwFrameCounter = 0;
}

/*0066E641*/void dx_spr_Render(struct t_dx_sfx_e0 *bp08, struct t_aa0 *bp0c) {
	struct {
		struct tRenderState *local_4;
		struct t_instance_8 *local_3;
		struct tIndexedVertices *local_2;
		struct tPolygonInfo *local_1;
	}lolo;

	if(bp08) {
		lolo.local_3 = bp08->f_30;
		if(bp08->dwFrameCounter == lolo.local_3->dwFrameCounter) {
			lolo.local_1 = bp08->f_14;
			//-- "dx_3d2d" --
			lolo.local_4 = lolo.local_1->f_34;
			if(bp0c->dwUse_3D2D && lolo.local_4 && lolo.local_4->dwUse_3D2D) {
				C_0066695C(bp08, bp0c);//dx_3d2d:...
				return;
			}
			//-- --
			lolo.local_2 = bp08->f_8c;
			if(lolo.local_2 && bp08->f_90) {
				bp08->f_90(lolo.local_1, lolo.local_2, bp0c);//set render state
				do {
					bp08->f_94(lolo.local_1, lolo.local_2, bp0c);//render
					lolo.local_2 = lolo.local_2->pNext;
				} while(lolo.local_2);
			}
			//-- --
		}
	}
}

//dx_spr:set some matrix?[for submarine]
void C_0066E70A(int bp08, LPD3DMATRIX bp0c, struct t_dx_sfx_e0 *bp10) {
	if(bp10) {
		bp10->f_98 = bp08;
		if(bp08)
			bp10->f_9c = bp0c;
		else
			bp10->f_a0 = *bp0c;
	}
}

/*0066E74C*/int dx_spr_StartLine(int dwCount/*bp08*/, struct t_dx_sfx_e0 *bp0c) {
	struct {
		void *local_9;
		void *local_8;
		void *local_7;
		unsigned short *local_6;
		unsigned char *local_5;
		int dwCapacity;//local_4
		struct t_instance_8 *local_3;
		struct tIndexedVertices *local_2;
		int dwNoError;//local_1
	}lolo;

	lolo.dwNoError = 0;
	if(bp0c) {
		//-- out of sync? --
		lolo.local_3 = bp0c->f_30;
		if(bp0c->dwFrameCounter < lolo.local_3->dwFrameCounter) {
			bp0c->f_4c = 0;
			bp0c->dwCapacity = 0;
			bp0c->f_8c = 0;
			//
			bp0c->dwFrameCounter = lolo.local_3->dwFrameCounter;
		}
		//-- alloc if necessary --
		if(dwCount > bp0c->dwCapacity) {//else 0066E903
			lolo.local_2 = (struct tIndexedVertices *)(lolo.local_7 = C_006A56F5(bp0c->f_2c->f_08));//heap:new element[recursive]
			lolo.local_2->f_30 = bp0c;
			lolo.local_2->pNext = bp0c->f_8c;
			bp0c->f_8c = lolo.local_2;
			lolo.local_2->dwPolygonCount = 0;
			lolo.local_2->dwVertexCount = 0;
			lolo.local_2->dwIndexCount = 0;
			if(dwCount > 0x20) {//else 0066E857
				lolo.dwCapacity = dwCount;
				lolo.local_5 = (unsigned char *)(lolo.local_8 = C_006A594D(lolo.dwCapacity, bp0c->f_2c->f_0c));//heap:new elements[recursive]
				lolo.local_2->lpvVertices = (struct t_dx_rend_vertex_20 *)lolo.local_5;
				lolo.local_2->lpwIndices = (unsigned short *)(lolo.local_5 + lolo.dwCapacity * 0x80);
				//
			} else {
				lolo.dwCapacity = 0x20;
				lolo.local_5 = (unsigned char *)(lolo.local_9 = C_006A594D(lolo.dwCapacity, bp0c->f_2c->f_0c));//heap:new elements[recursive]
				lolo.local_2->lpvVertices = (struct t_dx_rend_vertex_20 *)lolo.local_5;
				lolo.local_2->lpwIndices = (unsigned short *)(lolo.local_5 + 0x20 * 0x80);
				//
			}
			if(dwCount > 0x200) {
				lolo.local_6 = (unsigned short *)lolo.local_2->lpwIndices;
				C_0066E0BE(lolo.dwCapacity, lolo.local_6);//[local]make line indices?
			} else {
				lolo.local_2->lpwIndices = (unsigned short *)bp0c->f_6c;
			}
//0066E8C4
			STUPID(lolo.local_2->f_10, lolo.local_2->lpvVertices);
			STUPID(lolo.local_2->f_1c, lolo.local_2->lpwIndices);
//
			//
//0066E8DC
			STUPID(bp0c->f_80, lolo.local_2->f_10);
			STUPID(bp0c->f_84, lolo.local_2->f_1c);
//
			//
			bp0c->dwCapacity = lolo.dwCapacity;
		}
		//-- --
		lolo.local_2 = bp0c->f_8c;
		lolo.local_2->dwPolygonCount += dwCount;
		bp0c->f_4c += dwCount;
		bp0c->dwCapacity -= dwCount;
//0066E93C
		STUPID(bp0c->f_70, bp0c->f_80);
		STUPID(bp0c->f_74, bp0c->f_84);
//0066E95A
		bp0c->lpbCurPalette = bp0c->lpbNextPalette;
		if(dwCount > 1) {
			bp0c->f_80 += bp0c->f_64 * dwCount;
			bp0c->f_84 += bp0c->f_68 * dwCount;
			//
			lolo.local_2->dwVertexCount += bp0c->f_5c * dwCount;
			lolo.local_2->dwIndexCount += bp0c->f_60 * dwCount;
		} else {
			bp0c->f_80 += bp0c->f_64;
			bp0c->f_84 += bp0c->f_68;
			//
			lolo.local_2->dwVertexCount += bp0c->f_5c;
			lolo.local_2->dwIndexCount += bp0c->f_60;
		}
		lolo.dwNoError = 1;
	}

	return lolo.dwNoError;
}

////////////////////////////////////////
//unused/test stuff?
////////////////////////////////////////

void __0066EA3F(struct t_dx_sfx_e0 *bp08) {
	if(bp08)
		bp08->f_70.asUnsignedChar += bp08->f_64;
}

//dx_spr:render 2 test quads[unused]
void __0066EA5C(struct t_dx_sfx_e0 *bp08) {
	struct {
//		struct t_dx_rend_vertex_20 *local_15[4];
//		struct t_dx_rend_vertex_20 *local_11[4];
		float fZ;//local_7
		float fY;//local_6
		float fX;//local_5
		float fHeight;//local_4
		float fWidth;//local_3
		unsigned dwColor;//local_2
		int dwPolyCount;//local_1
	}lolo;

	lolo.dwPolyCount = 2;
	if(dx_spr_StartPolygon(lolo.dwPolyCount, bp08)) {
		lolo.fX = 300.0f;
		lolo.fY = 300.0f;
		lolo.fZ = 0.2f;
		lolo.fWidth = 100.0f;
		lolo.fHeight = 100.0f;
		//
		lolo.dwColor = 0xff000080;
		MK_VERTEX_NOTEXTURE(bp08, 0, lolo.fX, lolo.fY, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000);
		lolo.dwColor = 0xff008000;
		MK_VERTEX_NOTEXTURE(bp08, 1, lolo.fX, lolo.fY + lolo.fHeight, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000);
		lolo.dwColor = 0xff800000;
		MK_VERTEX_NOTEXTURE(bp08, 2, lolo.fX + lolo.fWidth, lolo.fY, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000);
		lolo.dwColor = 0xff808080;
		MK_VERTEX_NOTEXTURE(bp08, 3, lolo.fX + lolo.fWidth, lolo.fY + lolo.fHeight, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000);
		//
		NEXT_POLYGON(bp08);
		lolo.fX += 50.0f;
		lolo.fY += 50.0f;
		//
		lolo.dwColor = 0xff00ff00;
		//
		MK_QUAD_2D_NOTEXTURE(lolo.fX, lolo.fY, lolo.fWidth, lolo.fHeight, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000, bp08);
		//
		dx_spr_Render(bp08, C_00676578());
		dx_spr_Reset(bp08);
	}
}

//dx_spr:render 4 test quads[unused]
void __0066ED3D(struct t_dx_sfx_e0 *bp08) {
	struct {
		//struct t_dx_rend_vertex_20 *local_31[4];
		//struct t_dx_rend_vertex_20 *local_27[4];
		//struct t_dx_rend_vertex_20 *local_23[4];
		//struct t_dx_rend_vertex_20 *local_19[4];
		float fTexHeight;//local_15
		float local_14;
		float fTexWidth;//local_13
		float fWidth;//local_12
		float fY;//local_11
		float fX;//local_10
		float fHeight;//local_9
		float local_8;
		DECL_unsigned_char(c_1);//local_7
		float fV0;//local_6
		float fU0;//local_5
		unsigned dwColor;//local_4
		DECL_unsigned_char(c_0);//local_3
		DECL_unsigned_char(c_2);//local_2
		int dwPolyCount;//local_1
	}lolo;

	lolo.dwPolyCount = 4;
	if(dx_spr_StartPolygon(lolo.dwPolyCount, bp08)) {
		lolo.fX = 100.0f;
		lolo.fY = 200.0f;
		lolo.fWidth = 0.2f;
		lolo.local_14 = 1.0f;
		lolo.local_8 = 100.0f;
		lolo.fHeight = 100.0f;
		lolo.fU0 = 0;
		lolo.fV0 = 0;
		lolo.fTexWidth = 1.0f;
		lolo.fTexHeight = 1.0f;
		//
		lolo.dwColor = 0xff0000ff;
		MK_VERTEX(bp08, 0, lolo.fX, lolo.fY, lolo.fWidth, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0, lolo.fV0);
		lolo.dwColor = 0xff00ff00;
		MK_VERTEX(bp08, 1, lolo.fX, lolo.fY + lolo.fHeight, lolo.fWidth, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0, lolo.fV0 + lolo.fTexHeight);
		lolo.dwColor = 0xffff0000;
		MK_VERTEX(bp08, 2, lolo.fX + lolo.local_8, lolo.fY, lolo.fWidth, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0 + lolo.fTexWidth, lolo.fV0);
		lolo.dwColor = 0xffffffff;
		MK_VERTEX(bp08, 3, lolo.fX + lolo.local_8, lolo.fY + lolo.fHeight, lolo.fWidth, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0 + lolo.fTexWidth, lolo.fV0 + lolo.fTexHeight);
		NEXT_POLYGON(bp08);
		//-- --
		lolo.fX += 50.0f;
		lolo.fY += 50.0f;
		lolo.dwColor = 0xff00ff00;
		//
		MK_VERTEX(bp08, 0, lolo.fX, lolo.fY, lolo.fWidth, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0, lolo.fV0);
		MK_VERTEX(bp08, 1, lolo.fX, lolo.fY + lolo.fHeight, lolo.fWidth, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0, lolo.fV0 + lolo.fTexHeight);
		MK_VERTEX(bp08, 2, lolo.fX + lolo.local_8, lolo.fY, lolo.fWidth, 1.0f, 0xff0000ff, 0xff000000, lolo.fU0 + lolo.fTexWidth, lolo.fV0);
		MK_VERTEX(bp08, 3, lolo.fX + lolo.local_8, lolo.fY + lolo.fHeight, lolo.fWidth, 1.0f, 0xff0000ff, 0xff000000, lolo.fU0 + lolo.fTexWidth, lolo.fV0 + lolo.fTexHeight);
		NEXT_POLYGON(bp08);
		//-- --
		lolo.fX += 50.0f;
		lolo.fY += 50.0f;
		lolo.c_0 = 0x80; lolo.c_1 = 0; lolo.c_2 = 0;//[unused]
		//
		lolo.dwColor = 0xff0000ff;
		MK_VERTEX(bp08, 0, lolo.fX, lolo.fY, lolo.fWidth, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0, lolo.fV0);
		lolo.dwColor = 0xff00ff00;
		MK_VERTEX(bp08, 1, lolo.fX, lolo.fY + lolo.fHeight, lolo.fWidth, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0, lolo.fV0 + lolo.fTexHeight);
		lolo.dwColor = 0xffff0000;
		MK_VERTEX(bp08, 2, lolo.fX + lolo.local_8, lolo.fY, lolo.fWidth, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0 + lolo.fTexWidth, lolo.fV0);
		lolo.dwColor = 0xffffffff;
		MK_VERTEX(bp08, 3, lolo.fX + lolo.local_8, lolo.fY + lolo.fHeight, lolo.fWidth, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0 + lolo.fTexWidth, lolo.fV0 + lolo.fTexHeight);
		NEXT_POLYGON(bp08);
		//-- --
		lolo.fX += 50.0f;
		lolo.fY += 50.0f;
		//
		lolo.dwColor = 0xff0000ff;
		MK_VERTEX(bp08, 0, lolo.fX, lolo.fY, lolo.fWidth, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0, lolo.fV0);
		lolo.dwColor = 0xff00ff00;
		MK_VERTEX(bp08, 1, lolo.fX, lolo.fY + lolo.fHeight, lolo.fWidth, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0, lolo.fV0 + lolo.fTexHeight);
		lolo.dwColor = 0xffff0000;
		MK_VERTEX(bp08, 2, lolo.fX + lolo.local_8, lolo.fY, lolo.fWidth, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0 + lolo.fTexWidth, lolo.fV0);
		lolo.dwColor = 0xffffffff;
		MK_VERTEX(bp08, 3, lolo.fX + lolo.local_8, lolo.fY + lolo.fHeight, lolo.fWidth, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0 + lolo.fTexWidth, lolo.fV0 + lolo.fTexHeight);
		//-- --
		dx_spr_Render(bp08, C_00676578());
		dx_spr_Reset(bp08);
	}
}

//dx_spr:render 1 test triangle[unused]
void __0066F455(struct t_dx_sfx_e0 *bp08) {
	struct {
		//struct t_dx_rend_vertex_20 *local_15[3];
		float fTexHeight;//local_12
		float local_11;
		float fTexWidth;//local_10
		float fZ;//local_9
		float fY;//local_8
		float fX;//local_7
		float fHeight;//local_6
		float fWidth;//local_5
		float fV0;//local_4
		float fU0;//local_3
		unsigned dwColor;//local_2
		int dwPolyCount;//local_1
	}lolo;

	lolo.dwPolyCount = 1;
	if(dx_spr_StartPolygon(lolo.dwPolyCount, bp08)) {
		lolo.fX = 200.0f;
		lolo.fY = 100.0f;
		lolo.fZ = 0.2f;
		lolo.local_11 = 1.0f;
		lolo.fWidth = 100.0f;
		lolo.fHeight = 100.0f;
		lolo.fU0 = 0;
		lolo.fV0 = 0;
		lolo.fTexWidth = 1.0f;
		lolo.fTexHeight = 1.0f;
		lolo.dwColor = 0xff0000ff;
		MK_VERTEX(bp08, 0, lolo.fX, lolo.fY, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0, lolo.fV0);
		lolo.dwColor = 0xff00ff00;
		MK_VERTEX(bp08, 1, lolo.fX, lolo.fY + lolo.fHeight, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0, lolo.fV0 + lolo.fTexHeight);
		lolo.dwColor = 0xffff0000;
		MK_VERTEX(bp08, 2, lolo.fX + lolo.fWidth, lolo.fY, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0 + lolo.fTexWidth, lolo.fV0);
		//-- --
		dx_spr_Render(bp08, C_00676578());
		dx_spr_Reset(bp08);
	}
}

//dx_spr:render tiles[unused]
void __0066F5FF(struct t_dx_sfx_e0 *bp08) {
	struct {
		//int j_bis;//local_34
		//int dwy_bis;//local_33
		//int dwX_bis;//local_32
		//int i_bis;//local_31
		//struct t_dx_rend_vertex_20 *local_30[4];
		//struct t_dx_rend_vertex_20 *local_26[4];
		//struct t_dx_rend_vertex_20 *local_22[4];
		//struct t_dx_rend_vertex_20 *local_18[4];
		int j;//local_14
		float fTexHeight;//local_13
		float local_12;
		float fTexWidth;//local_11
		int dwPolyCount;//local_10
		float fZ;//local_9
		float fY;//local_8
		float fX;//local_7
		float fHeight;//local_6
		float fWidth;//local_5
		float fV0;//local_4
		float fU0;//local_3
		unsigned dwColor;//local_2
		int i;//local_1
	}lolo;

	if(bp08->dwPolygonType != DX_SFX_TYPE_11) {//else 0066FF73
		if(0) {//else 0066FAAB
			//-- --
			lolo.dwPolyCount = 14 * 20;
			lolo.fZ = 0.9f;
			lolo.local_12 = 1.0f;
			lolo.fWidth = 32.0f; lolo.fHeight = 32.0f;
			lolo.fU0 = 0; lolo.fV0 = 0;
			lolo.fTexWidth = 0.25f; lolo.fTexHeight = 0.5f;
			lolo.fY = 0;
			for(lolo.i = 0; lolo.i < 14; lolo.i ++) {
				lolo.fX = 0;
				for(lolo.j = 0; lolo.j < 20; lolo.j ++) {
					if(dx_spr_StartPolygon(1, bp08)) {//else 0066F83E
						lolo.dwColor = 0xff0000ff;
						MK_VERTEX(bp08, 0, lolo.fX, lolo.fY, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0, lolo.fV0);
						lolo.dwColor = 0xff00ff00;
						MK_VERTEX(bp08, 1, lolo.fX, lolo.fY + lolo.fHeight, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0, lolo.fV0 + lolo.fTexHeight);
						lolo.dwColor = 0xffff0000;
						MK_VERTEX(bp08, 2, lolo.fX + lolo.fWidth, lolo.fY, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0 + lolo.fTexWidth, lolo.fV0);
						lolo.dwColor = 0xffffffff;
						MK_VERTEX(bp08, 3, lolo.fX + lolo.fWidth, lolo.fY + lolo.fHeight, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0 + lolo.fTexWidth, lolo.fV0 + lolo.fTexHeight);
					}
					lolo.fX += 32.0f;
				}//end for
				lolo.fY += 32.0f;
			}//end for
			dx_spr_Render(bp08, C_00676578());
			dx_spr_Reset(bp08);
			//-- --
			lolo.dwPolyCount = 14 * 20;
			//
			//
			//
			//
			//
			lolo.fY = 0;
			for(lolo.i = 0; lolo.i < 14; lolo.i ++) {
				lolo.fX = 0;
				for(lolo.j = 0; lolo.j < 20; lolo.j ++) {
					if(dx_spr_StartPolygon(1, bp08)) {//else 0066FA66
						lolo.dwColor = 0xff0000ff;
						MK_VERTEX(bp08, 0, lolo.fX, lolo.fY, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0, lolo.fV0);
						lolo.dwColor = 0xff00ff00;
						MK_VERTEX(bp08, 1, lolo.fX, lolo.fY + lolo.fHeight, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0, lolo.fV0 + lolo.fTexHeight);
						lolo.dwColor = 0xffff0000;
						MK_VERTEX(bp08, 2, lolo.fX + lolo.fWidth, lolo.fY, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0 + lolo.fTexWidth, lolo.fV0);
						lolo.dwColor = 0xffffffff;
						MK_VERTEX(bp08, 3, lolo.fX + lolo.fWidth, lolo.fY + lolo.fHeight, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0 + lolo.fTexWidth, lolo.fV0 + lolo.fTexHeight);
					}
					lolo.fX += 32.0f;
				}//end for
				lolo.fY += 32.0f;
			}//end for
			dx_spr_Render(bp08, C_00676578());
			dx_spr_Reset(bp08);
			//-- --
		} else {
			//-- --
			lolo.dwPolyCount = 14 * 20;
			if(dx_spr_StartPolygon(lolo.dwPolyCount, bp08)) {//else 0066FD32
				SET_PALETTE(bp08, 0);
				lolo.fZ = 0.9f;
				lolo.local_12 = 1.0f;
				lolo.fWidth = 32.0f; lolo.fHeight = 32.0f;
				lolo.fU0 = 0; lolo.fV0 = 0;
				lolo.fTexWidth = 0.25f; lolo.fTexHeight = 0.5f;
				lolo.fY = 0;
				for(lolo.i = 0; lolo.i < 14; lolo.i ++) {
					lolo.fX = 0;
					for(lolo.j = 0; lolo.j < 20; lolo.j ++) {
						lolo.dwColor = 0xffff0000;//?!?
						lolo.dwColor = 0xff00ff00;//?!?
						lolo.dwColor = 0xff0000ff;//?!?
						lolo.dwColor = 0xffffffff;
						MK_QUAD_2D(lolo.fX, lolo.fY, lolo.fWidth, lolo.fHeight, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0, lolo.fV0, lolo.fTexWidth, lolo.fTexHeight, bp08);
						//
						NEXT_POLYGON(bp08);
						lolo.fX += 32.0f;
					}//end for
					lolo.fY += 32.0f;
				}//end for
				dx_spr_Render(bp08, C_00676578());
				dx_spr_Reset(bp08);
			}
			//-- --
			lolo.dwPolyCount = 14 * 20;
			if(dx_spr_StartPolygon(lolo.dwPolyCount, bp08)) {//else 0066FF6E
				//
				//
				//
				//
				//
				//
				//
				lolo.fY = 0;
				for(lolo.i = 0; lolo.i < 14; lolo.i ++) {
					lolo.fX = 0;
					for(lolo.j = 0; lolo.j < 20; lolo.j ++) {
						lolo.dwColor = 0xffff0000;//?!?
						lolo.dwColor = 0xff00ff00;//?!?
						lolo.dwColor = 0xff0000ff;//?!?
						lolo.dwColor = 0xffffffff;
						MK_QUAD_2D(lolo.fX, lolo.fY, lolo.fWidth, lolo.fHeight, lolo.fZ, 1.0f, lolo.dwColor, 0xff000000, lolo.fU0, lolo.fV0, lolo.fTexWidth, lolo.fTexHeight, bp08);
						//
						NEXT_POLYGON(bp08);
						lolo.fX += 32.0f;
					}//end for
					lolo.fY += 32.0f;
				}//end for
				dx_spr_Render(bp08, C_00676578());
				dx_spr_Reset(bp08);
			}
			//-- --
		}
//0066FF6E	goto 006700CF
	} else {
		struct {
			int j_bis;//local_34
			int dwy_bis;//local_33
			int dwX_bis;//local_32
			int i_bis;//local_31
		}lolo2;

		//-- --
		lolo2.dwy_bis = 0;
		for(lolo2.i_bis = 0; lolo2.i_bis < 14; lolo2.i_bis ++) {
			lolo2.dwX_bis = 0;
			for(lolo2.j_bis = 0; lolo2.j_bis < 20; lolo2.j_bis ++) {
				C_00672FBC(lolo2.dwX_bis, lolo2.dwy_bis, 0, 0, bp08);//dx_sfx:make some quad(5)
				lolo2.dwX_bis += 32;
			}//end for
			lolo2.dwy_bis += 32;
		}//end for
		C_00660E6A(bp08, C_00676578());//G_DRV_80:render "struct t_dx_sfx_e0 *"(through "G_DRV_78")?
		C_006716CD(bp08);//dx_sfx:reset something(2)?
		C_006716F5(bp08);//dx_sfx:reset something?
		//-- do the same thing twice? --
		lolo2.dwy_bis = 0;
		for(lolo2.i_bis = 0; lolo2.i_bis < 14; lolo2.i_bis ++) {
			lolo2.dwX_bis = 0;
			for(lolo2.j_bis = 0; lolo2.j_bis < 20; lolo2.j_bis ++) {
				C_00672FBC(lolo2.dwX_bis, lolo2.dwy_bis, 0, 0, bp08);//dx_sfx:make some quad(5)
				lolo2.dwX_bis += 32;
			}//end for
			lolo2.dwy_bis += 32;
		}//end for
		C_00660E6A(bp08, C_00676578());//G_DRV_80:render "struct t_dx_sfx_e0 *"(through "G_DRV_78")?
		C_006716CD(bp08);//dx_sfx:reset something(2)?
		C_006716F5(bp08);//dx_sfx:reset something?
		//-- --
	}
}
