/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\dx_rend5.cpp"

#include "../ff7.h"
////////////////////////////////////////
int D_00DB2D18;//possibly defined in this module
////////////////////////////////////////
//dx_rend5:clean
void C_006A3280(struct t_aa0 *bp08) {
	if(bp08 && bp08->lpD3D) {
		RELEASE(bp08->lpD3DViewport2);
		RELEASE(bp08->lpD3DDevice2);
		RELEASE(bp08->lpD3D2);
	}
}

//dx_rend5:initialize Direct3D2?
int C_006A3332(struct t_aa0 *bp08) {
	struct {
		int dwOK;//local_2
		LPDIRECT3D2 lpD3D2;//local_1
	}lolo;

	lolo.dwOK = 0;
	if(bp08 && bp08->dwUseD3D2) {
		if(bp08->lpD3D) {
			if(dx_dbg_Try(bp08->lpD3D->QueryInterface(IID_IDirect3D2, (LPVOID *)&(bp08->lpD3D2)), __FF7FILE__, 0x121)) {
				lolo.lpD3D2 = bp08->lpD3D2;
				if(lolo.lpD3D2)
					lolo.dwOK = 1;
			}
		}
	}

	return lolo.dwOK;
}

//dx_rend5:set rendertarget/currentViewport
int C_006A33BA(
	int dwSetRenderTarget/*bp08*/,
	int dwSetCurrentViewport/*bp0c*/,
	LPDIRECTDRAWSURFACE bp10,
	LPDIRECT3DVIEWPORT2 lpD3DViewport2/*bp14*/,
	struct t_aa0 *bp18
) {
	struct {
		LPDIRECT3DDEVICE2 lpD3DDevice2;//local_4
		int dwSuccess;//local_3
		LPDIRECT3D2 lpD3D2;//local_2
		int dwFlags;//local_1
	}lolo;

	lolo.dwSuccess = 0;
	if(bp10 && lpD3DViewport2 && bp18) {
		lolo.lpD3D2 = bp18->lpD3D2;
		lolo.lpD3DDevice2 = bp18->lpD3DDevice2;
		if(lolo.lpD3D2 && lolo.lpD3DDevice2) {
			lolo.dwSuccess = 1;
			//-- SetRenderTarget --
			lolo.dwFlags = 0;
			if(dwSetRenderTarget) {
				if(dx_dbg_Try(lolo.lpD3DDevice2->SetRenderTarget(bp10, lolo.dwFlags), __FF7FILE__, 0x142)) {
					;
				} else {
					lolo.dwSuccess = 0;
				}
			}
			//-- SetCurrentViewport --
			if(dwSetCurrentViewport) {
				lolo.dwSuccess = 0;
				if(dx_dbg_Try(lolo.lpD3DDevice2->SetCurrentViewport(lpD3DViewport2), __FF7FILE__, 0x14f)) {
					lolo.dwSuccess = 1;
				}
			}
			//-- --
		}
	}

	return lolo.dwSuccess;
}

//dx_rend5:init "struct tIndexedPrimitives"
void C_006A349B(struct tIndexedPrimitives *bp08) {
	if(bp08) {
		C_006600F2(sizeof(struct tIndexedPrimitives), bp08);//mem:ZeroMem
		bp08->d3dptPrimitiveType = D3DPT_TRIANGLELIST;
		bp08->dwFlags = D3DDP_DONOTUPDATEEXTENTS;
	}
}

//dx_rend5:release "struct tIndexedPrimitives"
void C_006A34C8(struct tIndexedPrimitives *bp08) {
	if(bp08) {
		mem_free(bp08->f_24, __FF7FILE__, 0x16d);
		mem_free(bp08->lpwIndices, __FF7FILE__, 0x16e);
		mem_free(bp08, __FF7FILE__, 0x16f);
	}
}

//dx_rend5:alloc&init "struct tIndexedPrimitives"
struct tIndexedPrimitives *C_006A351B() {
	struct tIndexedPrimitives *local_1;

	local_1 = (struct tIndexedPrimitives *)mem_malloc(sizeof(struct tIndexedPrimitives), __FF7FILE__, 0x177);
	if(local_1)
		C_006A349B(local_1);//dx_rend5:init "struct tIndexedPrimitives"

	return local_1;
}

int C_006A3C25(struct tPolygonData *);//get polygon's vertex's size
void *C_006A37F5(void *, struct tRenderState *, struct t_g_drv_GroupInfo *, struct tPolygonData *);//dx_rend5:make vertices stream

//dx_rend5:extract polygon data?
struct tIndexedPrimitives *C_006A354F(int dwIndex/*bp08*/, struct tPolygonData *bp0c) {
	struct {
		struct t_polygon_TriangleInfo *local_13;
		int dwCurrentIndex;//local_12
		int i;//local_11
		unsigned local_10;
		struct t_g_drv_GroupInfo *local_9;
		int dwVertexCount;//local_8
		int dwTriangleCount;//local_7
		int dwFirstVertex;//local_6
		int dwFirstIndex;//local_5
		struct tRenderState *local_4;
		int errIndex;//local_3
		int dwError;//local_2
		struct tIndexedPrimitives *local_1;
	}lolo;

