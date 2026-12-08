/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" -- implementation of "dx_spr.cpp"

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
extern void C_006AB1D0(unsigned, struct t_dx_rendi_e4 *, struct t_SW_TriangleTypeData *);//set state[sw]?
extern void C_006ABD9A(LPD3DMATRIX, LPD3DMATRIX, struct t_SW_VertexRenderData *);//sw_vert:set world_matrix and screen_matrix
extern void C_006ABDD6(float, float, struct t_SW_VertexRenderData *);//sw_vert:set texture_width and texture_height
extern void C_006AF01C(struct tTextureObj *, struct t_SW_2DTriangle *);//set texture infos(1)[sw]?
extern void C_006AF09E(struct tTextureObj *, struct t_SW_2DTriangle *);//set texture infos[sw]?
extern void C_006B1D60(int, int, unsigned short *, int, struct t_dx_rend_vertex_20 *, struct t_aa0 *);//render triangles[sw]?
extern int C_006BD8C1(int, int, unsigned short *, struct t_dx_rend_vertex_20 *, struct t_aa0 *);//render aligned quads?
extern void C_006BE305(struct t_dx_rendi_e4 *, struct t_SW_TriangleTypeData *);//renderstate line[sw]
extern void C_006BF11A(int, unsigned short *, int, struct t_dx_rend_vertex_20 *, struct t_aa0 *);//draw lines[sw]?
////////////////////////////////////////
//sw:"SetRenderState"
void C_006B6A10(struct tPolygonInfo *bp08, struct t_aa0 *bp0c) {
	struct {
		struct t_SW_2DTriangle *local_9;
		float local_8;
		struct tTexHeader *local_7;
		struct t_SW_VertexRenderData *local_6;
		float local_5;
		struct tTextureObj *local_4;
		struct t_dx_rendi_e4 *local_3;
		struct t_54a74 *local_2;
		struct t_SW_Data *local_1;
	}lolo;

	lolo.local_3 = bp0c->f_944;
	lolo.local_2 = bp0c->f_930;
	lolo.local_1 = &(lolo.local_2->f_00038);
	lolo.local_4 = lolo.local_3->f_28;
	if(lolo.local_4) {//else 006B6AE5
		lolo.local_7 = lolo.local_4->f_84;
		lolo.local_6 = lolo.local_2->f_548fc;
		lolo.local_9 = lolo.local_2->f_54a60;
		lolo.local_5 = lolo.local_1->int_to_float[lolo.local_7->f_3c.dwWidth];
		lolo.local_8 = lolo.local_1->int_to_float[lolo.local_7->f_3c.dwHeight];
		if(lolo.local_4->f_80->dwUsePalette)
			C_006AF09E(lolo.local_4, lolo.local_9);//set texture infos[sw]?
		else
			C_006AF01C(lolo.local_4, lolo.local_9);//set texture infos(1)[sw]?
		C_006ABDD6(lolo.local_5, lolo.local_8, lolo.local_6);//sw_vert:set texture_width and texture_height
		lolo.local_6->f_44 = lolo.local_7->f_3c.dwWidth;
	}
	C_006AB1D0(bp08->dwSWRenderFlags, lolo.local_3, &(lolo.local_1->triangle_type_data));//set state[sw]?
}

//GRAPHIC_1_94:state(polygon type 0/8)//GRAPHIC_1_98:state(polygon type 2/0xa)
void C_006B6B08(struct tPolygonInfo *bp08, struct tIndexedVertices *_p0c, struct t_aa0 *bp10) {
	struct tRenderState *local_1;

	if(bp08->f_2c) {
		local_1 = bp08->f_34;
		C_00660CCE(local_1, bp10);//G_DRV_6C(2):SetRenderState[b]
	}
	C_006B6A10(bp08, bp10);//sw:"SetRenderState"
}

