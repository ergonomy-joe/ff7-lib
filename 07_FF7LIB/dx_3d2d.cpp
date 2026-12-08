/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\dx_3d2d.cpp"

#include "../ff7.h"
////////////////////////////////////////
struct tRenderState *D_00D8E488;
////////////////////////////////////////
struct t_dx_3d2d_f0 {//size 0xf0
	/*00*/int f_00;
	/*04*/float f_04;
	/*08*/struct tPolygonInfo *f_08;
	/*0c*/struct tIndexedPrimitives *f_0c;
	/*10*/int dwPalette;
	/*14*/struct tRenderState *f_14;
	/*18*/void *f_18;
	/*1c*/D3DMATRIX f_1c;
	/*5c*/LPD3DMATRIX f_5c;
	/*60*/struct tMatrixInfo *f_60;
	/*64*/struct t_dx_sfx_e0 *f_64;
	/*68*/struct t_dx_rend_vertex_20 *f_68;
	/*6c*/unsigned short *lpwIndices;
	/*70*/struct t_dx_rend_vertex_20 lpvVertices[4];
};

struct t_dx_3d2d_28 {//size 0x28
	/*00*/int f_00;
	/*04*/char __04[4];
	/*08*/int dwZMax; float fZMax;
	/*10*/int dwIndexMax; float fIndexMax;
	/*18*/int f_18;//flag "depthtest"
	/*1c*/int f_1c;//flag "layer"/"isTransparent"?
	/*20*/struct t_heap_3c *f_20;
	/*24*/struct t_sort_20 *f_24;
};
////////////////////////////////////////
//2D triangle?
#define DX_3D2D_TYPE_0 0
//quad?
#define DX_3D2D_TYPE_1 1
//sprite triangle?
#define DX_3D2D_TYPE_2 2
//sprite quad?
#define DX_3D2D_TYPE_3 3
//?
#define DX_3D2D_TYPE_4 4
//?
#define DX_3D2D_TYPE_5 5
////////////////////////////////////////
#define ORIENTATION_TEST_1(v0,v1,v2) (           \
	((v0)->x - (v1)->x) * ((v2)->y - (v1)->y) <= \
	((v0)->y - (v1)->y) * ((v2)->x - (v1)->x)    \
)

#define ORIENTATION_TEST_2(v0,v1,v2) (           \
	((v0)->x - (v1)->x) * ((v2)->y - (v1)->y) >= \
	((v0)->y - (v1)->y) * ((v2)->x - (v1)->x)    \
)
////////////////////////////////////////
int __00664E90(struct t_dx_3d2d_14 *bp08, struct t_dx_3d2d_14 *bp0c, struct t_dx_3d2d_14 *bp10) {
	return ORIENTATION_TEST_1(bp08, bp0c, bp10);
}

//[local]render(DX_3D2D_TYPE_0,DX_3D2D_TYPE_1)
void C_00664EE4(struct t_dx_3d2d_f0 *bp08) {
	struct {
		HRESULT hResult;//local_7
		struct tIndexedPrimitives *local_6;
		int local_5;
		struct tTextureObj *local_4;
		LPDIRECT3DDEVICE2 lpD3DDevice2;//local_3
		struct tRenderState *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	lolo.lpD3DDevice2 = lolo.local_1->lpD3DDevice2;
	//
	lolo.local_2 = bp08->f_14;
	if(lolo.local_2) {
		lolo.local_4 = lolo.local_2->f_14;
		//-- try restore surface ? --
		if(lolo.local_4 && lolo.local_4->f_08) {
			lolo.local_5 = lolo.local_4->f_08->IsLost();
			if(lolo.local_5 == DDERR_SURFACELOST)
				lolo.local_2->f_14 = C_006888B2(lolo.local_4);//dx_graph:restore/reload texture[called after DDERR_SURFACELOST]?
			if(0);
			C_0068B239(bp08->dwPalette, lolo.local_2);//dx_rendi:change palette?
		}
		if(D_00D8E488 != lolo.local_2) {
			D_00D8E488 = lolo.local_2;
			C_00660D46(lolo.local_2, lolo.local_1);//G_DRV_68:SetRenderState
		}
	}
	lolo.local_6 = bp08->f_0c;
#if (_MSC_VER < 1500)
#line 0x7a __FF7FILE__	//0x7b
#endif
	DX_DRAWINDEXEDPRIMITIVE(lolo.hResult, lolo.lpD3DDevice2, D3DPT_TRIANGLELIST, D3DVT_TLVERTEX, bp08->lpvVertices, lolo.local_6->dwVertexCount, lolo.local_6->lpwIndices, lolo.local_6->dwIndexCount, lolo.local_6->dwFlags, lolo.local_1);
}

//[local]render(DX_3D2D_TYPE_4)
void C_00665018(struct t_dx_3d2d_f0 *bp08) {
	struct {
		HRESULT hResult;//local_10
		int local_9;
		struct tTextureObj *local_8;
		LPDIRECT3DDEVICE2 lpD3DDevice2;//local_7
		struct tMatrixInfo *local_6;
		struct tIndexedPrimitives *local_5;
		struct tRenderState *local_4;
		struct t_aa0 *local_3;
		LPD3DMATRIX local_2;
		struct tPolygonInfo *local_1;
	}lolo;

	lolo.local_3 = C_00676578();
	lolo.lpD3DDevice2 = lolo.local_3->lpD3DDevice2;
	lolo.local_1 = bp08->f_08;
	lolo.local_5 = bp08->f_0c;
	lolo.local_4 = bp08->f_14;
	lolo.local_6 = bp08->f_60;
	if(bp08->f_5c)
		lolo.local_2 = bp08->f_5c;
	else
		lolo.local_2 = &(bp08->f_1c);
	if(lolo.local_4) {
		lolo.local_8 = lolo.local_4->f_14;
		//-- try restore surface ? --
		if(lolo.local_8 && lolo.local_8->f_08) {
			lolo.local_9 = lolo.local_8->f_08->IsLost();
			if(lolo.local_9 == DDERR_SURFACELOST)
				lolo.local_4->f_14 = C_006888B2(lolo.local_8);//dx_graph:restore/reload texture[called after DDERR_SURFACELOST]?
			if(0);
			C_0068B239(bp08->dwPalette, lolo.local_4);//dx_rendi:change palette?
		}
		if(D_00D8E488 != lolo.local_4) {
			D_00D8E488 = lolo.local_4;
			C_00660D46(lolo.local_4, lolo.local_3);//G_DRV_68:SetRenderState
		}
	}
	if(lolo.local_5) {
		if(lolo.local_6 && lolo.local_6->f_20)
			lolo.lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, lolo.local_2);
		if(lolo.local_1->dwClipped == 0)
			lolo.local_5->dwFlags |= D3DDP_DONOTCLIP;//4
		else
			lolo.local_5->dwFlags &= ~D3DDP_DONOTCLIP;//4
#if (_MSC_VER < 1500)
#line 0x129 __FF7FILE__	//0x12a
#endif
		DX_DRAWINDEXEDPRIMITIVE(lolo.hResult, lolo.lpD3DDevice2, lolo.local_5->d3dptPrimitiveType, lolo.local_5->dwVertexTypeDesc, lolo.local_5->lpvVertices, lolo.local_5->dwVertexCount, lolo.local_5->lpwIndices, lolo.local_5->dwIndexCount, lolo.local_5->dwFlags, lolo.local_3);
	}
}