	lolo.dwError = 1;
	lolo.local_1 = 0;
	if(bp0c) {
		lolo.local_1 = C_006A351B();//dx_rend5:alloc&init "struct tIndexedPrimitives"
		if(lolo.local_1) {
			lolo.errIndex = 0;
			lolo.local_4 = 0;
			lolo.local_9 = 0;
			if(bp0c->dwGroupCount > 0) {//else 006A360B
				//-- group --
				if(dwIndex < bp0c->dwGroupCount) {//else 006A3602
					lolo.local_9 = &(bp0c->pGroupInfo[dwIndex]);
					lolo.dwVertexCount = lolo.local_9->f_10;
					lolo.dwTriangleCount = lolo.local_9->f_08;
					lolo.dwFirstVertex = lolo.local_9->f_0c;
					lolo.dwFirstIndex = lolo.local_9->f_04;
					if(bp0c->f_68)
						lolo.local_4 = &(bp0c->f_68[dwIndex]);
					else
						lolo.local_4 = 0;
				} else {
					//error:requested index is above # of groups
					lolo.errIndex = 1;
				}
			} else {
				//-- no group --
				lolo.dwVertexCount = bp0c->dwVertexCount;
				lolo.dwTriangleCount = bp0c->dwTriangleCount;
				lolo.dwFirstVertex = 0;
				lolo.dwFirstIndex = 0;
				lolo.local_4 = bp0c->f_68;
			}
			//-- --
			if(!lolo.errIndex) {//else 006A37D5
				lolo.local_1->f_04 = C_006A3C25(bp0c);//get polygon's vertex's size
				lolo.local_1->d3dptPrimitiveType = D3DPT_TRIANGLELIST;
				switch(bp0c->dwVertexType) {
					case 0: lolo.local_1->dwVertexTypeDesc = D3DVT_VERTEX; break;
					case 1: lolo.local_1->dwVertexTypeDesc = D3DVT_LVERTEX; break;
					case 2: lolo.local_1->dwVertexTypeDesc = D3DVT_TLVERTEX; break;
					default:
						lolo.local_1->dwVertexTypeDesc = D3DVT_VERTEX; break;
				}
				//-- allocate vertices buffer
				lolo.local_1->dwVertexCount = lolo.dwVertexCount;
				lolo.local_1->f_24 = mem_calloc(lolo.local_1->dwVertexCount + 1, lolo.local_1->f_04, __FF7FILE__, 0x1d6);
				//-- align it
				lolo.local_10 = (unsigned)lolo.local_1->f_24;
				lolo.local_1->lpvVertices = (struct t_dx_rend_vertex_20 *)ALIGN(lolo.local_10, sizeof(struct t_dx_rend_vertex_20));
				//-- allocate indexes buffer
				lolo.local_1->dwIndexCount = lolo.dwTriangleCount * 3;
				lolo.local_1->lpwIndices = (unsigned short *)mem_calloc(lolo.local_1->dwIndexCount, sizeof(unsigned short), __FF7FILE__, 0x1e2);
				if(lolo.local_1->lpvVertices && lolo.local_1->lpwIndices) {//else 006A37D5
					//load/convert vertices
					C_006A37F5(lolo.local_1->lpvVertices, lolo.local_4, lolo.local_9, bp0c);//dx_rend5:make vertices stream
					//load/convert indices
					lolo.dwCurrentIndex = 0;
					for(lolo.i = lolo.dwFirstIndex; lolo.i < lolo.dwFirstIndex + lolo.dwTriangleCount; lolo.i ++) {
						lolo.local_13 = &(bp0c->pTriangleInfo[lolo.i]);
						lolo.local_1->lpwIndices[lolo.dwCurrentIndex + 0] = lolo.local_13->f_02[0];
						lolo.local_1->lpwIndices[lolo.dwCurrentIndex + 1] = lolo.local_13->f_02[1];
						lolo.local_1->lpwIndices[lolo.dwCurrentIndex + 2] = lolo.local_13->f_02[2];
						lolo.dwCurrentIndex += 3;
					}
					lolo.dwError = 0;
				}
			}
			//-- release memory in case of error --
			if(lolo.dwError) {
				C_006A34C8(lolo.local_1);//dx_rend5:release "struct tIndexedPrimitives"
				lolo.local_1 = 0;
			}
		}
	}

	return lolo.local_1;
}

void C_006A3BEE(tBGRA *, struct tRenderState *);//alphablend related?