//GRAPHIC_1_9C:state(polygon type 4/6/0xc/0xe/0x11)[ter]
void C_006B6B42(struct tPolygonInfo *bp08, struct tIndexedVertices *_p0c, struct t_aa0 *bp10) {
	struct tRenderState *local_1;

	if(bp08->f_2c) {
		local_1 = bp08->f_34;
		C_00660CF6(local_1, bp10);//G_DRV_70:SetRenderState[c]
	}
	C_006B6A10(bp08, bp10);//sw:"SetRenderState"
}

//GRAPHIC_1_A0:state(polygon type 4/6/0xc/0xe/0x11)
void C_006B6B7C(struct tPolygonInfo *bp08, struct tIndexedVertices *_p0c, struct t_aa0 *bp10) {
	struct tRenderState *local_1;

	if(bp08->f_2c) {
		local_1 = bp08->f_34;
		C_00660CF6(local_1, bp10);//G_DRV_70:SetRenderState[c]
	}
	C_006B6A10(bp08, bp10);//sw:"SetRenderState"
}

//GRAPHIC_1_A4:state(polygon type 4/6/0xc/0xe/0x11)[bis]
void C_006B6BB6(struct tPolygonInfo *bp08, struct tIndexedVertices *_p0c, struct t_aa0 *bp10) {
	struct tRenderState *local_1;

	if(bp08->f_2c) {
		local_1 = bp08->f_34;
		C_00660CF6(local_1, bp10);//G_DRV_70:SetRenderState[c]
	}
	C_006B6A10(bp08, bp10);//sw:"SetRenderState"
}

//GRAPHIC_1_A8:render(polygon type 0/8)//GRAPHIC_1_AC:render(polygon type 2/0xa)
void C_006B6BF0(struct tPolygonInfo *_p08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	int dwTriangleCount;

	if(bp0c->f_30->dwPolygonType <= 7)
		dwTriangleCount = bp0c->dwPolygonCount;
	else
		dwTriangleCount = bp0c->dwPolygonCount * 2;
	C_006B1D60(0, bp0c->dwVertexCount, bp0c->lpwIndices, dwTriangleCount, bp0c->lpvVertices, bp10);//render triangles[sw]?
}

//GRAPHIC_1_B0:render(polygon type 4/6/0xc/0xe/0x11)[ter]
void C_006B6C40(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct {
		struct t_SW_2DTriangle *local_3;
		struct t_54a74 *local_2;
		int dwTriangleCount;//local_1
	}lolo;

	if(bp08->dwSWRenderFlags & SWRENDERFLAG_20) {//else 006B6D07
		//-- change half_color/saturation table --
		lolo.local_2 = bp10->f_930;
		lolo.local_3 = lolo.local_2->f_54a60;
		lolo.local_3->half_color_table = lolo.local_2->f_54a6c;//1/4 color table
		lolo.local_3->saturation_table = lolo.local_2->f_54a70;//3/4 color table
		//-- --
		if(bp0c->f_30->dwPolygonType <= 7)
			lolo.dwTriangleCount = bp0c->dwPolygonCount;
		else
			lolo.dwTriangleCount = bp0c->dwPolygonCount * 2;
		C_006B1D60(0, bp0c->dwVertexCount, bp0c->lpwIndices, lolo.dwTriangleCount, bp0c->lpvVertices, bp10);//render triangles[sw]?
		//-- restore tables --
		lolo.local_3->half_color_table = lolo.local_2->f_54a64;//half color table
		lolo.local_3->saturation_table = lolo.local_2->f_54a68;//saturation table
	} else {
		if(bp0c->f_30->dwPolygonType <= 7)
			lolo.dwTriangleCount = bp0c->dwPolygonCount;
		else
			lolo.dwTriangleCount = bp0c->dwPolygonCount * 2;
		C_006B1D60(0, bp0c->dwVertexCount, bp0c->lpwIndices, lolo.dwTriangleCount, bp0c->lpvVertices, bp10);//render triangles[sw]?
	}
}

