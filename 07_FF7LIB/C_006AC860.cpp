/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" -- 

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
//reset "struct t_SW_TriangleClip *"
void C_006AC860(struct t_SW_TriangleClip *bp08) {
	C_006600F2(sizeof(struct t_SW_TriangleClip), bp08);//mem:ZeroMem
}

//sw:set clipping box?
void C_006AC876(struct t_SW_TriangleClip *bp08,struct t_aa0 *bp0c) {
	bp08->f_0004[CLIP_LEFT] = (float)bp0c->dwView_x0;
	bp08->f_0004[CLIP_RIGHT] = (float)bp0c->dwView_x1 + 1.0f;
	bp08->f_0004[CLIP_TOP] = (float)bp0c->dwView_y0;
	bp08->f_0004[CLIP_BOTTOM] = bp0c->dwView_y1 + 1.0f;
	bp08->f_0004[CLIP_NEAR] = bp0c->fNear;
	bp08->f_0004[CLIP_FAR] = bp0c->fFar - 5.0f;
}

//[local]check one bound
int C_006AC8E7(
	int dwBoundId/*bp08*/,
	struct t_SW_Vertex *pVert/*bp0c*/,
	struct t_SW_TriangleClip *bp10
) {
	int dwInBound;//local_1
	
	dwInBound = pVert->visible;
	if(dwInBound) {
		;//
	} else {
		switch(dwBoundId) {
			case CLIP_LEFT: if(pVert->x >= bp10->f_0004[dwBoundId]) dwInBound = 1; break;
			case CLIP_RIGHT: if(pVert->x <= bp10->f_0004[dwBoundId]) dwInBound = 1; break;
			case CLIP_TOP: if(pVert->y >= bp10->f_0004[dwBoundId]) dwInBound = 1; break;
			case CLIP_BOTTOM: if(pVert->y <= bp10->f_0004[dwBoundId]) dwInBound = 1; break;
			case CLIP_NEAR: if(pVert->view.z >= bp10->f_0004[dwBoundId]) dwInBound = 1; break;
			case CLIP_FAR: if(pVert->view.z <= bp10->f_0004[dwBoundId]) dwInBound = 1; break;
		}//end switch
	}

	return dwInBound;
}