//[local]render(DX_3D2D_TYPE_5)
void C_006651DF(struct t_dx_3d2d_f0 *bp08) {
	struct {
		HRESULT hResult;//local_6
		int local_5;
		struct tTextureObj *local_4;
		LPDIRECT3DDEVICE2 lpD3DDevice2;//local_3
		struct tRenderState *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	lolo.lpD3DDevice2 = lolo.local_1->lpD3DDevice2;
	//
	lolo.local_2 = bp08->f_14;
	if(lolo.local_2) {
		lolo.local_4 = lolo.local_2->f_14;
		//-- try restore surface ? --
		if(lolo.local_4 && lolo.local_4->f_08) {
			lolo.local_5 = lolo.local_4->f_08->IsLost();
			if(lolo.local_5 == DDERR_SURFACELOST)
				lolo.local_2->f_14 = C_006888B2(lolo.local_4);//dx_graph:restore/reload texture[called after DDERR_SURFACELOST]?
			if(0);
			C_0068B239(bp08->dwPalette, lolo.local_2);//dx_rendi:change palette?
		}
		if(D_00D8E488 != lolo.local_2) {
			D_00D8E488 = lolo.local_2;
			C_00660D46(lolo.local_2, lolo.local_1);//G_DRV_68:SetRenderState
		}
	}
	//
#if (_MSC_VER < 1500)
#line 0x199 __FF7FILE__	//0x19a
#endif
	DX_DRAWPRIMITIVE(lolo.hResult, lolo.lpD3DDevice2, D3DPT_TRIANGLELIST, D3DVT_TLVERTEX, bp08->lpvVertices, 3, D3DDP_DONOTUPDATEEXTENTS/*8*/, lolo.local_1);
}

//[local]render(DX_3D2D_TYPE_2,DX_3D2D_TYPE_3)
void C_006652F5(struct t_dx_3d2d_f0 *bp08) {
	struct {
		HRESULT hResult;//local_7
		int local_6;
		struct tTextureObj *local_5;
		LPDIRECT3DDEVICE2 lpD3DDevice2;//local_4
		struct t_dx_sfx_e0 *local_3;
		struct tRenderState *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	lolo.lpD3DDevice2 = lolo.local_1->lpD3DDevice2;
	lolo.local_3 = bp08->f_64;
	lolo.local_2 = lolo.local_3->f_14->f_34;
	if(lolo.local_2) {
		lolo.local_5 = lolo.local_2->f_14;
		//-- try restore surface ? --
		if(lolo.local_5 && lolo.local_5->f_08) {
			lolo.local_6 = lolo.local_5->f_08->IsLost();
			if(lolo.local_6 == DDERR_SURFACELOST)
				lolo.local_2->f_14 = C_006888B2(lolo.local_5);//dx_graph:restore/reload texture[called after DDERR_SURFACELOST]?
			if(0);
			C_0068B239(bp08->dwPalette, lolo.local_2);//dx_rendi:change palette?
		}
		if(D_00D8E488 != lolo.local_2) {
			D_00D8E488 = lolo.local_2;
			C_00660D46(lolo.local_2, lolo.local_1);//G_DRV_68:SetRenderState
		}
	}
	//
#if (_MSC_VER < 1500)
#line 0x20d __FF7FILE__	//0x20e
#endif
	DX_DRAWINDEXEDPRIMITIVE(lolo.hResult, lolo.lpD3DDevice2, D3DPT_TRIANGLELIST, D3DVT_TLVERTEX, bp08->f_68, lolo.local_3->f_38, bp08->lpwIndices, lolo.local_3->f_3c, D3DDP_DONOTUPDATEEXTENTS/*8*/, lolo.local_1);
}

//GRAPHIC_0_90?(callback for sort)
void C_0066542A(int bp08, int _p0c) {
	struct t_dx_3d2d_f0 *local_1;

	local_1 = (struct t_dx_3d2d_f0 *)bp08;
	switch(local_1->f_00) {
		case DX_3D2D_TYPE_0: C_00664EE4(local_1); break;//[local]render(DX_3D2D_TYPE_0,DX_3D2D_TYPE_1)
		case DX_3D2D_TYPE_1: C_00664EE4(local_1); break;//[local]render(DX_3D2D_TYPE_0,DX_3D2D_TYPE_1)
		case DX_3D2D_TYPE_2: C_006652F5(local_1); break;//[local]render(DX_3D2D_TYPE_2,DX_3D2D_TYPE_3)
		case DX_3D2D_TYPE_3: C_006652F5(local_1); break;//[local]render(DX_3D2D_TYPE_2,DX_3D2D_TYPE_3)
		case DX_3D2D_TYPE_4: C_00665018(local_1); break;//[local]render(DX_3D2D_TYPE_4)
		case DX_3D2D_TYPE_5: C_006651DF(local_1); break;//[local]render(DX_3D2D_TYPE_5)
	}//end switch
}

//dx_3d2d:clean?
void C_006654BC(struct t_dx_3d2d_28 *bp08) {
	if(bp08) {
		C_006A5440(bp08->f_20);//heap:destroy[recursive]
		C_006A505E(bp08->f_24);//sort:clean?
		mem_free(bp08, __FF7FILE__, 0x257);
	}
}

//dx_3d2d:init?
struct t_dx_3d2d_28 *C_006654FB(int dwCount/*bp08*/, int dwZMax/*bp0c*/, int dwIndexMax/*bp10*/) {
	struct {
		int local_2;
		struct t_dx_3d2d_28 *local_1;
	}lolo;

	lolo.local_2 = 1;
	lolo.local_1 = (struct t_dx_3d2d_28 *)mem_calloc(1, sizeof(struct t_dx_3d2d_28), __FF7FILE__, 0x261);
	if(lolo.local_1) {//else 006655A3
		lolo.local_1->f_18 = 1;
		lolo.local_1->dwZMax = dwZMax;
		lolo.local_1->fZMax = (float)dwZMax;
		lolo.local_1->dwIndexMax = dwIndexMax;
		lolo.local_1->fIndexMax = (float)dwIndexMax;
		lolo.local_1->f_20 = C_006A5630(sizeof(struct t_dx_3d2d_f0), dwCount * sizeof(struct t_dx_3d2d_f0), 0);//heap:create(malloc style)
		if(lolo.local_1->f_20) {//else 006655A3
			lolo.local_1->f_24 = C_006A4F10(dwIndexMax, dwCount);//sort:init?
			if(lolo.local_1->f_24)
				lolo.local_2 = 0;
		}
	}
	if(lolo.local_2) {
		C_006654BC(lolo.local_1);//dx_3d2d:clean?
		lolo.local_1 = 0;
	}

	return lolo.local_1;
}

//[local]new polygon list?
struct t_dx_3d2d_f0 *C_006655C3(int dwPolygonCount/*bp08*/, struct t_dx_3d2d_28 *bp0c) {
	void *local_2;
	struct t_dx_3d2d_f0 *local_1;
	
	local_1 = 0;
	if(bp0c) {
		local_2 = C_006A594D(dwPolygonCount, bp0c->f_20);//heap:new elements[recursive]
		local_1 = (struct t_dx_3d2d_f0 *)local_2;
	}

	return local_1;
}

//[local]reset[sort related]?
void C_006655F9(struct t_dx_3d2d_28 *bp08, struct t_aa0 *bp0c) {
	if(bp08) {
		bp08->f_00 = 0;
		C_006A5686(bp08->f_20);//heap:reset[recursive]
		C_006A510B(bp08->f_24);//sort:reset?
	}
}

//[local]render[sort related]?
void C_0066562B(struct t_dx_3d2d_28 *bp08, struct t_aa0 *bp0c) {
	struct t_f0 *local_1;

	if(bp08) {
		local_1 = C_00666BBE(bp0c);
		if(bp08->f_1c)
			C_00660E95(1, bp0c);//G_DRV_84:change_layer?
		if(bp08->f_18)
			g_drv_setRenderState(G_DRV_STATE_0F, 1, bp0c);
		if(bp08->f_24) {
			D_00D8E488 = 0;
			C_006A5387(bp08->f_24, local_1->f_90);//sort:call function an all elements(already sorted)?
		}
	}
}

//dx_3d2d:reset[sort related]?
void C_006656A4(struct t_aa0 *bp08) {
	if(bp08 && bp08->dwUse_3D2D)
		C_006655F9(bp08->f_920, bp08);//[local]reset[sort related]?
}

//dx_3d2d:render[sort related]?
void C_006656D1(struct t_aa0 *bp08) {
	if(bp08 && bp08->dwUse_3D2D)
		C_0066562B(bp08->f_920, bp08);//[local]render[sort related]?
}

//[local]start polygon[add to z-list]?
int C_006656FE(float fZ/*bp08*/, struct t_dx_3d2d_f0 *bp0c, struct t_dx_3d2d_28 *bp10) {
	struct {
		int dwContent;//local_6
		float local_5;
		float local_4;
		int dwZ;//local_3
		int dwIndex;//local_2
		int dwSuccess;//local_1
	}lolo;

	lolo.dwSuccess = 0;
	fZ = 1.0f - fZ;
	lolo.local_4 = fZ * bp10->fIndexMax; fFloat2Int(lolo.dwIndex, lolo.local_4);
	lolo.dwIndex --;
	if(lolo.dwIndex >= 0 && lolo.dwIndex < bp10->dwIndexMax) {
		lolo.local_5 = fZ * bp10->fZMax; fFloat2Int(lolo.dwZ, lolo.local_5);
		bp0c->f_04 = lolo.local_5;
		lolo.dwContent = (int)bp0c;
		C_006A51C1(bp10->f_24, lolo.dwZ, lolo.dwIndex, lolo.dwContent);//sort:add node?
		lolo.dwSuccess = 1;
	}

	return lolo.dwSuccess;
}

//(called by sw/dx_rendi/gl)
//dx_3d2d:...
void C_00665793(LPD3DMATRIX bp08, LPD3DMATRIX bp0c, struct tIndexedPrimitives *bp10,  struct tPolygonInfo *bp14, struct tRenderState *bp18, struct t_g_drv_GroupInfo *pGroupInfo/*bp1c*/, struct t_aa0 *bp20) {
	struct {
		float fZ_2;//local_49
		struct t_dx_3d2d_14 *pCoord_1;//local_48
		struct t_dx_3d2d_14 *pCoord_0;//local_47
		struct t_dx_rend_vertex_20 *local_46;
		struct t_dx_rend_vertex_20 *local_45;
		struct t_dx_3d2d_14 *local_44;
		unsigned short *pwIndices;//local_43
		struct t_dx_3d2d_14 *pCoord_2;//local_42
		struct tVECTOR_F4 local_41;
		struct t_dx_rend_vertex_20 *local_37;
		int j;//local_36
		D3DMATRIX local_35;
		LPD3DMATRIX local_19;
		int i;//local_18
		int dwPolygonCount;//local_17
		int dwVertexCount;//local_16
		LPD3DVECTOR local_15;
		struct t_dx_rend_vertex_20 *local_14;
		struct t_dx_3d2d_14 *local_13;
		struct tVECTOR_F4 local_12;
		struct tVECTOR_F4 local_8;
		float fZ_1;//local_4
		LPD3DMATRIX local_3;
		struct t_dx_3d2d_f0 *local_2;
		struct t_dx_3d2d_28 *local_1;
	}lolo;

	if(bp20->dwUse_3D2D) {
		lolo.local_1 = bp20->f_920;
		if(bp18->f_4c == 0) {//else 006658A6
			if(lolo.local_2 = C_006655C3(1, lolo.local_1)) {//[local]new polygon list?//else 006658A1
				if(bp0c)
					lolo.local_3 = bp0c;
				else
					lolo.local_3 = bp08;
				C_0067D056(lolo.local_3, &lolo.local_8, &lolo.local_12);
				lolo.fZ_1 = lolo.local_12.z;
				if(C_006656FE(lolo.fZ_1, lolo.local_2, lolo.local_1)) {//[local]start polygon[add to z-list]?//else 006658A1
					lolo.local_2->f_00 = DX_3D2D_TYPE_4;
					lolo.local_2->f_08 = bp14;
					lolo.local_2->f_0c = bp10;
					lolo.local_2->dwPalette = 0;
					lolo.local_2->f_14 = bp18;
					lolo.local_2->f_18 = pGroupInfo;
					lolo.local_2->f_5c = bp0c;
					if(bp08)
						lolo.local_2->f_1c = *bp08;
					else if(bp0c == 0)
						fast_MatrixSetIdentity(&lolo.local_2->f_1c);
					lolo.local_2->f_60 = bp14->f_40;
				}
			}
//006658A1	goto 00665D94
		} else {
			if(pGroupInfo) {//else 006658EB
				lolo.dwPolygonCount = pGroupInfo->f_08;
				lolo.dwVertexCount = pGroupInfo->f_10;
				lolo.local_15 = &(bp14->f_30->pVertex[pGroupInfo->f_0c]);
				lolo.local_13 = &(bp14->f_58[pGroupInfo->f_0c]);
			} else {
				lolo.dwPolygonCount = bp14->f_30->dwTriangleCount;
				lolo.dwVertexCount = bp14->f_30->dwVertexCount;
				lolo.local_15 = bp14->f_30->pVertex;
				lolo.local_13 = bp14->f_58;
			}
			lolo.local_14 = bp10->lpvVertices;
			if(lolo.local_2 = C_006655C3(lolo.dwPolygonCount, lolo.local_1)) {//[local]new polygon list?//else 00665D94
				if(bp0c)
					lolo.local_19 = bp0c;
				else
					lolo.local_19 = bp08;
				if(bp14->f_58 && C_0067CE83(lolo.local_19, &lolo.local_35)) {//dx_mat:matrix multiplication by "struct t_aa0::f_8d0" 4x4[transpose](2)//else 00665D94
					//-- --
					lolo.local_44 = lolo.local_13;
					for(lolo.i = lolo.dwVertexCount; lolo.i > 0; lolo.i --) {
						fast_multVectorByTransform(&lolo.local_35, lolo.local_15, &lolo.local_41);
						C_0067BA56(&lolo.local_41, lolo.local_44);//dx_mat:homogenize vector[for dx_3d2d]
						lolo.local_15 ++;
						lolo.local_44 ++;
					}//end for
					//-- --
					lolo.pwIndices = bp10->lpwIndices;
					for(lolo.j = lolo.dwPolygonCount; lolo.j > 0; lolo.j --) {
						lolo.i = *lolo.pwIndices; lolo.pwIndices ++; lolo.pCoord_0 = &(lolo.local_13[lolo.i]); lolo.local_45 = &(lolo.local_14[lolo.i]);
						lolo.i = *lolo.pwIndices; lolo.pwIndices ++; lolo.pCoord_1 = &(lolo.local_13[lolo.i]); lolo.local_46 = &(lolo.local_14[lolo.i]);
						lolo.i = *lolo.pwIndices; lolo.pwIndices ++; lolo.pCoord_2 = &(lolo.local_13[lolo.i]); lolo.local_37 = &(lolo.local_14[lolo.i]);
						//
						//!!!at this point, none of the pCoord_?->f_10 is set
						if(
							lolo.pCoord_0->f_10 > 0.0 && lolo.pCoord_1->f_10 > 0.0 && lolo.pCoord_2->f_10 > 0.0 &&
							ORIENTATION_TEST_1(lolo.pCoord_0, lolo.pCoord_1, lolo.pCoord_2)
						) {//else 00665D8F
							lolo.fZ_2 = (lolo.pCoord_0->z + lolo.pCoord_1->z + lolo.pCoord_2->z) * (1.0f / 3.0f);
							if(C_006656FE(lolo.fZ_2, lolo.local_2, lolo.local_1)) {//[local]start polygon[add to z-list]?//else 00665D8F
								lolo.local_2->f_00 = DX_3D2D_TYPE_5;
								lolo.local_2->f_0c = bp10;
								lolo.local_2->dwPalette = 0;
								lolo.local_2->f_14 = bp18;
								//
								lolo.local_2->lpvVertices[0].x = lolo.pCoord_0->x;
								lolo.local_2->lpvVertices[0].y = lolo.pCoord_0->y;
								lolo.local_2->lpvVertices[0].z = lolo.pCoord_0->z;
								lolo.local_2->lpvVertices[0].rhw = lolo.pCoord_0->rhw;
								lolo.local_2->lpvVertices[0].color.bgra = lolo.local_45->color.bgra;
								lolo.local_2->lpvVertices[0].specular = lolo.local_45->specular;
								lolo.local_2->lpvVertices[0].tu = lolo.local_45->tu;
								lolo.local_2->lpvVertices[0].tv = lolo.local_45->tv;
								//
								lolo.local_2->lpvVertices[1].x = lolo.pCoord_1->x;
								lolo.local_2->lpvVertices[1].y = lolo.pCoord_1->y;
								lolo.local_2->lpvVertices[1].z = lolo.pCoord_1->z;
								lolo.local_2->lpvVertices[1].rhw = lolo.pCoord_1->rhw;
								lolo.local_2->lpvVertices[1].color.bgra = lolo.local_46->color.bgra;
								lolo.local_2->lpvVertices[1].specular = lolo.local_46->specular;
								lolo.local_2->lpvVertices[1].tu = lolo.local_46->tu;
								lolo.local_2->lpvVertices[1].tv = lolo.local_46->tv;
								//
								lolo.local_2->lpvVertices[2].x = lolo.pCoord_2->x;
								lolo.local_2->lpvVertices[2].y = lolo.pCoord_2->y;
								lolo.local_2->lpvVertices[2].z = lolo.pCoord_2->z;
								lolo.local_2->lpvVertices[2].rhw = lolo.pCoord_2->rhw;
								lolo.local_2->lpvVertices[2].color.bgra = lolo.local_37->color.bgra;
								lolo.local_2->lpvVertices[2].specular = lolo.local_37->specular;
								lolo.local_2->lpvVertices[2].tu = lolo.local_37->tu;
								lolo.local_2->lpvVertices[2].tv = lolo.local_37->tv;
								//
								lolo.local_2 ++;
							}
						}
					}//end for
				}
			}
		}
	}
}

//(called by sw/dx_rendi/gl)
//dx_3d2d:...
void C_00665D9A(LPD3DMATRIX bp08, void *lpvVertices/*bp0c*/, struct tIndexedPrimitives *bp10, struct tRenderState *bp14, struct t_dx_sfx_84 *pPoly/*bp18*/, struct t_aa0 *bp1c) {
	struct {
		struct t_dx_3d2d_14 *pCoord_1;//bp_d0
		struct t_dx_3d2d_14 *pCoord_0;//bp_cc
		float fZ;//bp_c8
		D3DMATRIX bp_c4;
		LPD3DVECTOR bp_84;
		struct t_dx_sfx_e0 *bp_80;
		struct t_dx_3d2d_14 *bp_7c;
		struct t_dx_3d2d_14 *pCoord_3;//bp_78
		struct t_dx_3d2d_14 *pCoord_2;//bp_74
		struct t_dx_3d2d_f0 *bp_70;
		int i;//bp_6c
		struct t_dx_3d2d_28 *bp_68;
		struct tVECTOR_F4 bp_64;
		void *lpvVertices_unused;//bp_54;
		struct t_dx_3d2d_14 bp_50[4];
	}lolo;

	if(bp1c->dwUse_3D2D) {//else 00666910
		lolo.bp_68 = bp1c->f_920;
		if(lolo.bp_70 = C_006655C3(1, lolo.bp_68)) {//[local]new polygon list?//else 00666910
			lolo.bp_84 = pPoly->f_0c;
			lolo.lpvVertices_unused = lpvVertices;
			lolo.bp_80 = pPoly->f_00;
			switch(lolo.bp_80->dwPolygonType) {
				case DX_SFX_TYPE_00: case DX_SFX_TYPE_02: case DX_SFX_TYPE_04:
					lolo.fZ = pPoly->f_0c[0].z;
					if(C_006656FE(lolo.fZ, lolo.bp_70, lolo.bp_68)) {//[local]start polygon[add to z-list]?//else 0066603A
						lolo.bp_70->f_00 = DX_3D2D_TYPE_0;
						lolo.bp_70->f_0c = bp10;
						lolo.bp_70->dwPalette = pPoly->f_80;
						lolo.bp_70->f_14 = bp14;
						//
						lolo.bp_70->lpvVertices[0].x = pPoly->f_0c[0].x;
						lolo.bp_70->lpvVertices[0].y = pPoly->f_0c[0].y;
						lolo.bp_70->lpvVertices[0].z = pPoly->f_0c[0].z;
						lolo.bp_70->lpvVertices[0].rhw = pPoly->f_6c[0];
						lolo.bp_70->lpvVertices[0].color.bgra = pPoly->f_5c[0].bgra;
						lolo.bp_70->lpvVertices[0].specular = 0xff000000;
						lolo.bp_70->lpvVertices[0].tu = pPoly->f_3c[0].fU;
						lolo.bp_70->lpvVertices[0].tv = pPoly->f_3c[0].fV;
						//
						lolo.bp_70->lpvVertices[1].x = pPoly->f_0c[1].x;
						lolo.bp_70->lpvVertices[1].y = pPoly->f_0c[1].y;
						lolo.bp_70->lpvVertices[1].z = pPoly->f_0c[1].z;
						lolo.bp_70->lpvVertices[1].rhw = pPoly->f_6c[1];
						lolo.bp_70->lpvVertices[1].color.bgra = pPoly->f_5c[1].bgra;
						lolo.bp_70->lpvVertices[1].specular = 0xff000000;
						lolo.bp_70->lpvVertices[1].tu = pPoly->f_3c[1].fU;
						lolo.bp_70->lpvVertices[1].tv = pPoly->f_3c[1].fV;
						//
						lolo.bp_70->lpvVertices[2].x = pPoly->f_0c[2].x;
						lolo.bp_70->lpvVertices[2].y = pPoly->f_0c[2].y;
						lolo.bp_70->lpvVertices[2].z = pPoly->f_0c[2].z;
						lolo.bp_70->lpvVertices[2].rhw = pPoly->f_6c[2];
						lolo.bp_70->lpvVertices[2].color.bgra = pPoly->f_5c[2].bgra;
						lolo.bp_70->lpvVertices[2].specular = 0xff000000;
						lolo.bp_70->lpvVertices[2].tu = pPoly->f_3c[2].fU;
						lolo.bp_70->lpvVertices[2].tv = pPoly->f_3c[2].fV;
						//
						lolo.bp_70->lpvVertices[3].x = pPoly->f_0c[3].x;
						lolo.bp_70->lpvVertices[3].y = pPoly->f_0c[3].y;
						lolo.bp_70->lpvVertices[3].z = pPoly->f_0c[3].z;
						lolo.bp_70->lpvVertices[3].rhw = pPoly->f_6c[3];
						lolo.bp_70->lpvVertices[3].color.bgra = pPoly->f_5c[3].bgra;
						lolo.bp_70->lpvVertices[3].specular = 0xff000000;
						lolo.bp_70->lpvVertices[3].tu = pPoly->f_3c[3].fU;
						lolo.bp_70->lpvVertices[3].tv = pPoly->f_3c[3].fV;
					}
				break;
				case DX_SFX_TYPE_08: case DX_SFX_TYPE_0A: case DX_SFX_TYPE_0C: case DX_SFX_TYPE_11:
					lolo.fZ = pPoly->f_0c[0].z;
					if(C_006656FE(lolo.fZ, lolo.bp_70, lolo.bp_68)) {//[local]start polygon[add to z-list]?
						lolo.bp_70->f_00 = DX_3D2D_TYPE_1;
						lolo.bp_70->f_0c = bp10;
						lolo.bp_70->dwPalette = pPoly->f_80;
						lolo.bp_70->f_14 = bp14;
						//
						lolo.bp_70->lpvVertices[0].x = pPoly->f_0c[0].x;
						lolo.bp_70->lpvVertices[0].y = pPoly->f_0c[0].y;
						lolo.bp_70->lpvVertices[0].z = pPoly->f_0c[0].z;
						lolo.bp_70->lpvVertices[0].rhw = pPoly->f_6c[0];
						lolo.bp_70->lpvVertices[0].color.bgra = pPoly->f_5c[0].bgra;
						lolo.bp_70->lpvVertices[0].specular = 0xff000000;
						lolo.bp_70->lpvVertices[0].tu = pPoly->f_3c[0].fU;
						lolo.bp_70->lpvVertices[0].tv = pPoly->f_3c[0].fV;
						//
						lolo.bp_70->lpvVertices[1].x = pPoly->f_0c[1].x;
						lolo.bp_70->lpvVertices[1].y = pPoly->f_0c[1].y;
						lolo.bp_70->lpvVertices[1].z = pPoly->f_0c[1].z;
						lolo.bp_70->lpvVertices[1].rhw = pPoly->f_6c[1];
						lolo.bp_70->lpvVertices[1].color.bgra = pPoly->f_5c[1].bgra;
						lolo.bp_70->lpvVertices[1].specular = 0xff000000;
						lolo.bp_70->lpvVertices[1].tu = pPoly->f_3c[1].fU;
						lolo.bp_70->lpvVertices[1].tv = pPoly->f_3c[1].fV;
						//
						lolo.bp_70->lpvVertices[2].x = pPoly->f_0c[2].x;
						lolo.bp_70->lpvVertices[2].y = pPoly->f_0c[2].y;
						lolo.bp_70->lpvVertices[2].z = pPoly->f_0c[2].z;
						lolo.bp_70->lpvVertices[2].rhw = pPoly->f_6c[2];
						lolo.bp_70->lpvVertices[2].color.bgra = pPoly->f_5c[2].bgra;
						lolo.bp_70->lpvVertices[2].specular = 0xff000000;
						lolo.bp_70->lpvVertices[2].tu = pPoly->f_3c[2].fU;
						lolo.bp_70->lpvVertices[2].tv = pPoly->f_3c[2].fV;
						//
						lolo.bp_70->lpvVertices[3].x = pPoly->f_0c[3].x;
						lolo.bp_70->lpvVertices[3].y = pPoly->f_0c[3].y;
						lolo.bp_70->lpvVertices[3].z = pPoly->f_0c[3].z;
						lolo.bp_70->lpvVertices[3].rhw = pPoly->f_6c[3];
						lolo.bp_70->lpvVertices[3].color.bgra = pPoly->f_5c[3].bgra;
						lolo.bp_70->lpvVertices[3].specular = 0xff000000;
						lolo.bp_70->lpvVertices[3].tu = pPoly->f_3c[3].fU;
						lolo.bp_70->lpvVertices[3].tv = pPoly->f_3c[3].fV;
					}
				break;
				case DX_SFX_TYPE_01: case DX_SFX_TYPE_03: case DX_SFX_TYPE_05:
					if(C_0067CE83(bp08, &lolo.bp_c4)) {//dx_mat:matrix multiplication by "struct t_aa0::f_8d0" 4x4[transpose](2)//else 0066656C
						//-- --
						lolo.bp_7c = lolo.bp_50;
						for(lolo.i = 3; lolo.i > 0; lolo.i --) {
							fast_multVectorByTransform(&lolo.bp_c4, lolo.bp_84, &lolo.bp_64);
							C_0067BA56(&lolo.bp_64, lolo.bp_7c);//dx_mat:homogenize vector[for dx_3d2d]
							lolo.bp_84 ++;
							lolo.bp_7c ++;
						}//end for
						//-- --
						lolo.pCoord_0 = &(lolo.bp_50[0]);
						lolo.pCoord_1 = &(lolo.bp_50[1]);
						lolo.pCoord_2 = &(lolo.bp_50[2]);
						//
						//!!!at this point, none of the pCoord_?->f_10 is set
						if(
							lolo.pCoord_0->f_10 > 0.0 && lolo.pCoord_1->f_10 > 0.0 && lolo.pCoord_2->f_10 > 0.0 &&
							ORIENTATION_TEST_2(lolo.pCoord_0, lolo.pCoord_1, lolo.pCoord_2)
						) {//else 0066656C
							lolo.fZ = (lolo.pCoord_0->z + lolo.pCoord_1->z + lolo.pCoord_2->z) * (1.0f / 3.0f);
							if(C_006656FE(lolo.fZ, lolo.bp_70, lolo.bp_68)) {//[local]start polygon[add to z-list]?//else 0066656C
								lolo.bp_70->f_00 = DX_3D2D_TYPE_0;
								lolo.bp_70->f_0c = bp10;
								lolo.bp_70->dwPalette = pPoly->f_80;
								lolo.bp_70->f_14 = bp14;
								//
								lolo.bp_70->lpvVertices[0].x = lolo.pCoord_0->x;
								lolo.bp_70->lpvVertices[0].y = lolo.pCoord_0->y;
								lolo.bp_70->lpvVertices[0].z = lolo.pCoord_0->z;
								lolo.bp_70->lpvVertices[0].rhw = lolo.pCoord_0->rhw;
								lolo.bp_70->lpvVertices[0].color.bgra = pPoly->f_5c[0].bgra;
								lolo.bp_70->lpvVertices[0].specular = 0xff000000;
								lolo.bp_70->lpvVertices[0].tu = pPoly->f_3c[0].fU;
								lolo.bp_70->lpvVertices[0].tv = pPoly->f_3c[0].fV;
								//
								lolo.bp_70->lpvVertices[1].x = lolo.pCoord_1->x;
								lolo.bp_70->lpvVertices[1].y = lolo.pCoord_1->y;
								lolo.bp_70->lpvVertices[1].z = lolo.pCoord_1->z;
								lolo.bp_70->lpvVertices[1].color.bgra = pPoly->f_5c[1].bgra;
								lolo.bp_70->lpvVertices[1].specular = 0xff000000;
								lolo.bp_70->lpvVertices[1].tu = pPoly->f_3c[1].fU;
								lolo.bp_70->lpvVertices[1].tv = pPoly->f_3c[1].fV;
								lolo.bp_70->lpvVertices[1].rhw = lolo.pCoord_1->rhw;//why is rhw here?
								//
								lolo.bp_70->lpvVertices[2].x = lolo.pCoord_2->x;
								lolo.bp_70->lpvVertices[2].y = lolo.pCoord_2->y;
								lolo.bp_70->lpvVertices[2].z = lolo.pCoord_2->z;
								lolo.bp_70->lpvVertices[2].rhw = lolo.pCoord_2->rhw;
								lolo.bp_70->lpvVertices[2].color.bgra = pPoly->f_5c[2].bgra;
								lolo.bp_70->lpvVertices[2].specular = 0xff000000;
								lolo.bp_70->lpvVertices[2].tu = pPoly->f_3c[2].fU;
								lolo.bp_70->lpvVertices[2].tv = pPoly->f_3c[2].fV;
							}
						}
					}
				break;
				case DX_SFX_TYPE_09: case DX_SFX_TYPE_0B: case DX_SFX_TYPE_0D:
					if(C_0067CE83(bp08, &lolo.bp_c4)) {//dx_mat:matrix multiplication by "struct t_aa0::f_8d0" 4x4[transpose](2)
						//-- --
						lolo.bp_7c = lolo.bp_50;
						for(lolo.i = 4; lolo.i > 0; lolo.i --) {
							fast_multVectorByTransform(&lolo.bp_c4, lolo.bp_84, &lolo.bp_64);
							C_0067BA56(&lolo.bp_64, lolo.bp_7c);//dx_mat:homogenize vector[for dx_3d2d]
							lolo.bp_84 ++;
							lolo.bp_7c ++;
						}//end for
						//-- --
						lolo.pCoord_0 = &(lolo.bp_50[0]);
						lolo.pCoord_1 = &(lolo.bp_50[1]);
						lolo.pCoord_2 = &(lolo.bp_50[2]);
						lolo.pCoord_3 = &(lolo.bp_50[3]);
						//!!!at this point, none of the pCoord_?->f_10 is set
						if(
							lolo.pCoord_0->f_10 > 0.0 && lolo.pCoord_1->f_10 > 0.0 && lolo.pCoord_2->f_10 > 0.0 && lolo.pCoord_3->f_10 > 0.0 &&
							ORIENTATION_TEST_2(lolo.pCoord_0, lolo.pCoord_1, lolo.pCoord_2)
						) {
							lolo.fZ = (lolo.pCoord_0->z + lolo.pCoord_1->z + lolo.pCoord_2->z + lolo.pCoord_3->z) * (1.0f / 4.0f);
							if(C_006656FE(lolo.fZ, lolo.bp_70, lolo.bp_68)) {//[local]start polygon[add to z-list]?
								lolo.bp_70->f_00 = DX_3D2D_TYPE_1;
								lolo.bp_70->f_0c = bp10;
								lolo.bp_70->dwPalette = pPoly->f_80;
								lolo.bp_70->f_14 = bp14;
								//
								lolo.bp_70->lpvVertices[0].x = lolo.pCoord_0->x;
								lolo.bp_70->lpvVertices[0].y = lolo.pCoord_0->y;
								lolo.bp_70->lpvVertices[0].z = lolo.pCoord_0->z;
								lolo.bp_70->lpvVertices[0].rhw = lolo.pCoord_0->rhw;
								lolo.bp_70->lpvVertices[0].color.bgra = pPoly->f_5c[0].bgra;
								lolo.bp_70->lpvVertices[0].specular = 0xff000000;
								lolo.bp_70->lpvVertices[0].tu = pPoly->f_3c[0].fU;
								lolo.bp_70->lpvVertices[0].tv = pPoly->f_3c[0].fV;
								//
								lolo.bp_70->lpvVertices[1].x = lolo.pCoord_1->x;
								lolo.bp_70->lpvVertices[1].y = lolo.pCoord_1->y;
								lolo.bp_70->lpvVertices[1].z = lolo.pCoord_1->z;
								lolo.bp_70->lpvVertices[1].rhw = lolo.pCoord_1->rhw;
								lolo.bp_70->lpvVertices[1].color.bgra = pPoly->f_5c[1].bgra;
								lolo.bp_70->lpvVertices[1].specular = 0xff000000;
								lolo.bp_70->lpvVertices[1].tu = pPoly->f_3c[1].fU;
								lolo.bp_70->lpvVertices[1].tv = pPoly->f_3c[1].fV;
								//
								lolo.bp_70->lpvVertices[2].x = lolo.pCoord_2->x;
								lolo.bp_70->lpvVertices[2].y = lolo.pCoord_2->y;
								lolo.bp_70->lpvVertices[2].z = lolo.pCoord_2->z;
								lolo.bp_70->lpvVertices[2].rhw = lolo.pCoord_2->rhw;
								lolo.bp_70->lpvVertices[2].color.bgra = pPoly->f_5c[2].bgra;
								lolo.bp_70->lpvVertices[2].specular = 0xff000000;
								lolo.bp_70->lpvVertices[2].tu = pPoly->f_3c[2].fU;
								lolo.bp_70->lpvVertices[2].tv = pPoly->f_3c[2].fV;
								//
								lolo.bp_70->lpvVertices[3].x = lolo.pCoord_3->x;
								lolo.bp_70->lpvVertices[3].y = lolo.pCoord_3->y;
								lolo.bp_70->lpvVertices[3].z = lolo.pCoord_3->z;
								lolo.bp_70->lpvVertices[3].rhw = lolo.pCoord_3->rhw;
								lolo.bp_70->lpvVertices[3].color.bgra = pPoly->f_5c[3].bgra;
								lolo.bp_70->lpvVertices[3].specular = 0xff000000;
								lolo.bp_70->lpvVertices[3].tu = pPoly->f_3c[3].fU;
								lolo.bp_70->lpvVertices[3].tv = pPoly->f_3c[3].fV;
							}
						}
					}
				break;
			}//end switch
		}
	}
}

//(called by dx_spr)
//dx_3d2d:...
void C_0066695C(struct t_dx_sfx_e0 *bp08, struct t_aa0 *bp0c) {
	struct {
		int i;//local_8
		struct t_dx_rend_vertex_20 *local_7;
		int local_6;
		int local_5;
		struct t_dx_3d2d_f0 *local_4;
		struct t_dx_3d2d_28 *local_3;
		struct tIndexedVertices *local_2;
		unsigned char *local_1;
	}lolo;

	lolo.local_2 = bp08->f_8c;
	if(lolo.local_2 && bp08->f_90) {
		lolo.local_3 = bp0c->f_920;
		if(bp08->dwPolygonType <= 5)
			lolo.local_5 = DX_3D2D_TYPE_2;
		else
			lolo.local_5 = DX_3D2D_TYPE_3;
		lolo.local_6 = 0;
		if(0);
		do {
			if(lolo.local_4 = C_006655C3(lolo.local_2->dwPolygonCount, lolo.local_3)) {//[local]new polygon list?//else 00666A90
				lolo.local_7 = lolo.local_2->lpvVertices;
				lolo.local_1 = lolo.local_2->lpbPalette;
				for(lolo.i = lolo.local_2->dwPolygonCount; lolo.i > 0; lolo.i --) {
					if(C_006656FE(lolo.local_7->z, lolo.local_4, lolo.local_3)) {//[local]start polygon[add to z-list]?//else 00666A65
						lolo.local_4->f_00 = lolo.local_5;
						if(bp08->f_48 == 2)
							lolo.local_4->dwPalette = *lolo.local_1;
						else
							lolo.local_4->dwPalette = lolo.local_6;
						lolo.local_4->f_64 = bp08;
						lolo.local_4->f_68 = lolo.local_7;
//00666A59
						STUPID(lolo.local_4->lpwIndices, lolo.local_2->lpwIndices);
					}
					lolo.local_7 += bp08->f_38;
					lolo.local_1 ++;
					lolo.local_4 ++;
				}//end for
			}
			lolo.local_2 = lolo.local_2->pNext;
		} while(lolo.local_2);
	}
}