//GRAPHIC_1_B4:render(polygon type 4/6/0xc/0xe/0x11)
void C_006B6D53(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct {
		tBGRA local_19;
		struct fBGRA local_18;
		int local_14;
		struct tPalette *local_13;
		struct t_dx_rend_vertex_20 *lpvVertices_1;//local_12
		int dwVertexCount;//local_11
		int dwQuadCount;//local_10
		struct t_dx_sfx_e0 *local_9;
		int dwCurPalette;//local_8
		int local_7;
		struct tRenderState *local_6;
		struct t_dx_rend_vertex_20 *lpvVertices_0;//local_5
		int dwSWRenderFlags;//local_4
		int dwTriangleCount;//local_3
		unsigned char *lpbPalette;//local_2
		int dwPolygonCount;//local_1
	}lolo;

	lolo.dwSWRenderFlags = bp08->dwSWRenderFlags;
	lolo.local_9 = bp0c->f_30;
	if(bp08->f_2c) {
		lolo.local_6 = bp08->f_34;
		lolo.lpbPalette = bp0c->lpbPalette;
		lolo.lpvVertices_0 = bp0c->lpvVertices;
		lolo.dwPolygonCount = bp0c->dwPolygonCount;
		if(bp08->dwSWRenderFlags & SWRENDERFLAG_24) {//else 006B6F79
			while(lolo.dwPolygonCount > 0) {
				lolo.dwQuadCount = 0;
				lolo.lpvVertices_1 = lolo.lpvVertices_0;
				lolo.dwVertexCount = lolo.local_9->f_38;
				lolo.local_7 = lolo.local_9->f_3c;
				lolo.dwCurPalette = *lolo.lpbPalette;
				//-- --
				lolo.local_13 = lolo.local_6->f_14->f_8c;
				if(lolo.dwCurPalette >= 0 && lolo.dwCurPalette < lolo.local_13->dwPaletteCount) {
					;
				} else {
					lolo.dwCurPalette = 0;
				}
				lolo.local_14 = lolo.dwCurPalette * lolo.local_13->f_10;
				lolo.local_19 = lolo.lpvVertices_1->color;
				C_0069BF90(lolo.local_19, &lolo.local_18);//light:tBGRA to fBGRA?
				C_006A5CE2(&lolo.local_18, lolo.dwCurPalette, lolo.local_13);
				C_0068924B(lolo.local_14, lolo.local_13->f_10, lolo.local_13->f_18, lolo.local_14, lolo.local_6->f_14);//dx_graph:PaletteSetData
				//-- --
				C_0068B239(lolo.dwCurPalette, lolo.local_6);//dx_rendi:change palette?
				C_006B6A10(bp08, bp10);//sw:"SetRenderState"
				lolo.lpbPalette ++;
				lolo.dwQuadCount ++;
				//-- --
				//
				//
				//
				//
				//
				//
				//
				//
				//
				//
				//-- --
				lolo.lpvVertices_0 += lolo.local_9->f_38 * lolo.dwQuadCount;
				lolo.dwPolygonCount -= lolo.dwQuadCount;
				if(lolo.local_9->dwPolygonType <= 7) {//else 006B6EF2
					lolo.dwTriangleCount = lolo.dwQuadCount;
					C_006B1D60(0, lolo.dwVertexCount, bp0c->lpwIndices, lolo.dwTriangleCount, lolo.lpvVertices_1, bp10);//render triangles[sw]?
					//goto 006B6F6F
				} else {
					lolo.dwTriangleCount = lolo.dwQuadCount * 2;
					if(lolo.dwSWRenderFlags & (SWRENDERFLAG_07|SWRENDERFLAG_06|SWRENDERFLAG_05)) {//else 006B6F4E
						if(C_006BD8C1(lolo.dwSWRenderFlags, lolo.dwQuadCount, bp0c->lpwIndices, lolo.lpvVertices_1, bp10)) {//render aligned quads?
							;//
						} else {
							C_006B1D60(0, lolo.dwVertexCount, bp0c->lpwIndices, lolo.dwTriangleCount, lolo.lpvVertices_1, bp10);//render triangles[sw]?
						}
						//goto 006B6F6F
					} else {
						C_006B1D60(0, lolo.dwVertexCount, bp0c->lpwIndices, lolo.dwTriangleCount, lolo.lpvVertices_1, bp10);//render triangles[sw]?
					}
				}
			}//end while
		} else {
			while(lolo.dwPolygonCount > 0) {
				lolo.dwQuadCount = 0;
				lolo.lpvVertices_1 = lolo.lpvVertices_0;
				lolo.dwVertexCount = lolo.local_9->f_38;
				lolo.local_7 = lolo.local_9->f_3c;
				lolo.dwCurPalette = *lolo.lpbPalette;
				//-- --
				//
				//
				//
				//
				//
				//
				//
				//
				//
				//
				//
				//-- --
				C_0068B239(lolo.dwCurPalette, lolo.local_6);//dx_rendi:change palette?
				C_006B6A10(bp08, bp10);//sw:"SetRenderState"
				lolo.lpbPalette ++;
				lolo.dwQuadCount ++;
				//-- --
				while(lolo.dwQuadCount < lolo.dwPolygonCount) {
					if(lolo.dwCurPalette == *lolo.lpbPalette) {//else 006B701E
						lolo.dwVertexCount += lolo.local_9->f_38;
						lolo.local_7 += lolo.local_9->f_3c;
						lolo.lpbPalette ++;
						lolo.dwQuadCount ++;
					} else {
						break;
					}
				}//end while
				//-- --
				lolo.lpvVertices_0 += lolo.local_9->f_38 * lolo.dwQuadCount;
				lolo.dwPolygonCount -= lolo.dwQuadCount;
				if(lolo.local_9->dwPolygonType <= 7) {//else 006B7071
					lolo.dwTriangleCount = lolo.dwQuadCount;
					C_006B1D60(0, lolo.dwVertexCount, bp0c->lpwIndices, lolo.dwTriangleCount, lolo.lpvVertices_1, bp10);//render triangles[sw]?
					//goto 006B70EE
				} else {
					lolo.dwTriangleCount = lolo.dwQuadCount * 2;
					if(lolo.dwSWRenderFlags & (SWRENDERFLAG_07|SWRENDERFLAG_06|SWRENDERFLAG_05)) {//else 006B70CD
						if(C_006BD8C1(lolo.dwSWRenderFlags, lolo.dwQuadCount, bp0c->lpwIndices, lolo.lpvVertices_1, bp10)) {//render aligned quads?
							;//
						} else {
							C_006B1D60(0, lolo.dwVertexCount, bp0c->lpwIndices, lolo.dwTriangleCount, lolo.lpvVertices_1, bp10);//render triangles[sw]?
						}
						//goto 006B70EE
					} else {
						C_006B1D60(0, lolo.dwVertexCount, bp0c->lpwIndices, lolo.dwTriangleCount, lolo.lpvVertices_1, bp10);//render triangles[sw]?
					}
				}
			}//end while
		}
	}
}

