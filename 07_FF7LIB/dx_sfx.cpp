/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\dx_sfx.cpp"

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
struct t_dx_sfx_10 {//size 0x10
	/*00*/int dwPolygonType;
	/*04*/int dwPaletteCount;
	/*08*/int dwWidth,dwHeight;
};

struct t_dx_sfx_3c {//size 0x3c
	/*00*/int dwX,dwY;
	/*08*/float fX,fY;
	/*10*/int dwWidth,dwHeight;
	/*18*/float fUnitU,fUnitV;
	/*20*/int dwTexX,dwTexY;
	/*28*/float fU,fV;
	/*30*/float fZ;
	/*34*/int dwQuadCount;
	/*38*/struct t_heap_3c *f_38;//heap of[4 * struct t_dx_rend_vertex_20]
};
////////////////////////////////////////
//-- [x,y,z] --
/*static */float D_0090CBC8[6][3] = {
	{-50.0f,-50.0f, 0.0f},
	{-50.0f, 50.0f, 0.0f},
	{ 50.0f,-50.0f, 0.0f},
	{ 50.0f,-50.0f, 0.0f},
	{-50.0f, 50.0f, 0.0f},
	{ 50.0f, 50.0f, 0.0f}
};
//-- [u,v] --
/*static */float D_0090CC10[6][2] = {
	{0.0f, 0.0f},
	{0.0f, 1.0f},
	{1.0f, 0.0f},
	{1.0f, 0.0f},
	{0.0f, 1.0f},
	{1.0f, 1.0f}
};

/*static */const char *D_0090CC40[0x10] = {
	/*0090CDD8*/"TF2D.P",
	/*0090CDE0*/"TF3D.P",
	/*0090CDE8*/"TG2D.P",
	/*0090CDF0*/"TG3D.P",
	/*0090CDF8*/"T2D.P",
	/*0090CE00*/"T3D.P",
	/*0090CE08*/"TGT2D.P",
	/*0090CE10*/"TGT3D.P",
	/*0090CE18*/"SF2D.P",
	/*0090CE20*/"SF3D.P",
	/*0090CE28*/"SG2D.P",
	/*0090CE30*/"SG3D.P",
	/*0090CE38*/"S2D.P",
	/*0090CE40*/"S3D.P",
	/*0090CE48*/"SGT2D.P",
	/*0090CE50*/"SGT3D.P",
};

/*static */struct t_dx_graph_18 D_0090CC80 = {
	0,0x20,0x000000FF,0x0000FF00,0x00FF0000,0xFF000000
};
////////////////////////////////////////
//dx_sfx:release some memory?
void C_006700E0(int bp08, struct t_g_drv_LockedVertexBuffer *bp0c) {
	int local_2;
	struct t_g_drv_LockedVertexBuffer *local_1;

	if(bp0c) {
		local_1 = bp0c;
		for(local_2 = 0; local_2 < bp08; local_2 ++) {
			mem_free(local_1->f_18, __FF7FILE__, 0x18);
			local_1 ++;
		}//end for
		mem_free(bp0c, __FF7FILE__, 0x1d);
	}
}

//dx_sfx:unlock vertex buffer
void C_00670144(int dwBufferIndex/*bp08*/, struct tPolygonInfo *bp0c, struct t_aa0 *bp10) {
	if(bp0c && dwBufferIndex < bp0c->dwGroupCount) {
		if(bp10->dwUseD3D2) {
			;
		} else {
			dx_dbg_Try(bp0c->f_4c[dwBufferIndex]->Unlock(), __FF7FILE__, 0x2c);
		}
	}
}

//dx_sfx:lock vertex buffer
struct t_g_drv_LockedVertexBuffer *C_00670196(int dwBufferIndex/*bp08*/, struct tPolygonInfo *bp0c, struct t_aa0 *bp10) {
	struct {
		D3DEXECUTEBUFFERDESC local_8;
		LPD3DEXECUTEBUFFERDESC local_3;
		struct tIndexedPrimitives *pIndexedPrimitives;//local_2
		struct t_g_drv_LockedVertexBuffer *pLockedVertexBuffer;//local_1
	}lolo;

	lolo.pLockedVertexBuffer = 0;
	if(bp0c && bp0c->f_5c && dwBufferIndex < bp0c->dwGroupCount) {
		if(bp10->dwUseD3D2) {//else 00670212
			if(bp0c->f_50 && (lolo.pIndexedPrimitives = bp0c->f_50[dwBufferIndex])) {//else 00670210
				lolo.pLockedVertexBuffer = &(bp0c->f_5c[dwBufferIndex]);
				lolo.pLockedVertexBuffer->f_08 = lolo.pIndexedPrimitives->lpvVertices;
			}
		} else {
			lolo.local_3 = &lolo.local_8;
			lolo.local_3->dwSize = sizeof(D3DEXECUTEBUFFERDESC);
			lolo.local_3->dwFlags = 0;
			if(dx_dbg_Try(bp0c->f_4c[dwBufferIndex]->Lock(lolo.local_3), __FF7FILE__, 0x52)) {
				if(lolo.local_3->lpData) {
					lolo.pLockedVertexBuffer = &(bp0c->f_5c[dwBufferIndex]);
					lolo.pLockedVertexBuffer->f_08 = lolo.local_3->lpData;
				}
			}
		}
	}

	return lolo.pLockedVertexBuffer;
}

//[local]get shade mode
D3DSHADEMODE C_0067028E(int dwGouraud/*bp08*/) {
	D3DSHADEMODE local_1;

	switch(dwGouraud) {
		case 0: local_1 = D3DSHADE_FLAT; break;//1
		case 1: local_1 = D3DSHADE_GOURAUD; break;//2
		default:
			local_1 = D3DSHADE_FLAT;//1
	}//end switch

	return local_1;
}

//[local]set render mode"non textured"(1)
void C_006702C8(int dwUseDriverInfo/*bp08*/, int dwGouraud/*bp0c*/, int dwBlendMode/*bp10*/, struct tRenderState *bp14) {
	int local_1;

	if(bp14) {
		local_1 = BIT(G_DRV_STATE_11)|BIT(G_DRV_STATE_01);
		bp14->f_0c = local_1;
		bp14->f_08 = 0;
		//
		bp14->f_08 |= BIT(G_DRV_STATE_11);
		bp14->dwD3DShadeMode = C_0067028E(dwGouraud);//[local]get shade mode
		//
		//
		bp14->f_08 |= BIT(G_DRV_STATE_09);
		bp14->f_08 |= BIT(G_DRV_STATE_0F);
		bp14->f_28 = 0xffffffff;
		C_00694C80(dwUseDriverInfo, dwBlendMode, bp14);//plytopd:init blend mode?
	}
}

//dx_sfx:create renderstate
struct tRenderState *C_00670350(int dwGouraud/*bp08*/, struct t_rsd_74 *bp0c, struct t_aa0 *_p10) {
	struct tRenderState *local_1;
	
	local_1 = C_0067A1D4();//dx_mat:alloc/init "struct tRenderState"
	if(local_1)
		C_006702C8(1, dwGouraud, bp0c->f_1c.dwBlendMode, local_1);//[local]set render mode"non textured"(1)

	return local_1;
}

//[local]set render mode"textured"(2)
void C_00670382(int dwUseDriverInfo/*bp08*/, int dwGouraud/*bp0c*/, int dwBlendMode/*bp10*/, struct tRenderState *bp14) {
	int local_1;

	if(bp14) {
		local_1 = BIT(G_DRV_STATE_11)|BIT(G_DRV_STATE_01);
		bp14->f_0c = local_1;
		bp14->f_08 = 0;
		bp14->f_08 |= BIT(G_DRV_STATE_01);
		bp14->f_08 |= BIT(G_DRV_STATE_11);
		bp14->dwD3DShadeMode = C_0067028E(dwGouraud);//[local]get shade mode
		bp14->f_08 |= BIT(G_DRV_STATE_02);
		bp14->f_08 |= BIT(G_DRV_STATE_03);
		bp14->f_08 |= BIT(G_DRV_STATE_09);
		bp14->f_08 |= BIT(G_DRV_STATE_0F);
		bp14->f_28 = 0xffffffff;
		C_00694C80(dwUseDriverInfo, dwBlendMode, bp14);//plytopd:init blend mode?
	}
}

//[local]clean material?
void C_00670439(int bp08, struct tRenderState *bp0c) {
	if(bp0c) {
		if(bp0c->f_14) {
			if(bp08)
				C_00688B95(bp0c->f_14->f_84);//dx_graph:registry.clean "struct tTexHeader *"
			C_00687AB1(bp0c->f_14);//dx_graph:registry.clean "struct tTextureObj *"
		}
		C_0067A1B6(bp0c);//dx_mat:release "struct tRenderState"
	}
}

//dx_sfx:clean material?
void C_00670483(struct tRenderState *bp08) {
	C_00670439(1, bp08);//[local]clean material?
}

//dx_sfx:init material/texture?
struct tRenderState *C_00670496(int dwTextureIndex/*bp08*/, int dwGouraud/*bp0c*/, const char *szPath/*bp10*/, struct t_rsd_74 *bp14, struct t_aa0 *bp18) {
	struct {
		struct tTextureObj *local_6;
		int dwFailed;//local_5
		struct t_plytopd_0c local_4;
		struct tRenderState *local_1;
	}lolo;

	lolo.local_1 = C_0067A1D4();//dx_mat:alloc/init "struct tRenderState"
	if(lolo.local_1) {
		if(bp14->f_28) {
			lolo.local_4.dwFailed = 0;
			lolo.local_4.f_04 = 0;
			lolo.local_4.f_08 = bp14->f_28;
		} else {
			lolo.local_4 = C_00694704(bp14, szPath);//plytopd:load TIM/TEX file?
		}
		lolo.dwFailed = lolo.local_4.dwFailed;
		if(!lolo.dwFailed) {//else 006705B1
			//-- (TEX only) --
			if(lolo.local_4.f_08) {
				if(bp14->dwRSDFlags & RSD_05)
					lolo.local_4.f_08->f_cc = 1;//alpha related flag
				lolo.local_4.f_08->dwCurrentPaletteIndex = bp14->dwCurrentPaletteIndex;
			}
			//-- --
			C_00670382(1, dwGouraud, bp14->f_1c.dwBlendMode, lolo.local_1);//[local]set render mode"textured"(2)
			C_0069382E(lolo.local_4.f_08, lolo.local_1);//plytopd:set alpha related info?
			lolo.local_6 = C_00688AA9(bp14, lolo.local_4.f_08, bp18);//dx_graph:allocate "struct tTextureObj"(2)
			if(lolo.local_6) {
				lolo.local_1->dwTextureIndex = dwTextureIndex;
				lolo.local_1->f_14 = lolo.local_6;
				C_00696FBA(lolo.local_4.f_04);//polygon.tim:release "struct t_tim_info"
			} else {
				lolo.dwFailed = 1;
			}
		} else {
			lolo.dwFailed = 1;
		}
		if(lolo.dwFailed) {
			if(bp14->f_28 == 0)
				C_006946CD(&lolo.local_4);//plytopd:reset "struct t_plytopd_0c"
			C_0067A1B6(lolo.local_1);//dx_mat:release "struct tRenderState"
			lolo.local_1 = 0;
		}
	}

	return lolo.local_1;
}