//dx_rend5:make vertices stream
void *C_006A37F5(void *bp08, struct tRenderState *bp0c, struct t_g_drv_GroupInfo *bp10, struct tPolygonData *bp14) {
	struct {
		LPD3DTLVERTEX pTLVertex;//local_10
		float local_9;
		LPD3DLVERTEX pLVertex;//local_8
		LPD3DVERTEX pVertex;//local_7
		int dwHas_uv;//local_6
		int i;//local_5
		int dwVertexCount;//local_4
		int dwFirstVertex;//local_3
		int dwCurrent_uv;//local_2
		int dwFirst_uv;//local_1
	}lolo;

	lolo.dwHas_uv = 0;
	if(bp10) {
		lolo.dwVertexCount = bp10->f_10;
		lolo.dwFirstVertex = bp10->f_0c;
		lolo.dwCurrent_uv = lolo.dwFirst_uv = bp10->f_2c;//start [u,v]
		lolo.dwHas_uv = bp10->f_30;//has [u,v]?
	} else {
		lolo.dwVertexCount = bp14->dwVertexCount;
		lolo.dwFirstVertex = 0;
		lolo.dwCurrent_uv = lolo.dwFirst_uv = 0;//start [u,v]
		lolo.dwHas_uv = (bp14->f_18 > 0);//has [u,v]?
	}
	switch(bp14->dwVertexType) {
		case 0://D3DVT_VERTEX
			lolo.pVertex = (LPD3DVERTEX)bp08;
			for(lolo.i = lolo.dwFirstVertex; lolo.i < lolo.dwFirstVertex + lolo.dwVertexCount; lolo.i ++) {
				lolo.pVertex->x = bp14->pVertex[lolo.i].x;
				lolo.pVertex->y = bp14->pVertex[lolo.i].y;
				lolo.pVertex->z = bp14->pVertex[lolo.i].z;
				if(bp14->dwNormalCount > 0) {
					lolo.pVertex->nx = bp14->pNormal[lolo.i].x;
					lolo.pVertex->ny = bp14->pNormal[lolo.i].y;
					lolo.pVertex->nz = bp14->pNormal[lolo.i].z;
				} else {
					lolo.pVertex->nx = 1.0f;
					lolo.pVertex->ny = 0;
					lolo.pVertex->nz = 0;
				}
				if(lolo.dwHas_uv && lolo.dwCurrent_uv < bp14->f_18) {
					lolo.pVertex->tu = bp14->f_4c[lolo.dwCurrent_uv].fU;
					lolo.pVertex->tv = bp14->f_4c[lolo.dwCurrent_uv].fV;
				} else {
					lolo.pVertex->tu = 0;
					lolo.pVertex->tv = 0;
				}
				lolo.pVertex ++;
				lolo.dwCurrent_uv ++;
			}
			bp08 = lolo.pVertex;
		break;
		case 1://D3DVT_LVERTEX
			lolo.pLVertex = (LPD3DLVERTEX)bp08;
			for(lolo.i = lolo.dwFirstVertex; lolo.i < lolo.dwFirstVertex + lolo.dwVertexCount; lolo.i ++) {
				lolo.pLVertex->x = bp14->pVertex[lolo.i].x;
				lolo.pLVertex->y = bp14->pVertex[lolo.i].y;
				lolo.pLVertex->z = bp14->pVertex[lolo.i].z;
				lolo.pLVertex->dwReserved = 0;
				lolo.pLVertex->color = bp14->pColorVertex[lolo.i].bgra;
				C_006A3BEE((tBGRA *)&(lolo.pLVertex->color), bp0c);//alphablend related?
				lolo.pLVertex->specular = 0xff000000;
				if(lolo.dwHas_uv > 0 && lolo.dwCurrent_uv < bp14->f_18) {
					lolo.pLVertex->tu = bp14->f_4c[lolo.dwCurrent_uv].fU;
					lolo.pLVertex->tv = bp14->f_4c[lolo.dwCurrent_uv].fV;
				} else {
					lolo.pLVertex->tu = 0;
					lolo.pLVertex->tv = 0;
				}
				lolo.pLVertex ++;
				lolo.dwCurrent_uv ++;
			}
			bp08 = lolo.pLVertex;
		break;
		case 2://D3DVT_TLVERTEX
			lolo.pTLVertex = (LPD3DTLVERTEX)bp08;
			for(lolo.i = lolo.dwFirstVertex; lolo.i < lolo.dwFirstVertex + lolo.dwVertexCount; lolo.i ++) {
				lolo.pTLVertex->sx = bp14->pVertex[lolo.i].x;
				lolo.pTLVertex->sy = bp14->pVertex[lolo.i].y;
				lolo.pTLVertex->sz = bp14->pVertex[lolo.i].z;
				lolo.local_9 = 1.0f;
				lolo.pTLVertex->rhw = 1.0f / lolo.local_9;
				lolo.pTLVertex->color = bp14->pColorVertex[lolo.i].bgra;
				C_006A3BEE((tBGRA *)&(lolo.pTLVertex->color), bp0c);//alphablend related?
				lolo.pTLVertex->specular = 0xff000000;
				if(lolo.dwHas_uv > 0 && lolo.dwCurrent_uv < bp14->f_18) {
					lolo.pTLVertex->tu = bp14->f_4c[lolo.dwCurrent_uv].fU;
					lolo.pTLVertex->tv = bp14->f_4c[lolo.dwCurrent_uv].fV;
				} else {
					lolo.pTLVertex->tu = 0;
					lolo.pTLVertex->tv = 0;
				}
				lolo.pTLVertex ++;
				lolo.dwCurrent_uv ++;
			}
			bp08 = lolo.pTLVertex;
		break;
	}//end switch

	return bp08;
}

//alphablend related?
void C_006A3BEE(tBGRA *bp08, struct tRenderState *bp0c) {
	tBGRA local_1;

	if(bp0c && (bp0c->f_08 & BIT(G_DRV_STATE_0A))) {
		local_1 = *bp08;
		local_1.c.a = (unsigned char)bp0c->dwBlendAlpha;
		*bp08 = local_1;
	}
}

int C_006A3C39(int);//get vertex's size

