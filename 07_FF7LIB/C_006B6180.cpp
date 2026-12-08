/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//OpenGL:implementation of "dx_spr.cpp"

#include "../ff7.h"
#include <GL/gl.h>
////////////////////////////////////////
D3DMATRIX D_00DB2D40;

LPD3DMATRIX D_009196C0 = &D_00DB2D40;
////////////////////////////////////////
//gl:"SetRenderState"
void C_006B6180(struct tPolygonInfo *bp08, struct t_aa0 *bp0c) {
	struct tTextureObj *local_2;
	struct tRenderState *local_1;

	glFlush();
	local_1 = bp08->f_34;
	C_006B4AF2(local_1, bp0c);//GRAPHIC_3_68:SetRenderState
	if(local_1->f_14) {
		local_2 = local_1->f_14;
		C_006A74F9(local_2->dwTextureHandle);//gl_code:bindTexture
		if(local_2->f_8c)
			C_006A7928(0, 0, local_2->f_8c->f_10, local_2->dwCurrentPaletteIndex, local_2->f_8c->f_18, C_006B3D27(local_2->f_8c), local_2);//gl_code:changeTexturePalette
	} else {
		C_006A73D3(0);
	}
}

//GRAPHIC_3_94:state(polygon type 0/8)//GRAPHIC_3_98:state(polygon type 2/0xa)
void C_006B6229(struct tPolygonInfo *bp08, struct tIndexedVertices *_p0c, struct t_aa0 *bp10) {
	if(bp08->f_2c)
		C_006B6180(bp08, bp10);//gl:"SetRenderState"
}

//GRAPHIC_3_9C:state(polygon type 4/6/0xc/0xe/0x11)[ter]
void C_006B6247(struct tPolygonInfo *bp08, struct tIndexedVertices *_p0c, struct t_aa0 *bp10) {
	if(bp08->f_2c)
		C_006B6180(bp08, bp10);//gl:"SetRenderState"
}

//GRAPHIC_3_A0:state(polygon type 4/6/0xc/0xe/0x11)
void C_006B6265(struct tPolygonInfo *bp08, struct tIndexedVertices *_p0c, struct t_aa0 *bp10) {
	if(bp08->f_2c)
		C_006B6180(bp08, bp10);//gl:"SetRenderState"
}

//GRAPHIC_3_A4:state(polygon type 4/6/0xc/0xe/0x11)[bis]
void C_006B6283(struct tPolygonInfo *bp08, struct tIndexedVertices *_p0c, struct t_aa0 *bp10) {
	if(bp08->f_2c)
		C_006B6180(bp08, bp10);//gl:"SetRenderState"
}

//GRAPHIC_3_A8:render(polygon type 0/8)//GRAPHIC_3_AC:render(polygon type 2/0xa)
void C_006B62A1(struct tPolygonInfo *_p08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct t_dx_rendi_e4 *local_1;
	
	local_1 = bp10->f_944;
	if(!local_1->dwGouraud)
		C_006A8242(bp0c->dwIndexCount, bp0c->lpwIndices, bp0c->lpvVertices);//gl_code:draw triangles(FLAT)?
	else
		C_006A83AE(bp0c->dwIndexCount, bp0c->lpwIndices, bp0c->lpvVertices);//gl_code:draw triangles(GOURAUD)?
}