//GRAPHIC_1_B8:state(polygon type 1/9)//GRAPHIC_1_BC:state(polygon type 3/0xb)
void C_006B70F7(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct {
		struct tRenderState *local_5;
		LPD3DMATRIX lpD3DMatrixScreen;//local_4
		struct t_dx_sfx_e0 *local_3;
		LPD3DMATRIX lpD3DMatrixWorld;//local_2
		struct t_54a74 *local_1;
	}lolo;

	lolo.local_1 = bp10->f_930;
	lolo.local_3 = bp0c->f_30;
	if(lolo.local_3->f_98)
		lolo.lpD3DMatrixWorld = lolo.local_3->f_9c;
	else
		lolo.lpD3DMatrixWorld = &(lolo.local_3->f_a0);
	lolo.lpD3DMatrixScreen = &(lolo.local_1->f_00038.screen_matrix);
	fast_MatrixMultiplication4x4_transpose(lolo.lpD3DMatrixWorld, &bp10->f_8d0, lolo.lpD3DMatrixScreen);
	C_006ABD9A(lolo.lpD3DMatrixWorld, lolo.lpD3DMatrixScreen, lolo.local_1->f_548fc);//sw_vert:set world_matrix and screen_matrix
	if(bp08->f_2c) {
		lolo.local_5 = bp08->f_34;
		C_00660CCE(lolo.local_5, bp10);//G_DRV_6C(2):SetRenderState[b]
	}
	C_006B6A10(bp08, bp10);//sw:"SetRenderState"
}