//dx_sfx:create "POLYGON FILE"
int C_006705ED(int dwType/*bp08*/, const char *bp0c) {
	struct {
		int dwIsTextured;//bp_a8
		LPD3DVECTOR bp_a4;
		struct t_g_drv_GroupInfo *bp_a0;
		int dwMaterialType;//bp_9c//flat/gouraud/texture type?
		int i;//bp_98
		int dwVertexCount;//bp_94
		tBGRA bp_90;
		LPD3DVECTOR bp_8c;
		int bp_88;
		int dwTriangleCount;//bp_84
		struct t_g_drv_FTexCoord bp_80;
		D3DVECTOR bp_78;
		tBGRA *bp_6c;
		struct t_polygon_TriangleInfo *bp_68;
		struct tPolygonData *bp_64;
		struct t_g_drv_FTexCoord *pTexCoord;//bp_60
		struct t_g_drv_GroupInfo bp_5c;
		D3DVECTOR bp_24;
		struct t_polygon_TriangleInfo bp_18;
	}lolo;

	lolo.pTexCoord = &lolo.bp_80;
	lolo.bp_8c = &lolo.bp_24;
	lolo.bp_a4 = &lolo.bp_78;
	lolo.bp_a4 = 0;
	lolo.bp_6c = &lolo.bp_90;
	lolo.bp_68 = &lolo.bp_18;
	lolo.bp_88 = 0;
	lolo.dwIsTextured = 0;
	lolo.bp_64 = 0;
	lolo.dwMaterialType = 0;
	lolo.dwTriangleCount = 0;
	lolo.dwVertexCount = 0;
	switch(dwType) {
		//T=Triangle, S=Square?
		//F=Flat, G=Gouraud,  =Textured, GT=Gouraud Textured?
		//2=textured/lit, 3=lit {vertex type}?
		//{TF|TG|T|TGT|SF|SG|S|SGT}{2|3}D.P
		case DX_SFX_TYPE_00://"TF2D.P"
			lolo.dwMaterialType = 0;
			lolo.dwTriangleCount = 1;
			lolo.dwVertexCount = 3;
			lolo.bp_64 = C_006997C9(1, 2);//polygon:alloc something?
		break;
		case DX_SFX_TYPE_01://"TF3D.P"
			lolo.dwMaterialType = 0;
			lolo.dwTriangleCount = 1;
			lolo.dwVertexCount = 3;
			lolo.bp_64 = C_006997C9(1, 1);//polygon:alloc something?
		break;
		case DX_SFX_TYPE_02://"TG2D.P"
			lolo.dwMaterialType = 1;
			lolo.dwTriangleCount = 1;
			lolo.dwVertexCount = 3;
			lolo.bp_64 = C_006997C9(1, 2);//polygon:alloc something?
		break;
		case DX_SFX_TYPE_03://"TG3D.P"
			lolo.dwMaterialType = 1;
			lolo.dwTriangleCount = 1;
			lolo.dwVertexCount = 3;
			lolo.bp_64 = C_006997C9(1, 1);//polygon:alloc something?
		break;
		case DX_SFX_TYPE_04://"T2D.P"
			lolo.dwIsTextured = 1;
			lolo.dwMaterialType = 2;
			lolo.dwTriangleCount = 1;
			lolo.dwVertexCount = 3;
			lolo.bp_64 = C_006997C9(1, 2);//polygon:alloc something?
		break;
		case DX_SFX_TYPE_05://"T3D.P"
			lolo.dwIsTextured = 1;
			lolo.dwMaterialType = 2;
			lolo.dwTriangleCount = 1;
			lolo.dwVertexCount = 3;
			lolo.bp_64 = C_006997C9(1, 1);//polygon:alloc something?
		break;
		case DX_SFX_TYPE_06://"TGT2D.P"
			lolo.dwIsTextured = 1;
			lolo.dwMaterialType = 4;
			lolo.dwTriangleCount = 1;
			lolo.dwVertexCount = 3;
			lolo.bp_64 = C_006997C9(1, 2);//polygon:alloc something?
		break;
		case DX_SFX_TYPE_07://"TGT3D.P"
			lolo.dwIsTextured = 1;
			lolo.dwMaterialType = 4;
			lolo.dwTriangleCount = 1;
			lolo.dwVertexCount = 3;
			lolo.bp_64 = C_006997C9(1, 1);//polygon:alloc something?
		break;
		case DX_SFX_TYPE_08://"SF2D.P"
			lolo.dwMaterialType = 0;
			lolo.dwTriangleCount = 2;
			lolo.dwVertexCount = 6;
			lolo.bp_64 = C_006997C9(1, 2);//polygon:alloc something?
		break;
		case DX_SFX_TYPE_09://"SF3D.P"
			lolo.dwMaterialType = 0;
			lolo.dwTriangleCount = 2;
			lolo.dwVertexCount = 6;
			lolo.bp_64 = C_006997C9(1, 1);//polygon:alloc something?
		break;
		case DX_SFX_TYPE_0A://"SG2D.P"
			lolo.dwMaterialType = 1;
			lolo.dwTriangleCount = 2;
			lolo.dwVertexCount = 6;
			lolo.bp_64 = C_006997C9(1, 2);//polygon:alloc something?
		break;
		case DX_SFX_TYPE_0B://"SG3D.P"
			lolo.dwMaterialType = 1;
			lolo.dwTriangleCount = 2;
			lolo.dwVertexCount = 6;
			lolo.bp_64 = C_006997C9(1, 1);//polygon:alloc something?
		break;
		case DX_SFX_TYPE_0C://"S2D.P"
			lolo.dwIsTextured = 1;
			lolo.dwMaterialType = 2;
			lolo.dwTriangleCount = 2;
			lolo.dwVertexCount = 6;
			lolo.bp_64 = C_006997C9(1, 2);//polygon:alloc something?
		break;
		case DX_SFX_TYPE_0D://"S3D.P"
			lolo.dwIsTextured = 1;
			lolo.dwMaterialType = 2;
			lolo.dwTriangleCount = 2;
			lolo.dwVertexCount = 6;
			lolo.bp_64 = C_006997C9(1, 1);//polygon:alloc something?
		break;
		case DX_SFX_TYPE_0E://"SGT2D.P"
			lolo.dwIsTextured = 1;
			lolo.dwMaterialType = 4;
			lolo.dwTriangleCount = 2;
			lolo.dwVertexCount = 6;
			lolo.bp_64 = C_006997C9(1, 2);//polygon:alloc something?
		break;
		case DX_SFX_TYPE_0F://"SGT3D.P"
			lolo.dwIsTextured = 1;
			lolo.dwMaterialType = 4;
			lolo.dwTriangleCount = 2;
			lolo.dwVertexCount = 6;
			lolo.bp_64 = C_006997C9(1, 1);//polygon:alloc something?
		break;
	}//end switch
	if(lolo.bp_64) {
		for(lolo.i = 0; lolo.i < lolo.dwVertexCount; lolo.i ++) {
			//x,y,z
			lolo.bp_8c->x = D_0090CBC8[lolo.i][0];
			lolo.bp_8c->y = D_0090CBC8[lolo.i][1];
			lolo.bp_8c->z = D_0090CBC8[lolo.i][2];
			//u,v
			lolo.pTexCoord->fU = D_0090CC10[lolo.i][0];
			lolo.pTexCoord->fV = D_0090CC10[lolo.i][1];
			//
			lolo.bp_6c->bgra = 0xffffffff;
			//
			if(lolo.dwIsTextured)
				C_00699972(lolo.i, lolo.bp_6c, lolo.pTexCoord, lolo.bp_a4, lolo.bp_8c, lolo.bp_64);//polygon:add elements to list #8 #4 #3 #1 #0
			else
				C_00699972(lolo.i, lolo.bp_6c, 0, lolo.bp_a4, lolo.bp_8c, lolo.bp_64);//polygon:add elements to list #8 #4 #3 #1 #0
		}
		//-- 1st triangle --
		C_006600F2(sizeof(struct t_polygon_TriangleInfo), lolo.bp_68);//mem:ZeroMem
		lolo.bp_68->f_00 = 0;
		lolo.bp_68->f_02[0] = 2;
		lolo.bp_68->f_02[1] = 1;
		lolo.bp_68->f_02[2] = 0;
		C_00699A7A(lolo.bp_68, lolo.bp_64);//polygon:add element to list #5
		//-- 2nd triangle --
		if(lolo.dwTriangleCount > 1) {
			C_006600F2(sizeof(struct t_polygon_TriangleInfo), lolo.bp_68);//mem:ZeroMem
			lolo.bp_68->f_00 = 0;
			lolo.bp_68->f_02[0] = 5;
			lolo.bp_68->f_02[1] = 4;
			lolo.bp_68->f_02[2] = 3;
			C_00699A7A(lolo.bp_68, lolo.bp_64);//polygon:add element to list #5
		}
		//-- --
		lolo.bp_a0 = &lolo.bp_5c;
		C_006600F2(sizeof(struct t_g_drv_GroupInfo), lolo.bp_a0);//mem:ZeroMem
		lolo.bp_a0->dwMaterialType = lolo.dwMaterialType;
		lolo.bp_a0->f_04 = 0;
		lolo.bp_a0->f_08 = lolo.dwTriangleCount;
		lolo.bp_a0->f_0c = 0;
		lolo.bp_a0->f_10 = lolo.dwVertexCount;
		lolo.bp_a0->f_2c = 0;
		lolo.bp_a0->f_30 = lolo.dwIsTextured;
		lolo.bp_a0->dwTextureIndex = 0;
		C_00699C00(lolo.bp_a0, lolo.bp_64);
		C_00699C56(lolo.bp_64);//polygon:serialize data?
		C_0069A611(bp0c, lolo.bp_64);//polygon:write "POLYGON FILE"
		C_006997B6(lolo.bp_64);//polygon:release data(+lists)
		lolo.bp_88 = 1;
	}

	return lolo.bp_88;
}

//dx_sfx:clean some objects
void C_00670C97(struct t_dx_sfx_70 *bp08) {
	int i;

	if(bp08) {
		mem_free(bp08->f_58, __FF7FILE__, 0x253);
		mem_free(bp08->f_5c, __FF7FILE__, 0x254);
		mem_free(bp08->f_60, __FF7FILE__, 0x255);
		mem_free(bp08->f_64, __FF7FILE__, 0x256);
		mem_free(bp08->f_68, __FF7FILE__, 0x257);
		for(i = 0; i < 0x10; i ++)
			C_006997B6(bp08->f_10[i]);//polygon:release data(+lists)
		C_006A5440(bp08->f_08);//heap:destroy[recursive]
		C_006A5440(bp08->f_0c);//heap:destroy[recursive]
		C_006A5440(bp08->f_00);//heap:destroy[recursive]
		C_006A5440(bp08->f_04);//heap:destroy[recursive]
		mem_free(bp08, __FF7FILE__, 0x263);
	}
}

//dx_sfx:alloc "struct t_dx_sfx_70 *"
struct t_dx_sfx_70 *C_00670DA4(int dwMax_1/*bp08*/, int dwMax_2/*bp0c*/, int dwMax_3/*bp10*/, int dwMax_4/*bp14*/, struct t_aa0 *bp18) {
	struct {
		struct t_file_10 sLocator;//local_10
		int i;//local_6
		const char *local_5;
		int local_4;
		struct t_dx_sfx_70 *local_3;
		int dwFailed;//local_2
		int dwMax_5;//local_1
	}lolo;

	lolo.dwMax_5 = 0x200;
	lolo.dwFailed = 1;
	lolo.local_3 = (struct t_dx_sfx_70 *)mem_calloc(1, sizeof(struct t_dx_sfx_70), __FF7FILE__, 0x288);
	if(lolo.local_3) {
		lolo.local_3->f_00 = C_006A5630(sizeof(struct t_dx_sfx_e0), dwMax_1 * sizeof(struct t_dx_sfx_e0), 0);//heap:create(malloc style)
		if(lolo.local_3->f_00) {
			lolo.local_4 = 0xa0;
				//----
				//lpvVertices: 4 * sizeof(struct t_dx_rend_vertex_20) +
				//lpwIndices:  8 * sizeof(unsigned short) +
				//lpbPalette:  0x10
				//----
			lolo.local_3->f_6c = bp18;
			lolo.local_3->f_04 = C_006A5630(sizeof(struct t_dx_sfx_84), dwMax_2 * sizeof(struct t_dx_sfx_84), 0);//heap:create(malloc style)
			lolo.local_3->f_08 = C_006A5630(sizeof(struct tIndexedVertices), dwMax_3 * sizeof(struct tIndexedVertices), 0);//heap:create(malloc style)
			lolo.local_3->f_0c = C_006A5630(lolo.local_4, dwMax_4 * lolo.local_4, 0);//heap:create(malloc style)
			//-- create/load basic "POLYGON FILE"s
			if(lolo.local_3->f_04 && lolo.local_3->f_08 && lolo.local_3->f_0c) {
				lolo.dwFailed = 0;
				for(lolo.i = 0; lolo.i < 0x10; lolo.i ++) {
					lolo.local_5 = D_0090CC40[lolo.i];
					if(C_006705ED(lolo.i, lolo.local_5)) {//dx_sfx:create "POLYGON FILE"
						file_initLocator(0/*READ*/, &lolo.sLocator);
						lolo.local_3->f_10[lolo.i] = C_0069A028(&lolo.sLocator, 0, lolo.local_5);//polygon:load "POLYGON FILE"
						if(lolo.local_3->f_10[lolo.i]) {
							;//success
						} else {
							lolo.dwFailed = 1;
							break;
						}
					} else {
						lolo.dwFailed = 1;
						break;
					}
				}//end for
				C_0066E104(lolo.dwMax_5, lolo.local_3);//dx_spr:create lists of indices
			}
			//-- --
		}
	}
	if(lolo.dwFailed) {
		C_00670C97(lolo.local_3);//dx_sfx:clean some objects
		lolo.local_3 = 0;
	}

	return lolo.local_3;
}

//dx_sfx:reset heaps
void C_00670F4F(struct t_dx_sfx_70 *bp08) {
	if(bp08) {
		C_006A5686(bp08->f_04);//heap:reset[recursive]
		C_006A5686(bp08->f_08);//heap:reset[recursive]
		C_006A5686(bp08->f_0c);//heap:reset[recursive]
		bp08->f_50 = 0;
		bp08->f_54 = 0;
	}
}

//dx_sfx:destroy+reset heaps
void C_00670F9B(struct t_dx_sfx_70 *bp08) {
	if(bp08) {
		C_006A56C7(bp08->f_04);//heap:destroy+reset?
		C_006A56C7(bp08->f_08);//heap:destroy+reset?
		C_006A56C7(bp08->f_0c);//heap:destroy+reset?
	}
}

void C_00672DF9(struct t_dx_sfx_3c *);//[local]

//dx_sfx:release "struct t_dx_sfx_e0 *"
void C_00670FD3(struct t_dx_sfx_e0 *bp08) {
	unsigned char *local_1;

	if(bp08 && bp08->f_2c) {
		C_006A21DF(bp08->f_14, bp08->f_2c->f_6c);//dx_rend:remove element
		C_00670439(bp08->f_18, bp08->f_0c);//[local]clean material?
		C_0067C6A6(bp08->f_10);//dx_mat:destroy "struct tMatrixInfo *"
		C_0069FCD7(bp08->f_14);//dx_rend:release "struct tPolygonInfo"?
		C_00672DF9(bp08->f_1c);//[local]
		mem_free(bp08->f_20, __FF7FILE__, 0x2ee);
		local_1 = (unsigned char *)bp08; C_006A584A(local_1, bp08->f_2c->f_00);//heap:delete element[recursive]
	}
}

//dx_sfx:release "struct t_dx_sfx_e0 **"
void C_00671082(struct t_dx_sfx_e0 **bp08) {
	if(bp08 && *bp08) {
		C_00670FD3(*bp08);//dx_sfx:release "struct t_dx_sfx_e0 **"
		*bp08 = 0;
	}
}

//[local]
int C_00672C95(struct t_dx_sfx_10 *, struct t_dx_sfx_e0 *);

//dx_sfx:alloc/create?
struct t_dx_sfx_e0 *C_006710AC(int dwClipped/*bp08*/, int dwType/*bp0c*/, struct t_rsd_74 *bp10, const char *bp14, struct t_dx_sfx_70 *bp18) {
	struct {
		void *bp_124;
		struct t_dx_sfx_10 bp_120;
		LPD3DMATRIX bp_110;
		struct tMatrixInfo *bp_10c;
		struct tPolygonData *bp_108;
		struct t_dx_sfx_10 bp_104;
		struct t_dx_sfx_10 bp_f4;
		int dwIs3D;//bp_e4
		char bp_e0[200];
		int dwTextureIndex;//bp_18
		int bp_14;
		struct t_dx_sfx_e0 *bp_10;
		int bp_0c;
		int dwPolygonType;//bp_08
		struct tRenderState *bp_04;
	}lolo;