//get polygon's vertex's size
int C_006A3C25(struct tPolygonData *bp08) {
	return C_006A3C39(bp08->dwVertexType);//get vertex's size
}

//get vertex's size
int C_006A3C39(int bp08) {
	int local_1;

	switch(bp08) {
		case 0: local_1 = sizeof(D3DVERTEX); break;
		case 1: local_1 = sizeof(D3DLVERTEX); break;
		case 2: local_1 = sizeof(D3DTLVERTEX); break;
		default:
			local_1 = sizeof(D3DVERTEX);
	}//end switch

	return local_1;
}

//[D3D2]GRAPHIC_0_40:PolyAllocMemory
int C_006A3C82(struct tPolygonInfo *bp08) {
	int dwOK;
	
	dwOK = 0;
	if(bp08) {
		bp08->f_50 = (struct tIndexedPrimitives **)mem_calloc(bp08->dwGroupCount, sizeof(struct tIndexedPrimitives **), __FF7FILE__, 0x219);
		if(bp08->f_50)
			dwOK = 1;
	}

	return dwOK;
}

//[D3D2]GRAPHIC_0_44:PolyLoad
int C_006A3CCB(int dwIndex/*bp08*/, struct tMatrixInfo *_p0c, struct tRenderState *_p10, struct t_g_drv_GroupInfo *_p14, struct tPolygonData *bp18, struct tPolygonInfo *bp1c, struct t_aa0 *_p20) {
	int dwOK;
	
	dwOK = 0;
	if(bp18) {//else 006A3D22
		if(bp1c->f_50) {
			bp1c->f_50[dwIndex] = C_006A354F(dwIndex, bp18);//dx_rend5:extract polygon data?
			if(bp1c->f_50[dwIndex])
				dwOK = 1;
			else
				dwOK = 0;
		}
	} else {
		dwOK = 1;
	}

	return dwOK;
}

//GRAPHIC_0_68:SetRenderState
void C_006A3D30(struct tRenderState *bp08, struct t_aa0 *bp0c) {
	struct {
		struct tTextureObj *local_14;
		struct tTexHeader *local_13;
		int dwTextureHandle_2;//local_12
		struct tPalette *local_11;
		int local_10;
		int dwAlphaRef;//local_9
		struct tTextureObj *local_8;
		struct tTexHeader *local_7;
		int dwTextureHandle_1;//local_6
		struct tPalette *local_5;
		int dwValue;//local_4
		int local_3;
		int local_2;
		LPDIRECT3DDEVICE2 lpD3DDevice2;//local_1
	}lolo;

	lolo.lpD3DDevice2 = bp0c->lpD3DDevice2;
	if(bp08 && lolo.lpD3DDevice2) {
		lolo.local_2 = bp08->f_0c;
		if(lolo.local_2 & ~(BIT(G_DRV_STATE_11)|BIT(G_DRV_STATE_0A)|BIT(G_DRV_STATE_01))) {//0xFFFDFBFD//else 006A4515
			//-- WIREFRAME --
			if(lolo.local_2 & BIT(G_DRV_STATE_00)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_00))
					lolo.dwValue = D3DFILL_WIREFRAME;
				else
					lolo.dwValue = D3DFILL_SOLID;
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_FILLMODE, lolo.dwValue);
			}
			//-- TEXTURE --
			if(lolo.local_2 & BIT(G_DRV_STATE_01)) {//else 006A3EA9
				lolo.local_8 = bp08->f_14;
				if(lolo.local_8 && (bp08->f_08 & BIT(G_DRV_STATE_01))) {//else 006A3E80
					lolo.local_7 = lolo.local_8->f_84;
					lolo.dwTextureHandle_1 = lolo.local_8->dwTextureHandle;
					lolo.local_5 = lolo.local_8->f_8c;
					if(lolo.local_5) {//else 006A3E53
						if(lolo.local_5->f_1c) {//else 006A3E38
							if(lolo.local_5->f_20[lolo.local_8->dwCurrentPaletteIndex] & 1)
								lolo.local_3 = TRUE;
							else
								lolo.local_3 = FALSE;
						} else {
							if(lolo.local_7->f_08)
								lolo.local_3 = TRUE;
							else
								lolo.local_3 = FALSE;
						}
					} else {
						if(lolo.local_7->f_08)
							lolo.local_3 = TRUE;
						else
							lolo.local_3 = FALSE;
					}
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, lolo.local_3);
				} else {
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, 0);
					lolo.dwTextureHandle_1 = 0;
				}
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, lolo.dwTextureHandle_1);
			}
			//-- DITHER --
			if(lolo.local_2 & BIT(G_DRV_STATE_09)) {//else 006A3EE7
				if(bp08->f_08 & BIT(G_DRV_STATE_09))
					lolo.local_3 = TRUE;
				else
					lolo.local_3 = FALSE;
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_DITHERENABLE, lolo.local_3);
			}
			//-- LINEARFILTER --
			if(lolo.local_2 & BIT(G_DRV_STATE_02)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_02)) {
					if(bp0c) {
						if(bp0c->f_988)
							//sw[emulation]
							lolo.dwValue = D3DFILTER_NEAREST;
						else
							//hw
							lolo.dwValue = D3DFILTER_LINEAR;
					} else {
						lolo.dwValue = D3DFILTER_NEAREST;
					}
				} else {
					lolo.dwValue = D3DFILTER_NEAREST;
				}
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_TEXTUREMAG, lolo.dwValue);
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_TEXTUREMIN, lolo.dwValue);
			}
			//-- PERSPECTIVE --
			if(lolo.local_2 & BIT(G_DRV_STATE_03)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_03))
					lolo.local_3 = TRUE;
				else
					lolo.local_3 = FALSE;
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_TEXTUREPERSPECTIVE, lolo.local_3);
			}
			//-- NOCULL --
			if(lolo.local_2 & BIT(G_DRV_STATE_0E)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_0E)) {
					lolo.dwValue = D3DCULL_NONE;
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_CULLMODE, lolo.dwValue);
				} else if(lolo.local_2 & BIT(G_DRV_STATE_0D)) {
					if(bp08->f_08 & BIT(G_DRV_STATE_0D))
						lolo.dwValue = D3DCULL_CW;
					else
						lolo.dwValue = D3DCULL_CCW;
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_CULLMODE, lolo.dwValue);
				}
			} else if(lolo.local_2 & BIT(G_DRV_STATE_0D)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_0D))
					lolo.dwValue = D3DCULL_CW;
				else
					lolo.dwValue = D3DCULL_CCW;
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_CULLMODE, lolo.dwValue);
			}
			//-- DEPTHTEST --
			if(lolo.local_2 & BIT(G_DRV_STATE_0F)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_0F))
					lolo.local_3 = TRUE;
				else
					lolo.local_3 = FALSE;
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ZENABLE, lolo.local_3);
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);
			}
			//-- DEPTHMASK --
			if(lolo.local_2 & BIT(G_DRV_STATE_10)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_10))
					lolo.local_3 = TRUE;
				else
					lolo.local_3 = FALSE;
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, lolo.local_3);
			}
			//-- COLORKEY --
			if(lolo.local_2 & BIT(G_DRV_STATE_08)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_08))
					lolo.local_3 = TRUE;
				else
					lolo.local_3 = FALSE;
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, lolo.local_3);
			}