//GRAPHIC_1_CC:render(polygon type 1/9)//GRAPHIC_1_D0:render(polygon type 3/0xb)
void C_006B71AE(struct tPolygonInfo *_p08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	int dwTriangleCount;

	if(bp0c->f_30->dwPolygonType <= 7)
		dwTriangleCount = bp0c->dwPolygonCount;
	else
		dwTriangleCount = bp0c->dwPolygonCount * 2;
	C_006B1D60(1, bp0c->dwVertexCount, bp0c->lpwIndices, dwTriangleCount, bp0c->lpvVertices, bp10);//render triangles[sw]?
}

//GRAPHIC_1_C0:state(polygon type 5/7/0xd/0xf)[ter]
void C_006B71FE(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct {
		struct tRenderState *local_5;
		LPD3DMATRIX lpD3DMatrixScreen;//local_4
		struct t_dx_sfx_e0 *local_3;
		LPD3DMATRIX lpD3DMatrixWorld;//local_2
		struct t_54a74 *local_1;
	}lolo;

	lolo.local_1 = bp10->f_930;
	lolo.local_3 = bp0c->f_30;
	if(lolo.local_3->f_98)
		lolo.lpD3DMatrixWorld = lolo.local_3->f_9c;
	else
		lolo.lpD3DMatrixWorld = &(lolo.local_3->f_a0);
	lolo.lpD3DMatrixScreen = &(lolo.local_1->f_00038.screen_matrix);
	fast_MatrixMultiplication4x4_transpose(lolo.lpD3DMatrixWorld, &bp10->f_8d0, lolo.lpD3DMatrixScreen);
	C_006ABD9A(lolo.lpD3DMatrixWorld, lolo.lpD3DMatrixScreen, lolo.local_1->f_548fc);//sw_vert:set world_matrix and screen_matrix
	if(bp08->f_2c) {
		lolo.local_5 = bp08->f_34;
		C_00660CF6(lolo.local_5, bp10);//G_DRV_70:SetRenderState[c]
	}
	C_006B6A10(bp08, bp10);//sw:"SetRenderState"
}

//GRAPHIC_1_C4:state(polygon type 5/7/0xd/0xf)
void C_006B72B5(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct {
		struct tRenderState *local_5;
		LPD3DMATRIX lpD3DMatrixScreen;//local_4
		struct t_dx_sfx_e0 *local_3;
		LPD3DMATRIX lpD3DMatrixWorld;//local_2
		struct t_54a74 *local_1;
	}lolo;

	lolo.local_1 = bp10->f_930;
	lolo.local_3 = bp0c->f_30;
	if(lolo.local_3->f_98)
		lolo.lpD3DMatrixWorld = lolo.local_3->f_9c;
	else
		lolo.lpD3DMatrixWorld = &(lolo.local_3->f_a0);
	lolo.lpD3DMatrixScreen = &(lolo.local_1->f_00038.screen_matrix);
	fast_MatrixMultiplication4x4_transpose(lolo.lpD3DMatrixWorld, &bp10->f_8d0, lolo.lpD3DMatrixScreen);
	C_006ABD9A(lolo.lpD3DMatrixWorld, lolo.lpD3DMatrixScreen, lolo.local_1->f_548fc);//sw_vert:set world_matrix and screen_matrix
	if(bp08->f_2c) {
		lolo.local_5 = bp08->f_34;
		C_00660CF6(lolo.local_5, bp10);//G_DRV_70:SetRenderState[c]
	}
	C_006B6A10(bp08, bp10);//sw:"SetRenderState"
}

