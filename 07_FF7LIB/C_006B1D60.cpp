/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" -- renderer?

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
extern void C_006AB1D0(unsigned int, struct t_dx_rendi_e4 *, struct t_SW_TriangleTypeData *);//set state[sw]?
extern void C_006AB76F(struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_TriangleTypeData *, struct t_SW_Data *);//(callback)draw_triangle_function
extern void C_006ABD7E(LPD3DMATRIX, struct t_SW_VertexRenderData *);//sw_vert:set world_matrix
extern void C_006ABD8C(LPD3DMATRIX, struct t_SW_VertexRenderData *);//sw_vert:set screen_matrix
extern void C_006ABD9A(LPD3DMATRIX, LPD3DMATRIX , struct t_SW_VertexRenderData *);//sw_vert:set world_matrix and screen_matrix
extern void C_006ABDD6(float, float, struct t_SW_VertexRenderData *);//sw_vert:set texture_width and texture_height
extern void C_006AC22B(int, struct t_dx_rend_vertex_20 *, struct t_SW_VertexRenderData *, struct t_SW_Data *);//sw_vert:clipping related[+matrix](optimized)?
extern void C_006AC391(int, struct t_dx_rend_vertex_20 *, struct t_SW_VertexRenderData *, struct t_SW_Data *);//sw_vert:clipping related?
extern void C_006AF01C(struct tTextureObj *, struct t_SW_2DTriangle *);//set texture infos(1)[sw]?
extern void C_006AF09E(struct tTextureObj *, struct t_SW_2DTriangle *);//set texture infos[sw]?
extern void C_006B8C11(int, int, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_TriangleTypeData *, struct t_SW_Data *);
////////////////////////////////////////
//render triangles[sw]?
void C_006B1D60(int bp08, int numVert/*bp0c*/, unsigned short *pIndices/*bp10*/, int dwTriangleCount/*bp14*/, struct t_dx_rend_vertex_20 *bp18, struct t_aa0 *bp1c) {
	struct {
		struct t_SW_Vertex *pVert_2;//local_15
		struct t_SW_Vertex *pVert_1;//local_14
		int i;//local_13
		struct t_SW_TriangleTypeData *local_12;
		struct t_SW_Vertex *pVert_3;//local_11
		int ind_2;//local_10
		int no_cull;//local_9
		int ind_3;//local_8
		int ind_1;//local_7
		struct t_SW_Vertex *local_6;
		struct t_SW_2DTriangle *local_5;
		struct t_SW_VertexRenderData *local_4;
		struct t_dx_rendi_e4 *local_3;
		struct t_54a74 *local_2;
		struct t_SW_Data *local_1;
	}lolo;

	lolo.local_2 = bp1c->f_930;
	lolo.local_1 = &(lolo.local_2->f_00038);
	lolo.local_4 = lolo.local_2->f_548fc;

	lolo.local_5 = lolo.local_2->f_54a60;
	lolo.local_5->constant_z = lolo.local_4->z_asUnsigned;
	if(bp08)
		C_006AC22B(numVert, bp18, lolo.local_4, lolo.local_1);//sw_vert:clipping related[+matrix](optimized)?
	else
		C_006AC391(numVert, bp18, lolo.local_4, lolo.local_1);//sw_vert:clipping related?
	if(lolo.local_4->and_clip)
		return;
	lolo.local_12 = &(lolo.local_1->triangle_type_data);
	lolo.local_6 = lolo.local_4->sw_vertex_array;
	lolo.local_3 = bp1c->f_944;
	lolo.no_cull = lolo.local_3->f_00[G_DRV_STATE_0E];
	if(lolo.local_4->or_clip) {
		//-- clipped --
		for(lolo.i = dwTriangleCount; lolo.i > 0; lolo.i --) {
			lolo.ind_1 = *(pIndices ++); lolo.pVert_1 = &(lolo.local_6[lolo.ind_1]);
			lolo.ind_2 = *(pIndices ++); lolo.pVert_2 = &(lolo.local_6[lolo.ind_2]);
			lolo.ind_3 = *(pIndices ++); lolo.pVert_3 = &(lolo.local_6[lolo.ind_3]);
			if(lolo.pVert_1->visible && lolo.pVert_2->visible && lolo.pVert_3->visible) {//else 006B1F41
				if(CHECK_TRIANGLE_ORIENTATION(lolo.pVert_1, lolo.pVert_2, lolo.pVert_3)) {
					lolo.local_12->draw_triangle_function(lolo.pVert_1, lolo.pVert_2, lolo.pVert_3, lolo.local_12, lolo.local_1);
				} else if(lolo.no_cull) {
					lolo.local_12->draw_triangle_function(lolo.pVert_3, lolo.pVert_2, lolo.pVert_1, lolo.local_12, lolo.local_1);
				}
			} else {
				C_006B8C11(bp08, lolo.no_cull, lolo.pVert_1, lolo.pVert_2, lolo.pVert_3, lolo.local_12, lolo.local_1);
			}
		}//end for
	} else {
		//-- not clipped --
		for(lolo.i = dwTriangleCount; lolo.i > 0; lolo.i --) {
			lolo.ind_1 = *(pIndices ++); lolo.pVert_1 = &(lolo.local_6[lolo.ind_1]);
			lolo.ind_2 = *(pIndices ++); lolo.pVert_2 = &(lolo.local_6[lolo.ind_2]);
			lolo.ind_3 = *(pIndices ++); lolo.pVert_3 = &(lolo.local_6[lolo.ind_3]);
			//
				if(CHECK_TRIANGLE_ORIENTATION(lolo.pVert_1, lolo.pVert_2, lolo.pVert_3)) {
					lolo.local_12->draw_triangle_function(lolo.pVert_1, lolo.pVert_2, lolo.pVert_3, lolo.local_12, lolo.local_1);
				} else if(lolo.no_cull) {
					lolo.local_12->draw_triangle_function(lolo.pVert_1, lolo.pVert_3, lolo.pVert_2, lolo.local_12, lolo.local_1);
				}
			//
			//
			//
		}//end for
	}
}