//006A4110
			//-- ALPHABLEND --
			if(lolo.local_2 & BIT(G_DRV_STATE_0A)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_0A))
					lolo.local_3 = TRUE;
				else
					lolo.local_3 = FALSE;
				if(bp0c->f_94c)//???
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, lolo.local_3);
				else
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, lolo.local_3);
				if(lolo.local_3) {//else 006A4204
					if(bp0c->f_93c) {//else 006A41CC
						lolo.dwValue = bp0c->f_940->dwSrcBlend;
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_SRCBLEND, lolo.dwValue);
						lolo.dwValue = bp0c->f_940->dwDstBlend;
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_DESTBLEND, lolo.dwValue);
					} else {
						lolo.dwValue = bp08->dwSrcBlend;
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_SRCBLEND, lolo.dwValue);
						lolo.dwValue = bp08->dwDstBlend;
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_DESTBLEND, lolo.dwValue);
					}
				} else {
					lolo.dwValue = D3DBLEND_ONE;
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_SRCBLEND, lolo.dwValue);
					lolo.dwValue = D3DBLEND_ZERO;
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_DESTBLEND, lolo.dwValue);
				}
			}
			//-- TMAPBLEND --
			if(lolo.local_2 & BIT(G_DRV_STATE_04)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_04))
					lolo.dwValue = D3DTBLEND_MODULATE;
				else
					lolo.dwValue = D3DTBLEND_MODULATE;
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_TEXTUREMAPBLEND, lolo.dwValue);
			}
			//-- ALPHATEST --
			if(lolo.local_2 & BIT(G_DRV_STATE_0B)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_0B))
					lolo.local_3 = TRUE;
				else
					lolo.local_3 = FALSE;
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ALPHATESTENABLE, lolo.local_3);
				if(lolo.local_3) {
					lolo.dwValue = D3DCMP_GREATER;
					lolo.dwAlphaRef = bp08->dwAlphaRef;
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ALPHAFUNC, lolo.dwValue);
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ALPHAREF, lolo.dwAlphaRef);
				} else {
					lolo.dwValue = D3DCMP_ALWAYS;
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ALPHAFUNC, lolo.dwValue);
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ALPHAREF, bp08->dwAlphaRef);
				}
			}
			//-- ANTIALIAS --
			if(lolo.local_2 & BIT(G_DRV_STATE_0C)) {
				//maybe original programmer expected TRUE/FALSE for lolo.local_3?
				if(bp08->f_08 & BIT(G_DRV_STATE_0C))
					lolo.local_3 = D3DANTIALIAS_SORTDEPENDENT;//1
				else
					lolo.local_3 = D3DANTIALIAS_NONE;//0
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ANTIALIAS, lolo.local_3);
			}
			//-- FOG --
			if(lolo.local_2 & BIT(G_DRV_STATE_14)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_14))
					lolo.local_3 = TRUE;
				else
					lolo.local_3 = FALSE;
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_FOGENABLE, lolo.local_3);
			}
			//-- SPECULAR --
			if(lolo.local_2 & BIT(G_DRV_STATE_12)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_12))
					lolo.local_3 = TRUE;
				else
					lolo.local_3 = FALSE;
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_SPECULARENABLE, lolo.local_3);
			}
			//-- SHADEMODE --
			if(lolo.local_2 & BIT(G_DRV_STATE_11)) {
				if((bp08->f_08 & BIT(G_DRV_STATE_11)) && bp0c->f_92c == 0)
					lolo.dwValue = bp08->dwD3DShadeMode;
				else
					lolo.dwValue = D3DSHADE_FLAT;
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_SHADEMODE, lolo.dwValue);
			}
			//-- LIGHTSTATE --
			if(lolo.local_2 & BIT(G_DRV_STATE_13)) {
				lolo.local_10 = bp08->f_28;
				if(bp08->f_30 && (bp08->f_08 & BIT(G_DRV_STATE_13))) {
					lolo.lpD3DDevice2->SetLightState(D3DLIGHTSTATE_MATERIAL, *(bp08->f_30));
					lolo.lpD3DDevice2->SetLightState(D3DLIGHTSTATE_AMBIENT, lolo.local_10);
				} else {
					lolo.lpD3DDevice2->SetLightState(D3DLIGHTSTATE_MATERIAL, 0);
					lolo.lpD3DDevice2->SetLightState(D3DLIGHTSTATE_AMBIENT, lolo.local_10);
				}
			}
			//-- WRAPU --
			if(lolo.local_2 & BIT(G_DRV_STATE_05)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_05))
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_WRAPU, 1);
				else
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_WRAPU, 0);
			}
			//-- WRAPV --
			if(lolo.local_2 & BIT(G_DRV_STATE_06)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_06))
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_WRAPV, 1);
				else
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_WRAPV, 0);
			}
			//goto 006A4798
		} else {
			if(lolo.local_2 & ~(BIT(G_DRV_STATE_11)|BIT(G_DRV_STATE_01))) {//0xfffdfffd//006A464C
				//-- ALPHABLEND --
				if(lolo.local_2 & BIT(G_DRV_STATE_0A)) {//006A464C
					if(bp08->f_08 & BIT(G_DRV_STATE_0A))
						lolo.local_3 = TRUE;
					else
						lolo.local_3 = FALSE;
					if(bp0c->f_94c)//???
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, lolo.local_3);
					else
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, lolo.local_3);
					if(lolo.local_3) {
						if(bp0c->f_93c) {
							lolo.dwValue = bp0c->f_940->dwSrcBlend;
							lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_SRCBLEND, lolo.dwValue);
							lolo.dwValue = bp0c->f_940->dwDstBlend;
							lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_DESTBLEND, lolo.dwValue);
						} else {
							lolo.dwValue = bp08->dwSrcBlend;
							lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_SRCBLEND, lolo.dwValue);
							lolo.dwValue = bp08->dwDstBlend;
							lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_DESTBLEND, lolo.dwValue);
						}
					} else {
						lolo.dwValue = D3DBLEND_ONE;
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_SRCBLEND, lolo.dwValue);
						lolo.dwValue = D3DBLEND_ZERO;
						lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_DESTBLEND, lolo.dwValue);
					}
				}
			}
			//-- TEXTURE --
			if(lolo.local_2 & BIT(G_DRV_STATE_01)) {
				lolo.local_14 = bp08->f_14;
				if(lolo.local_14 && (bp08->f_08 & BIT(G_DRV_STATE_01))) {
					lolo.local_13 = lolo.local_14->f_84;
					lolo.dwTextureHandle_2 = lolo.local_14->dwTextureHandle;
					lolo.local_11 = lolo.local_14->f_8c;
					if(lolo.local_11) {
						if(lolo.local_11->f_1c) {
							if(lolo.local_11->f_20[lolo.local_14->dwCurrentPaletteIndex] & 1)
								lolo.local_3 = TRUE;
							else
								lolo.local_3 = FALSE;
						} else {
							if(lolo.local_13->f_08)
								lolo.local_3 = TRUE;
							else
								lolo.local_3 = FALSE;
						}
					} else {
						if(lolo.local_13->f_08)
							lolo.local_3 = TRUE;
						else
							lolo.local_3 = FALSE;
					}
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, lolo.local_3);
				} else {
					lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, 0);
					lolo.dwTextureHandle_2 = 0;
				}
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, lolo.dwTextureHandle_2);
			}
			//-- SHADEMODE --
			if(lolo.local_2 & BIT(G_DRV_STATE_11)) {
				if((bp08->f_08 & BIT(G_DRV_STATE_11)) && bp0c->f_92c == 0)
					lolo.dwValue = bp08->dwD3DShadeMode;
				else
					lolo.dwValue = D3DSHADE_FLAT;
				lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_SHADEMODE, lolo.dwValue);
			}
			//
		}
	}
}