//GRAPHIC_1_C8:state(polygon type 5/7/0xd/0xf)[bis]
void C_006B736C(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct {
		struct tRenderState *local_5;
		LPD3DMATRIX lpD3DMatrixScreen;//local_4
		struct t_dx_sfx_e0 *local_3;
		LPD3DMATRIX lpD3DMatrixWorld;//local_2
		struct t_54a74 *local_1;
	}lolo;

	lolo.local_1 = bp10->f_930;
	lolo.local_3 = bp0c->f_30;
	if(lolo.local_3->f_98)
		lolo.lpD3DMatrixWorld = lolo.local_3->f_9c;
	else
		lolo.lpD3DMatrixWorld = &(lolo.local_3->f_a0);
	lolo.lpD3DMatrixScreen = &(lolo.local_1->f_00038.screen_matrix);
	fast_MatrixMultiplication4x4_transpose(lolo.lpD3DMatrixWorld, &bp10->f_8d0, lolo.lpD3DMatrixScreen);
	C_006ABD9A(lolo.lpD3DMatrixWorld, lolo.lpD3DMatrixScreen, lolo.local_1->f_548fc);//sw_vert:set world_matrix and screen_matrix
	if(bp08->f_2c) {
		lolo.local_5 = bp08->f_34;
		C_00660CF6(lolo.local_5, bp10);//G_DRV_70:SetRenderState[c]
	}
	C_006B6A10(bp08, bp10);//sw:"SetRenderState"
}

//GRAPHIC_1_D4:render(polygon type 5/7/0xd/0xf)[ter]
void C_006B7423(struct tPolygonInfo *_p08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	int dwTriangleCount;

	if(bp0c->f_30->dwPolygonType <= 7)
		dwTriangleCount = bp0c->dwPolygonCount;
	else
		dwTriangleCount = bp0c->dwPolygonCount * 2;
	C_006B1D60(1, bp0c->dwVertexCount, bp0c->lpwIndices, dwTriangleCount, bp0c->lpvVertices, bp10);//render triangles[sw]?
}