	lolo.bp_14 = 1;
	lolo.bp_0c = 1;
	lolo.dwPolygonType = dwType;
	lolo.bp_10 = 0;
	//-- --
	if(dwType == DX_SFX_TYPE_11)
		dwType = DX_SFX_TYPE_0C;
	//-- --
	if(bp10 && bp18) {//else 006715DF
		lolo.dwTextureIndex = 0;
		//-- set some flag --
		switch(dwType) {
			//-- "...2D.P" --
			case DX_SFX_TYPE_00: case DX_SFX_TYPE_02: case DX_SFX_TYPE_04: case DX_SFX_TYPE_06:
			case DX_SFX_TYPE_08: case DX_SFX_TYPE_0A: case DX_SFX_TYPE_0C: case DX_SFX_TYPE_0E:
				lolo.dwIs3D = 0;
			break;
			//-- "...3D.P" --
			case DX_SFX_TYPE_01: case DX_SFX_TYPE_03: case DX_SFX_TYPE_05: case DX_SFX_TYPE_07:
			case DX_SFX_TYPE_09: case DX_SFX_TYPE_0B: case DX_SFX_TYPE_0D: case DX_SFX_TYPE_0F:
				lolo.dwIs3D = 1;
			break;
			//-- --
			case DX_SFX_TYPE_12:
			case DX_SFX_TYPE_13:
				lolo.dwIs3D = 0;
			break;
			default://case DX_SFX_TYPE_10: case DX_SFX_TYPE_11:
				lolo.dwIs3D = 0;
		}//end switch
		//-- load material/texture? --
		switch(dwType) {
			//-- FLAT --
			case DX_SFX_TYPE_00: case DX_SFX_TYPE_01:
			case DX_SFX_TYPE_08: case DX_SFX_TYPE_09:
				lolo.bp_04 = C_00670350(0, bp10, bp18->f_6c);//dx_sfx:create renderstate
			break;
			//-- GOURAUD --
			case DX_SFX_TYPE_02: case DX_SFX_TYPE_03:
			case DX_SFX_TYPE_0A: case DX_SFX_TYPE_0B:
				lolo.bp_04 = C_00670350(1, bp10, bp18->f_6c);//dx_sfx:create renderstate
			break;
			//-- FLAT/TEXTURED --
			case DX_SFX_TYPE_04: case DX_SFX_TYPE_05:
			case DX_SFX_TYPE_0C: case DX_SFX_TYPE_0D:
				if(bp10 && bp10->szDir)
					C_006901DD(&(bp10->f_40), bp10->szDir, lolo.bp_e0);//direct:set some current path?
				lolo.bp_04 = C_00670496(lolo.dwTextureIndex, 0, bp14, bp10, bp18->f_6c);//dx_sfx:init material/texture?
				if(bp10 && bp10->szDir)
					C_006901DD(&(bp10->f_40), lolo.bp_e0, 0);//direct:set some current path?
				if(C_00672C95(&lolo.bp_f4, lolo.bp_10)) {//[local]
					lolo.bp_10->f_24 = 1.0f / lolo.bp_f4.dwWidth;
					lolo.bp_10->f_28 = 1.0f / lolo.bp_f4.dwHeight;
				}
			break;
			//-- GOURAUD/TEXTURED --
			case DX_SFX_TYPE_06: case DX_SFX_TYPE_07:
			case DX_SFX_TYPE_0E: case DX_SFX_TYPE_0F:
				if(bp10 && bp10->szDir)
					C_006901DD(&(bp10->f_40), bp10->szDir, lolo.bp_e0);//direct:set some current path?
				lolo.bp_04 = C_00670496(lolo.dwTextureIndex, 1, bp14, bp10, bp18->f_6c);//dx_sfx:init material/texture?
				if(bp10 && bp10->szDir)
					C_006901DD(&(bp10->f_40), lolo.bp_e0, 0);//direct:set some current path?
				if(C_00672C95(&lolo.bp_104, lolo.bp_10)) {//[local]
					lolo.bp_10->f_24 = 1.0f / lolo.bp_104.dwWidth;
					lolo.bp_10->f_28 = 1.0f / lolo.bp_104.dwHeight;
				}
			break;
			//-- --
			case DX_SFX_TYPE_12:
				lolo.bp_04 = C_00670350(0, bp10, bp18->f_6c);//dx_sfx:create renderstate
				lolo.bp_0c = 0;
			break;
			case DX_SFX_TYPE_13:
				lolo.bp_04 = C_00670350(1, bp10, bp18->f_6c);//dx_sfx:create renderstate
				lolo.bp_0c = 0;
			break;
		}//end switch
		//-- --
		if(lolo.bp_04) {//else 006715DF
			lolo.bp_10 = (struct t_dx_sfx_e0 *)(lolo.bp_124 = C_006A56F5(bp18->f_00));//heap:new element[recursive]
			if(lolo.bp_10) {//else 006715C6
				C_006600F2(sizeof(struct t_dx_sfx_e0), lolo.bp_10);//mem:ZeroMem
				lolo.bp_10->dwPolygonType = lolo.dwPolygonType;
				lolo.bp_10->f_0c = lolo.bp_04;
				lolo.bp_10->f_04 = bp10->dwMtxCount > 0;
				lolo.bp_10->f_18 = 1;
				if(bp10->f_28)
					lolo.bp_10->f_18 = 0;
				lolo.bp_10->f_2c = bp18;
				lolo.bp_10->f_30 = bp18->f_6c->f_300;
				if(bp10->f_18)
					lolo.bp_10->f_30 = bp10->f_18;
				lolo.bp_108 = 0;
				if(lolo.bp_0c)
					lolo.bp_108 = bp18->f_10[dwType];
				if(lolo.bp_108) {//else 00671511
					lolo.bp_10c = C_0067C77C(bp10->dwMtxCount);//dx_mat:create "struct tMatrixInfo *"
					if(lolo.bp_10c) {//else 0067150F
						lolo.bp_110 = dx_mat_D3DMATRIX_alloc();
						if(lolo.bp_110)
							C_00660BE3(0/*world?*/, lolo.bp_110, lolo.bp_10c, bp18->f_6c);//G_DRV_48:SetMatrix
						lolo.bp_10->f_10 = lolo.bp_10c;
						lolo.bp_10->f_14 = C_006607A3(lolo.bp_10c, lolo.bp_04, lolo.bp_108, bp10, bp18->f_6c);//G_DRV_40/44:PolyAllocMemory/PolyLoad
						if(lolo.bp_10->f_14) {//else 0067150F
							lolo.bp_10->f_14->f_14.f_08 = lolo.dwIs3D;
							if(lolo.bp_10->f_04)
								lolo.bp_10->f_14->f_14.dwActive = 1;
							lolo.bp_10->f_14->dwClipped = dwClipped;
							C_006A21B5(lolo.bp_10->f_14, bp18->f_6c);//dx_rend:add element?
							lolo.bp_14 = 0;
						}
					}
//0067150F goto 00671542
				} else {
					lolo.bp_10->f_14 = C_006607A3(0, lolo.bp_04, 0, bp10, bp18->f_6c);//G_DRV_40/44:PolyAllocMemory/PolyLoad
					if(lolo.bp_10->f_14)
						lolo.bp_14 = 0;
				}
//00671542
				switch(dwType) {
					case DX_SFX_TYPE_04:case DX_SFX_TYPE_05:
					case DX_SFX_TYPE_06:case DX_SFX_TYPE_07:
					case DX_SFX_TYPE_0C:case DX_SFX_TYPE_0D:
					case DX_SFX_TYPE_0E:case DX_SFX_TYPE_0F:
						if(C_00672C95(&lolo.bp_120, lolo.bp_10)) {//[local]
							lolo.bp_10->f_24 = 1.0f / lolo.bp_120.dwWidth;
							lolo.bp_10->f_28 = 1.0f / lolo.bp_120.dwHeight;
						}
					break;
				}//end switch
				C_0066D95D(bp10->f_2c, lolo.bp_10);//dx_spr:prepare some render state?
			}
			if(lolo.bp_14) {
				C_00670FD3(lolo.bp_10);//dx_sfx:release "struct t_dx_sfx_e0 *"
				lolo.bp_10 = 0;
			}
		}
	}

	return lolo.bp_10;
}

void __0067168E(int dwClipped/*bp08*/, struct t_dx_sfx_e0 *bp0c) {
	if(bp0c && bp0c->f_14)
		bp0c->f_14->dwClipped = dwClipped;
}

void __006716AE(int dwActive/*bp08*/, struct t_dx_sfx_e0 *bp0c) {
	if(bp0c && bp0c->f_14)
		bp0c->f_14->dwActive = dwActive;
}

//dx_sfx:reset something(2)?
void C_006716CD(struct t_dx_sfx_e0 *bp08) {
	if(bp08->dwPolygonType == DX_SFX_TYPE_11 && bp08->f_1c)
		C_006A5686(bp08->f_1c->f_38);//heap:reset[recursive]
}

//dx_sfx:reset something?
void C_006716F5(struct t_dx_sfx_e0 *bp08) {
	struct t_instance_18 *local_1;

	if(bp08 && bp08->f_14) {
		local_1 = &(bp08->f_14->f_14);
		local_1->f_04 = 0;
		local_1->dwFrameCounter = 0;
		bp08->dwFrameCounter = 0;
		C_006716CD(bp08);//dx_sfx:reset something(2)?
	}
}

//dx_sfx:convert to vertices?
void C_00671742(int dwUse_3D2D/*bp08*/, struct tRenderState *bp0c, struct t_dx_sfx_84 *pPoly/*bp10*/) {
	struct {
		int dwEdgeCount;//bp_1c
		struct t_dx_sfx_70 *bp_18;
		int i;//bp_14
		struct t_dx_sfx_e0 *bp_10;
		struct t_g_drv_LockedVertexBuffer *pLockedVertexBuffer;//bp_0c
		struct t_aa0 *bp_08;
		struct tPolygonInfo *bp_04;
	}lolo;

	if((lolo.bp_10 = pPoly->f_00) && (lolo.bp_18 = lolo.bp_10->f_2c)) {
		lolo.bp_04 = lolo.bp_10->f_14;
		lolo.bp_08 = lolo.bp_18->f_6c;
		if(lolo.pLockedVertexBuffer = C_00670196(0, lolo.bp_04, lolo.bp_18->f_6c)) {//dx_sfx:lock vertex buffer
			//-- --
			if(dwUse_3D2D == 0)
				C_0068B239(pPoly->f_80, bp0c);//dx_rendi:change palette?
			//-- --
			if(pPoly->dwPolygonType <= DX_SFX_TYPE_07)
				lolo.dwEdgeCount = 3;
			else
				lolo.dwEdgeCount = 4;
			switch(pPoly->dwPolygonType) {
				case DX_SFX_TYPE_00: case DX_SFX_TYPE_08: {
					struct {
						struct t_dx_rend_vertex_20 *pDestVertex;//bp_4c
						struct t_dx_rend_vertex_20 *pUnusedVertex;//bp_48
					}lolo2;

					lolo2.pDestVertex = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_08;
					lolo2.pUnusedVertex = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_0c;
					for(lolo.i = 0; lolo.i < lolo.dwEdgeCount; lolo.i ++) {
						lolo2.pDestVertex->x = pPoly->f_0c[lolo.i].x;
						lolo2.pDestVertex->y = pPoly->f_0c[lolo.i].y;
						lolo2.pDestVertex->z = pPoly->f_0c[lolo.i].z;
						lolo2.pDestVertex->rhw = pPoly->f_6c[lolo.i];
						lolo2.pDestVertex->color.bgra = pPoly->f_5c[lolo.i].bgra;
						lolo2.pUnusedVertex ++;
						lolo2.pDestVertex ++;
					}//end for
				} break;
				case DX_SFX_TYPE_01: case DX_SFX_TYPE_09: {
					struct {
						struct t_dx_rend_vertex_20 *pDestVertex;//bp_44
						struct t_dx_rend_vertex_20 *pUnusedVertex;//bp_40
					}lolo2;

					lolo2.pDestVertex = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_08;
					lolo2.pUnusedVertex = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_0c;
					for(lolo.i = 0; lolo.i < lolo.dwEdgeCount; lolo.i ++) {
						lolo2.pDestVertex->x = pPoly->f_0c[lolo.i].x;
						lolo2.pDestVertex->y = pPoly->f_0c[lolo.i].y;
						lolo2.pDestVertex->z = pPoly->f_0c[lolo.i].z;
						lolo2.pDestVertex->rhw = 0;
						lolo2.pDestVertex->color.bgra = pPoly->f_5c[lolo.i].bgra;
						lolo2.pUnusedVertex ++;
						lolo2.pDestVertex ++;
					}//end for
				} break;
				case DX_SFX_TYPE_02: case DX_SFX_TYPE_0A: {
					struct {
						struct t_dx_rend_vertex_20 *pDestVertex;//bp_3c
						struct t_dx_rend_vertex_20 *pUnusedVertex;//bp_38
					}lolo2;

					lolo2.pDestVertex = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_08;
					lolo2.pUnusedVertex = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_0c;
					for(lolo.i = 0; lolo.i < lolo.dwEdgeCount; lolo.i ++) {
						lolo2.pDestVertex->x = pPoly->f_0c[lolo.i].x;
						lolo2.pDestVertex->y = pPoly->f_0c[lolo.i].y;
						lolo2.pDestVertex->z = pPoly->f_0c[lolo.i].z;
						lolo2.pDestVertex->rhw = pPoly->f_6c[lolo.i];
						lolo2.pDestVertex->color.bgra = pPoly->f_5c[lolo.i].bgra;
						lolo2.pUnusedVertex ++;
						lolo2.pDestVertex ++;
					}//end for
				} break;
				case DX_SFX_TYPE_03: case DX_SFX_TYPE_0B: {
					struct {
						struct t_dx_rend_vertex_20 *pDestVertex;//bp_34
						struct t_dx_rend_vertex_20 *pUnusedVertex;//bp_30
					}lolo2;

					lolo2.pDestVertex = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_08;
					lolo2.pUnusedVertex = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_0c;
					for(lolo.i = 0; lolo.i < lolo.dwEdgeCount; lolo.i ++) {
						lolo2.pDestVertex->x = pPoly->f_0c[lolo.i].x;
						lolo2.pDestVertex->y = pPoly->f_0c[lolo.i].y;
						lolo2.pDestVertex->z = pPoly->f_0c[lolo.i].z;
						lolo2.pDestVertex->rhw = 0;
						lolo2.pDestVertex->color.bgra = pPoly->f_5c[lolo.i].bgra;
						lolo2.pUnusedVertex ++;
						lolo2.pDestVertex ++;
					}//end for
				} break;
				case DX_SFX_TYPE_04: case DX_SFX_TYPE_0C:
				case DX_SFX_TYPE_06: case DX_SFX_TYPE_0E: {
					struct {
						struct t_dx_rend_vertex_20 *pDestVertex;//bp_2c
						struct t_dx_rend_vertex_20 *pUnusedVertex;//bp_28
					}lolo2;

					lolo2.pDestVertex = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_08;
					lolo2.pUnusedVertex = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_0c;
					for(lolo.i = 0; lolo.i < lolo.dwEdgeCount; lolo.i ++) {
						lolo2.pDestVertex->x = pPoly->f_0c[lolo.i].x;
						lolo2.pDestVertex->y = pPoly->f_0c[lolo.i].y;
						lolo2.pDestVertex->z = pPoly->f_0c[lolo.i].z;
						lolo2.pDestVertex->rhw = pPoly->f_6c[lolo.i];
						lolo2.pDestVertex->color.bgra = pPoly->f_5c[lolo.i].bgra;
						lolo2.pDestVertex->tu = pPoly->f_3c[lolo.i].fU;
						lolo2.pDestVertex->tv = pPoly->f_3c[lolo.i].fV;
						//== "tnt fix" ==
						if(lolo.bp_08->f_a94) {
							lolo2.pDestVertex->tu += -(lolo.bp_10->f_24 * -0.5f);
							lolo2.pDestVertex->tv += -(lolo.bp_10->f_28 * -0.5f);
						}
						//== =
						lolo2.pUnusedVertex ++;
						lolo2.pDestVertex ++;
					}//end for
				} break;
				case DX_SFX_TYPE_05: case DX_SFX_TYPE_0D:
				case DX_SFX_TYPE_07: case DX_SFX_TYPE_0F: {
					struct {
						struct t_dx_rend_vertex_20 *pDestVertex;//bp_24
						struct t_dx_rend_vertex_20 *pUnusedVertex;//bp_20
					}lolo2;

					lolo2.pDestVertex = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_08;
					lolo2.pUnusedVertex = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_0c;
					for(lolo.i = 0; lolo.i < lolo.dwEdgeCount; lolo.i ++) {
						lolo2.pDestVertex->x = pPoly->f_0c[lolo.i].x;
						lolo2.pDestVertex->y = pPoly->f_0c[lolo.i].y;
						lolo2.pDestVertex->z = pPoly->f_0c[lolo.i].z;
						lolo2.pDestVertex->rhw = 0;
						lolo2.pDestVertex->color.bgra = pPoly->f_5c[lolo.i].bgra;
						lolo2.pDestVertex->tu = pPoly->f_3c[lolo.i].fU;
						lolo2.pDestVertex->tv = pPoly->f_3c[lolo.i].fV;
						lolo2.pUnusedVertex ++;
						lolo2.pDestVertex ++;
					}//end for
				} break;
			}//end switch
			C_00670144(0, lolo.bp_04, lolo.bp_18->f_6c);//dx_sfx:unlock vertex buffer
		}
	}
}