//render triangles(2)[sw driver]?
void C_006B2074(LPD3DMATRIX lpD3DMatrixWorld/*bp08*/, struct tIndexedPrimitives *bp0c, struct tPolygonInfo *bp10, struct tRenderState *_p14, struct t_g_drv_GroupInfo *bp18, struct t_aa0 *bp1c) {
	struct {
		struct t_dx_rend_vertex_20 *local_13;
		struct t_SW_2DTriangle *local_12;
		struct tTexHeader *local_11;
		struct tTextureObj *local_10;
		float tex_h;//local_9
		float tex_w;//local_8
		int numVert;//local_7
		struct t_SW_VertexRenderData *local_6;
		int dwTriangleCount;//local_5
		struct t_dx_rendi_e4 *local_4;
		struct tPolygonData *local_3;
		struct t_54a74 *local_2;
		struct t_SW_Data *local_1;
	}lolo;

	lolo.local_2 = bp1c->f_930;
	lolo.local_1 = &(lolo.local_2->f_00038);
	lolo.local_6 = lolo.local_2->f_548fc;
	lolo.local_4 = bp1c->f_944;
	//
	//
	//-- texture --
	lolo.local_10 = lolo.local_4->f_28;
	if(lolo.local_10) {//else 006B213D
		lolo.local_12 = lolo.local_2->f_54a60;
		lolo.local_11 = lolo.local_10->f_84;
		lolo.tex_w = lolo.local_1->int_to_float[lolo.local_11->f_3c.dwWidth];
		lolo.tex_h = lolo.local_1->int_to_float[lolo.local_11->f_3c.dwHeight];
		if(lolo.local_10->f_80->dwUsePalette)
			C_006AF09E(lolo.local_10, lolo.local_12);//set texture infos[sw]?
		else
			C_006AF01C(lolo.local_10, lolo.local_12);//set texture infos(1)[sw]?
		C_006ABDD6(lolo.tex_w, lolo.tex_h, lolo.local_6);//sw_vert:set texture_width and texture_height
	}
	//-- --
	C_006AB1D0(bp10->dwSWRenderFlags, lolo.local_4, &(lolo.local_1->triangle_type_data));//set state[sw]?
	//-- --
	if(bp18) {
		lolo.dwTriangleCount = bp18->f_08;
		lolo.numVert = bp18->f_10;
	} else {
		lolo.local_3 = bp10->f_30;
		lolo.dwTriangleCount = lolo.local_3->dwTriangleCount;
		lolo.numVert = lolo.local_3->dwVertexCount;
	}
	lolo.local_13 = bp0c->lpvVertices;
	fast_MatrixMultiplication4x4_transpose(lpD3DMatrixWorld, &(bp1c->f_8d0), &(lolo.local_2->f_00038.screen_matrix));
	C_006ABD9A(lpD3DMatrixWorld, &(lolo.local_2->f_00038.screen_matrix), lolo.local_6);//sw_vert:set world_matrix and screen_matrix
	C_006B1D60(1, lolo.numVert, bp0c->lpwIndices, lolo.dwTriangleCount, lolo.local_13, bp1c);//render triangles[sw]?
}