//[local]
void C_006AC9F9(
	int dwBoundId/*bp08*/,
	struct t_SW_Vertex *pVert_1/*bp0c*/,
	struct t_SW_Vertex *pVert_2/*bp10*/,
	struct t_SW_Vertex *bp14,
	struct t_SW_TriangleClip *bp18
) {
	struct {
		float bp_2c;
		float bp_28;
		float fTexU_2;//bp_24
		t_dx_rend_vertex_20 *bp_20;
		float fTexU_1;//bp_1c
		t_dx_rend_vertex_20 *bp_18;
		float fDeltaZ;//bp_14
		float fTexV_2;//bp_10
		float fTexV_1;//bp_0c
		float fDeltaX;//bp_08
		float fDeltaY;//bp_04
	}lolo;

	switch(dwBoundId) {
		case CLIP_LEFT: case CLIP_RIGHT:
			lolo.fDeltaX = pVert_2->x - pVert_1->x;
			lolo.fDeltaY = pVert_2->y - pVert_1->y;
			bp14->x = bp18->f_0004[dwBoundId];
			if(lolo.fDeltaX == 0.0f)
				bp14->y = pVert_1->y;
			else
				bp14->y = ((bp14->x - pVert_1->x) * lolo.fDeltaY) / lolo.fDeltaX + pVert_1->y;
		break;
		case CLIP_TOP: case CLIP_BOTTOM:
			lolo.fDeltaX = pVert_2->x - pVert_1->x;
			lolo.fDeltaY = pVert_2->y - pVert_1->y;
			bp14->y = bp18->f_0004[dwBoundId];
			if(lolo.fDeltaY == 0.0f)
				bp14->x = pVert_1->x;
			else
				bp14->x = ((bp14->y - pVert_1->y) * lolo.fDeltaX) / lolo.fDeltaY + pVert_1->x;
		break;
		case CLIP_NEAR: case CLIP_FAR:
			lolo.bp_18 = pVert_1->vertex_pointer;
			if(lolo.bp_18) {
				lolo.fTexU_1 = lolo.bp_18->tu;
				lolo.fTexV_1 = lolo.bp_18->tv;
			} else {
				lolo.fTexU_1 = pVert_1->u;
				lolo.fTexV_1 = pVert_1->v;
			}
			lolo.bp_20 = pVert_2->vertex_pointer;
			if(lolo.bp_20) {
				lolo.fTexU_2 = lolo.bp_20->tu;
				lolo.fTexV_2 = lolo.bp_20->tv;
			} else {
				lolo.fTexU_2 = pVert_2->u;
				lolo.fTexV_2 = pVert_2->v;
			}
			lolo.fDeltaZ = pVert_2->view.z - pVert_1->view.z;
			bp14->view.z = bp18->f_0004[dwBoundId];
			if(lolo.fDeltaZ == 0.0f) {
				bp14->view.x = pVert_1->view.x;
				bp14->view.y = pVert_1->view.y;
				bp14->u = lolo.fTexU_1;
				bp14->v = lolo.fTexV_1;
				bp14->r = pVert_1->r;
				bp14->g = pVert_1->g;
				bp14->b = pVert_1->b;
				bp14->color.bgra = pVert_1->color.bgra;
			} else {
				lolo.fDeltaX = pVert_2->view.x - pVert_1->view.x;
				lolo.fDeltaY = pVert_2->view.y - pVert_1->view.y;
				lolo.bp_28 = bp14->view.z - pVert_1->view.z;
				lolo.bp_2c = lolo.bp_28 / lolo.fDeltaZ;
				bp14->view.x = lolo.fDeltaX * lolo.bp_2c + pVert_1->view.x;
				bp14->view.y = lolo.fDeltaY * lolo.bp_2c + pVert_1->view.y;
				bp14->u = (lolo.fTexU_2 - lolo.fTexU_1) * lolo.bp_2c + lolo.fTexU_1;
				bp14->v = (lolo.fTexV_2 - lolo.fTexV_1) * lolo.bp_2c + lolo.fTexV_1;
				bp14->r = (pVert_2->r - pVert_1->r) * lolo.bp_2c + pVert_1->r;
				bp14->g = (pVert_2->g - pVert_1->g) * lolo.bp_2c + pVert_1->g;
				bp14->b = (pVert_2->b - pVert_1->b) * lolo.bp_2c + pVert_1->b;
				bp14->color.bgra = pVert_1->color.bgra;
			}
		break;
	}//end switch
}

//[local]
int C_006ACCD8(
	int dwBoundId/*bp08*/,
	int bp0c,
	struct t_SW_Vertex **bp10,
	struct t_SW_Vertex *pVert_1/*bp14*/,
	struct t_SW_Vertex *pVert_2/*bp18*/,
	struct t_SW_TriangleClip *bp1c
) {
	struct t_SW_Vertex *local_1;

	if(C_006AC8E7(dwBoundId, pVert_1, bp1c)) {//else 006ACD8F
		if(C_006AC8E7(dwBoundId, pVert_2, bp1c)) {//else 006ACD27
			bp10[bp0c] = pVert_2;
			bp0c ++;
		} else {
			local_1 = &(bp1c->f_00ec[dwBoundId][bp0c]);
			bp10[bp0c] = local_1;
			local_1->visible = 0;
			local_1->converted = 0;
			C_006AC9F9(dwBoundId, pVert_1, pVert_2, local_1, bp1c);
			bp0c ++;
		}
	} else {
		if(C_006AC8E7(dwBoundId, pVert_2, bp1c)) {//else 006ACE1F
			local_1 = &(bp1c->f_00ec[dwBoundId][bp0c]);
			bp10[bp0c] = local_1;
			local_1->visible = 0;
			local_1->converted = 0;
			C_006AC9F9(dwBoundId, pVert_1, pVert_2, local_1, bp1c);
			bp0c ++;
			//-- --
			bp10[bp0c] = pVert_2;
			bp0c ++;
		}
	}

	return bp0c;
}