//dx_sfx:start quad/triangle?
struct t_instance_90 *C_00671C71(struct t_dx_sfx_e0 *bp08) {
	struct {
		void *local_5;
		struct t_dx_sfx_84 *pPoly;//local_4
		struct t_aa0 *local_3;
		struct t_dx_sfx_70 *local_2;
		struct t_instance_90 *local_1;
	}lolo;

	lolo.local_1 = 0;
	if(bp08 && bp08->f_2c) {
		lolo.local_2 = bp08->f_2c;
		if(bp08->f_04) {
			lolo.local_3 = lolo.local_2->f_6c;
			lolo.pPoly = (struct t_dx_sfx_84 *)(lolo.local_5 = C_006A56F5(lolo.local_2->f_04));//heap:new element[recursive]
			if(lolo.pPoly) {
				lolo.pPoly->dwPolygonType = bp08->dwPolygonType;
				lolo.pPoly->f_08_unused = 0;
				lolo.pPoly->f_00 = bp08;
				if(lolo.local_1 = C_0068F860(&(bp08->f_14->f_14), bp08->f_14->f_14.f_14)) {//instance:allocate new
					lolo.local_1->f_04 = 2;//set to render special meshes
					lolo.local_1->f_08 = lolo.pPoly;
				}
			}
		}
	}

	return lolo.local_1;
}

//dx_sfx:make "plain" quad
struct t_dx_sfx_84 *C_00671D2A(
	int dwX/*bp08*/, int dwY/*bp0c*/, int dwWidth/*bp10*/, int dwHeight/*bp14*/,
	int dwBGRA/*bp18*/,
	int _p1c,
	float fZ/*bp20*/,
	struct t_dx_sfx_e0 *bp24
) {
	struct {
		int i;//local_8
		float fY;//local_7
		float fX;//local_6
		float fHeight;//local_5
		float fWidth;//local_4
		float local_3;
		struct t_dx_sfx_84 *pPoly;//local_2
		struct t_instance_90 *local_1;
	}lolo;

	lolo.pPoly = 0;
	if(lolo.local_1 = C_00671C71(bp24)) {//dx_sfx:start quad/triangle?
		lolo.local_3 = 1.0f;
		lolo.i = 0;
		lolo.pPoly = lolo.local_1->f_08;
		lolo.fX = (float)dwX;
		lolo.fY = (float)dwY;
		lolo.fWidth = (float)dwWidth;
		lolo.fHeight = (float)dwHeight;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fX;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fY;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA;
		lolo.pPoly->f_6c[lolo.i] = lolo.local_3;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fX;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fY + lolo.fHeight;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA;
		lolo.pPoly->f_6c[lolo.i] = lolo.local_3;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fX + lolo.fWidth;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fY;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA;
		lolo.pPoly->f_6c[lolo.i] = lolo.local_3;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fX + lolo.fWidth;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fY + lolo.fHeight;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA;
		lolo.pPoly->f_6c[lolo.i] = lolo.local_3;
	}

	return lolo.pPoly;
}

//dx_sfx:make "multicolored" quad
struct t_dx_sfx_84 *C_00671ED5(
	int dwX/*bp08*/, int dwY/*bp0c*/, int dwWidth/*bp10*/, int dwHeight/*bp14*/,
	int dwBGRA_0/*bp18*/, int dwBGRA_1/*bp1c*/, int dwBGRA_2/*bp20*/, int dwBGRA_3/*bp24*/,
	int _b28,
	float fZ/*bp2c*/,
	struct t_dx_sfx_e0 *bp30
) {
	struct {
		int i;//local_8
		float fY;//local_7
		float fX;//local_6
		float fHeight;//local_5
		float fWidth;//local_4
		float local_3;
		struct t_dx_sfx_84 *pPoly;//local_2
		struct t_instance_90 *local_1;
	}lolo;

	lolo.pPoly = 0;
	if(lolo.local_1 = C_00671C71(bp30)) {//dx_sfx:start quad/triangle?
		lolo.local_3 = 1.0f;
		lolo.i = 0;
		lolo.pPoly = lolo.local_1->f_08;
		lolo.fX = (float)dwX;
		lolo.fY = (float)dwY;
		lolo.fWidth = (float)dwWidth;
		lolo.fHeight = (float)dwHeight;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fX;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fY;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA_0;
		lolo.pPoly->f_6c[lolo.i] = lolo.local_3;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fX;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fY + lolo.fHeight;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA_1;
		lolo.pPoly->f_6c[lolo.i] = lolo.local_3;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fX + lolo.fWidth;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fY;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA_2;
		lolo.pPoly->f_6c[lolo.i] = lolo.local_3;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fX + lolo.fWidth;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fY + lolo.fHeight;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA_3;
		lolo.pPoly->f_6c[lolo.i] = lolo.local_3;
	}

	return lolo.pPoly;
}

//dx_sfx:make "textured" quad
struct t_dx_sfx_84 *C_00672080(
	int dwX/*bp08*/, int dwY/*bp0c*/, int dwWidth/*bp10*/, int dwHeight/*bp14*/,
	int dwTexX/*bp18*/, int dwTexY/*bp1c*/, int dwTexWidth/*bp20*/, int dwTexHeight/*bp24*/,
	unsigned dwPalette/*bp28*/,
	float fZ/*bp2c*/,
	float bp30,
	struct t_dx_sfx_e0 *bp34
) {
	struct {
		float fV0;//local_15
		float fRight;//local_14
		float fBottom;//local_13
		int i;//local_12
		float fLeft;//local_11
		float fTop;//local_10
		float fU1;//local_9
		float fU0;//local_8
		float fTexY;//local_7
		float fTexX;//local_6
		float fTexWidth;//local_5
		float fTexHeight;//local_4
		float fV1;//local_3
		struct t_dx_sfx_84 *pPoly;//local_2
		struct t_instance_90 *local_1;
	}lolo;

	lolo.pPoly = 0;
	if(lolo.local_1 = C_00671C71(bp34)) {//dx_sfx:start quad/triangle?
		lolo.fTexX = (float)dwTexX * bp34->f_24;
		lolo.fTexY = (float)dwTexY * bp34->f_28;
		lolo.fTexWidth = (float)dwTexWidth * bp34->f_24;
		lolo.fTexHeight = (float)dwTexHeight * bp34->f_28;
		lolo.i = 0;
		lolo.pPoly = lolo.local_1->f_08;
		//-- x flip --
		if(dwPalette & 0x10000) {
			lolo.fU1 = lolo.fTexX;
			lolo.fU0 = lolo.fTexX + lolo.fTexWidth;
		} else {
			lolo.fU0 = lolo.fTexX;
			lolo.fU1 = lolo.fTexX + lolo.fTexWidth;
		}
		//-- y flip --
		if(dwPalette & 0x20000) {
			lolo.fV1 = lolo.fTexY;
			lolo.fV0 = lolo.fTexY + lolo.fTexHeight;
		} else {
			lolo.fV0 = lolo.fTexY;
			lolo.fV1 = lolo.fTexY + lolo.fTexHeight;
		}
		//-- --
		lolo.fLeft = (float)dwX;
		lolo.fTop = (float)dwY;
		lolo.fRight = (float)dwWidth + lolo.fLeft;
		lolo.fBottom = (float)dwHeight + lolo.fTop;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fLeft;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fTop;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = 0xffffffff;
		lolo.pPoly->f_3c[lolo.i].fU = lolo.fU0;
		lolo.pPoly->f_3c[lolo.i].fV = lolo.fV0;
		lolo.pPoly->f_6c[lolo.i] = bp30;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fLeft;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fBottom;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = 0xffffffff;
		lolo.pPoly->f_3c[lolo.i].fU = lolo.fU0;
		lolo.pPoly->f_3c[lolo.i].fV = lolo.fV1;
		lolo.pPoly->f_6c[lolo.i] = bp30;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fRight;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fTop;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = 0xffffffff;
		lolo.pPoly->f_3c[lolo.i].fU = lolo.fU1;
		lolo.pPoly->f_3c[lolo.i].fV = lolo.fV0;
		lolo.pPoly->f_6c[lolo.i] = bp30;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fRight;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fBottom;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = 0xffffffff;
		lolo.pPoly->f_3c[lolo.i].fU = lolo.fU1;
		lolo.pPoly->f_3c[lolo.i].fV = lolo.fV1;
		lolo.pPoly->f_6c[lolo.i] = bp30;

		lolo.pPoly->f_80 = dwPalette & 0xff;
	}

	return lolo.pPoly;
}

