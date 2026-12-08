/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\dx_mesh.cpp"

#include "../ff7.h"
////////////////////////////////////////
//[local]draw_single_triangle
void C_006B26C0(void *bp08, LPDIRECT3DDEVICE2 lpD3DDevice2/*bp0c*/, struct t_aa0 *bp10) {
	HRESULT hResult;

#if (_MSC_VER < 1500)
#line 0x2a __FF7FILE__	//0x2b
#endif
	DX_DRAWPRIMITIVE_BIS(hResult, lpD3DDevice2, D3DPT_TRIANGLELIST, D3DVT_TLVERTEX, bp08, 3, D3DDP_DONOTUPDATEEXTENTS/*8*/, bp10);
}

//[local]"draws a single set of 2D vertices"
void C_006B2720(struct tIndexedPrimitives *bp08, LPDIRECT3DDEVICE2 lpD3DDevice2/*bp0c*/, struct t_aa0 *bp10) {
	HRESULT hResult;

#if (_MSC_VER < 1500)
#line 0x57 __FF7FILE__	//0x58
#endif
	DX_DRAWINDEXEDPRIMITIVE(hResult, lpD3DDevice2, bp08->d3dptPrimitiveType, D3DVT_TLVERTEX, bp08->lpvVertices, bp08->dwVertexCount, bp08->lpwIndices, bp08->dwIndexCount, D3DDP_DONOTUPDATEEXTENTS/*8*/, bp10);
}