//sw:
void C_006ACE26(
	unsigned dwClip/*bp08*/,
	struct t_SW_Vertex *pVert_1/*bp0c*/,
	struct t_SW_Vertex *pVert_2/*bp10*/,
	struct t_SW_Vertex *pVert_3/*bp14*/,
	int bp18,
	struct t_SW_TriangleClip *bp1c
) {
	struct {
		int dwClipMask;//local_7
		int local_6;
		struct t_SW_Vertex **local_5;
		struct t_SW_Vertex **local_4;
		int j;//local_3
		int i;//local_2
		int local_1;
	}lolo;

	//
	bp1c->f_0000 = bp18;
	bp1c->f_001c[0] = pVert_1;
	bp1c->f_001c[1] = pVert_2;
	bp1c->f_001c[2] = pVert_3;
	bp1c->f_12ec = 0;
	//
	//
	//
	lolo.local_6 = 3;
	lolo.local_5 = bp1c->f_001c;
	lolo.local_4 = lolo.local_5;
	lolo.dwClipMask = BIT(CLIP_LEFT);
	for(lolo.i = CLIP_LEFT; lolo.i <= bp18; lolo.i ++) {
		if(dwClip & lolo.dwClipMask) {//else 006ACF4B
			lolo.local_1 = lolo.local_6;
			lolo.local_6 = 0;
			lolo.local_4 = bp1c->f_002c[lolo.i];
			for(lolo.j = 0; lolo.j < lolo.local_1 - 1; lolo.j ++)
				lolo.local_6 = C_006ACCD8(lolo.i, lolo.local_6, lolo.local_4, lolo.local_5[lolo.j], lolo.local_5[lolo.j + 1], bp1c);
			lolo.local_6 = C_006ACCD8(lolo.i, lolo.local_6, lolo.local_4, lolo.local_5[lolo.local_1 - 1], lolo.local_5[0], bp1c);
			lolo.local_5 = lolo.local_4;
			if(lolo.local_6 <= 0)
				break;
		}
		lolo.dwClipMask <<= 1;
	}//end for
	bp1c->f_12ec = lolo.local_6;
	bp1c->f_12f0 = lolo.local_4;
}

//sw:
void C_006ACF74(
	struct t_SW_Vertex *pVert_1/*bp08*/,
	struct t_SW_Vertex *pVert_2/*bp0c*/,
	struct t_SW_Vertex *pVert_3/*bp10*/,
	int bp14,
	struct t_SW_TriangleClip *bp18,
	struct t_SW_Data *bp1c
) {
	struct {
		int local_7;
		struct t_SW_Vertex **local_6;
		struct t_SW_VertexRenderData *local_5;
		struct t_SW_Vertex **local_4;
		int j;//local_3
		int i;//local_2
		int local_1;
	}lolo;

	lolo.local_5 = bp1c->vertex_render_data;
	bp18->f_0000 = bp14;
	bp18->f_001c[0] = pVert_1;
	bp18->f_001c[1] = pVert_2;
	bp18->f_001c[2] = pVert_3;
	bp18->f_12ec = 0;
	fast_multVectorByRotTrans(lolo.local_5->world_matrix, (LPD3DVECTOR)pVert_1->vertex_pointer, &(pVert_1->view));
	fast_multVectorByRotTrans(lolo.local_5->world_matrix, (LPD3DVECTOR)pVert_2->vertex_pointer, &(pVert_2->view));
	fast_multVectorByRotTrans(lolo.local_5->world_matrix, (LPD3DVECTOR)pVert_3->vertex_pointer, &(pVert_3->view));
	lolo.local_7 = 3;
	lolo.local_6 = bp18->f_001c;
	lolo.local_4 = lolo.local_6;
	//
	for(lolo.i = CLIP_NEAR; lolo.i <= bp14; lolo.i ++) {
		//
			lolo.local_1 = lolo.local_7;
			lolo.local_7 = 0;
			lolo.local_4 = bp18->f_002c[lolo.i];
			for(lolo.j = 0; lolo.j < lolo.local_1 - 1; lolo.j ++)
				lolo.local_7 = C_006ACCD8(lolo.i, lolo.local_7, lolo.local_4, lolo.local_6[lolo.j], lolo.local_6[lolo.j + 1], bp18);
			lolo.local_7 = C_006ACCD8(lolo.i, lolo.local_7, lolo.local_4, lolo.local_6[lolo.local_1 - 1], lolo.local_6[0], bp18);
			lolo.local_6 = lolo.local_4;
			if(lolo.local_7 <= 0)
				break;
		//
		//
	}//end for
	bp18->f_12ec = lolo.local_7;
	bp18->f_12f0 = lolo.local_4;
}