//GRAPHIC_1_D8:render(polygon type 5/7/0xd/0xf)
void C_006B7473(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct {
		struct t_dx_rend_vertex_20 *lpvVertices_1;//local_11
		int dwVertexCount;//local_10
		int dwQuadCount;//local_9
		struct t_dx_sfx_e0 *local_8;
		int dwCurPalette;//local_7
		int local_6;
		struct tRenderState *local_5;
		struct t_dx_rend_vertex_20 *lpvVertices_0;//local_4
		int dwTriangleCount;//local_3
		unsigned char *lpbPalette;//local_2
		int dwPolygonCount;//local_1
	}lolo;

	lolo.local_8 = bp0c->f_30;
	if(bp08->f_2c) {//else 006B75B8
		lolo.local_5 = bp08->f_34;
		lolo.lpbPalette = bp0c->lpbPalette;
		lolo.lpvVertices_0 = bp0c->lpvVertices;
		lolo.dwPolygonCount = bp0c->dwPolygonCount;
		{
			while(lolo.dwPolygonCount > 0) {
				lolo.dwQuadCount = 0;
				lolo.lpvVertices_1 = lolo.lpvVertices_0;
				lolo.dwVertexCount = lolo.local_8->f_38;
				lolo.local_6 = lolo.local_8->f_3c;
				lolo.dwCurPalette = *lolo.lpbPalette;
				//-- --
				//
				//
				//
				//
				//
				//
				//
				//
				//
				//
				//
				//-- --
				C_0068B239(lolo.dwCurPalette, lolo.local_5);//dx_rendi:change palette?
				C_006B6A10(bp08, bp10);//sw:"SetRenderState"
				lolo.lpbPalette ++;
				lolo.dwQuadCount ++;
				//-- --
				while(lolo.dwQuadCount < lolo.dwPolygonCount) {
					if(lolo.dwCurPalette == *lolo.lpbPalette) {
						lolo.dwVertexCount += lolo.local_8->f_38;
						lolo.local_6 += lolo.local_8->f_3c;
						lolo.lpbPalette ++;
						lolo.dwQuadCount ++;
					} else {
						break;
					}
				}//end while
				//-- --
				lolo.lpvVertices_0 += lolo.local_8->f_38 * lolo.dwQuadCount;
				lolo.dwPolygonCount -= lolo.dwQuadCount;
				if(lolo.local_8->dwPolygonType <= 7)
					lolo.dwTriangleCount = lolo.dwQuadCount;
				else
					lolo.dwTriangleCount = lolo.dwQuadCount * 2;
				C_006B1D60(1, lolo.dwVertexCount, bp0c->lpwIndices, lolo.dwTriangleCount, lolo.lpvVertices_1, bp10);//render triangles[sw]?
			}//end while
		}
	}
}

//GRAPHIC_1_DC:state(polygon type 0x12)
void C_006B75BC(struct tPolygonInfo *bp08, struct tIndexedVertices *_p0c, struct t_aa0 *bp10) {
	struct {
		struct t_SW_TriangleTypeData *local_3;
		struct t_dx_rendi_e4 *local_2;
		struct tRenderState *local_1;
	}lolo;

	if(bp08->f_2c) {
		lolo.local_1 = bp08->f_34;
		C_00660CF6(lolo.local_1, bp10);//G_DRV_70:SetRenderState[c]
	}
	C_006B6A10(bp08, bp10);//sw:"SetRenderState"
	lolo.local_3 = &(bp10->f_930->f_00038.triangle_type_data);
	lolo.local_2 = bp10->f_944;
	C_006BE305(lolo.local_2, lolo.local_3);//renderstate line[sw]
}

//GRAPHIC_1_E0:state(polygon type 0x13)
void C_006B7626(struct tPolygonInfo *bp08, struct tIndexedVertices *_p0c, struct t_aa0 *bp10) {
	struct {
		struct t_SW_TriangleTypeData *local_3;
		struct t_dx_rendi_e4 *local_2;
		struct tRenderState *local_1;
	}lolo;

	if(bp08->f_2c) {
		lolo.local_1 = bp08->f_34;
		C_00660CF6(lolo.local_1, bp10);//G_DRV_70:SetRenderState[c]
	}
	C_006B6A10(bp08, bp10);//sw:"SetRenderState"
	lolo.local_3 = &(bp10->f_930->f_00038.triangle_type_data);
	lolo.local_2 = bp10->f_944;
	C_006BE305(lolo.local_2, lolo.local_3);//renderstate line[sw]
}

//GRAPHIC_1_E4:render(polygon type 0x12)
void C_006B7690(struct tPolygonInfo *_p08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	C_006BF11A(bp0c->dwVertexCount, bp0c->lpwIndices, bp0c->dwPolygonCount, bp0c->lpvVertices, bp10);//draw lines[sw]?
}

//GRAPHIC_1_E8:render(polygon type 0x13)
void C_006B76BD(struct tPolygonInfo *_p08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	C_006BF11A(bp0c->dwVertexCount, bp0c->lpwIndices, bp0c->dwPolygonCount, bp0c->lpvVertices, bp10);//draw lines[sw]?
}