//render triangles(3)[sw driver]?
void C_006B21F9(struct tIndexedPrimitives *bp08, struct tPolygonInfo *bp0c, struct tRenderState *_p10, struct t_g_drv_GroupInfo *bp14, struct t_aa0 *bp18) {
	struct {
		struct t_dx_rend_vertex_20 *local_13;
		struct t_SW_2DTriangle *local_12;
		struct tTexHeader *local_11;
		struct tTextureObj *local_10;
		float tex_h;//local_9
		float tex_w;//local_8
		int numVert;//local_7
		struct t_SW_VertexRenderData *local_6;
		int dwTriangleCount;//local_5
		struct t_dx_rendi_e4 *local_4;
		struct tPolygonData *local_3;
		struct t_54a74 *local_2;
		struct t_SW_Data *local_1;
	}lolo;

	lolo.local_2 = bp18->f_930;
	lolo.local_1 = &(lolo.local_2->f_00038);
	lolo.local_6 = lolo.local_2->f_548fc;
	lolo.local_4 = bp18->f_944;
	//
	//
	//-- texture --
	lolo.local_10 = lolo.local_4->f_28;
	if(lolo.local_10) {//else 006B22C2
		lolo.local_12 = lolo.local_2->f_54a60;
		lolo.local_11 = lolo.local_10->f_84;
		lolo.tex_w = lolo.local_1->int_to_float[lolo.local_11->f_3c.dwWidth];
		lolo.tex_h = lolo.local_1->int_to_float[lolo.local_11->f_3c.dwHeight];
		if(lolo.local_10->f_80->dwUsePalette)
			C_006AF09E(lolo.local_10, lolo.local_12);//set texture infos[sw]?
		else
			C_006AF01C(lolo.local_10, lolo.local_12);//set texture infos(1)[sw]?
		C_006ABDD6(lolo.tex_w, lolo.tex_h, lolo.local_6);//sw_vert:set texture_width and texture_height
	}
	//-- --
	C_006AB1D0(bp0c->dwSWRenderFlags, lolo.local_4, &(lolo.local_1->triangle_type_data));//set state[sw]?
	//-- --
	if(bp14) {
		lolo.dwTriangleCount = bp14->f_08;
		lolo.numVert = bp14->f_10;
	} else {
		lolo.local_3 = bp0c->f_30;
		lolo.dwTriangleCount = lolo.local_3->dwTriangleCount;
		lolo.numVert = lolo.local_3->dwVertexCount;
	}
	lolo.local_13 = bp08->lpvVertices;
	//
	//
	C_006B1D60(0, lolo.numVert, bp08->lpwIndices, lolo.dwTriangleCount, lolo.local_13, bp18);//render triangles[sw]?
}

unsigned short D_00919514[3] = {0, 1, 2};
//__0091951A 00 00

//[local]render one triangle?
void C_006B2344(struct t_dx_rend_vertex_20 *pVert_1/*bp08*/, struct t_dx_rend_vertex_20 *pVert_2/*bp0c*/, struct t_dx_rend_vertex_20 *pVert_3/*bp10*/, struct t_ComplexBlendInfo *bp14, struct t_aa0 *bp18) {
	struct {
		struct t_dx_rend_vertex_20 local_31[3];
		struct t_dx_rend_vertex_20 *local_7;
		int i;//local_6
		struct t_dx_rend_vertex_20 *local_5;
		struct t_dx_rend_vertex_20 *local_4;
		struct t_dx_rend_vertex_20 *local_3[3];
	}lolo;

	lolo.local_3[0] = pVert_1;
	lolo.local_3[1] = pVert_2;
	lolo.local_3[2] = pVert_3;
	lolo.local_5 = lolo.local_31;
	lolo.local_7 = lolo.local_31;
	switch(bp14->f_00[7]) {
		case 0: case 1: case 2:
			for(lolo.i = 0; lolo.i < 3; lolo.i ++) {
				lolo.local_4 = lolo.local_3[lolo.i];
				if(bp14->f_00[6]) {
					lolo.local_5->x = lolo.local_4->x + bp14->f_14;
					lolo.local_5->y = lolo.local_4->y + bp14->f_18;
					lolo.local_5->z = lolo.local_4->z + bp14->f_1c;
				} else {
					lolo.local_5->x = lolo.local_4->x;
					lolo.local_5->y = lolo.local_4->y;
					lolo.local_5->z = lolo.local_4->z;
				}
				lolo.local_5->color.bgra = lolo.local_4->color.bgra;
				lolo.local_5->tu = lolo.local_4->tu;
				lolo.local_5->tv = lolo.local_4->tv;
				lolo.local_5 ++;
			}//end for
			C_006B1D60(1, 3, D_00919514, 1, lolo.local_7, bp18);//render triangles[sw]?
		break;
	}//end switch
}

