/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\dx_rendx.cpp"

#include "../ff7.h"
////////////////////////////////////////
//dx_rendx:render a polygon?
//(called by unused functions)
void C_006A6790(struct tPolygonInfo *bp08, struct t_aa0 *bp0c) {
	struct {
		HRESULT hResult;//local_7
		int local_6;
		struct tTextureObj *local_5;
		struct tRenderState *local_4;
		void *lpvVertices;//local_3
		LPDIRECT3DDEVICE2 lpD3DDevice2;//local_2
		struct tIndexedPrimitives *pIndexedPrimitives;//local_1
	}lolo;

	lolo.lpD3DDevice2 = bp0c->lpD3DDevice2;
	lolo.local_4 = bp08->f_34;
	lolo.local_5 = lolo.local_4->f_14;
	//-- try restore surface ? --
	if(lolo.local_5 && lolo.local_5->f_08) {
		lolo.local_6 = lolo.local_5->f_08->IsLost();
		if(lolo.local_6 == DDERR_SURFACELOST)
			lolo.local_4->f_14 = C_006888B2(lolo.local_5);//dx_graph:restore/reload texture[called after DDERR_SURFACELOST]?
	}
	if(0);
	lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, lolo.local_5->dwTextureHandle);
	lolo.lpD3DDevice2->SetRenderState(D3DRENDERSTATE_SHADEMODE, lolo.local_4->dwD3DShadeMode);
	lolo.pIndexedPrimitives = bp08->f_50[0];
	if(bp08->dwClipped)
		lolo.pIndexedPrimitives->dwFlags &= ~D3DDP_DONOTCLIP;//4
	else
		lolo.pIndexedPrimitives->dwFlags |= D3DDP_DONOTCLIP;//4
	lolo.lpvVertices = bp08->f_54;
	//-- --
#if (_MSC_VER < 1500)
#line 0xe1 __FF7FILE__	//0xec
#endif
	DX_DRAWINDEXEDPRIMITIVE(
		lolo.hResult, lolo.lpD3DDevice2,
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