//dx_sfx:make "plain/textured" quad
//(used by condor)
struct t_dx_sfx_84 *C_00672325(
	int dwX/*bp08*/, int dwY/*bp0c*/, int dwWidth/*bp10*/, int dwHeight/*bp14*/,
	int dwTexX/*bp18*/, int dwTexY/*bp1c*/, int dwTexWidth/*bp20*/, int dwTexHeight/*bp24*/,
	int dwBGRA/*bp28*/,
	unsigned dwPalette/*bp2c*/,
	float fZ/*bp30*/,
	float bp34,
	struct t_dx_sfx_e0 *bp38
) {
	struct {
		float fV0;//local_15
		float fRight;//local_14
		float fBottom;//local_13
		int i;//local_12
		float fLeft;//local_11
		float fTop;//local_10
		float fU1;//local_9
		float fU0;//local_8
		float fTexY;//local_7
		float fTexX;//local_6
		float fTexWidth;//local_5
		float fTexHeight;//local_4
		float fV1;//local_3
		struct t_dx_sfx_84 *pPoly;//local_2
		struct t_instance_90 *local_1;
	}lolo;

	lolo.pPoly = 0;
	if(lolo.local_1 = C_00671C71(bp38)) {//dx_sfx:start quad/triangle?
		lolo.fTexX = (float)dwTexX * bp38->f_24;
		lolo.fTexY = (float)dwTexY * bp38->f_28;
		lolo.fTexWidth = (float)dwTexWidth * bp38->f_24;
		lolo.fTexHeight = (float)dwTexHeight * bp38->f_28;
		lolo.i = 0;
		lolo.pPoly = lolo.local_1->f_08;
		//-- x flip --
		if(dwPalette & 0x10000) {
			lolo.fU1 = lolo.fTexX;
			lolo.fU0 = lolo.fTexX + lolo.fTexWidth;
		} else {
			lolo.fU0 = lolo.fTexX;
			lolo.fU1 = lolo.fTexX + lolo.fTexWidth;
		}
		//-- y flip --
		if(dwPalette & 0x20000) {
			lolo.fV1 = lolo.fTexY;
			lolo.fV0 = lolo.fTexY + lolo.fTexHeight;
		} else {
			lolo.fV0 = lolo.fTexY;
			lolo.fV1 = lolo.fTexY + lolo.fTexHeight;
		}
		//-- --
		lolo.fLeft = (float)dwX;
		lolo.fTop = (float)dwY;
		lolo.fRight = (float)dwWidth + lolo.fLeft;
		lolo.fBottom = (float)dwHeight + lolo.fTop;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fLeft;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fTop;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA;
		lolo.pPoly->f_3c[lolo.i].fU = lolo.fU0;
		lolo.pPoly->f_3c[lolo.i].fV = lolo.fV0;
		lolo.pPoly->f_6c[lolo.i] = bp34;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fLeft;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fBottom;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA;
		lolo.pPoly->f_3c[lolo.i].fU = lolo.fU0;
		lolo.pPoly->f_3c[lolo.i].fV = lolo.fV1;
		lolo.pPoly->f_6c[lolo.i] = bp34;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fRight;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fTop;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA;
		lolo.pPoly->f_3c[lolo.i].fU = lolo.fU1;
		lolo.pPoly->f_3c[lolo.i].fV = lolo.fV0;
		lolo.pPoly->f_6c[lolo.i] = bp34;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fRight;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fBottom;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA;
		lolo.pPoly->f_3c[lolo.i].fU = lolo.fU1;
		lolo.pPoly->f_3c[lolo.i].fV = lolo.fV1;
		lolo.pPoly->f_6c[lolo.i] = bp34;

		lolo.pPoly->f_80 = dwPalette & 0xff;
	}

	return lolo.pPoly;
}

//dx_sfx:make "multicolored/textured" quad[unused]
struct t_dx_sfx_84 *__006725C7(
	int dwX/*bp08*/, int dwY/*bp0c*/, int dwWidth/*bp10*/, int dwHeight/*bp14*/,
	int dwTexX/*bp18*/, int dwTexY/*bp1c*/, int dwTexWidth/*bp20*/, int dwTexHeight/*bp24*/,
	int dwBGRA_0/*bp28*/, int dwBGRA_1/*bp2c*/, int dwBGRA_2/*bp30*/, int dwBGRA_3/*bp34*/,
	unsigned dwPalette/*bp38*/,
	float fZ/*bp3c*/,
	float bp40,
	struct t_dx_sfx_e0 *bp44
) {
	struct {
		float fV0;//local_15
		float fRight;//local_14
		float fBottom;//local_13
		int i;//local_12
		float fLeft;//local_11
		float fTop;//local_10
		float fU1;//local_9
		float fU0;//local_8
		float fTexY;//local_7
		float fTexX;//local_6
		float fTexWidth;//local_5
		float fTexHeight;//local_4
		float fV1;//local_3
		struct t_dx_sfx_84 *pPoly;//local_2
		struct t_instance_90 *local_1;
	}lolo;

	lolo.pPoly = 0;
	if(lolo.local_1 = C_00671C71(bp44)) {//dx_sfx:start quad/triangle?
		lolo.fTexX = (float)dwTexX * bp44->f_24;
		lolo.fTexY = (float)dwTexY * bp44->f_28;
		lolo.fTexWidth = (float)dwTexWidth * bp44->f_24;
		lolo.fTexHeight = (float)dwTexHeight * bp44->f_28;
		lolo.i = 0;
		lolo.pPoly = lolo.local_1->f_08;
		//-- x flip --
		if(dwPalette & 0x10000) {
			lolo.fU1 = lolo.fTexX;
			lolo.fU0 = lolo.fTexX + lolo.fTexWidth;
		} else {
			lolo.fU0 = lolo.fTexX;
			lolo.fU1 = lolo.fTexX + lolo.fTexWidth;
		}
		//-- y flip --
		if(dwPalette & 0x20000) {
			lolo.fV1 = lolo.fTexY;
			lolo.fV0 = lolo.fTexY + lolo.fTexHeight;
		} else {
			lolo.fV0 = lolo.fTexY;
			lolo.fV1 = lolo.fTexY + lolo.fTexHeight;
		}
		//-- --
		lolo.fLeft = (float)dwX;
		lolo.fTop = (float)dwY;
		lolo.fRight = (float)dwWidth + lolo.fLeft;
		lolo.fBottom = (float)dwHeight + lolo.fTop;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fLeft;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fTop;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA_0;
		lolo.pPoly->f_3c[lolo.i].fU = lolo.fU0;
		lolo.pPoly->f_3c[lolo.i].fV = lolo.fV0;
		lolo.pPoly->f_6c[lolo.i] = bp40;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fLeft;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fBottom;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA_1;
		lolo.pPoly->f_3c[lolo.i].fU = lolo.fU0;
		lolo.pPoly->f_3c[lolo.i].fV = lolo.fV1;
		lolo.pPoly->f_6c[lolo.i] = bp40;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fRight;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fTop;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA_2;
		lolo.pPoly->f_3c[lolo.i].fU = lolo.fU1;
		lolo.pPoly->f_3c[lolo.i].fV = lolo.fV0;
		lolo.pPoly->f_6c[lolo.i] = bp40;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = lolo.fRight;
		lolo.pPoly->f_0c[lolo.i].y = lolo.fBottom;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA_3;
		lolo.pPoly->f_3c[lolo.i].fU = lolo.fU1;
		lolo.pPoly->f_3c[lolo.i].fV = lolo.fV1;
		lolo.pPoly->f_6c[lolo.i] = bp40;

		lolo.pPoly->f_80 = dwPalette & 0xff;
	}

	return lolo.pPoly;
}

//dx_sfx:make "plain" triangle[unused]
struct t_dx_sfx_84 *__00672869(
	int dwX_0/*bp08*/, int dwY_0/*bp0c*/,
	int dwX_1/*bp10*/, int dwY_1/*bp14*/,
	int dwX_2/*bp18*/, int dwY_2/*bp1c*/,
	int dwBGRA/*bp20*/,
	int _p24,
	float fZ/*bp28*/,
	struct t_dx_sfx_e0 *bp2c
) {
	struct {
		int i;//local_4
		float local_3;
		struct t_dx_sfx_84 *pPoly;//local_2
		struct t_instance_90 *local_1;
	}lolo;

	lolo.pPoly = 0;
	if(lolo.local_1 = C_00671C71(bp2c)) {//dx_sfx:start quad/triangle?
		lolo.local_3 = 1.0f;
		lolo.i = 0;
		lolo.pPoly = lolo.local_1->f_08;

		lolo.pPoly->f_0c[lolo.i].x = (float)dwX_0;
		lolo.pPoly->f_0c[lolo.i].y = (float)dwY_0;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA;
		//
		//
		lolo.pPoly->f_6c[lolo.i] = lolo.local_3;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = (float)dwX_1;
		lolo.pPoly->f_0c[lolo.i].y = (float)dwY_1;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA;
		//
		//
		lolo.pPoly->f_6c[lolo.i] = lolo.local_3;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = (float)dwX_2;
		lolo.pPoly->f_0c[lolo.i].y = (float)dwY_2;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA;
		//
		//
		lolo.pPoly->f_6c[lolo.i] = lolo.local_3;
	}

	return lolo.pPoly;
}

//dx_sfx:make "multicolored" triangle[unused]
struct t_dx_sfx_84 *__0067299D(
	int dwX_0/*bp08*/, int dwY_0/*bp0c*/,
	int dwX_1/*bp10*/, int dwY_1/*bp14*/,
	int dwX_2/*bp18*/, int dwY_2/*bp1c*/,
	int dwBGRA_0/*bp20*/, int dwBGRA_1/*bp24*/, int dwBGRA_2/*bp28*/,
	int _p2c,
	float fZ/*bp30*/,
	struct t_dx_sfx_e0 *bp34
) {
	struct {
		int i;//local_4
		float local_3;
		struct t_dx_sfx_84 *pPoly;//local_2
		struct t_instance_90 *local_1;
	}lolo;

	lolo.pPoly = 0;
	if(lolo.local_1 = C_00671C71(bp34)) {//dx_sfx:start quad/triangle?
		lolo.local_3 = 1.0f;
		lolo.i = 0;
		lolo.pPoly = lolo.local_1->f_08;

		lolo.pPoly->f_0c[lolo.i].x = (float)dwX_0;
		lolo.pPoly->f_0c[lolo.i].y = (float)dwY_0;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA_0;
		//
		//
		lolo.pPoly->f_6c[lolo.i] = lolo.local_3;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = (float)dwX_1;
		lolo.pPoly->f_0c[lolo.i].y = (float)dwY_1;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA_1;
		//
		//
		lolo.pPoly->f_6c[lolo.i] = lolo.local_3;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = (float)dwX_2;
		lolo.pPoly->f_0c[lolo.i].y = (float)dwY_2;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = dwBGRA_2;
		//
		//
		lolo.pPoly->f_6c[lolo.i] = lolo.local_3;
	}

	return lolo.pPoly;
}

//dx_sfx:make "textured" triangle[unused]
struct t_dx_sfx_84 *__00672AD1(
	int dwX_0/*bp08*/, int dwY_0/*bp0c*/,
	int dwX_1/*bp10*/, int dwY_1/*bp14*/,
	int dwX_2/*bp18*/, int dwY_2/*bp1c*/,
	float fU0/*bp20*/, float fV0/*bp24*/,
	float fU1/*bp28*/, float fV1/*bp2c*/,
	float fU2/*bp30*/, float fV2/*bp34*/,
	unsigned dwPalette/*bp38*/,
	float fZ/*bp3c*/,
	float bp40,
	struct t_dx_sfx_e0 *bp44
) {
	struct {
		//
		int i;//local_3
		struct t_dx_sfx_84 *pPoly;//local_2
		struct t_instance_90 *local_1;
	}lolo;

	lolo.pPoly = 0;
	if(lolo.local_1 = C_00671C71(bp44)) {//dx_sfx:start quad/triangle?
		//
		lolo.i = 0;
		lolo.pPoly = lolo.local_1->f_08;

		lolo.pPoly->f_0c[lolo.i].x = (float)dwX_0;
		lolo.pPoly->f_0c[lolo.i].y = (float)dwY_0;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = 0xffffffff;
		lolo.pPoly->f_3c[lolo.i].fU = fU0;
		lolo.pPoly->f_3c[lolo.i].fV = fV0;
		lolo.pPoly->f_6c[lolo.i] = bp40;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = (float)dwX_1;
		lolo.pPoly->f_0c[lolo.i].y = (float)dwY_1;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = 0xffffffff;
		lolo.pPoly->f_3c[lolo.i].fU = fU1;
		lolo.pPoly->f_3c[lolo.i].fV = fV1;
		lolo.pPoly->f_6c[lolo.i] = bp40;
		lolo.i ++;

		lolo.pPoly->f_0c[lolo.i].x = (float)dwX_2;
		lolo.pPoly->f_0c[lolo.i].y = (float)dwY_2;
		lolo.pPoly->f_0c[lolo.i].z = fZ;
		lolo.pPoly->f_5c[lolo.i].bgra = 0xffffffff;
		lolo.pPoly->f_3c[lolo.i].fU = fU2;
		lolo.pPoly->f_3c[lolo.i].fV = fV2;
		lolo.pPoly->f_6c[lolo.i] = bp40;

		lolo.pPoly->f_80 = dwPalette & 0xff;
	}

	return lolo.pPoly;
}

//dx_sfx:start quad/triangle(2)?[used by coaster]
void C_00672C61(struct t_dx_sfx_xxx_08 *bp08, struct t_dx_sfx_e0 *bp0c) {
	struct t_instance_90 *local_1;

	if(local_1 = C_00671C71(bp0c)) {//dx_sfx:start quad/triangle?
		bp08->f_00 = &(local_1->f_0c);
		bp08->f_04 = local_1->f_08;
	}
}

//[local]
int C_00672C95(struct t_dx_sfx_10 *bp08, struct t_dx_sfx_e0 *bp0c) {
	struct {
		struct tTexHeader *local_2;
		int local_1;
	}lolo;
	
	lolo.local_1 = 0;
	if(bp0c && bp0c->f_0c) {
		bp08->dwPolygonType = bp0c->dwPolygonType;
		if(bp0c->f_0c->f_14) {
			lolo.local_2 = bp0c->f_0c->f_14->f_84;
			if(lolo.local_2) {
				bp08->dwPaletteCount = lolo.local_2->dwPaletteCount;
				bp08->dwWidth = lolo.local_2->f_3c.dwWidth;
				bp08->dwHeight = lolo.local_2->f_3c.dwHeight;
				lolo.local_1 = 1;
			}
		} else {
			bp08->dwWidth = 0;
			bp08->dwHeight = 0;
			lolo.local_1 = 1;
		}
	}

	return lolo.local_1;
}

//[local]init some vertices?
void C_00672D2E(int dwCount/*bp08*/, struct t_dx_rend_vertex_20 *bp0c, int dwUser/*bp10*/) {
	struct {
		int i;//local_2
		struct t_dx_sfx_3c *local_1;
	}lolo;
	
	lolo.local_1 = (struct t_dx_sfx_3c *)dwUser;
	if(lolo.local_1) {
		for(lolo.i = 0; lolo.i < dwCount; lolo.i ++) {
			bp0c->x = 0;
			bp0c->y = 0;
			bp0c->z = lolo.local_1->fZ;
			bp0c->rhw = 1.0f;
			bp0c->color.bgra = 0xffffffff;
			bp0c->specular = 0xff000000;
			bp0c->tu = 0;
			bp0c->tv = 0;
			bp0c ++;
		}//end for
	}
}