////////////////////////////////////////
#define Local_TransformVertex0(mtx, v_in, v_tmp, v_out) {     \
	fast_multVectorByTransform((mtx), (v_in), &(v_tmp));      \
	if((v_tmp).w > 0.0f) {                                    \
		float fRHW = 1.0f / (v_tmp).w;                        \
		(v_out)->x = (v_tmp).x * fRHW;                        \
		(v_out)->y = (v_tmp).y * fRHW;                        \
		(v_out)->z = (v_tmp).z * fRHW;                        \
		(v_out)->rhw = fRHW;                                  \
	} else {                                                  \
		(v_out)->x = -1.0f;                                   \
		(v_out)->y = -1.0f;                                   \
		(v_out)->z = -1.0f;                                   \
		(v_out)->rhw = -1.0f;                                 \
	}                                                         \
}
////////////////////////////////////////
#define Local_TransformVertex1(mtx, v_in, _z, v_tmp, v_out) { \
	fast_multVectorByTransform((mtx), (v_in), &(v_tmp));      \
	if((v_tmp).w > 0.0f) {                                    \
		float fRHW = 1.0f / (v_tmp).w;                        \
		(v_out)->x = (v_tmp).x * fRHW;                        \
		(v_out)->y = (v_tmp).y * fRHW;                        \
		(v_out)->z = (v_tmp).z * fRHW + (_z);                 \
		(v_out)->rhw = fRHW;                                  \
	} else {                                                  \
		(v_out)->x = -1.0f;                                   \
		(v_out)->y = -1.0f;                                   \
		(v_out)->z = -1.0f;                                   \
		(v_out)->rhw = -1.0f;                                 \
	}                                                         \
}
////////////////////////////////////////
//NOTE: parenthesis around _z causes the generated code to be different
// so we remove them
#define Local_TransformVertex2(mtx, v_in, _z, v_tmp, v_out) { \
	fast_multVectorByTransform((mtx), (v_in), &(v_tmp));      \
	if((v_tmp).w > 0.0f) {                                    \
		float fRHW = 1.0f / (v_tmp).w;                        \
		(v_out)->x = (v_tmp).x * fRHW;                        \
		(v_out)->y = (v_tmp).y * fRHW;                        \
		(v_out)->z = _z;                                      \
		(v_out)->rhw = fRHW;                                  \
	} else {                                                  \
		(v_out)->x = -1.0f;                                   \
		(v_out)->y = -1.0f;                                   \
		(v_out)->z = -1.0f;                                   \
		(v_out)->rhw = -1.0f;                                 \
	}                                                         \
}
////////////////////////////////////////
//dx_mesh:...
void C_006B27A9(LPD3DMATRIX lpD3DMatrixWorld/*bp08*/, struct tIndexedPrimitives *bp0c, struct tPolygonInfo *bp10, struct tRenderState *bp14, struct t_g_drv_GroupInfo *bp18, struct t_ComplexBlendInfo *bp1c, struct t_aa0 *bp20) {
	struct {
		LPD3DVECTOR pSrcVertex;//local_98
		int i;//local_97
		D3DVECTOR local_96;
		struct tVECTOR_F4 local_93;
		struct t_dx_rend_vertex_20 *pDstVertex;//local_89
		float local_88;
		float local_87;
		float local_86;
		LPD3DTLVERTEX local_85;
		struct tVECTOR_F4 *local_84;
		D3DVECTOR local_83;
		LPD3DTLVERTEX local_80;
		struct tVECTOR_F4 *local_79;
		D3DVECTOR local_78;
		D3DVECTOR local_75;
		unsigned short *local_72;
		LPD3DTLVERTEX local_71;
		int local_70;
		LPD3DVECTOR local_69;
		struct t_dx_rend_vertex_20 *local_68;
		int local_67;
		LPD3DVECTOR local_66;
		struct tVECTOR_F4 local_65;
		int local_61;
		struct tVECTOR_F4 local_60;
		struct tVECTOR_F4 local_56;
		LPD3DVECTOR local_52;
		struct t_dx_rend_vertex_20 *local_51;
		D3DTLVERTEX local_50[3];
		struct t_dx_rend_vertex_20 *local_26;
		struct tVECTOR_F4 *local_25;
		int local_24;
		D3DMATRIX local_23;
		LPDIRECT3DDEVICE2 lpD3DDevice2;//local_07
		int dwVertexCount;//local_06
		LPD3DVECTOR local_05;
		int local_04;
		void *local_03;
		struct t_dx_rend_vertex_20 *local_02;
		struct tPolygonData *local_01;
	}lolo;

	lolo.lpD3DDevice2 = bp20->lpD3DDevice2;
	if(lolo.lpD3DDevice2 && lpD3DMatrixWorld) {
		lolo.local_01 = bp10->f_30;
		if(bp18) {//else 006B281B
			lolo.local_04 = bp18->f_08;
			lolo.dwVertexCount = bp18->f_10;
			lolo.local_05 = &(lolo.local_01->pVertex[bp18->f_0c]);
			lolo.local_03 = &(lolo.local_01->f_74[bp18->f_0c]);
		} else {
			lolo.local_04 = bp10->f_30->dwTriangleCount;
			lolo.dwVertexCount = bp10->f_30->dwVertexCount;
			lolo.local_05 = lolo.local_01->pVertex;
			lolo.local_03 = lolo.local_01->f_74;
		}
		lolo.local_02 = bp0c->lpvVertices;
		fast_MatrixMultiplication4x4_transpose(lpD3DMatrixWorld, &bp20->f_8d0, &lolo.local_23);
		//-- commented out --
		if(0) {//else 006B2E1E
			lolo.local_79 = &lolo.local_56;
			lolo.local_84 = &lolo.local_65;
			lolo.local_25 = &lolo.local_60;
			lolo.local_80 = &(lolo.local_50[0]);
			lolo.local_85 = &(lolo.local_50[1]);
			lolo.local_71 = &(lolo.local_50[2]);
			lolo.local_72 = bp0c->lpwIndices;
			for(lolo.local_24 = lolo.local_04; lolo.local_24 > 0; lolo.local_24 --) {
				lolo.local_61 = *lolo.local_72; lolo.local_72 ++;
				lolo.local_70 = *lolo.local_72; lolo.local_72 ++;
				lolo.local_67 = *lolo.local_72; lolo.local_72 ++;
				lolo.local_52 = (LPD3DVECTOR)&(lolo.local_02[lolo.local_61]);
				lolo.local_66 = (LPD3DVECTOR)&(lolo.local_02[lolo.local_70]);
				lolo.local_69 = (LPD3DVECTOR)&(lolo.local_02[lolo.local_67]);
				if(bp1c->f_00[6]) {//else 006B2A90
					lolo.local_83.x = lolo.local_52->x + bp1c->f_14;
					lolo.local_83.y = lolo.local_52->y + bp1c->f_18;
					lolo.local_83.z = lolo.local_52->z + bp1c->f_1c;
					lolo.local_78.x = lolo.local_66->x + bp1c->f_14;
					lolo.local_78.y = lolo.local_66->y + bp1c->f_18;
					lolo.local_78.z = lolo.local_66->z + bp1c->f_1c;
					lolo.local_75.x = lolo.local_69->x + bp1c->f_14;
					lolo.local_75.y = lolo.local_69->y + bp1c->f_18;
					lolo.local_75.z = lolo.local_69->z + bp1c->f_1c;
					fast_multVectorByTransform(&lolo.local_23, &lolo.local_83, lolo.local_79);
					fast_multVectorByTransform(&lolo.local_23, &lolo.local_78, lolo.local_84);
					fast_multVectorByTransform(&lolo.local_23, &lolo.local_75, lolo.local_25);
				} else {
					fast_multVectorByTransform(&lolo.local_23, lolo.local_52, lolo.local_79);
					fast_multVectorByTransform(&lolo.local_23, lolo.local_66, lolo.local_84);
					fast_multVectorByTransform(&lolo.local_23, lolo.local_69, lolo.local_25);
				}
				if(
					lolo.local_79->w > 0.0 &&
					lolo.local_84->w > 0.0 &&
					lolo.local_25->w > 0.0
				) {//else 006B2E14
					lolo.local_86 = 1.0f / lolo.local_79->w;
					lolo.local_87 = 1.0f / lolo.local_84->w;
					lolo.local_88 = 1.0f / lolo.local_25->w;
					lolo.local_80->sx = lolo.local_79->x * lolo.local_86;
					lolo.local_80->sy = lolo.local_79->y * lolo.local_86;
					lolo.local_80->sz = lolo.local_79->z * lolo.local_86;
					lolo.local_80->rhw = lolo.local_86;
					lolo.local_85->sx = lolo.local_84->x * lolo.local_87;
					lolo.local_85->sy = lolo.local_84->y * lolo.local_87;
					lolo.local_85->sz = lolo.local_84->z * lolo.local_87;
					lolo.local_85->rhw = lolo.local_87;
					lolo.local_71->sx = lolo.local_25->x * lolo.local_88;
					lolo.local_71->sy = lolo.local_25->y * lolo.local_88;
					lolo.local_71->sz = lolo.local_25->z * lolo.local_88;
					lolo.local_71->rhw = lolo.local_88;
					//-- --
					switch(bp1c->f_00[7]) {
						case 0: break;
						case 1:
							lolo.local_80->sz += bp1c->f_20;
							lolo.local_85->sz += bp1c->f_20;
							lolo.local_71->sz += bp1c->f_20;
						break;
						case 2:
							lolo.local_80->sz = bp1c->f_20;
							lolo.local_85->sz = bp1c->f_20;
							lolo.local_71->sz = bp1c->f_20;
						break;
					}//end switch
					//-- --
					if(
						(lolo.local_80->sx - lolo.local_85->sx) * (lolo.local_71->sy - lolo.local_85->sy) <=
						(lolo.local_80->sy - lolo.local_85->sy) * (lolo.local_71->sx - lolo.local_85->sx)
					) {//else 006B2E14
						lolo.local_68 = &(lolo.local_02[lolo.local_61]);
						lolo.local_26 = &(lolo.local_02[lolo.local_70]);
						lolo.local_51 = &(lolo.local_02[lolo.local_67]);
						lolo.local_50[0].color = lolo.local_68->color.bgra;
						lolo.local_50[0].tu = lolo.local_68->tu;
						lolo.local_50[0].tv = lolo.local_68->tv;
						lolo.local_50[1].color = lolo.local_26->color.bgra;
						lolo.local_50[1].tu = lolo.local_26->tu;
						lolo.local_50[1].tv = lolo.local_26->tv;
						lolo.local_50[2].color = lolo.local_51->color.bgra;
						lolo.local_50[2].tu = lolo.local_51->tu;
						lolo.local_50[2].tv = lolo.local_51->tv;
						C_006B26C0(&lolo.local_50, lolo.lpD3DDevice2, bp20);//[local]draw_single_triangle
					}
				}
			}//end for
		} else {
			lolo.pSrcVertex = lolo.local_05;
			lolo.pDstVertex = lolo.local_02;
			switch(bp1c->f_00[7]) {
				case 0:
					if(bp1c->f_00[6] != 0) {//else 006B2FC2
						for(lolo.i = lolo.dwVertexCount; lolo.i > 0; lolo.i --) {
							lolo.local_96.x = lolo.pSrcVertex->x + bp1c->f_14;
							lolo.local_96.y = lolo.pSrcVertex->y + bp1c->f_18;
							lolo.local_96.z = lolo.pSrcVertex->z + bp1c->f_1c;
							Local_TransformVertex0(&lolo.local_23, &lolo.local_96, lolo.local_93, lolo.pDstVertex);
							lolo.pDstVertex ++;
							lolo.pSrcVertex ++;
						}//end for
						//goto 006B30CD
					} else {
						for(lolo.i = lolo.dwVertexCount; lolo.i > 0; lolo.i --) {
							Local_TransformVertex0(&lolo.local_23, lolo.pSrcVertex, lolo.local_93, lolo.pDstVertex);
							lolo.pDstVertex ++;
							lolo.pSrcVertex ++;
						}//end for
					}
				break;
				case 1:
					if(bp1c->f_00[6] != 0) {//else 006B3236
						for(lolo.i = lolo.dwVertexCount; lolo.i > 0; lolo.i --) {
							lolo.local_96.x = lolo.pSrcVertex->x + bp1c->f_14;
							lolo.local_96.y = lolo.pSrcVertex->y + bp1c->f_18;
							lolo.local_96.z = lolo.pSrcVertex->z + bp1c->f_1c;
							Local_TransformVertex1(&lolo.local_23, &lolo.local_96, bp1c->f_20, lolo.local_93, lolo.pDstVertex);
							lolo.pDstVertex ++;
							lolo.pSrcVertex ++;
						}//end for
					} else {
						for(lolo.i = lolo.dwVertexCount; lolo.i > 0; lolo.i --) {
							Local_TransformVertex1(&lolo.local_23, lolo.pSrcVertex, bp1c->f_20, lolo.local_93, lolo.pDstVertex);
							lolo.pDstVertex ++;
							lolo.pSrcVertex ++;
						}//end for
					}
				break;
				case 2:
					if(bp1c->f_00[6] != 0) {//else 006B34A4
						for(lolo.i = lolo.dwVertexCount; lolo.i > 0; lolo.i --) {
							lolo.local_96.x = lolo.pSrcVertex->x + bp1c->f_14;
							lolo.local_96.y = lolo.pSrcVertex->y + bp1c->f_18;
							lolo.local_96.z = lolo.pSrcVertex->z + bp1c->f_1c;
							Local_TransformVertex2(&lolo.local_23, &lolo.local_96, bp1c->f_20, lolo.local_93, lolo.pDstVertex);
							lolo.pDstVertex ++;
							lolo.pSrcVertex ++;
						}//end for
					} else {
						for(lolo.i = lolo.dwVertexCount; lolo.i > 0; lolo.i --) {
							Local_TransformVertex2(&lolo.local_23, lolo.pSrcVertex, bp1c->f_20, lolo.local_93, lolo.pDstVertex);
							lolo.pDstVertex ++;
							lolo.pSrcVertex ++;
						}//end for
					}
				break;
			}//end switch
			C_006B2720(bp0c, lolo.lpD3DDevice2, bp20);//[local]"draws a single set of 2D vertices"
		}
	}
}