//dx_rend5:increment "ASYNC COUNT"
void C_006A479C(int _p08, struct t_aa0 *_p0c) {
	//_p08 is always 1?
	D_00DB2D18 ++;
}

D3DMATRIX D_00912C50 = {
	1.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 1.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 1.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 1.0f
};

//dx_rend5:render for "_EC"[d3d2]
void C_006A47AE(int dwLayer/*bp08*/, struct t_list_List *bp0c, struct t_aa0 *bp10) {
	struct {
		char bp_12c[200];
		HRESULT hResult_3;//bp_64
		HRESULT hResult_2;//bp_60
		struct t_dx_sfx_84 *pPoly;//bp_5c
		void *bp_58;
		LPD3DMATRIX bp_54;
		HRESULT hResult_1;//bp_50
		LPD3DMATRIX bp_4c;
		struct t_instance_90 *bp_48;
		int bp_44;
		struct tTextureObj *bp_40;
		int dwRenderNow;//bp_3c
		struct t_light_5ac *bp_38;
		int bp_34;
		struct t_g_drv_GroupInfo *bp_30;
		int i;//bp_2c
		struct t_instance_18 *bp_28;
		int dwIsSync;//bp_24
		struct tRenderState *pRenderState;//bp_20
		int dwIsActive;//bp_1c
		struct tMatrixInfo *bp_18;
		LPDIRECT3DDEVICE2 lpD3DDevice2;//local_5
		struct t_list_Node *bp_10;//local_4
		struct tIndexedPrimitives *pIndexedPrimitives;//local_3
		int bp_08;//local_2;
		struct tPolygonInfo *bp_04;
	}lolo;

	lolo.bp_08 = 0;
	lolo.lpD3DDevice2 = bp10->lpD3DDevice2;
	//
	if(bp0c && bp10 && lolo.lpD3DDevice2) {//else 006A4ED0
		lolo.bp_10 = bp0c->pHead;
		while(lolo.bp_10) {
			lolo.bp_04 = (struct tPolygonInfo *)lolo.bp_10->pData;
			if(lolo.bp_04 && lolo.bp_04->dwActive) {//else 006A4EC3
				lolo.bp_18 = lolo.bp_04->f_40;
				lolo.bp_28 = &(lolo.bp_04->f_14);
				lolo.dwIsActive = 0;
				//-- is sync? --
				if(lolo.bp_28->dwActive) {//==was allocated with C_0068F860?
					lolo.dwIsActive = 1;
					if(lolo.bp_28->f_14->dwFrameCounter == lolo.bp_28->dwFrameCounter)
						lolo.dwIsSync = 1;
					else
						lolo.dwIsSync = 0;
				}
				//-- --
				lolo.pRenderState = lolo.bp_04->f_34;
				lolo.bp_34 = 0;
				lolo.bp_38 = lolo.bp_04->f_44;
				if(lolo.bp_38 && (lolo.bp_38->dwFlags & 2))
					lolo.bp_34 = 1;
				g_drv_setRenderState(G_DRV_STATE_12, lolo.bp_34, bp10);
				//-- --
				lolo.bp_30 = 0;
				if(lolo.bp_04->f_30)
					lolo.bp_30 = lolo.bp_04->f_30->pGroupInfo;
				//-- --
				for(lolo.i = 0; lolo.i < lolo.bp_04->dwGroupCount; lolo.i ++) {
					if(lolo.pRenderState) {//else 006A4936
						switch(dwLayer) {
							case 0: lolo.dwRenderNow = !(lolo.pRenderState->f_08 & (BIT(G_DRV_STATE_0A)|BIT(G_DRV_STATE_04))); break;
							case 1: lolo.dwRenderNow = (lolo.pRenderState->f_08 & (BIT(G_DRV_STATE_0A)|BIT(G_DRV_STATE_04))); break;
							default:
								lolo.dwRenderNow = 0;
						}//end switch
					} else {
						lolo.dwRenderNow = 1;
					}
					if(lolo.dwRenderNow) {//else 006A4EA0
						//-- try restore surface ? --
						if(lolo.pRenderState && (lolo.bp_40 = lolo.pRenderState->f_14) && lolo.bp_40->f_08) {//else 006A49A3
							if((lolo.bp_44 = lolo.bp_40->f_08->IsLost()) == DDERR_SURFACELOST) {//else 006A49A3
								if((lolo.pRenderState->f_14 = C_006888B2(lolo.bp_40)) == 0)//dx_graph:restore/reload texture[called after DDERR_SURFACELOST]?
									break;//goto 006A4EC3
							}
						}
//006A49A3
						//-- --
						C_00660D46(lolo.pRenderState, bp10);//G_DRV_68:SetRenderState
						if(lolo.bp_18) {
							if(lolo.bp_18->f_24)
								lolo.lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_VIEW, lolo.bp_18->f_18);
							if(lolo.bp_18->f_28)
								lolo.lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_PROJECTION, lolo.bp_18->f_1c);
						}
						//-- --
						if(lolo.dwIsActive) {//else 006A4D96
							if(lolo.dwIsSync && (lolo.bp_48 = lolo.bp_28->f_10)) {//else 006A4D91
								switch(lolo.bp_48->f_04) {
									case 0:
										do {
											switch(lolo.bp_28->f_08) {
												case 0: lolo.bp_4c = 0; break;//2D?
												case 1: lolo.bp_4c = &(lolo.bp_48->f_0c); break;//3D?
												case 2:
													fast_MatrixMultiplicationRotTrans(&(lolo.bp_48->f_0c), bp10->f_2fc, &D_00912C50);
													lolo.bp_4c = &D_00912C50;
												break;
												default:
													lolo.bp_4c = 0;
											}//end switch
											if(lolo.bp_4c && lolo.bp_18 && lolo.bp_18->f_20)
												lolo.lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, lolo.bp_4c);
											if(lolo.bp_04->f_50 && (lolo.pIndexedPrimitives = lolo.bp_04->f_50[lolo.i])) {//else 006A4BBB
												//-- --







												//-- --
												if(lolo.bp_04->dwClipped == 0)
													lolo.pIndexedPrimitives->dwFlags |= D3DDP_DONOTCLIP;//4
												else
													lolo.pIndexedPrimitives->dwFlags &= ~D3DDP_DONOTCLIP;//4
												//-- --
#if (_MSC_VER < 1500)
#line 0x5bd __FF7FILE__	//0x5c8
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
													bp10
												);
											}//if(lolo.bp_04->f_50 && ...) ...
//006A4BBB
											lolo.bp_48 = lolo.bp_48->pNext;
										} while(lolo.bp_48);
									break;
									case 2:
										do {
											switch(lolo.bp_28->f_08) {
												case 0: lolo.bp_54 = 0; break;//2D?
												case 1: lolo.bp_54 = &(lolo.bp_48->f_0c); break;//3D?
												case 2:
													fast_MatrixMultiplicationRotTrans(&(lolo.bp_48->f_0c), bp10->f_2fc, &D_00912C50);
													lolo.bp_54 = &D_00912C50;
												break;
												default:
													lolo.bp_54 = 0;
											}//end switch
											if(lolo.bp_54 && lolo.bp_18 && lolo.bp_18->f_20)
												lolo.lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, lolo.bp_54);
											if(lolo.bp_04->f_50 && (lolo.pIndexedPrimitives = lolo.bp_04->f_50[lolo.i])) {//else 006A4D7F
												//-- --
												lolo.pPoly = lolo.bp_48->f_08;
												if(lolo.pPoly->dwPolygonType == DX_SFX_TYPE_11) {
													lolo.bp_58 = lolo.pPoly->f_7c;
												} else {
													C_00671742(0, lolo.pRenderState, lolo.pPoly);//dx_sfx:convert to vertices?
													lolo.bp_58 = lolo.pIndexedPrimitives->lpvVertices;
												}
												//-- --
												if(lolo.bp_04->dwClipped == 0)
													lolo.pIndexedPrimitives->dwFlags |= D3DDP_DONOTCLIP;//4
												else
													lolo.pIndexedPrimitives->dwFlags &= ~D3DDP_DONOTCLIP;//4
												//-- --
#if (_MSC_VER < 1500)
#line 0x644 __FF7FILE__	//0x64f
#endif
												DX_DRAWINDEXEDPRIMITIVE(
													lolo.hResult_2, lolo.lpD3DDevice2,
													lolo.pIndexedPrimitives->d3dptPrimitiveType,
													lolo.pIndexedPrimitives->dwVertexTypeDesc,
													lolo.bp_58,
													lolo.pIndexedPrimitives->dwVertexCount,
													lolo.pIndexedPrimitives->lpwIndices,
													lolo.pIndexedPrimitives->dwIndexCount,
													lolo.pIndexedPrimitives->dwFlags,
													bp10
												);
											}//if(lolo.bp_04->f_50 && ...) ...
//006A4D7F
											lolo.bp_48 = lolo.bp_48->pNext;
										} while(lolo.bp_48);
									break;
								}//end switch
							}//if(lolo.dwIsSync && ...) ...
//006A4D91 goto 006A4EA0
						} else {
							if(lolo.bp_04->f_50 && (lolo.pIndexedPrimitives = lolo.bp_04->f_50[lolo.i])) {//else 006A4EA0
								//-- --
								if(lolo.bp_18 && lolo.bp_18->f_20)
									lolo.lpD3DDevice2->SetTransform(D3DTRANSFORMSTATE_WORLD, lolo.bp_18->f_14);





								//-- --
								if(lolo.bp_04->dwClipped == 0)
									lolo.pIndexedPrimitives->dwFlags |= D3DDP_DONOTCLIP;//4
								else
									lolo.pIndexedPrimitives->dwFlags &= ~D3DDP_DONOTCLIP;//4
								//-- --
#if (_MSC_VER < 1500)
#line 0x6bd __FF7FILE__	//0x6c8
#endif
								DX_DRAWINDEXEDPRIMITIVE(
									lolo.hResult_3, lolo.lpD3DDevice2,
									lolo.pIndexedPrimitives->d3dptPrimitiveType,
									lolo.pIndexedPrimitives->dwVertexTypeDesc,
									lolo.pIndexedPrimitives->lpvVertices,
									lolo.pIndexedPrimitives->dwVertexCount,
									lolo.pIndexedPrimitives->lpwIndices,
									lolo.pIndexedPrimitives->dwIndexCount,
									lolo.pIndexedPrimitives->dwFlags,
									bp10
								);
							}//if(lolo.bp_04->f_50 && ...) ...
						}//if(lolo.dwIsActive) ...
					}//if(lolo.dwRenderNow) ...
//006A4EA0
					if(lolo.pRenderState)
						lolo.pRenderState ++;
					if(lolo.bp_30)
						lolo.bp_30 ++;
				}//end for
			}
//006A4EC3
			lolo.bp_10 = lolo.bp_10->pNext;
		}//while(lolo.bp_10) {...
	}
//006A4ED0
	if(0) {
		sprintf(lolo.bp_12c, "ASYNC COUNT %d \n", D_00DB2D18);
		dx_dbg_puts(lolo.bp_12c);
		D_00DB2D18 = 0;
	}
}