//(callback)for heap creation
void C_00672DBA(int dwUser/*bp08*/, struct t_heap_3c *bp0c) {
	struct {
		struct t_dx_sfx_3c *local_2;
		struct t_dx_rend_vertex_20 *local_1;
	}lolo;

	lolo.local_2 = (struct t_dx_sfx_3c *)dwUser;
	if(lolo.local_2 && bp0c) {
		lolo.local_1 = (struct t_dx_rend_vertex_20 *)bp0c->f_10;
		C_00672D2E(lolo.local_2->dwQuadCount * 4, lolo.local_1, dwUser);//[local]init some vertices?
	}
}

//[local]
void C_00672DF9(struct t_dx_sfx_3c *bp08) {
	if(bp08) {
		C_006A5440(bp08->f_38);//heap:destroy[recursive]
		mem_free(bp08, __FF7FILE__, 0x92a);
	}
}

////////////////////////////////////////
//(unused stuff)
////////////////////////////////////////

struct t_dx_sfx_e0 *__00672E29(int dwX/*bp08*/, int dwY/*bp0c*/, int dwTexX/*bp10*/, int dwTexY/*bp14*/, int dwQuadCount/*bp18*/, float fZ/*bp1c*/, int dwClipped/*bp20*/, struct t_rsd_74 *bp24, const char *bp28, struct t_dx_sfx_70 *bp2c) {
	struct {
		struct t_dx_rend_vertex_20 *local_9;
		int local_8;
		struct t_dx_sfx_10 local_7;
		struct t_dx_sfx_3c *local_3;
		struct t_dx_sfx_e0 *local_2;
		int dwUser;//local_1
	}lolo;

	lolo.local_2 = C_006710AC(dwClipped, DX_SFX_TYPE_11, bp24, bp28, bp2c);//dx_sfx:alloc/create?
	if(lolo.local_2) {
		lolo.local_3 = (struct t_dx_sfx_3c *)mem_calloc(1, sizeof(struct t_dx_sfx_3c), __FF7FILE__, 0x939);
		if(lolo.local_3) {
			lolo.local_3->dwX = dwX;
			lolo.local_3->dwY = dwY;
			lolo.local_3->fX = (float)dwX;
			lolo.local_3->fY = (float)dwY;
			if(C_00672C95(&lolo.local_7, lolo.local_2)) {
				lolo.local_3->dwWidth = lolo.local_7.dwWidth;
				lolo.local_3->dwHeight = lolo.local_7.dwHeight;
				lolo.local_3->fUnitU = 1.0f / lolo.local_7.dwWidth;
				lolo.local_3->fUnitV = 1.0f / lolo.local_7.dwHeight;
				lolo.local_3->dwTexX = dwTexX;
				lolo.local_3->dwTexY = dwTexY;
				lolo.local_3->fU = (float)dwTexX * lolo.local_3->fUnitU;
				lolo.local_3->fV = (float)dwTexY * lolo.local_3->fUnitV;
				lolo.local_3->fZ = fZ;
				lolo.local_3->dwQuadCount = dwQuadCount;
				//-- --
				//0x80 = 4 * sizeof(struct t_dx_rend_vertex_20)
				lolo.dwUser = (int)lolo.local_3;
				lolo.local_3->f_38 = C_006A5498(0x80, dwQuadCount * 0x80, 0, lolo.dwUser, C_00672DBA);//heap:create
				//-- --
				if(bp24->dwRSDFlags & RSD_21) {//else 00672FAC
					lolo.local_8 = (int)lolo.local_3;
					lolo.local_2->f_08 = 1;
					lolo.local_2->f_20 = mem_calloc(4, sizeof(struct t_dx_rend_vertex_20), __FF7FILE__, 0x95d);
					lolo.local_9 = (struct t_dx_rend_vertex_20 *)lolo.local_2->f_20;
					if(lolo.local_9)
						C_00672D2E(4, lolo.local_9, lolo.local_8);//[local]init some vertices?
				}
				//-- --
				lolo.local_2->f_1c = lolo.local_3;
			}
		}
	}

	return lolo.local_2;
}

//dx_sfx:make some quad(5)[called by unused functions]
void C_00672FBC(
	int dwX/*bp08*/, int dwY/*bp0c*/,
	int dwTexX/*bp10*/, int dwTexY/*bp14*/,
	//
	struct t_dx_sfx_e0 *bp18
) {
	struct {
		void *local_16;
		float fV_0_bis;//local_15
		float fU_0_bis;//local_14
		float fV_0;//local_13
		float fU_0;//local_12
		struct t_dx_rend_vertex_20 *local_11;
		struct t_dx_sfx_84 *pPoly;//local_10
		struct t_dx_sfx_3c *local_9;
		float fY_1;//local_8
		struct t_dx_rend_vertex_20 *local_7;
		float fX_1;//local_6
		float fV_1;//local_5
		float fU_1;//local_4
		struct t_instance_90 *local_3;
		float fX_0;//local_2
		float fY_0;//local_1
	}lolo;

	if(bp18) {//else 0067327E
		if(bp18->f_08) {//else 00673116
			//
			lolo.local_9 = bp18->f_1c;
			//
			//
				bp18->f_14->f_54 = lolo.local_11 = (struct t_dx_rend_vertex_20 *)bp18->f_20;
				if(lolo.local_11) {//else 006730FC
					lolo.fU_0 = (float)dwTexX * lolo.local_9->fUnitU;
					lolo.fV_0 = (float)dwTexY * lolo.local_9->fUnitV;
					//
					//
					//
					lolo.fX_0 = (float)dwX;
					lolo.fY_0 = (float)dwY;

					lolo.local_11->x = lolo.fX_0;
					lolo.local_11->y = lolo.fY_0;
					//
					lolo.local_11->tu = lolo.fU_0;
					lolo.local_11->tv = lolo.fV_0;

					lolo.local_11 ++;

					lolo.fX_1 = lolo.fX_0 + lolo.local_9->fX;
					lolo.fY_1 = lolo.fY_0 + lolo.local_9->fY;
					lolo.fU_1 = lolo.fU_0 + lolo.local_9->fU;
					lolo.fV_1 = lolo.fV_0 + lolo.local_9->fV;

					lolo.local_11->x = lolo.fX_0;
					lolo.local_11->y = lolo.fY_1;
					//
					lolo.local_11->tu = lolo.fU_0;
					lolo.local_11->tv = lolo.fV_1;

					lolo.local_11 ++;

					lolo.local_11->x = lolo.fX_1;
					lolo.local_11->y = lolo.fY_0;
					//
					lolo.local_11->tu = lolo.fU_1;
					lolo.local_11->tv = lolo.fV_0;

					lolo.local_11 ++;

					lolo.local_11->x = lolo.fX_1;
					lolo.local_11->y = lolo.fY_1;
					//
					lolo.local_11->tu = lolo.fU_1;
					lolo.local_11->tv = lolo.fV_1;
				}
			//
			C_006A6790(bp18->f_14, C_00676578());//dx_rendx:render a polygon?
		} else {
			lolo.local_3 = C_00671C71(bp18);//dx_sfx:start quad/triangle?
			lolo.local_9 = bp18->f_1c;
			if(lolo.local_3 && lolo.local_9) {//else 0067327E
				//
				lolo.local_7 = (struct t_dx_rend_vertex_20 *)(lolo.local_16 = C_006A56F5(lolo.local_9->f_38));//heap:new element[recursive]
				if(lolo.local_7) {//else 0067327E
					lolo.fU_0_bis = (float)dwTexX * lolo.local_9->fUnitU;
					lolo.fV_0_bis = (float)dwTexY * lolo.local_9->fUnitV;
					lolo.pPoly = lolo.local_3->f_08;
					lolo.pPoly->f_7c = lolo.local_7;
					lolo.pPoly->f_80 = 0;
					lolo.fX_0 = (float)dwX;
					lolo.fY_0 = (float)dwY;

					lolo.local_7->x = lolo.fX_0;
					lolo.local_7->y = lolo.fY_0;
					//
					lolo.local_7->tu = lolo.fU_0_bis;
					lolo.local_7->tv = lolo.fV_0_bis;

					lolo.local_7 ++;

					lolo.fX_1 = lolo.fX_0 + lolo.local_9->fX;
					lolo.fY_1 = lolo.fY_0 + lolo.local_9->fY;
					lolo.fU_1 = lolo.fU_0_bis + lolo.local_9->fU;
					lolo.fV_1 = lolo.fV_0_bis + lolo.local_9->fV;

					lolo.local_7->x = lolo.fX_0;
					lolo.local_7->y = lolo.fY_1;
					//
					lolo.local_7->tu = lolo.fU_0_bis;
					lolo.local_7->tv = lolo.fV_1;

					lolo.local_7 ++;

					lolo.local_7->x = lolo.fX_1;
					lolo.local_7->y = lolo.fY_0;
					//
					lolo.local_7->tu = lolo.fU_1;
					lolo.local_7->tv = lolo.fV_0_bis;

					lolo.local_7 ++;

					lolo.local_7->x = lolo.fX_1;
					lolo.local_7->y = lolo.fY_1;
					//
					lolo.local_7->tu = lolo.fU_1;
					lolo.local_7->tv = lolo.fV_1;
				}
			}
		}
	}
}

//dx_sfx:make some quad[unused]
void __00673282(
	int dwX/*bp08*/, int dwY/*bp0c*/,
	int dwTexX/*bp10*/, int dwTexY/*bp14*/,
	int dwPalette/*bp18*/,
	struct t_dx_sfx_e0 *bp1c
) {
	struct {
		void *local_16;
		float fV_0_bis;//local_15
		float fU_0_bis;//local_14
		float fV_0;//local_13
		float fU_0;//local_12
		struct t_dx_rend_vertex_20 *local_11;
		struct t_dx_sfx_84 *pPoly;//local_10
		struct t_dx_sfx_3c *local_9;
		float fY_1;//local_8
		struct t_dx_rend_vertex_20 *local_7;
		float fX_1;//local_6
		float fV_1;//local_5
		float fU_1;//local_4
		struct t_instance_90 *local_3;
		float fX_0;//local_2
		float fY_0;//local_1
	}lolo;

	if(bp1c) {
		if(bp1c->f_08) {//else 006733DC
			//
			lolo.local_9 = bp1c->f_1c;
			//
			//
				bp1c->f_14->f_54 = lolo.local_11 = (struct t_dx_rend_vertex_20 *)bp1c->f_20;
				if(lolo.local_11) {//else 006733C2
					lolo.fU_0 = (float)dwTexX * lolo.local_9->fUnitU;
					lolo.fV_0 = (float)dwTexY * lolo.local_9->fUnitV;
					//
					//
					//
					lolo.fX_0 = (float)dwX;
					lolo.fY_0 = (float)dwY;

					lolo.local_11->x = lolo.fX_0;
					lolo.local_11->y = lolo.fY_0;
					//
					lolo.local_11->tu = lolo.fU_0;
					lolo.local_11->tv = lolo.fV_0;

					lolo.local_11 ++;

					lolo.fX_1 = lolo.fX_0 + lolo.local_9->fX;
					lolo.fY_1 = lolo.fY_0 + lolo.local_9->fY;
					lolo.fU_1 = lolo.fU_0 + lolo.local_9->fU;
					lolo.fV_1 = lolo.fV_0 + lolo.local_9->fV;

					lolo.local_11->x = lolo.fX_0;
					lolo.local_11->y = lolo.fY_1;
					//
					lolo.local_11->tu = lolo.fU_0;
					lolo.local_11->tv = lolo.fV_1;

					lolo.local_11 ++;

					lolo.local_11->x = lolo.fX_1;
					lolo.local_11->y = lolo.fY_0;
					//
					lolo.local_11->tu = lolo.fU_1;
					lolo.local_11->tv = lolo.fV_0;

					lolo.local_11 ++;

					lolo.local_11->x = lolo.fX_1;
					lolo.local_11->y = lolo.fY_1;
					//
					lolo.local_11->tu = lolo.fU_1;
					lolo.local_11->tv = lolo.fV_1;
				}
			//
			C_006A6790(bp1c->f_14, C_00676578());//dx_rendx:render a polygon?
		} else {
			lolo.local_3 = C_00671C71(bp1c);//dx_sfx:start quad/triangle?
			lolo.local_9 = bp1c->f_1c;
			if(lolo.local_3 && lolo.local_9) {
				//
				lolo.local_7 = (struct t_dx_rend_vertex_20 *)(lolo.local_16 = C_006A56F5(lolo.local_9->f_38));//heap:new element[recursive]
				if(lolo.local_7) {
					lolo.fU_0_bis = (float)dwTexX * lolo.local_9->fUnitU;
					lolo.fV_0_bis = (float)dwTexY * lolo.local_9->fUnitV;
					lolo.pPoly = lolo.local_3->f_08;
					lolo.pPoly->f_7c = lolo.local_7;
					lolo.pPoly->f_80 = dwPalette;
					lolo.fX_0 = (float)dwX;
					lolo.fY_0 = (float)dwY;

					lolo.local_7->x = lolo.fX_0;
					lolo.local_7->y = lolo.fY_0;
					//
					lolo.local_7->tu = lolo.fU_0_bis;
					lolo.local_7->tv = lolo.fV_0_bis;

					lolo.local_7 ++;

					lolo.fX_1 = lolo.fX_0 + lolo.local_9->fX;
					lolo.fY_1 = lolo.fY_0 + lolo.local_9->fY;
					lolo.fU_1 = lolo.fU_0_bis + lolo.local_9->fU;
					lolo.fV_1 = lolo.fV_0_bis + lolo.local_9->fV;

					lolo.local_7->x = lolo.fX_0;
					lolo.local_7->y = lolo.fY_1;
					//
					lolo.local_7->tu = lolo.fU_0_bis;
					lolo.local_7->tv = lolo.fV_1;

					lolo.local_7 ++;

					lolo.local_7->x = lolo.fX_1;
					lolo.local_7->y = lolo.fY_0;
					//
					lolo.local_7->tu = lolo.fU_1;
					lolo.local_7->tv = lolo.fV_0_bis;

					lolo.local_7 ++;

					lolo.local_7->x = lolo.fX_1;
					lolo.local_7->y = lolo.fY_1;
					//
					lolo.local_7->tu = lolo.fU_1;
					lolo.local_7->tv = lolo.fV_1;
				}
			}
		}
	}
}