//render triangles(4)[sw driver]?
//(sw implementation of dx_mesh:C_006B27A9?)
void C_006B2464(LPD3DMATRIX lpD3DMatrixWorld/*bp08*/, struct tIndexedPrimitives *bp0c, struct tPolygonInfo *bp10, struct tRenderState *bp14, struct t_g_drv_GroupInfo *bp18, struct t_ComplexBlendInfo *bp1c, struct t_aa0 *bp20) {
	struct {
		struct t_dx_rend_vertex_20 *pVertices;//local_22
		struct t_dx_rend_vertex_20 *pVert_2;//local_21
		int i;//local_20
		struct t_dx_rend_vertex_20 *pVert_1;//local_19
		unsigned short *pIndices;//local_18
		int ind_2;//local_17
		int ind_3;//local_16
		int ind_1;//local_15
		struct t_dx_rend_vertex_20 *pVert_3;//local_14
		struct tTexHeader *local_13;
		struct tTextureObj *local_12;
		struct t_SW_2DTriangle *local_11;
		int numVert;//local_10
		float tex_h;//local_9
		struct t_SW_VertexRenderData *local_8;
		int dwTriangleCount;//local_7
		float tex_w;//local_6
		struct t_dx_rendi_e4 *local_5;
		void (*local_4)(struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_TriangleTypeData *, struct t_SW_Data *);
		struct tPolygonData *local_3;
		struct t_54a74 *local_2;
		struct t_SW_Data *local_1;
	}lolo;

	lolo.local_2 = bp20->f_930;
	lolo.local_1 = &(lolo.local_2->f_00038);
	lolo.local_8 = lolo.local_2->f_548fc;
	lolo.local_5 = bp20->f_944;
	lolo.local_11 = lolo.local_2->f_54a60;
	lolo.local_11->constant_z = lolo.local_8->z_asUnsigned;
	//-- texture --
	lolo.local_12 = lolo.local_5->f_28;
	if(lolo.local_12) {//else 006B2538
		//
		lolo.local_13 = lolo.local_12->f_84;
		lolo.tex_w = lolo.local_1->int_to_float[lolo.local_13->f_3c.dwWidth];
		lolo.tex_h = lolo.local_1->int_to_float[lolo.local_13->f_3c.dwHeight];
		if(lolo.local_12->f_80->dwUsePalette)
			C_006AF09E(lolo.local_12, lolo.local_11);//set texture infos[sw]?
		else
			C_006AF01C(lolo.local_12, lolo.local_11);//set texture infos(1)[sw]?
		C_006ABDD6(lolo.tex_w, lolo.tex_h, lolo.local_8);//sw_vert:set texture_width and texture_height
	}
	//-- --
	C_006AB1D0(bp10->dwSWRenderFlags, lolo.local_5, &(lolo.local_1->triangle_type_data));//set state[sw]?
	//-- --
	if(bp18) {
		lolo.dwTriangleCount = bp18->f_08;
		lolo.numVert = bp18->f_10;
	} else {
		lolo.local_3 = bp10->f_30;
		lolo.dwTriangleCount = lolo.local_3->dwTriangleCount;
		lolo.numVert = lolo.local_3->dwVertexCount;
	}
	//
	fast_MatrixMultiplication4x4_transpose(lpD3DMatrixWorld, &(bp20->f_8d0), &(lolo.local_2->f_00038.screen_matrix));
	C_006ABD7E(lpD3DMatrixWorld, lolo.local_8);//sw_vert:set world_matrix
	C_006ABD8C(&(lolo.local_2->f_00038.screen_matrix), lolo.local_8);//sw_vert:set screen_matrix
	//-- backup and set new "draw_triangle_function" --
	lolo.local_4 = lolo.local_1->triangle_type_data.draw_triangle_function;
	lolo.local_1->triangle_type_data.draw_triangle_function = C_006AB76F;
	//--  --
	lolo.local_1->triangle_type_data.dynamic_polygon_data = bp1c;
	lolo.pVertices = bp0c->lpvVertices;
	lolo.pIndices = bp0c->lpwIndices;
	for(lolo.i = lolo.dwTriangleCount; lolo.i > 0; lolo.i --) {
		lolo.ind_1 = *(lolo.pIndices ++); lolo.pVert_1 = &(lolo.pVertices[lolo.ind_1]);
		lolo.ind_2 = *(lolo.pIndices ++); lolo.pVert_2 = &(lolo.pVertices[lolo.ind_2]);
		lolo.ind_3 = *(lolo.pIndices ++); lolo.pVert_3 = &(lolo.pVertices[lolo.ind_3]);
		C_006B2344(lolo.pVert_1, lolo.pVert_2, lolo.pVert_3, bp1c, bp20);//[local]render one triangle?
	}//end switch
	//-- restore "draw_triangle_function" --
	lolo.local_1->triangle_type_data.draw_triangle_function = lolo.local_4;
}