void C_006B63F7(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_B4:render(polygon type 4/6/0xc/0xe/0x11)

//GRAPHIC_3_B0:render(polygon type 4/6/0xc/0xe/0x11)[ter]
void C_006B62FA(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct {
		struct t_dx_sfx_e0 *local_6;
		float fPatchU;//local_5
		float fPatchV;//local_4
		struct tTextureObj *local_3;
		struct tTexHeader *local_2;
		struct t_dx_rendi_e4 *local_1;
	} lolo;

	lolo.local_1 = bp10->f_944;
	lolo.local_3 = lolo.local_1->f_28;
	if(lolo.local_3) {//else 006B63F3
		lolo.local_2 = lolo.local_3->f_84;
		if(lolo.local_2->f_3c.dwUsePalette) {
			C_006B63F7(bp08, bp0c, bp10);//GRAPHIC_3_B4:render(polygon type 4/6/0xc/0xe/0x11)
			//goto 006B63F3
		} else {
			//== "tnt fix" ==
			if(bp10->f_a94) {//else 006B63AE
				lolo.local_6 = bp0c->f_30;
				if(lolo.local_6->f_0c->f_14) {
					lolo.fPatchU = -(lolo.local_6->f_24 * -0.5f);
					lolo.fPatchV = -(lolo.local_6->f_28 * -0.5f);
					C_00666F09(lolo.fPatchU, lolo.fPatchV, bp0c->dwVertexCount, bp0c->lpvVertices);//patch vertex [u,v] "tnt_fix"
				}
			}
			//== ==
			if(!lolo.local_1->dwGouraud)
				C_006A8A3E(bp0c->dwIndexCount, bp0c->lpwIndices, bp0c->lpvVertices);//gl_code:draw triangles(TEXTURED FLAT)?
			else
				C_006A8BFC(bp0c->dwIndexCount, bp0c->lpwIndices, bp0c->lpvVertices);//gl_code:draw triangles(TEXTURED GOURAUD)?
		}
	}
}

//GRAPHIC_3_B4:render(polygon type 4/6/0xc/0xe/0x11)
void C_006B63F7(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct {
		float fPatchU;//local_14
		float fPatchV;//local_13
		struct t_dx_rend_vertex_20 *local_12;
		int local_11;
		int local_10;
		struct t_dx_sfx_e0 *local_9;
		int dwPalette;//local_8
		int local_7;
		struct tRenderState *local_6;
		struct t_dx_rend_vertex_20 *local_5;
		struct t_dx_rendi_e4 *local_4;
		unsigned unused_dwSWRenderFlags;//local_3
		unsigned char *lpbPalette;//local_2
		int dwPolygonCount;//local_1
	} lolo;

	lolo.local_4 = bp10->f_944;
	lolo.unused_dwSWRenderFlags = bp08->dwSWRenderFlags;
	lolo.local_9 = bp0c->f_30;
	if(bp08->f_2c) {
		lolo.local_6 = bp08->f_34;
		lolo.lpbPalette = bp0c->lpbPalette;
		lolo.local_5 = bp0c->lpvVertices;
		lolo.dwPolygonCount = bp0c->dwPolygonCount;
		//== "tnt fix" ==
		if(bp10->f_a94) {
			lolo.fPatchU = -(lolo.local_9->f_24 * -0.5f);
			lolo.fPatchV = -(lolo.local_9->f_28 * -0.5f);
			C_00666F09(lolo.fPatchU, lolo.fPatchV, bp0c->dwVertexCount, bp0c->lpvVertices);//patch vertex [u,v] "tnt_fix"
		}
		//== ==
		while(lolo.dwPolygonCount > 0) {
			lolo.local_10 = 0;
			lolo.local_12 = lolo.local_5;
			lolo.local_11 = lolo.local_9->f_38;
			lolo.local_7 = lolo.local_9->f_3c;
			lolo.dwPalette = *lolo.lpbPalette;
			C_0068B239(lolo.dwPalette, lolo.local_6);//dx_rendi:change palette?
			C_006B6180(bp08, bp10);//gl:"SetRenderState"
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
			if(!lolo.local_4->dwGouraud)
				C_006A8A3E(lolo.local_7, bp0c->lpwIndices, lolo.local_12);//gl_code:draw triangles(TEXTURED FLAT)?
			else
				C_006A8BFC(lolo.local_7, bp0c->lpwIndices, lolo.local_12);//gl_code:draw triangles(TEXTURED GOURAUD)?
		}//end while
	}
}

//GRAPHIC_3_B8:state(polygon type 1/9)//GRAPHIC_3_BC:state(polygon type 3/0xb)
void C_006B65A4(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct t_dx_sfx_e0 *local_2;
	LPD3DMATRIX local_1;

	local_2 = bp0c->f_30;
	if(local_2->f_98)
		local_1 = local_2->f_9c;
	else
		local_1 = &(local_2->f_a0);
	fast_MatrixMultiplication4x4_transpose(local_1, &bp10->f_8d0, D_009196C0);
	if(bp08->f_2c)
		C_006B6180(bp08, bp10);//gl:"SetRenderState"
}

//GRAPHIC_3_CC:render(polygon type 1/9)//GRAPHIC_3_D0:render(polygon type 3/0xb)
void C_006B6612(struct tPolygonInfo *_p08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct t_dx_rendi_e4 *local_1;

	local_1 = bp10->f_944;
	if(!local_1->dwGouraud)
		C_006A7DEE(bp0c->dwIndexCount, bp0c->lpwIndices, bp0c->lpvVertices, D_009196C0);//gl_code:draw triangles(FLAT+TRANSFORM)?
	else
		C_006A8002(bp0c->dwIndexCount, bp0c->lpwIndices, bp0c->lpvVertices, D_009196C0);//gl_code:draw triangles(GOURAUD+TRANSFORM)?
}

//GRAPHIC_3_C0:state(polygon type 5/7/0xd/0xf)[ter]
void C_006B6678(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct t_dx_sfx_e0 *local_2;
	LPD3DMATRIX local_1;

	local_2 = bp0c->f_30;
	if(local_2->f_98)
		local_1 = local_2->f_9c;
	else
		local_1 = &(local_2->f_a0);
	fast_MatrixMultiplication4x4_transpose(local_1, &bp10->f_8d0, D_009196C0);
	if(bp08->f_2c)
		C_006B6180(bp08, bp10);//gl:"SetRenderState"
}

//GRAPHIC_3_C4:state(polygon type 5/7/0xd/0xf)
void C_006B66E6(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct t_dx_sfx_e0 *local_2;
	LPD3DMATRIX local_1;

	local_2 = bp0c->f_30;
	if(local_2->f_98)
		local_1 = local_2->f_9c;
	else
		local_1 = &(local_2->f_a0);
	fast_MatrixMultiplication4x4_transpose(local_1, &bp10->f_8d0, D_009196C0);
	if(bp08->f_2c)
		C_006B6180(bp08, bp10);//gl:"SetRenderState"
}

//GRAPHIC_3_C8:state(polygon type 5/7/0xd/0xf)[bis]
void C_006B6754(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct t_dx_sfx_e0 *local_2;
	LPD3DMATRIX local_1;

	local_2 = bp0c->f_30;
	if(local_2->f_98)
		local_1 = local_2->f_9c;
	else
		local_1 = &(local_2->f_a0);
	fast_MatrixMultiplication4x4_transpose(local_1, &bp10->f_8d0, D_009196C0);
	if(bp08->f_2c)
		C_006B6180(bp08, bp10);//gl:"SetRenderState"
}

//GRAPHIC_3_D4:render(polygon type 5/7/0xd/0xf)[ter]
void C_006B67C2(struct tPolygonInfo *_p08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct t_dx_rendi_e4 *local_1;
	
	local_1 = bp10->f_944;
	if(!local_1->dwGouraud)
		C_006A8558(bp0c->dwIndexCount, bp0c->lpwIndices, bp0c->lpvVertices, D_009196C0);//gl_code:draw triangles(TEXTURED FLAT+TRANSFORM)?
	else
		C_006A87AC(bp0c->dwIndexCount, bp0c->lpwIndices, bp0c->lpvVertices, D_009196C0);//gl_code:draw triangles(TEXTURED GOURAUD+TRANSFORM)?
}

//GRAPHIC_3_D8:render(polygon type 5/7/0xd/0xf)
void C_006B6828(struct tPolygonInfo *bp08, struct tIndexedVertices *bp0c, struct t_aa0 *bp10) {
	struct {
		//
		//
		struct t_dx_rend_vertex_20 *local_11;
		int local_10;
		int local_9;
		struct t_dx_sfx_e0 *local_8;
		int dwPalette;//local_7
		int local_6;
		struct tRenderState *local_5;
		struct t_dx_rend_vertex_20 *local_4;
		struct t_dx_rendi_e4 *local_3;
		//
		unsigned char *lpbPalette;//local_2
		int dwPolygonCount;//local_1
	} lolo;

	lolo.local_3 = bp10->f_944;
	//
	lolo.local_8 = bp0c->f_30;
	if(bp08->f_2c) {
		lolo.local_5 = bp08->f_34;
		lolo.lpbPalette = bp0c->lpbPalette;
		lolo.local_4 = bp0c->lpvVertices;
		lolo.dwPolygonCount = bp0c->dwPolygonCount;
		//
		//
		//
		//
		//
		//
		//
		while(lolo.dwPolygonCount > 0) {
			lolo.local_9 = 0;
			lolo.local_11 = lolo.local_4;
			lolo.local_10 = lolo.local_8->f_38;
			lolo.local_6 = lolo.local_8->f_3c;
			lolo.dwPalette = *lolo.lpbPalette;
			C_0068B239(lolo.dwPalette, lolo.local_5);//dx_rendi:change palette?
			C_006B6180(bp08, bp10);//gl:"SetRenderState"
			lolo.lpbPalette ++;
			lolo.local_9 ++;
			while(lolo.local_9 < lolo.dwPolygonCount) {
				if(lolo.dwPalette == *lolo.lpbPalette) {
					lolo.local_10 += lolo.local_8->f_38;
					lolo.local_6 += lolo.local_8->f_3c;
					lolo.lpbPalette ++;
					lolo.local_9 ++;
				} else {
					break;
				}
			}//end while
			lolo.local_4 += lolo.local_8->f_38 * lolo.local_9;
			lolo.dwPolygonCount -= lolo.local_9;
			if(!lolo.local_3->dwGouraud)
				C_006A8558(lolo.local_6, bp0c->lpwIndices, lolo.local_11, D_009196C0);//gl_code:draw triangles(TEXTURED FLAT+TRANSFORM)?
			else
				C_006A87AC(lolo.local_6, bp0c->lpwIndices, lolo.local_11, D_009196C0);//gl_code:draw triangles(TEXTURED GOURAUD+TRANSFORM)?
		}//end while
	}
}

//GRAPHIC_3_DC:state(polygon type 0x12)
void C_006B698A(struct tPolygonInfo *bp08, struct tIndexedVertices *_p0c, struct t_aa0 *bp10) {
	if(bp08->f_2c)
		C_006B6180(bp08, bp10);//gl:"SetRenderState"
}

//GRAPHIC_3_E0:state(polygon type 0x13)
void C_006B69A8(struct tPolygonInfo *bp08, struct tIndexedVertices *_p0c, struct t_aa0 *bp10) {
	if(bp08->f_2c)
		C_006B6180(bp08, bp10);//gl:"SetRenderState"
}

//GRAPHIC_3_E4:render(polygon type 0x12)
void C_006B69C6(struct tPolygonInfo *_p08, struct tIndexedVertices *bp0c, struct t_aa0 *_p10) {
	C_006A8DF8(bp0c->lpwIndices, bp0c->dwPolygonCount, bp0c->lpvVertices);//gl_code:draw lines(FLAT)?
}

//GRAPHIC_3_E8:render(polygon type 0x13)
void C_006B69E8(struct tPolygonInfo *_p08, struct tIndexedVertices *bp0c, struct t_aa0 *_p10) {
	C_006A8ECD(bp0c->lpwIndices, bp0c->dwPolygonCount, bp0c->lpvVertices);//gl_code:draw lines(GOURAUD)?
}