//dx_sfx:some quad[unused]?
void __00673547(
	int dwX/*bp08*/, int dwY/*bp0c*/,
	int dwTexX/*bp10*/, int dwTexY/*bp14*/,
	float fZ/*bp18*/,
	struct t_dx_sfx_e0 *bp1c
) {
	struct {
		void *local_13;
		float fV_0;//local_12
		float fU_0;//local_11
		struct t_dx_sfx_84 *pPoly;//local_10
		struct t_dx_sfx_3c *local_9;
		float fY_1;//local_8
		struct t_dx_rend_vertex_20 *local_7;
		float fX_1;//local_6
		float fV_1;//local_5
		float fU_1;//local_4
		struct t_instance_90 *local_3;
		float fX_0;//local_2
		float fY_0;//local_1
	}lolo;

	if(bp1c) {
		lolo.local_3 = C_00671C71(bp1c);//dx_sfx:start quad/triangle?
		lolo.local_9 = bp1c->f_1c;
		if(lolo.local_3 && lolo.local_9) {
			lolo.local_7 = (struct t_dx_rend_vertex_20 *)(lolo.local_13 = C_006A56F5(lolo.local_9->f_38));//heap:new element[recursive]
			if(lolo.local_7) {
				lolo.fU_0 = (float)dwTexX * lolo.local_9->fUnitU;
				lolo.fV_0 = (float)dwTexY * lolo.local_9->fUnitV;
				lolo.pPoly = lolo.local_3->f_08;
				lolo.pPoly->f_7c = lolo.local_7;
				lolo.pPoly->f_80 = 0;
				lolo.fX_0 = (float)dwX;
				lolo.fY_0 = (float)dwY;

				lolo.local_7->x = lolo.fX_0;
				lolo.local_7->y = lolo.fY_0;
				lolo.local_7->z = fZ;
				lolo.local_7->tu = lolo.fU_0;
				lolo.local_7->tv = lolo.fV_0;

				lolo.local_7 ++;

				lolo.fX_1 = lolo.fX_0 + lolo.local_9->fX;
				lolo.fY_1 = lolo.fY_0 + lolo.local_9->fY;
				lolo.fU_1 = lolo.fU_0 + lolo.local_9->fU;
				lolo.fV_1 = lolo.fV_0 + lolo.local_9->fV;

				lolo.local_7->x = lolo.fX_0;
				lolo.local_7->y = lolo.fY_1;
				lolo.local_7->z = fZ;
				lolo.local_7->tu = lolo.fU_0;
				lolo.local_7->tv = lolo.fV_1;

				lolo.local_7 ++;

				lolo.local_7->x = lolo.fX_1;
				lolo.local_7->y = lolo.fY_0;
				lolo.local_7->z = fZ;
				lolo.local_7->tu = lolo.fU_1;
				lolo.local_7->tv = lolo.fV_0;

				lolo.local_7 ++;

				lolo.local_7->x = lolo.fX_1;
				lolo.local_7->y = lolo.fY_1;
				lolo.local_7->z = fZ;
				lolo.local_7->tu = lolo.fU_1;
				lolo.local_7->tv = lolo.fV_1;
			}
		}
	}
}

//dx_sfx:some quad[unused]?
void __006736E7(
	int dwX/*bp08*/, int dwY/*bp0c*/,
	float fU_0/*bp10*/, float fV_0/*bp14*/,
	struct t_dx_sfx_e0 *bp18
) {
	struct {
		void *local_11;
		struct t_dx_sfx_84 *pPoly;//local_10
		struct t_dx_sfx_3c *local_9;
		float fY_1;//local_8
		struct t_dx_rend_vertex_20 *local_7;
		float fX_1;//local_6
		float fV_1;//local_5
		float fU_1;//local_4
		struct t_instance_90 *local_3;
		float fX_0;//local_2
		float fY_0;//local_1
	}lolo;

	if(bp18) {
		lolo.local_3 = C_00671C71(bp18);//dx_sfx:start quad/triangle?
		lolo.local_9 = bp18->f_1c;
		if(lolo.local_3 && lolo.local_9) {
			lolo.local_7 = (struct t_dx_rend_vertex_20 *)(lolo.local_11 = C_006A56F5(lolo.local_9->f_38));//heap:new element[recursive]
			if(lolo.local_7) {
				//
				//
				lolo.pPoly = lolo.local_3->f_08;
				lolo.pPoly->f_7c = lolo.local_7;
				lolo.pPoly->f_80 = 0;
				lolo.fX_0 = (float)dwX;
				lolo.fY_0 = (float)dwY;

				lolo.local_7->x = lolo.fX_0;
				lolo.local_7->y = lolo.fY_0;
				//
				lolo.local_7->tu = fU_0;
				lolo.local_7->tv = fV_0;

				lolo.local_7 ++;

				lolo.fX_1 = lolo.fX_0 + lolo.local_9->fX;
				lolo.fY_1 = lolo.fY_0 + lolo.local_9->fY;
				lolo.fU_1 = fU_0 + lolo.local_9->fU;
				lolo.fV_1 = fV_0 + lolo.local_9->fV;

				lolo.local_7->x = lolo.fX_0;
				lolo.local_7->y = lolo.fY_1;
				//
				lolo.local_7->tu = fU_0;
				lolo.local_7->tv = lolo.fV_1;

				lolo.local_7 ++;

				lolo.local_7->x = lolo.fX_1;
				lolo.local_7->y = lolo.fY_0;
				//
				lolo.local_7->tu = lolo.fU_1;
				lolo.local_7->tv = fV_0;

				lolo.local_7 ++;

				lolo.local_7->x = lolo.fX_1;
				lolo.local_7->y = lolo.fY_1;
				//
				lolo.local_7->tu = lolo.fU_1;
				lolo.local_7->tv = lolo.fV_1;
			}
		}
	}
}

//dx_sfx:some quad[unused]?
void __0067384B(
	int dwX/*bp08*/, int dwY/*bp0c*/,
	float fU_0/*bp10*/, float fV_0/*bp14*/,
	float fZ/*bp18*/,
	struct t_dx_sfx_e0 *bp1c
) {
	struct {
		void *local_11;
		struct t_dx_sfx_84 *pPoly;//local_10
		struct t_dx_sfx_3c *local_9;
		float fY_1;//local_8
		struct t_dx_rend_vertex_20 *local_7;
		float fX_1;//local_6
		float fV_1;//local_5
		float fU_1;//local_4
		struct t_instance_90 *local_3;
		float fX_0;//local_2
		float fY_0;//local_1
	}lolo;

	if(bp1c) {
		lolo.local_3 = C_00671C71(bp1c);//dx_sfx:start quad/triangle?
		lolo.local_9 = bp1c->f_1c;
		if(lolo.local_3 && lolo.local_9) {
			lolo.local_7 = (struct t_dx_rend_vertex_20 *)(lolo.local_11 = C_006A56F5(lolo.local_9->f_38));//heap:new element[recursive]
			if(lolo.local_7) {
				//
				//
				lolo.pPoly = lolo.local_3->f_08;
				lolo.pPoly->f_7c = lolo.local_7;
				lolo.pPoly->f_80 = 0;
				lolo.fX_0 = (float)dwX;
				lolo.fY_0 = (float)dwY;

				lolo.local_7->x = lolo.fX_0;
				lolo.local_7->y = lolo.fY_0;
				lolo.local_7->z = fZ;
				lolo.local_7->tu = fU_0;
				lolo.local_7->tv = fV_0;

				lolo.local_7 ++;

				lolo.fX_1 = lolo.fX_0 + lolo.local_9->fX;
				lolo.fY_1 = lolo.fY_0 + lolo.local_9->fY;
				lolo.fU_1 = fU_0 + lolo.local_9->fU;
				lolo.fV_1 = fV_0 + lolo.local_9->fV;

				lolo.local_7->x = lolo.fX_0;
				lolo.local_7->y = lolo.fY_1;
				lolo.local_7->z = fZ;
				lolo.local_7->tu = fU_0;
				lolo.local_7->tv = lolo.fV_1;

				lolo.local_7 ++;

				lolo.local_7->x = lolo.fX_1;
				lolo.local_7->y = lolo.fY_0;
				lolo.local_7->z = fZ;
				lolo.local_7->tu = lolo.fU_1;
				lolo.local_7->tv = fV_0;

				lolo.local_7 ++;

				lolo.local_7->x = lolo.fX_1;
				lolo.local_7->y = lolo.fY_1;
				lolo.local_7->z = fZ;
				lolo.local_7->tu = lolo.fU_1;
				lolo.local_7->tv = lolo.fV_1;
			}
		}
	}
}

////////////////////////////////////////
//
////////////////////////////////////////

//dx_sfx:PaletteSetData
int C_006739D3(int src_start/*bp08*/, int dwCount/*bp0c*/, tBGRA *pSrc/*bp10*/, int dst_start/*bp14*/, struct t_dx_sfx_e0 *bp18) {
	int local_1;
	
	local_1 = 0;
	if(bp18 && bp18->f_0c && bp18->f_0c->f_14)
		local_1 = C_0068924B(src_start, dwCount, pSrc, dst_start, bp18->f_0c->f_14);//dx_graph:PaletteSetData

	return local_1;
}

//dx_sfx:...
void C_00673A25(void (*bp08)(int, void *), struct tPolygonInfo *bp0c) {
	struct {
		void *local_6;
		int j;//local_5
		struct t_dx_rend_vertex_20 *pVertex;//local_4
		int i;//local_3
		struct t_g_drv_LockedVertexBuffer *pLockedVertexBuffer;//local_2
		struct t_aa0 *local_1;
	}lolo;

	if(bp08 && bp0c) {
		lolo.local_1 = C_00676578();
		for(lolo.i = 0; lolo.i < bp0c->dwGroupCount; lolo.i ++) {
			if(lolo.pLockedVertexBuffer = C_00670196(lolo.i, bp0c, lolo.local_1)) {//dx_sfx:lock vertex buffer
				lolo.pVertex = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_08;

				for(lolo.j = 0; lolo.j < lolo.pLockedVertexBuffer->dwVertexCount; lolo.j ++) {
					lolo.local_6 = lolo.pVertex;

					bp08(lolo.j, lolo.local_6);
					lolo.pVertex ++;

				}//end for


				C_00670144(lolo.i, bp0c, lolo.local_1);//dx_sfx:unlock vertex buffer
			}
		}//end for
	}
}

//dx_sfx:...
void C_00673AE3(void (*bp08)(int, void *, void *, void *), struct tPolygonInfo *bp0c, struct tPolygonInfo *bp10) {
	struct {
		void *local_11;
		void *local_10;
		void *local_9;
		struct t_dx_rend_vertex_20 *pVertex_2;//local_8
		int j;//local_7
		struct t_dx_rend_vertex_20 *pVertex_1;//local_6
		LPD3DVECTOR local_5;
		int i;//local_4
		struct t_g_drv_LockedVertexBuffer *pLockedVertexBuffer_1;//local_3
		struct t_aa0 *local_2;
		struct t_g_drv_LockedVertexBuffer *pLockedVertexBuffer_2;//local_1
	}lolo;

	if(bp08 && bp0c) {
		lolo.local_2 = C_00676578();
		if(bp0c->dwGroupCount == bp10->dwGroupCount) {
			for(lolo.i = 0; lolo.i < bp0c->dwGroupCount; lolo.i ++) {
				lolo.pLockedVertexBuffer_1 = C_00670196(lolo.i, bp0c, lolo.local_2);//dx_sfx:lock vertex buffer
				lolo.pLockedVertexBuffer_2 = C_00670196(lolo.i, bp10, lolo.local_2);//dx_sfx:lock vertex buffer
				if(lolo.pLockedVertexBuffer_1 && lolo.pLockedVertexBuffer_2) {//else 00673BF3
					if(lolo.pLockedVertexBuffer_1->dwVertexCount == lolo.pLockedVertexBuffer_2->dwVertexCount) {//else 00673BF1
						lolo.pVertex_1 = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer_1->f_08;
						lolo.pVertex_2 = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer_2->f_08;
						lolo.local_5 = lolo.pLockedVertexBuffer_2->f_14;
						for(lolo.j = 0; lolo.j < lolo.pLockedVertexBuffer_1->dwVertexCount; lolo.j ++) {
							lolo.local_11 = lolo.pVertex_1;
							lolo.local_10 = lolo.pVertex_2;
							lolo.local_9 = lolo.local_5;
							bp08(lolo.j, lolo.local_11, lolo.local_9, lolo.local_10);
							lolo.pVertex_1 ++;
						}//end for
					} else {
						return;
					}
				}
				if(lolo.pLockedVertexBuffer_1)
					C_00670144(lolo.i, bp0c, lolo.local_2);//dx_sfx:unlock vertex buffer
				if(lolo.pLockedVertexBuffer_2)
					C_00670144(lolo.i, bp10, lolo.local_2);//dx_sfx:unlock vertex buffer
			}//end for
		}
	}
}

//dx_sfx:...
void C_00673C30(void (*bp08)(int, void *, void *), struct tPolygonInfo *bp0c) {
	struct {
		void *local_8;
		void *local_7;
		int j;//local_6
		struct t_dx_rend_vertex_20 *local_5;
		LPD3DVECTOR local_4;
		int i;//local_3
		struct t_g_drv_LockedVertexBuffer *pLockedVertexBuffer;//local_2
		struct t_aa0 *local_1;
	}lolo;

	if(bp08 && bp0c) {
		lolo.local_1 = C_00676578();
		for(lolo.i = 0; lolo.i < bp0c->dwGroupCount; lolo.i ++) {
			lolo.pLockedVertexBuffer = C_00670196(lolo.i, bp0c, lolo.local_1);//dx_sfx:lock vertex buffer
			if(lolo.pLockedVertexBuffer && lolo.pLockedVertexBuffer->f_10) {
				lolo.local_5 = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_08;
				lolo.local_4 = lolo.pLockedVertexBuffer->f_14;
				for(lolo.j = 0; lolo.j < lolo.pLockedVertexBuffer->dwVertexCount; lolo.j ++) {
					lolo.local_8 = lolo.local_5;
					lolo.local_7 = lolo.local_4;
					bp08(lolo.pLockedVertexBuffer->f_10[lolo.j], lolo.local_7, lolo.local_8);
					lolo.local_4 ++;
					lolo.local_5 ++;
				}//end for
			}
			if(lolo.pLockedVertexBuffer)
				C_00670144(lolo.i, bp0c, lolo.local_1);//dx_sfx:unlock vertex buffer
		}//end for
	}
}

//[local]
void C_00673D26(struct t_dx_sfx_b8 *pCaptureInfo/*bp08*/) {
	struct {
		unsigned short *pLineDst;//local_17
		int dwXEnd;//local_16
		int i;//local_15
		int j;//local_14
		int dwYEnd;//local_13
		unsigned short *pLineSrc;//local_12
		struct t_aa0 *local_11;
		unsigned short *pSrc;//local_10
		int dwSrcPitch;//local_9
		unsigned short *pDst;//local_8
		int local_7;
		int local_6;
		int local_5;
		unsigned char *pSrc_0;//local_4
		int local_3;
		unsigned char *local_2;
		unsigned char *pDst_0;//local_1
	}lolo;

	if(pCaptureInfo->f_14 == 0 && pCaptureInfo->f_18 == 0) {//else 00673DDC
		lolo.local_6 = pCaptureInfo->f_0c * pCaptureInfo->f_2c;
		lolo.local_5 = pCaptureInfo->f_10;
		lolo.local_3 = pCaptureInfo->f_28 - pCaptureInfo->f_0c * pCaptureInfo->f_2c;
		lolo.local_7 = 0;
		lolo.pSrc_0 = (unsigned char *)pCaptureInfo->f_30;
		lolo.local_2 = lolo.pSrc_0 + pCaptureInfo->f_04 * pCaptureInfo->f_2c + pCaptureInfo->f_08 * pCaptureInfo->f_28;
		lolo.pDst_0 = (unsigned char *)pCaptureInfo->f_b4;
		C_0069BEFB(lolo.local_6, lolo.local_5, lolo.local_3, lolo.local_7, lolo.local_2, lolo.pDst_0);//some bitblt(2)?
	} else if(pCaptureInfo->f_2c == 2) {
		lolo.local_11 = C_00676578();
		lolo.dwXEnd = pCaptureInfo->f_04 + pCaptureInfo->f_0c * pCaptureInfo->f_14;
		lolo.dwYEnd = pCaptureInfo->f_08 + pCaptureInfo->f_10 * pCaptureInfo->f_18;
		lolo.dwSrcPitch = (pCaptureInfo->f_28 >> 1) * pCaptureInfo->f_18;
		lolo.pSrc = (unsigned short *)pCaptureInfo->f_30;
		lolo.pSrc += pCaptureInfo->f_04 + pCaptureInfo->f_08 * (pCaptureInfo->f_28 >> 1);
		lolo.pDst = (unsigned short *)pCaptureInfo->f_b4;
		for(lolo.i = pCaptureInfo->f_08; lolo.i < lolo.dwYEnd; lolo.i += pCaptureInfo->f_18) {
			lolo.pLineSrc = lolo.pSrc;
			lolo.pLineDst = lolo.pDst;
			if(lolo.i < lolo.local_11->dwDisplayHeight) {
				for(lolo.j = pCaptureInfo->f_04; lolo.j < lolo.dwXEnd; lolo.j += pCaptureInfo->f_14) {
					if(lolo.j < lolo.local_11->dwDisplayWidth)
						*lolo.pLineDst = *lolo.pLineSrc;
					else
						*lolo.pLineDst = 0;
					lolo.pLineSrc += pCaptureInfo->f_14;
					lolo.pLineDst ++;
				}//end for
			} else {
				for(lolo.j = pCaptureInfo->f_04; lolo.j < lolo.dwXEnd; lolo.j += pCaptureInfo->f_14) {
					*lolo.pLineDst = 0;
					lolo.pLineDst ++;
				}//end for
			}
			lolo.pSrc += lolo.dwSrcPitch;
			lolo.pDst += pCaptureInfo->f_0c;
		}//end for
	}
}

//[local]make texture from framebuffer[other]
struct tTexHeader *C_00673F5C(struct t_dx_sfx_b8 *pCaptureInfo/*bp08*/) {
	struct {
		struct t_54a74 *local_6;
		struct t_aa0 *local_5;
		int dwError;//local_4
		//
		struct tTexHeader *pTexObj;//local_3
		int local_2;
		struct tTextureInfo *local_1;
		//
	}lolo;

	//
	//
	lolo.dwError = 1;
	lolo.pTexObj = 0;
	if(pCaptureInfo) {
		lolo.local_5 = C_00676578();
		lolo.pTexObj = C_00688C46();//dx_graph:alloc "struct tTexHeader *"
		if(lolo.pTexObj) {//else 006741C6
			if(pCaptureInfo->f_1c) {
				lolo.pTexObj->f_08 = 1;
				lolo.pTexObj->f_cc = 1;
			}
			lolo.pTexObj->f_14 = 4;
			lolo.pTexObj->f_18 = 8;
			lolo.pTexObj->f_1c = 0;
			lolo.pTexObj->f_20 = 0;
			lolo.pTexObj->f_24 = 0x10;
			lolo.pTexObj->f_28 = 0x20;
			lolo.local_1 = 0;
			switch(pCaptureInfo->f_00) {
				case 0:
				case 1: lolo.local_1 = &(lolo.local_5->f_79c); break;
				case 2: lolo.local_1 = &(pCaptureInfo->f_34); break;
			}//end switch
			if(lolo.local_1) {//else 006741C6
				lolo.pTexObj->f_d4 = (unsigned char *)mem_malloc(pCaptureInfo->f_0c * pCaptureInfo->f_10 * lolo.local_1->dwBytesPerPixel, __FF7FILE__, 0xc83);
				if(lolo.pTexObj->f_d4) {//else 006741C6
					pCaptureInfo->f_b4 = lolo.pTexObj->f_d4;
					lolo.pTexObj->dwBPP = lolo.local_1->dwBitsPerPixel;
					lolo.pTexObj->f_3c = *lolo.local_1;//sizeof(struct tTextureInfo)
					lolo.pTexObj->f_3c.dwWidth = pCaptureInfo->f_0c;
					lolo.pTexObj->f_3c.dwHeight = pCaptureInfo->f_10;
					lolo.pTexObj->f_3c.dwPitch = lolo.local_1->dwBytesPerPixel;
					lolo.pTexObj->f_3c.pPixels = 0;
					switch(pCaptureInfo->f_00) {
						case 0:
						case 1:
							if(pCaptureInfo->f_00 == 0)
								lolo.local_2 = 0;
							else
								lolo.local_2 = 1;
							pCaptureInfo->f_20 = lolo.local_1->dwWidth;
							pCaptureInfo->f_24 = lolo.local_1->dwHeight;
							pCaptureInfo->f_2c = lolo.local_1->dwBytesPerPixel;
							pCaptureInfo->f_28 = lolo.local_1->dwPitch;
							pCaptureInfo->f_30 = lolo.local_1->pPixels;
							//-- sw renderer --
							if(lolo.local_5->f_a60 == 1) {//else 00674182
								lolo.local_6 = lolo.local_5->f_930;
								if(lolo.local_6->f_00000.f_10) {//else 00674182
									pCaptureInfo->f_28 = lolo.local_6->f_00024;
									pCaptureInfo->f_30 = lolo.local_6->f_0002c;
								}
							}
							//-- --
							if(g_drv_lockSurface(lolo.local_2)) {
								C_00673D26(pCaptureInfo);//[local]
								lolo.dwError = 0;
								g_drv_unlockSurface(lolo.local_2);
							}
						break;
						case 2:
							C_00673D26(pCaptureInfo);//[local]
							lolo.dwError = 0;
						break;
					}//end switch
				}
			}
		}
		if(lolo.dwError) {
			C_00688B03(lolo.pTexObj);//dx_graph:clean "struct tTexHeader *"
			lolo.pTexObj = 0;
		}
	}

	return lolo.pTexObj;
}

//[local]make texture from framebuffer[OpenGL]
struct tTexHeader *C_006741E8(struct t_dx_sfx_b8 *pCaptureInfo/*bp08*/) {
	struct {
		//
		struct t_aa0 *local_7;
		int dwError;//local_6
		int dwBytesPerPixel;//local_5
		struct tTexHeader *pTexObj;//local_4
		int local_3;
		struct tTextureInfo *local_2;
		int dwBPP;//local_1
	}lolo;

	lolo.dwBPP = 0x20;
	lolo.dwBytesPerPixel = 4;
	lolo.dwError = 1;
	lolo.pTexObj = 0;
	if(pCaptureInfo) {
		lolo.local_7 = C_00676578();
		lolo.pTexObj = C_00688C46();//dx_graph:alloc "struct tTexHeader *"
		if(lolo.pTexObj) {//else 006743E2
			if(pCaptureInfo->f_1c) {
				lolo.pTexObj->f_08 = 1;
				lolo.pTexObj->f_cc = 1;
			}
			lolo.pTexObj->f_14 = 4;
			lolo.pTexObj->f_18 = 8;
			lolo.pTexObj->f_1c = 0;
			lolo.pTexObj->f_20 = 0;
			lolo.pTexObj->f_24 = 0x10;
			lolo.pTexObj->f_28 = 0x20;
			lolo.local_2 = 0;
			switch(pCaptureInfo->f_00) {
				case 0:
				case 1: lolo.local_2 = &(lolo.local_7->f_79c); break;
				case 2: lolo.local_2 = &(pCaptureInfo->f_34); break;
			}//end switch
			if(lolo.local_2) {//else 006743E2
				lolo.pTexObj->f_d4 = (unsigned char *)mem_malloc(pCaptureInfo->f_0c * pCaptureInfo->f_10 * lolo.dwBytesPerPixel, __FF7FILE__, 0xd0d);
				if(lolo.pTexObj->f_d4) {//else 006743E2
					pCaptureInfo->f_b4 = lolo.pTexObj->f_d4;
					lolo.pTexObj->dwBPP = lolo.dwBPP;
					C_006860EF(&D_0090CC80, &(lolo.pTexObj->f_3c));//dx_graph:init "struct tTextureInfo *"[2]
					lolo.pTexObj->f_3c.dwWidth = pCaptureInfo->f_0c;
					lolo.pTexObj->f_3c.dwHeight = pCaptureInfo->f_10;
					lolo.pTexObj->f_3c.dwPitch = 0;
					lolo.pTexObj->f_3c.pPixels = 0;
					switch(pCaptureInfo->f_00) {
						case 0:
						case 1:
							if(pCaptureInfo->f_00 == 0)
								lolo.local_3 = 0;
							else
								lolo.local_3 = 1;
							C_006A7BF2(
								pCaptureInfo->f_04,
								pCaptureInfo->f_08,
								pCaptureInfo->f_0c,
								pCaptureInfo->f_10,
								lolo.local_7->dwDisplayHeight,
								pCaptureInfo->f_14,
								pCaptureInfo->f_18,
								lolo.local_3,
								lolo.pTexObj->f_d4
							);//gl_code:swirl related?
							lolo.dwError = 0;
						break;
					}//end switch
				}
			}
		}
		if(lolo.dwError) {
			C_00688B03(lolo.pTexObj);//dx_graph:clean "struct tTexHeader *"
			lolo.pTexObj = 0;
		}
	}

	return lolo.pTexObj;
}

//dx_sfx:reset "struct t_dx_sfx_b8"?
void C_00674402(struct t_dx_sfx_b8 *pCaptureInfo/*bp08*/) {
	C_006600F2(sizeof(struct t_dx_sfx_b8), pCaptureInfo);//mem:ZeroMem
}

//dx_sfx:capture framebuffer content?
struct t_dx_sfx_e0 *C_00674418(int dwType, int dwBlendMode/*bp0c*/, int bp10, struct t_dx_sfx_b8 *pCaptureInfo/*bp14*/, struct t_instance_8 *bp18, struct t_dx_sfx_70 *bp1c) {
	struct {
		const char *local_34;
		struct t_dx_sfx_e0 *local_33;
		struct t_rsd_74 *local_32;
		struct tTexHeader *local_31;
		struct t_aa0 *local_30;
		struct t_rsd_74 local_29;
	}lolo;

	lolo.local_30 = C_00676578();
	lolo.local_33 = 0;
	lolo.local_34 = 0;
	lolo.local_32 = &lolo.local_29;
	C_006745E6(dwBlendMode, lolo.local_32);//rsd:init with blend mode?
	lolo.local_32->dwRSDFlags |= RSD_02;
	if(bp10)
		lolo.local_32->f_2c |= 2;//LH/RH related?
	lolo.local_32->f_18 = bp18;
	if(lolo.local_30->f_a60 == 3) {
		//-- OpenGL --
		lolo.local_31 = C_006741E8(pCaptureInfo);//[local]make texture from framebuffer[OpenGL]
		lolo.local_31->f_cd |= 1;//"y mirror on"?
	} else {
		//-- other --
		lolo.local_31 = C_00673F5C(pCaptureInfo);//[local]make texture from framebuffer[other]
	}
	if(lolo.local_31) {
		lolo.local_32->f_28 = lolo.local_31;
		lolo.local_33 = C_006710AC(1, dwType, lolo.local_32, lolo.local_34, bp1c);//dx_sfx:alloc/create?
		if(lolo.local_33) {
			switch(pCaptureInfo->f_00) {
				case 0:
				case 1:
					lolo.local_33->f_18 = 1;
				break;
			}//end switch
		}
	}

	return lolo.local_33;
}
