/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\sw\\sw.cpp"

#include "../ff7.h"
#include "sw.h"

#include <math.h>
////////////////////////////////////////
extern void C_00666E66(int, int, int, int, int, struct t_aa0 *);//set some blit info
extern void C_00666EB1(struct t_aa0 *);//reset some stat info?
extern void C_00677067(struct t_aa0 *);//GRAPHIC_0_10:Flip
extern void C_0067F9A3(int, int, int, int, int, void *, int, int, int, void *);//blit_1x
extern int C_0069BF6D(int);//a := a | (a << 0x10)
extern int C_006A3C82(struct tPolygonInfo *);//[D3D2]GRAPHIC_0_40:PolyAllocMemory
extern void C_006AB584(struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_TriangleTypeData *, struct t_SW_Data *);//(callback)draw_triangle_function[default]
//-- --
extern void C_006AB9C0(struct t_ZBuffer *);//sw.z:clean
extern struct t_ZBuffer *C_006AB9FD(int, int, int, int);//sw.z:init[+alloc]
extern struct t_ZBuffer *C_006ABAA9(int, int, int, int, int, void *);//sw.z:init
extern void C_006ABB66(int, int, int, int, struct t_ZBuffer *);//sw.z:clear
//-- --
extern void C_006ABC60(struct t_SW_VertexRenderData *);//sw_vert:release "struct t_SW_VertexRenderData"
extern struct t_SW_VertexRenderData *C_006ABC94(int);//sw_vert:alloc "struct t_SW_VertexRenderData"
extern void C_006ABD19(struct t_SW_VertexRenderData *, struct t_aa0 *);//sw_vert:update clipping info?
extern void C_006ABDB1(float, float, struct t_SW_VertexRenderData *);//sw_vert:set z_offset/z_asUnsigned and z_resolution
extern void C_006AC860(struct t_SW_TriangleClip *);//reset "struct t_SW_TriangleClip *"
extern void C_006AC876(struct t_SW_TriangleClip *, struct t_aa0 *);//sw:set clipping box?
extern void C_006AD4A4(struct t_SW_2DTriangle *, struct t_aa0 *);//attach color-buffer?
extern void C_006AD5A1(struct t_ZBuffer *, struct t_SW_2DTriangle *);//attach z-buffer
extern void C_006B1CA4(void);//<debug purpose>?
extern void C_006B2074(LPD3DMATRIX, struct tIndexedPrimitives *, struct tPolygonInfo *, struct tRenderState *, struct t_g_drv_GroupInfo *, struct t_aa0 *);//render triangles(2)[sw driver]?
extern void C_006B21F9(struct tIndexedPrimitives *, struct tPolygonInfo *, struct tRenderState *, struct t_g_drv_GroupInfo *, struct t_aa0 *);//render triangles(3)[sw driver]?
extern void C_006B2464(LPD3DMATRIX, struct tIndexedPrimitives *, struct tPolygonInfo *, struct tRenderState *, struct t_g_drv_GroupInfo *, struct t_ComplexBlendInfo *, struct t_aa0 *);//render triangles(4)[sw driver]?
//////////////////////////////////////////
struct t_dx_graph_18 D_0090F490[1] = {
	{1,8,0,0,0,0}
};

struct tBlendModeInfo D_0090F4A8 = {1, 0, 0, (D3DBLEND)0, 0, (D3DBLEND)0, 0, 0, 0};

D3DMATRIX D_0090F4D0 = {
	1.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 1.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 1.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 1.0f
};
////////////////////////////////////////
void C_0067FA90(struct t_aa0 *bp08) {
	struct {
		struct tD3DTextureInfo *local_6;
		struct tD3DTextureInfo *local_5;
		//
		struct tTextureInfo *local_4;
		struct t_dx_graph_18 *local_3;
		int i;//local_2
		struct tD3DTextureInfo *local_1;
	}lolo;

	lolo.local_3 = D_0090F490;
	for(lolo.i = 0; lolo.i < 1; lolo.i ++) {
		lolo.local_1 = (lolo.local_5 = C_00677A38());//graphicx.directx:alloc "struct tD3DTextureInfo"
		lolo.local_4 = lolo.local_1;
		if(lolo.local_4) {
			C_006860EF(lolo.local_3, lolo.local_4);//dx_graph:init "struct tTextureInfo *"[2]
			C_00677B11(lolo.local_1, bp08);//graphicx.directx:add "struct tD3DTextureInfo" to list
		}
		lolo.local_3 ++;
	}//end for
	lolo.local_1 = (lolo.local_6 = C_00677A38());//graphicx.directx:alloc "struct tD3DTextureInfo"
	lolo.local_4 = lolo.local_1;
	if(lolo.local_4) {
		memcpy(lolo.local_1, &(bp08->f_79c), sizeof(struct tTextureInfo));
		C_00677B11(lolo.local_1, bp08);//graphicx.directx:add "struct tD3DTextureInfo" to list
	}
}

//init some struct(size 0x24)?
void C_0067FB3F(struct t_sw_24 *bp08, struct t_aa0 *bp0c) {
	if(bp08) {
		C_006600F2(sizeof(struct t_sw_24), bp08);//mem:ZeroMem
		bp08->f_00 = bp0c->dwDisplayWidth;
		bp08->f_04 = bp0c->dwDisplayHeight;
		//-- --
		bp08->f_08 = 1;//"backbuffer lock" related flag
		bp08->f_0c = 2;//size of pixel
		//-- --
		bp08->f_10 = 1;//a flag
		//-- for z buffer --
		bp08->f_14 = 4;//sizeof(unsigned)?
		bp08->f_18 = 0xffffffff;
		bp08->f_1c = 16777216.0f;//0x1000000
		//-- --
		bp08->maximum_vertices = 0x800;
	}
}

void C_0067FBBB(struct t_SW_Data *bp08, struct t_aa0 *bp0c) {
	struct {
		tBGRA color_key;//local_7
		int local_6;
		int alpha_i;//local_5
		int alpha_j;//local_4
		float local_3;
		float local_2;
		int i;//local_1
	}lolo;

	C_006600F2(sizeof(struct t_SW_Data), bp08);//mem:ZeroMem
	//-- --
	bp08->left_edge_vertex_table[0] = 2;
	bp08->left_edge_vertex_table[1] = 0;
	bp08->left_edge_vertex_table[2] = 1;
	bp08->right_edge_vertex_table[0] = 1;
	bp08->right_edge_vertex_table[1] = 2;
	bp08->right_edge_vertex_table[2] = 0;
	bp08->middle_vertex_table[0 * 4 + 0] = 0;//i.e nonsense?
	bp08->middle_vertex_table[0 * 4 + 1] = 2;
	bp08->middle_vertex_table[0 * 4 + 2] = 1;
	bp08->middle_vertex_table[1 * 4 + 0] = 2;
	bp08->middle_vertex_table[1 * 4 + 1] = 0;//i.e nonsense?
	bp08->middle_vertex_table[1 * 4 + 2] = 0;
	bp08->middle_vertex_table[2 * 4 + 0] = 1;
	bp08->middle_vertex_table[2 * 4 + 1] = 0;
	bp08->middle_vertex_table[2 * 4 + 2] = 0;//i.e nonsense?
	//-- --
	for(lolo.i = 0; lolo.i <= 0x280; lolo.i ++) {
		bp08->int_to_float[lolo.i] = (float)lolo.i;
		if(lolo.i > 0)
			bp08->one_over_float[lolo.i] = 1.0f / lolo.i;
	}
	//-- --
	for(lolo.i = 0; lolo.i < 0x300; lolo.i ++)
		bp08->divide_by_three[lolo.i] = lolo.i / 3;
	//-- --
	bp08->triangle_type_data.draw_triangle_function = C_006AB584;
	//-- --
	for(lolo.i = 0; lolo.i < 0x10000; lolo.i ++)
		bp08->pixel_to_rgb_table[lolo.i] = C_00686514(lolo.i, &(bp0c->f_79c));//dx_graph:[16bpp,24bpp,32bpp]
	//-- make alpha_table --
	for(lolo.alpha_i = 0; lolo.alpha_i < 0x100; lolo.alpha_i ++) {
		lolo.local_2 = lolo.alpha_i / 255.0f;
		for(lolo.alpha_j = 0; lolo.alpha_j < 0x100; lolo.alpha_j ++) {
			lolo.local_3 = (lolo.alpha_j / 255.0f) * lolo.local_2 * 255.0f;
			fFloat2Int(lolo.local_6, lolo.local_3);
			bp08->alpha_table[lolo.alpha_j + lolo.alpha_i * 0x100] = lolo.local_6;
		}
	}//end for
	//-- --
	lolo.color_key.c.r = 0;
	lolo.color_key.c.g = 0;
	lolo.color_key.c.b = 0;
	lolo.color_key.c.a = 0xff;
	bp08->sw_triangle.color_key_16 = C_00686351(lolo.color_key, bp0c);//dx_graph:BGRA to "system" palette?
}

//release "struct t_54a74"
void C_0067FDE3(struct t_54a74 *bp08) {
	if(bp08) {
		C_006ABC60(bp08->f_548fc);//sw_vert:release "struct t_SW_VertexRenderData"
		mem_free(bp08->f_54a64, __FF7FILE__, 0xc2);
		mem_free(bp08->f_54a68, __FF7FILE__, 0xc3);
		mem_free(bp08->f_54a6c, __FF7FILE__, 0xc4);
		mem_free(bp08->f_54a70, __FF7FILE__, 0xc5);
		if(bp08->f_00000.f_10) {
			mem_free(bp08->f_00030, __FF7FILE__, 0xc9);
			bp08->f_00030 = 0;
			bp08->f_0002c = 0;
		} else {
			mem_free(bp08->f_00028, __FF7FILE__, 0xcf);
			bp08->f_00028 = 0;
		}
		C_006AB9C0(bp08->f_00034);//sw.z:clean?
		bp08->f_00034 = 0;
		mem_free(bp08, __FF7FILE__, 0xd7);
	}
}

//init "struct t_54a74"
struct t_54a74 *C_0067FEFE(struct t_sw_24 *bp08, struct t_aa0 *bp0c) {
	struct {
		void *local_4;
		int local_3;
		struct t_54a74 *local_2;
		int local_1;
	}lolo;

	lolo.local_1 = 0;
	lolo.local_2 = (struct t_54a74 *)mem_calloc(1, sizeof(struct t_54a74), __FF7FILE__, 0xe3);
	if(lolo.local_2) {//else 006801B3
		lolo.local_2->f_00000 = *bp08;
		lolo.local_1 = 1;
		if(bp08->f_10) {//else 00680072
			lolo.local_3 = 0x1000;//requested pitch
#ifdef TRY_32BPP
lolo.local_3 *= 2;
#endif
			lolo.local_2->f_00030 = mem_calloc(lolo.local_3 * 0x200, 1, __FF7FILE__, 0xf2);
			lolo.local_2->f_0002c = (unsigned char *)ALIGN_buggy(lolo.local_2->f_00030, lolo.local_3);
#ifdef TRY_32BPP
lolo.local_3 /= 2;
#endif
			lolo.local_2->f_00024 = lolo.local_3;//pitch
			lolo.local_2->f_00028 = lolo.local_2->f_0002c + 0x1000;
			//0x1000 -  sizeof(struct t_SW_2DTriangle) == 0xea0
			lolo.local_2->f_54a60 = (struct t_SW_2DTriangle *)(lolo.local_2->f_0002c + 0x1000 -  sizeof(struct t_SW_2DTriangle));//why 2 times?
			//0x9000 -  sizeof(struct t_SW_2DTriangle) == 0x8ea0
			lolo.local_2->f_54a60 = (struct t_SW_2DTriangle *)(bp0c->f_a44->f_0000 + 0x9000 -  sizeof(struct t_SW_2DTriangle));//why 2 times?
			lolo.local_2->f_54a60->_esp_ = (struct t_SW_2DTriangle *)(bp0c->f_a44->f_0000 + 0x9000 -  sizeof(struct t_SW_2DTriangle));
			if(lolo.local_1) {//else 0068006D
				lolo.local_4 = lolo.local_2->f_0002c + 0x1500;
				lolo.local_2->f_00034 = C_006ABAA9(bp08->f_00, bp08->f_04, bp08->f_14, bp08->f_18, lolo.local_3, lolo.local_4);//sw.z:init
				if(lolo.local_2->f_00034)
					lolo.local_2->f_00034->max_counter = (int)(4294967296.0 / lolo.local_2->f_00000.f_1c);//0x100000000=4294967296
				else
					lolo.local_1 = 0;
			}
			//goto 00680126
		} else {
			if(bp08->f_08) {
				lolo.local_2->f_00024 = bp08->f_00 * bp08->f_0c;//pitch
				lolo.local_2->f_00028 = mem_calloc(bp08->f_00 * bp08->f_04, bp08->f_0c, __FF7FILE__, 0x11a);
			}
			lolo.local_2->f_54a60 = &(lolo.local_2->f_54900);
			if(lolo.local_1) {//else 00680126
				lolo.local_2->f_00034 = C_006AB9FD(bp08->f_00, bp08->f_04, bp08->f_14, bp08->f_18);//sw.z:init[+alloc]
				if(lolo.local_2->f_00034)
					lolo.local_2->f_00034->max_counter = (int)(4294967296.0 / lolo.local_2->f_00000.f_1c);//0x100000000=4294967296
				else
					lolo.local_1 = 0;
			}
		}
//00680126
		C_0067FBBB(&(lolo.local_2->f_00038), bp0c);
		lolo.local_2->f_00038.f_00188 = lolo.local_2->f_54a60;
		C_006AC860(&(lolo.local_2->f_00038.triangle_clip));//reset "struct t_SW_TriangleClip *"
		C_006AC860(&(lolo.local_2->f_00038.triangle_clip_z));//reset "struct t_SW_TriangleClip *"
		if(lolo.local_1) {
			lolo.local_2->f_548fc = C_006ABC94(bp08->maximum_vertices);//sw_vert:alloc "struct t_SW_VertexRenderData"
			if(lolo.local_2->f_548fc)
				lolo.local_2->f_00038.vertex_render_data = lolo.local_2->f_548fc;
			else
				lolo.local_1 = 0;
		}
	}
//006801B3
	if(lolo.local_1 == 0) {
		C_0067FDE3(lolo.local_2);//release "struct t_54a74"
		lolo.local_2 = 0;
	}

	return lolo.local_2;
}

//GRAPHIC_1_04:Stop
void C_006801D5(struct t_aa0 *bp08) {
	struct t_54a74 *local_1;

	local_1 = C_00666B96(bp08);//get "struct t_aa0:f_930"
	C_0067FDE3(local_1);//release "struct t_54a74"
}

//GRAPHIC_1_00:Start
int C_006801F8(struct t_aa0 *bp08) {
	struct {
		int bits_per_pixel;//local_14
		struct t_SW_Data *local_13;
		struct t_54a74 *local_12;
		struct t_sw_24 *local_11;
		int local_10;
		struct t_sw_24 local_9;
	}lolo;

	lolo.local_10 = 0;
	C_006B1CA4();//<debug purpose>?
	lolo.local_11 = &lolo.local_9;
	C_0067FB3F(lolo.local_11, bp08);//init some struct(size 0x24)?
	lolo.local_12 = C_0067FEFE(lolo.local_11, bp08);//init "struct t_54a74"
	if(lolo.local_12) {
		lolo.local_13 = &(lolo.local_12->f_00038);
		C_00666B85(lolo.local_12, bp08);//set "struct t_aa0:f_930"
		C_0067FA90(bp08);
		C_006AD4A4(lolo.local_12->f_54a60, bp08);//attach color-buffer?
		C_006AD5A1(lolo.local_12->f_00034, lolo.local_12->f_54a60);//attach z-buffer
		lolo.bits_per_pixel = 0x10;
		//half color table
		lolo.local_12->f_54a64 = C_0069F910(0.5, lolo.bits_per_pixel, &(bp08->f_79c));//trans:scale?
		//saturation table
		lolo.local_12->f_54a68 = C_0069FA43(lolo.bits_per_pixel, &(bp08->f_79c));//trans:double?
		//1/4 color table
		lolo.local_12->f_54a6c = C_0069F910(0.25, lolo.bits_per_pixel, &(bp08->f_79c));//trans:scale?
		//3/4 color table
		lolo.local_12->f_54a70 = C_0069F910(0.75, lolo.bits_per_pixel, &(bp08->f_79c));//trans:scale?

		lolo.local_12->f_54a60->half_color_table = lolo.local_12->f_54a64;
		lolo.local_12->f_54a60->saturation_table = lolo.local_12->f_54a68;

		lolo.local_10 = 1;
	}

	return lolo.local_10;
}

//GRAPHIC_1_14:Clear
void C_00680367(int bp08, int bp0c, int bp10, struct t_aa0 *bp14) {
	struct {
		struct t_ZBuffer *local_45;
		unsigned char *local_44;
		int local_43;
		struct tTextureInfo *local_42;
		LPDIRECTDRAWSURFACE local_41;
		DDBLTFX local_40;
		RECT local_15;
		int local_11;
		unsigned char *local_10;
		int local_9;
		struct tTextureInfo *local_8;
		struct t_ZBuffer *local_7;
		int clear_y2;//local_6
		int clear_y1;//local_5;
		int clear_x2;//local_4
		int clear_x1;//local_3
		struct t_54a74 *local_2;
		struct t_f0 *local_1;
	}lolo;

	lolo.local_2 = C_00666B96(bp14);//get "struct t_aa0:f_930"
	lolo.local_1 = C_00666BBE(bp14);
	if(lolo.local_2) {
		//-- --
		if(bp10) {
			//-- viewport --
			lolo.clear_x1 = bp14->dwView_x0;
			lolo.clear_y1 = bp14->dwView_y0;
			lolo.clear_x2 = bp14->dwView_width;
			lolo.clear_y2 = bp14->dwView_height;
		} else {
			//-- whole screen --
			lolo.clear_x1 = 0;
			lolo.clear_y1 = 0;
			lolo.clear_x2 = bp14->dwDisplayWidth;
			lolo.clear_y2 = bp14->dwDisplayHeight;
		}
		//-- z-buffer related --
		lolo.local_7 = lolo.local_2->f_00034;
		if(lolo.local_7) {
			if(!(
				lolo.clear_x1 == lolo.local_7->x1 &&
				lolo.clear_y1 == lolo.local_7->y1 &&
				lolo.clear_x2 == lolo.local_7->x2 &&
				lolo.clear_y2 == lolo.local_7->y2
			)) {
				lolo.local_7->counter = 0;//force clear
			}
			lolo.local_7->x1 = lolo.clear_x1;
			lolo.local_7->y1 = lolo.clear_y1;
			lolo.local_7->x2 = lolo.clear_x2;
			lolo.local_7->y2 = lolo.clear_y2;
		}
		//-- clear backbuffer --
		if(bp08) {//else 00680693
			if(lolo.local_2->f_00000.f_08) {//else 006804FD
				lolo.local_8 = &(bp14->f_79c);
				if(lolo.local_8->dwBytesPerPixel == 2)
					lolo.local_9 = C_0069BF6D(lolo.local_1->f_24);//a := a | (a << 0x10)
				else
					lolo.local_9 = lolo.local_1->f_24;
				lolo.local_10 = (unsigned char *)lolo.local_2->f_00028;
				C_0069BE5F(
					lolo.local_9,
					lolo.clear_x2 * lolo.local_2->f_00000.f_0c,
					lolo.clear_y2,
					lolo.local_2->f_00024 - lolo.clear_x2 * lolo.local_2->f_00000.f_0c,
					lolo.clear_x1 * lolo.local_2->f_00000.f_0c + lolo.clear_y1 * lolo.local_2->f_00024 + lolo.local_10
				);//kind of memsetdw(2)?
				//goto 00680693
			} else {
				lolo.local_11 = 1;
				if(bp14->f_4bc.dwCaps & DDCAPS_BLTCOLORFILL/*0x4000000*/) {//else 006805C3
					lolo.local_15.left = lolo.clear_x1;
					lolo.local_15.top = lolo.clear_y1;
					lolo.local_15.right = lolo.clear_x1 + lolo.clear_x2;
					lolo.local_15.bottom = lolo.clear_y1 + lolo.clear_y2;
					C_006600F2(sizeof(DDBLTFX), &lolo.local_40);//mem:ZeroMem
					lolo.local_40.dwSize = sizeof(DDBLTFX);//0x64
					lolo.local_40.dwFillColor = lolo.local_1->f_24;
					lolo.local_41 = C_006778C8(1);//directx:get DDSurface?
					if(lolo.local_41) {//else 006805C3
						if(dx_dbg_Try(lolo.local_41->Blt(&lolo.local_15, 0, 0, DDBLT_COLORFILL|DDBLT_ASYNC/*0x600*/, &lolo.local_40), __FF7FILE__, 0x205))
							lolo.local_11 = 0;
						else
							lolo.local_11 = 1;
					}
				}
//006805C3
				if(lolo.local_11 && g_drv_lockSurface(1)) {//else 00680693
					lolo.local_42 = &(bp14->f_79c);
					lolo.local_44 = (unsigned char *)lolo.local_42->pPixels;
					if(lolo.local_42->dwBytesPerPixel == 2)
						lolo.local_43 = C_0069BF6D(lolo.local_1->f_24);//a := a | (a << 0x10)
					else
						lolo.local_43 = lolo.local_1->f_24;
					C_0069BE5F(
						lolo.local_43,
						lolo.clear_x2 * lolo.local_42->dwBytesPerPixel,
						lolo.clear_y2,
						lolo.local_42->dwPitch - lolo.clear_x2 * lolo.local_42->dwBytesPerPixel,
						lolo.clear_x1 * lolo.local_42->dwBytesPerPixel + lolo.clear_y1 * lolo.local_42->dwPitch + lolo.local_44
					);//kind of memsetdw(2)?
					g_drv_unlockSurface(1);
				}
			}
		}
//00680693
		//-- clear z-buffer --
		if(bp0c) {
			lolo.local_45 = lolo.local_2->f_00034;
			if(bp10)
				C_006ABB66(lolo.clear_x1, lolo.clear_y1, lolo.clear_x2, lolo.clear_y2, lolo.local_45);//sw.z:clear
			else
				C_006ABB66(lolo.clear_x1, lolo.clear_y1, lolo.clear_x2, lolo.clear_y2, lolo.local_45);//sw.z:clear
		}
	}
}

//GRAPHIC_1_18:ClearAll
void C_006806EF(struct t_aa0 *bp08) {
	C_00680367(1, 1, 1, bp08);//GRAPHIC_1_14:Clear
}

//GRAPHIC_1_1C:Viewport
void C_00680706(int _p08, int _p0c, int _p10, int _p14, struct t_aa0 *bp18) {
	struct t_54a74 *local_1;

	local_1 = C_00666B96(bp18);//get "struct t_aa0:f_930"
	if(local_1) {
		C_006ABD19(local_1->f_548fc, bp18);//sw_vert:update clipping info?
		C_006AC876(&(local_1->f_00038.triangle_clip), bp18);//sw:set clipping box?
		C_006AC876(&(local_1->f_00038.triangle_clip_z), bp18);//sw:set clipping box?
	}
}

//GRAPHIC_1_20:ClearColor
void C_00680765(struct fBGRA *bp08, struct t_aa0 *bp0c) {
	struct t_f0 *local_1;

	local_1 = C_00666BBE(bp0c);
	C_0069C032(&(local_1->f_38), bp08);//light:normalized fBGRA to tBGRA?
	local_1->f_24 = C_00686351(local_1->f_38, bp0c);//dx_graph:BGRA to "system" palette?
}

//GRAPHIC_3_40:PolyAllocMemory
//GRAPHIC_1_40:PolyAllocMemory
int C_006807A8(struct tPolygonInfo *bp08) {
	int local_1;
	
	local_1 = 0;
	if(bp08) {
		if(C_006A3C82(bp08))//[D3D2]GRAPHIC_0_40:PolyAllocMemory
			local_1 = 1;
	}

	return local_1;
}

//GRAPHIC_3_44:PolyLoad
//GRAPHIC_1_44:PolyLoad
int C_006807D7(int bp08, struct tMatrixInfo *bp0c, struct tRenderState *bp10, struct t_g_drv_GroupInfo *bp14, struct tPolygonData *bp18, struct tPolygonInfo *bp1c, struct t_aa0 *bp20) {
	int local_1;
	
	local_1 = 0;
	if(bp1c) {
		if(C_006A3CCB(bp08, bp0c, bp10, bp14, bp18, bp1c, bp20)) {//[D3D2]GRAPHIC_0_44:PolyLoad
			if(bp18)
				local_1 = 1;
			else
				local_1 = 1;
		}
	}

	return local_1;
}

//GRAPHIC_1_48:SetMatrix
void C_0068082D(int bp08, LPD3DMATRIX bp0c, struct tMatrixInfo *bp10, struct t_aa0 *bp14) {
	if(bp10) {
		switch(bp08) {
			case 0://world
				if(bp10->f_14)
					*bp10->f_14 = *bp0c;
				else
					bp10->f_14 = bp0c;
			break;
			case 1://view
				if(bp10->f_18)
					*bp10->f_18 = *bp0c;
				else
					bp10->f_18 = bp0c;
			break;
			case 2://projection
				if(bp10->f_1c)
					*bp10->f_1c = *bp0c;
				else
					bp10->f_1c = bp0c;
			break;
		}//end switch
	}
}

//GRAPHIC_1_4C:ReleaseTexture
void C_006808CD(struct tTextureObj *_p0c) {
}

//GRAPHIC_1_50:CreateTexture
struct tTextureObj *C_006808D2(struct tTextureObj *bp08, struct tTexHeader *bp0c, struct tTextureInfo *bp10) {
	struct {
		void *local_7;
		struct tPalette *local_6;
		struct tTextureInfo *local_5;
		struct tTextureInfo *local_4;
		int local_3;
		int local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_3 = 1;
	lolo.local_1 = C_00676578();
	if(lolo.local_1 && bp10) {
		//=== create a "struct tTextureObj" if necessary ===
		if(bp08 == 0) {
			bp08 = C_00687B53();//dx_graph:allocate "struct tTextureObj"

		
		}
		//===   ===
		if(bp08) {
			bp08->f_84 = bp0c;
			bp08->f_80 = bp10;
			//===========================
			//== check compatibility ? ==
			lolo.local_5 = &(bp0c->f_3c);
			lolo.local_4 = bp10;
			if(
				lolo.local_5->dwUsePalette == lolo.local_4->dwUsePalette &&
				lolo.local_5->dwBitsPerIndex == lolo.local_4->dwBitsPerIndex &&
				lolo.local_5->f_18 == lolo.local_4->f_18 &&
				lolo.local_5->dwBitsPerPixel == lolo.local_4->dwBitsPerPixel &&
				lolo.local_5->dwBytesPerPixel == lolo.local_4->dwBytesPerPixel &&
				lolo.local_5->dwRedMask == lolo.local_4->dwRedMask &&
				lolo.local_5->dwGreenMask == lolo.local_4->dwGreenMask &&
				lolo.local_5->dwBlueMask == lolo.local_4->dwBlueMask &&
				lolo.local_5->dwAlphaMask == lolo.local_4->dwAlphaMask
			) {
				lolo.local_2 = 0;
			} else {
				lolo.local_2 = 1;
			}
			//==                       ==
			//===========================

			//=================================
			//== create palette if necessary ==
			if(bp10->dwUsePalette) {
				//== use_palette on ==
				lolo.local_6 = C_00686FB6(bp10->dwBitsPerPixel, bp0c, bp08);//dx_graph:TextureCreatePalette
				if(lolo.local_6) {
					bp08->f_8c = lolo.local_6;
					lolo.local_3 = 0;
				} else {
					lolo.local_3 = 1;
				}
			} else {
				//== use_palette off ==
				lolo.local_3 = 0;
			}
			//==                             ==
			//=================================

			//=======================
			//== palette related ? ==
			if(lolo.local_3 == 0 && lolo.local_2) {
				lolo.local_7 = mem_calloc(lolo.local_5->dwWidth * lolo.local_5->dwHeight * lolo.local_4->dwBytesPerPixel, 1, __FF7FILE__, 0x326);
				if(lolo.local_7) {
					lolo.local_4->dwPitch = lolo.local_5->dwWidth * lolo.local_4->dwBytesPerPixel;
					C_0068702C(bp0c, lolo.local_4, lolo.local_7);//dx_graph:texture conversion?
					bp0c->f_d8 = lolo.local_7;
				} else {
					lolo.local_3 = 1;
				}
			}
			//==                   ==
			//=======================
			if(lolo.local_3) {
				C_00687AB1(bp08);//dx_graph:registry.clean "struct tTextureObj *"
				bp08 = 0;
			}
		}
	}

	return bp08;
}

//GRAPHIC_1_EC:"render polygons in list struct t_aa0::f_2e8"?
void C_00680AAE(struct t_aa0 *_p0c) {
}

//GRAPHIC_1_5C:get "struct tBlendModeInfo *"?
struct tBlendModeInfo *C_00680AB3(int dwBlendMode/*_p08*/, struct t_aa0 *_p0c) {
	struct tBlendModeInfo *local_1;

	local_1 = &D_0090F4A8;

	return local_1;
}

//GRAPHIC_1_64? [joe:set state flag?]
void C_00680AC5(int bp08, int bp0c, struct t_aa0 *bp10) {
	struct t_dx_rendi_e4 *local_1;

	local_1 = bp10->f_944;
	if(local_1)
		local_1->f_00[bp08] = bp0c;
}

void C_00680B37(struct tRenderState *, struct t_aa0 *);//GRAPHIC_1_68:SetRenderState

//GRAPHIC_1_6C:SetRenderState[b]
void C_00680AEA(struct tRenderState *bp08, struct t_aa0 *bp0c) {
	C_00680B37(bp08, bp0c);//GRAPHIC_1_68:SetRenderState
}

//GRAPHIC_1_70:SetRenderState[c]
void C_00680AFF(struct tRenderState *bp08, struct t_aa0 *bp0c) {
	C_00680B37(bp08, bp0c);//GRAPHIC_1_68:SetRenderState
}

//GRAPHIC_1_74:SetBlendMode
void C_00680B14(int dwBlendMode/*bp08*/, struct t_aa0 *bp0c) {
	struct t_dx_rendi_e4 *local_1;

	local_1 = bp0c->f_944;
	if(local_1)
		local_1->dwBlendMode = dwBlendMode;
}

//GRAPHIC_1_68:SetRenderState
void C_00680B37(struct tRenderState *bp08, struct t_aa0 *bp0c) {
	struct {
		struct tTextureObj *local_9;
		struct tTexHeader *local_8;
		struct tPalette *local_7;

		struct tTextureObj *local_6;
		struct tTexHeader *local_5;
		struct tPalette *local_4;

		int local_3;
		struct t_dx_rendi_e4 *local_2;
		unsigned local_1;
	}lolo;

	if(bp08) {
		lolo.local_1 = bp08->f_0c;
		lolo.local_2 = bp0c->f_944;

		if(lolo.local_1 & ~(BIT(G_DRV_STATE_11)|BIT(G_DRV_STATE_0A)|BIT(G_DRV_STATE_01))) {//0xfffdfbfd//else 00680ECE
			//-- TEXTURE --
			if(lolo.local_1 & BIT(G_DRV_STATE_01)) {//else 00680C39
				lolo.local_6 = bp08->f_14;
				lolo.local_2->f_28 = lolo.local_6;
				if(lolo.local_6 && (bp08->f_08 & BIT(G_DRV_STATE_01))) {//else 00680C39
					lolo.local_5 = lolo.local_6->f_84;
					lolo.local_4 = lolo.local_6->f_8c;
					if(lolo.local_4) {//else 00680C17
						if(lolo.local_4->f_1c) {//else 00680BFC
							if(lolo.local_4->f_20[lolo.local_6->dwCurrentPaletteIndex] & 1)
								lolo.local_3 = 1;
							else
								lolo.local_3 = 0;
						} else {
							if(lolo.local_5->f_08)
								lolo.local_3 = 1;
							else
								lolo.local_3 = 0;
						}
					} else {
						if(lolo.local_5->f_08)
							lolo.local_3 = 1;
						else
							lolo.local_3 = 0;
					}
					lolo.local_2->f_00[G_DRV_STATE_08] = lolo.local_3;
				}
			}
			//-- DITHER --
			if(lolo.local_1 & BIT(G_DRV_STATE_09)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_09))
					lolo.local_3 = 1;
				else
					lolo.local_3 = 0;
				lolo.local_2->f_00[G_DRV_STATE_09] = lolo.local_3;
			}
			//-- --
			//
			//
			//
			//
			//
			//
			//
			//-- PERSPECTIVE --
			if(lolo.local_1 & BIT(G_DRV_STATE_03)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_03))
					lolo.local_3 = 1;
				else
					lolo.local_3 = 0;
				lolo.local_2->f_00[G_DRV_STATE_03] = lolo.local_3;
				//
			}
			//-- NOCULL --
			if(lolo.local_1 & BIT(G_DRV_STATE_0E)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_0E)) {
					lolo.local_2->f_00[G_DRV_STATE_0E] = 1;
					//
				} else if(lolo.local_1 & BIT(G_DRV_STATE_0D)) {
					if(bp08->f_08 & BIT(G_DRV_STATE_0D)) {
						lolo.local_2->f_00[G_DRV_STATE_0D] = 1;
						//
					} else {
						lolo.local_2->f_00[G_DRV_STATE_0D] = 0;
						//
					}
				}
			} else if(lolo.local_1 & BIT(G_DRV_STATE_0D)) {//CULLFACE
				if(bp08->f_08 & BIT(G_DRV_STATE_0D)) {
					lolo.local_2->f_00[G_DRV_STATE_0D] = 1;
					//
				} else {
					lolo.local_2->f_00[G_DRV_STATE_0D] = 0;
					//
				}
			}
			//-- DEPTHTEST --
			if(lolo.local_1 & BIT(G_DRV_STATE_0F)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_0F))
					lolo.local_3 = 1;
				else
					lolo.local_3 = 0;
				lolo.local_2->f_00[G_DRV_STATE_0F] = lolo.local_3;
				//
			}
			//-- DEPTHMASK --
			if(lolo.local_1 & BIT(G_DRV_STATE_10)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_10))
					lolo.local_3 = 1;
				else
					lolo.local_3 = 0;
				lolo.local_2->f_00[G_DRV_STATE_10] = lolo.local_3;
				//
			}
			//-- COLORKEY --
			if(lolo.local_1 & BIT(G_DRV_STATE_08)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_08))
					lolo.local_3 = 1;
				else
					lolo.local_3 = 0;
				lolo.local_2->f_00[G_DRV_STATE_08] = lolo.local_3;
			}
			//-- ALPHABLEND --
			if(lolo.local_1 & BIT(G_DRV_STATE_0A)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_0A))
					lolo.local_3 = 1;
				else
					lolo.local_3 = 0;
				if(lolo.local_3) {
					if(bp0c->f_93c)
						lolo.local_2->dwBlendMode = bp0c->f_940->dwBlendMode;
					else
						lolo.local_2->dwBlendMode = bp08->dwBlendMode;
				} else {
					lolo.local_2->dwBlendMode = BLEND_MODE_4;
				}
				//
			}
			//-- SHADEMODE --
			if(lolo.local_1 & BIT(G_DRV_STATE_11)) {
				if((bp08->f_08 & BIT(G_DRV_STATE_11)) && !bp0c->f_92c) {
					if(bp08->dwD3DShadeMode == D3DSHADE_FLAT) {
						lolo.local_2->dwGouraud = 0;
						//
					} else {
						lolo.local_2->dwGouraud = 1;
						//
					}
				} else {
					lolo.local_2->dwGouraud = 0;
					//
				}
			}
			//-- --
			if(0);
			//-- WRAPU --
			if(lolo.local_1 & BIT(G_DRV_STATE_05)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_05))
					lolo.local_2->f_00[G_DRV_STATE_05] = 1;
				else
					lolo.local_2->f_00[G_DRV_STATE_06] = 0;//6 is error?
				//
			}
			//-- WRAPV --
			if(lolo.local_1 & BIT(G_DRV_STATE_06)) {
				if(bp08->f_08 & BIT(G_DRV_STATE_06))
					lolo.local_2->f_00[G_DRV_STATE_06] = 1;
				else
					lolo.local_2->f_00[G_DRV_STATE_06] = 0;
				//
			}
		} else {
			if(lolo.local_1 & ~(BIT(G_DRV_STATE_11)|BIT(G_DRV_STATE_01))) {//0xfffdfffd
				//-- ALPHABLEND --
				if(lolo.local_1 & BIT(G_DRV_STATE_0A)) {
					if(bp08->f_08 & BIT(G_DRV_STATE_0A))
						lolo.local_3 = 1;
					else
						lolo.local_3 = 0;
					if(lolo.local_3) {
						if(bp0c->f_93c)
							lolo.local_2->dwBlendMode = bp0c->f_940->dwBlendMode;
						else
							lolo.local_2->dwBlendMode = bp08->dwBlendMode;
					} else {
						lolo.local_2->dwBlendMode = BLEND_MODE_4;
					}
					//
				} else {
					lolo.local_2->dwBlendMode = BLEND_MODE_4;
					//
				}
			}
			//-- TEXTURE --
			if(lolo.local_1 & BIT(G_DRV_STATE_01)) {
				lolo.local_9 = bp08->f_14;
				lolo.local_2->f_28 = lolo.local_9;
				if(lolo.local_9 && (bp08->f_08 & BIT(G_DRV_STATE_01))) {
					lolo.local_8 = lolo.local_9->f_84;
					lolo.local_7 = lolo.local_9->f_8c;
					if(lolo.local_7) {
						if(lolo.local_7->f_1c) {
							if(lolo.local_7->f_20[lolo.local_9->dwCurrentPaletteIndex] & 1)
								lolo.local_3 = 1;
							else
								lolo.local_3 = 0;
						} else {
							if(lolo.local_8->f_08)
								lolo.local_3 = 1;
							else
								lolo.local_3 = 0;
						}
					} else {
						if(lolo.local_8->f_08)
							lolo.local_3 = 1;
						else
							lolo.local_3 = 0;
					}
					lolo.local_2->f_00[G_DRV_STATE_08] = lolo.local_3;
				}
			}
			//-- SHADEMODE --
			if(lolo.local_1 & BIT(G_DRV_STATE_11)) {
				if((bp08->f_08 & BIT(G_DRV_STATE_11)) && !bp0c->f_92c) {
					if(bp08->dwD3DShadeMode == D3DSHADE_FLAT) {
						lolo.local_2->dwGouraud = 0;
						//
					} else {
						lolo.local_2->dwGouraud = 1;
						//
					}
				} else {
					lolo.local_2->dwGouraud = 0;
					//
				}
			}
			//-- --
		}
	}
}

void C_0068131D(struct tPolygonInfo *, struct t_aa0 *);//GRAPHIC_1_78:render "struct tPolygonInfo *"?

//GRAPHIC_1_80?
void C_00681075(struct t_dx_sfx_e0 *bp08, struct t_aa0 *bp0c) {
	if(bp08)
		C_0068131D(bp08->f_14, bp0c);//GRAPHIC_1_78:render "struct tPolygonInfo *"?
}

//GRAPHIC_1_84?change_layer
void C_00681093(int dwLayer/*bp08*/, struct t_aa0 *bp0c) {
	bp0c->f_928 = dwLayer;
	switch(dwLayer) {
		case 0:
			bp0c->f_2ec->dwActive = 1;
			bp0c->f_2f0->dwActive = 0;
			C_00660D6E(bp0c->f_2ec, bp0c);//G_DRV_78:render "struct tPolygonInfo *"?
		break;
		case 1:
			bp0c->f_2ec->dwActive = 0;
			bp0c->f_2f0->dwActive = 1;
			C_00660D6E(bp0c->f_2f0, bp0c);//G_DRV_78:render "struct tPolygonInfo *"?
		break;
	}//end switch
}

//GRAPHIC_1_88:BeginScene
int C_00681125(int dwLayer/*bp08*/, struct t_aa0 *bp0c) {
	struct {
		struct t_54a74 *local_2;
		int dwSuccess;//local_1
	}lolo;

	lolo.dwSuccess = 0;
	if(bp0c->f_81c == 0) {
		lolo.local_2 = C_00666B96(bp0c);//get "struct t_aa0:f_930"
		C_00681093(dwLayer, bp0c);//GRAPHIC_1_84?change_layer
		lolo.dwSuccess = 1;
		bp0c->f_81c = 1;
		//-- "sw_lock" --
		if(bp0c->f_a30) {
			if(lolo.local_2->f_00000.f_08) {
				;//
			} else {
				if(g_drv_lockSurface(1)) {
					;//
				} else {
					lolo.dwSuccess = 0;
				}
			}
		}
		//-- --
		C_00666EB1(C_00676578());//reset sw driver pixel count for stats?
		C_006ABDB1(lolo.local_2->f_00034->counter * lolo.local_2->f_00000.f_1c, lolo.local_2->f_00000.f_1c, lolo.local_2->f_548fc);//sw_vert:set z_offset/z_asUnsigned and z_resolution
	}

	return lolo.dwSuccess;
}

//GRAPHIC_1_8C:EndScene
void C_006811E3(struct t_aa0 *bp08) {
	struct t_54a74 *local_1;

	if(bp08->f_81c) {
		//-- "sw_lock" --
		if(bp08->f_a30) {
			local_1 = C_00666B96(bp08);//get "struct t_aa0:f_930"
			if(local_1->f_00000.f_08) {
				;//
			} else {
				g_drv_unlockSurface(1);
			}
		}
		//-- some stats? --
		if(bp08->f_794)
			bp08->f_794->f_f0 = C_00666ED7(C_00676578());//get sw driver pixel count for stats?
		//-- --
		bp08->f_81c = 0;
	}
}

//GRAPHIC_1_54:TextureSetPalette
int C_0068125D(int _p08, int _p0c, int _p10, struct tPalette * _p14, struct tTextureObj * _p18) {
	return 1;
}

//GRAPHIC_1_58:SetPaletteData
int C_00681267(int src_start/*bp08*/, int num/*bp0c*/, tBGRA *pSrc/*bp10*/, int dst_start/*bp14*/, struct tPalette *bp18, struct tTextureObj *_p1c) {
	struct {
		tBGRA *half_color_table;//local_3
		struct t_54a74 *local_2;
		int local_1;
	}lolo;

	lolo.local_1 = 0;
	if(bp18) {
		lolo.local_2 = C_00666B96(C_00676578());//get "struct t_aa0:f_930"
		if(lolo.local_2) {
			lolo.half_color_table = (tBGRA *)lolo.local_2->f_54a64;
			C_006A5FEB(num, src_start, pSrc, dst_start, bp18->f_34);//dx_pal:palette copy(3)
			C_006A604A(num, src_start, src_start, bp18->f_34, lolo.half_color_table, bp18->f_38);//dx_pal:palette copy(4)
			lolo.local_1 = 1;
		}
	}

	return lolo.local_1;
}

//GRAPHIC_3_60:PolyApplyLight
//GRAPHIC_1_60:PolyApplyLight
void C_006812F0(struct tPolygonInfo *bp08, struct t_light_5ac *bp0c) {
	C_0068E92D(bp08, bp0c);//GRAPHIC_0_60:PolyApplyLight
}

//GRAPHIC_1_90?(callback for sort)
void C_00681305(int bp08, int _p0c) {
	void *local_1;
	
	local_1 = (void *)bp08;//possibly "struct t_dx_3d2d_f0 *"
	switch(FKMB(int, local_1, 0x00)) {
		case 0: break;//just for the build
	}
}

//GRAPHIC_1_78?
void C_0068131D(struct tPolygonInfo *bp08, struct t_aa0 *bp0c) {
	struct {
		//
		LPD3DMATRIX local_22;
		struct tTransparentElement *local_21;
		struct t_dx_sfx_84 *pPoly;//local_20
		LPD3DMATRIX local_19;
		void *lpvVertices;//local_18
		LPD3DMATRIX local_17;
		struct tTransparentElement *local_16;
		LPD3DMATRIX local_15;
		struct tTransparentElement *local_14;
		struct t_instance_90 *local_13;
		int dwUse_3D2D;//local_12
		int dwIsTransparent;//local_11
		int dwRenderNow;//local_10
		struct t_g_drv_GroupInfo *local_9;
		int i;//local_8
		struct t_instance_18 *local_7;
		int dwIsSync;//local_6
		struct tRenderState *pRenderState;//local_5
		int dwIsActive;//local_4
		struct tMatrixInfo *local_3;
		struct tIndexedPrimitives *pIndexedPrimitives;//local_2
		//
		//
		//
		int local_1;
	}lolo;

	lolo.local_1 = 0;
	//
	//
	if(bp08 && bp08->dwActive) {
		lolo.local_3 = bp08->f_40;
		lolo.local_7 = &(bp08->f_14);
		//-- is sync? --
		lolo.dwIsActive = 0;
		if(lolo.local_7->dwActive) {//==was allocated with C_0068F860?
			lolo.dwIsActive = 1;
			if(lolo.local_7->f_14->dwFrameCounter == lolo.local_7->dwFrameCounter)
				lolo.dwIsSync = 1;
			else
				lolo.dwIsSync = 0;
		}
		//-- global renderState --
		lolo.pRenderState = 0;
		if(bp08->f_2c)
			lolo.pRenderState = bp08->f_34;
		//-- --
		lolo.local_9 = 0;
		if(bp08->f_30)
			lolo.local_9 = bp08->f_30->pGroupInfo;
		//-- --
		for(lolo.i = 0; lolo.i < bp08->dwGroupCount; lolo.i ++) {
			lolo.dwIsTransparent = 0;
			//-- individual renderState --
			if(bp08->f_38)
				lolo.pRenderState = bp08->f_3c[lolo.i];
			//-- set some other flag --
			if(bp0c->dwUse_3D2D && lolo.pRenderState && lolo.pRenderState->dwUse_3D2D)
				lolo.dwUse_3D2D = 1;
			else
				lolo.dwUse_3D2D = 0;
			//-- check if transparent --
			if(lolo.pRenderState) {
				switch(bp0c->f_928) {//"layer"
					case 0:
						lolo.dwRenderNow = !(lolo.pRenderState->f_08 & (BIT(G_DRV_STATE_0A)|BIT(G_DRV_STATE_04)));
						if(lolo.dwUse_3D2D) {
							;//
						} else {
							lolo.dwIsTransparent = !lolo.dwRenderNow;
						}
						lolo.dwRenderNow = 1;
					break;
					case 1: lolo.dwRenderNow = 1; break;
					case 3: lolo.dwRenderNow = 1; break;
					default:
						lolo.dwRenderNow = 0;
				}//end switch
			} else {
				lolo.dwRenderNow = 1;
			}
			//-- --
			if(lolo.dwRenderNow) {//else 00681C1C
				//-- --
				//-- --
				//
				//
				//
				//
				//
				//
				//-- --
				if(lolo.dwIsTransparent) {
					;//
				} else {
					C_00680B37(lolo.pRenderState, bp0c);//GRAPHIC_1_68:SetRenderState
				}
				//-- --
				//
				//
				//
				//
				//
				//
				//-- --
				if(lolo.dwIsActive) {//else 00681AE0
					//****************************
					//*** lolo.dwIsActive true ***
					//****************************
					if(lolo.dwIsSync && (lolo.local_13 = lolo.local_7->f_10)) {//else 00681ADB
						switch(lolo.local_13->f_04) {
							case 0://[unused]?
								do {
									if(lolo.dwIsTransparent) {//else 0068162D
										if(lolo.local_14 = C_006A2865(bp0c->f_938)) {//dx_rend:"transparent" heap alloc//else 00681628
											lolo.local_14->dwGroupIndex = lolo.i;
											lolo.local_14->f_08 = bp08;
											lolo.local_14->f_0c = lolo.pRenderState;
											if(bp08->f_94)
												lolo.local_14->f_5c = *(bp08->f_9c);
											//-- --
											switch(lolo.local_7->f_08) {
												case 0://2D?
													lolo.local_14->f_10 = 0;
													lolo.local_14->f_54 = 0;
												break;
												case 1://3D?
													lolo.local_14->f_10 = 0;
													lolo.local_14->f_54 = 1;
													lolo.local_14->f_58 = &(lolo.local_13->f_0c);
												break;
												case 2:
													lolo.local_14->f_10 = 1;
													fast_MatrixMultiplicationRotTrans(&(lolo.local_13->f_0c), bp0c->f_2fc, &(lolo.local_14->f_14));
													C_0067BC5B(&(lolo.local_14->f_14));//dx_mat:last column to {0,0,0,1}
													lolo.local_14->f_54 = 0;
												break;
												default:
													lolo.local_14->f_10 = 0;
													lolo.local_14->f_54 = 0;
											}//end switch
										}
//00681628	goto 00681703
									} else {
										switch(lolo.local_7->f_08) {
											case 0: lolo.local_15 = 0; break;//2D?
											case 1: lolo.local_15 = &(lolo.local_13->f_0c); break;//3D?
											case 2:
												fast_MatrixMultiplicationRotTrans(&(lolo.local_13->f_0c), bp0c->f_2fc, &D_0090F4D0);
												lolo.local_15 = &D_0090F4D0;
											break;
											default:
												lolo.local_15 = 0;
										}//end switch
										//-- --
										if(bp08->f_50 && (lolo.pIndexedPrimitives = bp08->f_50[lolo.i])) {//else 00681703
											if(lolo.dwUse_3D2D)
												C_00665793(lolo.local_15, 0, lolo.pIndexedPrimitives, bp08, lolo.pRenderState, lolo.local_9, bp0c);//dx_3d2d:...
											else if(bp08->dwClipped && lolo.local_15)
												C_006B2074(lolo.local_15, lolo.pIndexedPrimitives, bp08, lolo.pRenderState, lolo.local_9, bp0c);//render triangles(2)[sw driver]?
										}//if(bp08->f_50 && ...) ...
									}//if(lolo.dwIsTransparent) ...
									lolo.local_13 = lolo.local_13->pNext;
								} while(lolo.local_13);
							break;
							case 1://render special meshes[combat]?
								do {
									if(lolo.dwIsTransparent) {//else 00681833
										if(lolo.local_16 = C_006A2865(bp0c->f_938)) {//dx_rend:"transparent" heap alloc//else 0068182E
											lolo.local_16->dwGroupIndex = lolo.i;
											lolo.local_16->f_08 = bp08;
											lolo.local_16->f_0c = lolo.pRenderState;
											if(bp08->f_94)
												lolo.local_16->f_5c = *(bp08->f_9c);
											//-- --
											switch(lolo.local_7->f_08) {
												case 0://2D?
													lolo.local_16->f_10 = 0;
													lolo.local_16->f_54 = 0;
												break;
												case 1://3D?
													lolo.local_16->f_10 = 0;
													lolo.local_16->f_54 = 1;
													lolo.local_16->f_58 = &(lolo.local_13->f_0c);
												break;
												case 2:
													lolo.local_16->f_10 = 1;
													fast_MatrixMultiplicationRotTrans(&(lolo.local_13->f_0c), bp0c->f_2fc, &(lolo.local_16->f_14));
													C_0067BC5B(&(lolo.local_16->f_14));//dx_mat:last column to {0,0,0,1}
													lolo.local_16->f_54 = 0;
												break;
												default:
													lolo.local_16->f_10 = 0;
													lolo.local_16->f_54 = 0;
											}//end switch
										}
//0068182E	goto 00681980
									} else {
										switch(lolo.local_7->f_08) {
											case 0: lolo.local_17 = 0; break;//2D?
											case 1: lolo.local_17 = &(lolo.local_13->f_0c); break;//3D?
											case 2:
												fast_MatrixMultiplicationRotTrans(&(lolo.local_13->f_0c), bp0c->f_2fc, &D_0090F4D0);
												lolo.local_17 = &D_0090F4D0;
											break;
											default:
												lolo.local_17 = 0;
										}//end switch
										//-- --
										if(bp08->f_50 && (lolo.pIndexedPrimitives = bp08->f_50[lolo.i])) {//else 00681980
											if(lolo.local_13->f_4c.f_00[6] || lolo.local_13->f_4c.f_00[7]) {//else 00681910
												C_0068D2B8(lolo.i, bp08, &(lolo.local_13->f_4c));//vertex buffer:complex blend?
												C_006B2464(lolo.local_17, lolo.pIndexedPrimitives, bp08, lolo.pRenderState, lolo.local_9, &(lolo.local_13->f_4c), bp0c);//render triangles(4)[sw driver]?
											} else if(lolo.dwUse_3D2D) {//else 0068193A
												C_00665793(lolo.local_17, 0, lolo.pIndexedPrimitives, bp08, lolo.pRenderState, lolo.local_9, bp0c);//dx_3d2d:...
											} else {
												C_0068D2B8(lolo.i, bp08, &(lolo.local_13->f_4c));//vertex buffer:complex blend?
												if(bp08->dwClipped && lolo.local_17)//else 00681980
													C_006B2074(lolo.local_17, lolo.pIndexedPrimitives, bp08, lolo.pRenderState, lolo.local_9, bp0c);//render triangles(2)[sw driver]?
											}
										}//if(bp08->f_50 && ...) ...
									}//if(lolo.dwIsTransparent) ...
									lolo.local_13 = lolo.local_13->pNext;
								} while(lolo.local_13);
							break;
							case 2://render special triangles/quads(dx_sfx)?
								if(bp08->f_50 && (lolo.pIndexedPrimitives = bp08->f_50[lolo.i])) {//else 00681ADB
									lolo.lpvVertices = lolo.pIndexedPrimitives->lpvVertices;
									//-- --
									//
									//
									//
									//
									//-- --
									do {
										switch(lolo.local_7->f_08) {
											case 0: lolo.local_19 = 0; break;//2D?
											case 1: lolo.local_19 = &(lolo.local_13->f_0c); break;//3D?
											case 2:
												fast_MatrixMultiplicationRotTrans(&(lolo.local_13->f_0c), bp0c->f_2fc, &D_0090F4D0);
												lolo.local_19 = &D_0090F4D0;
											break;
											default:
												lolo.local_19 = 0;
										}//end switch
										//-- --
										//
										//
										//
										//
										//-- --
										lolo.pPoly = lolo.local_13->f_08;
										if(lolo.pPoly->dwPolygonType == DX_SFX_TYPE_11)
											lolo.lpvVertices = lolo.pPoly->f_7c;
										else
											C_00671742(lolo.dwUse_3D2D, lolo.pRenderState, lolo.pPoly);//dx_sfx:convert to vertices?
										if(lolo.dwUse_3D2D) {
											C_00665D9A(lolo.local_19, lolo.lpvVertices, lolo.pIndexedPrimitives, lolo.pRenderState, lolo.pPoly, bp0c);//dx_3d2d:...
										} else if(bp08->dwClipped) {
											if(lolo.local_19)
												C_006B2074(lolo.local_19, lolo.pIndexedPrimitives, bp08, lolo.pRenderState, 0, bp0c);//render triangles(2)[sw driver]?
											else
												C_006B21F9(lolo.pIndexedPrimitives, bp08, lolo.pRenderState, lolo.local_9, bp0c);//render triangles(3)[sw driver]?
										}
										lolo.local_13 = lolo.local_13->pNext;
									} while(lolo.local_13);
								}//if(bp08->f_50 && ...) ...
							break;
						}//end switch
					}//if(lolo.dwIsSync && ...) ...
//00681ADB	goto 00681C1C
				} else {
					//*****************************
					//*** lolo.dwIsActive false ***
					//*****************************
					if(lolo.dwIsTransparent) {//else 00681B9C
						if(lolo.local_21 = C_006A2865(bp0c->f_938)) {//dx_rend:"transparent" heap alloc//else 00681B97
							lolo.local_21->dwGroupIndex = lolo.i;
							lolo.local_21->f_08 = bp08;
							lolo.local_21->f_0c = lolo.pRenderState;
							if(bp08->f_94)
								lolo.local_21->f_5c = *(bp08->f_9c);
							//-- --
							lolo.local_22 = C_0067C9BE(0/*world?*/, lolo.local_3);//dx_mat:get "global" matrix
							if(lolo.local_22) {
								lolo.local_21->f_10 = 1;
								lolo.local_21->f_14 = *lolo.local_22;
								lolo.local_21->f_54 = 0;
							} else {
								lolo.local_21->f_10 = 0;
								lolo.local_21->f_54 = 0;
							}
						}
//00681B97	goto 00681C1C
					} else {
						if(bp08->f_50 && (lolo.pIndexedPrimitives = bp08->f_50[lolo.i])) {//else 00681C1C
							if(lolo.dwUse_3D2D)
								C_00665793(lolo.local_3->f_14, 0, lolo.pIndexedPrimitives, bp08, lolo.pRenderState, lolo.local_9, bp0c);//dx_3d2d:...
							else if(bp08->dwClipped && lolo.local_3->f_14)
								C_006B2074(lolo.local_3->f_14, lolo.pIndexedPrimitives, bp08, lolo.pRenderState, lolo.local_9, bp0c);//render triangles(2)[sw driver]?
						}//if(bp08->f_50 && ...) ...
					}//if(lolo.dwIsTransparent) ...
				}//if(lolo.dwIsActive) ...
			}//if(lolo.dwRenderNow) ...
//00681C1C
			if(lolo.pRenderState)
				lolo.pRenderState ++;
			if(lolo.local_9)
				lolo.local_9 ++;
		}//end for
	}
}

//GRAPHIC_1_7C:RenderTransparent
void C_00681C45(struct tTransparentElement *bp08, struct t_aa0 *bp0c) {
	struct {
		struct t_g_drv_GroupInfo *local_5;
		struct tIndexedPrimitives *pIndexedPrimitives;//local_4
		struct tRenderState *local_3;
		LPD3DMATRIX local_2;
		struct tPolygonInfo *local_1;
	}lolo;

	//
	lolo.local_1 = bp08->f_08;
	lolo.local_3 = bp08->f_0c;
	if(lolo.local_1->f_50 && (lolo.pIndexedPrimitives = lolo.local_1->f_50[bp08->dwGroupIndex])) {
		if(lolo.local_1->f_30->pGroupInfo)
			lolo.local_5 = &(lolo.local_1->f_30->pGroupInfo[bp08->dwGroupIndex]);
		else
			lolo.local_5 = 0;
		C_00680B37(lolo.local_3, bp0c);//GRAPHIC_1_68:SetRenderState
		if(bp08->f_10)
			lolo.local_2 = &(bp08->f_14);
		if(bp08->f_54)
			lolo.local_2 = bp08->f_58;
		//-- --
		if(lolo.local_1->dwClipped)
			C_006B2074(lolo.local_2, lolo.pIndexedPrimitives, lolo.local_1, lolo.local_3, lolo.local_5, bp0c);//render triangles(2)[sw driver]?
	}
}

//GRAPHIC_1_10:Flip
void C_00681D13(struct t_aa0 *bp08) {
	struct {
		struct t_drv_14 *local_11;
		unsigned char *pDst;//local_10
		unsigned char *pSrc;//local_9
		int i;//local_8
		struct tTextureInfo *local_7;
		int blt_height;//local_6
		int blt_y;//local_5
		int blt_width;//local_4
		int blt_x;//local_3
		void *local_2;
		struct t_54a74 *local_1;
	}lolo;

	lolo.local_1 = C_00666B96(bp08);//get "struct t_aa0:f_930"
	if(lolo.local_1 && lolo.local_1->f_00000.f_08) {//else 00681F5D
		//-- debug/test feature? --
		if(0) {//else 00681D78
			lolo.local_2 = lolo.local_1->f_00028;
			C_0067F9A3(
				100, 100,
				0, 0, lolo.local_1->f_00024, lolo.local_2,//src
				100, 100, lolo.local_1->f_00024, lolo.local_2//dst
			);//blit_1x
		}
		//-- --
		if(g_drv_lockSurface(1)) {//else 00681F5D
			lolo.local_7 = &(bp08->f_79c);
			lolo.pDst = (unsigned char *)lolo.local_7->pPixels;
			lolo.pSrc = (unsigned char *)lolo.local_1->f_00028;
			if(bp08->f_864) {//else 00681EB2
				//-- unused feature --
				for(lolo.i = 0; lolo.i < 2; lolo.i ++) {
					lolo.local_11 = &(bp08->f_868[lolo.i]);
					if(lolo.local_11->f_00) {//else 00681EA8
						lolo.blt_x = lolo.local_11->f_04;
						lolo.blt_y = lolo.local_11->f_08;
						lolo.blt_width = lolo.local_11->f_0c;
						lolo.blt_height = lolo.local_11->f_10;
						C_00666E66(lolo.i, lolo.blt_x, lolo.blt_y, lolo.blt_width, lolo.blt_height, bp08);//set some blit info[unused feature]
						C_0069BEFB(
							lolo.blt_width * lolo.local_7->dwBytesPerPixel,
							lolo.blt_height,
							lolo.local_1->f_00024 - lolo.blt_width * lolo.local_1->f_00000.f_0c,
							lolo.local_7->dwPitch - lolo.blt_width * lolo.local_7->dwBytesPerPixel,
							lolo.blt_x * lolo.local_1->f_00000.f_0c + lolo.blt_y * lolo.local_1->f_00024 + lolo.pSrc,
							lolo.blt_x * lolo.local_7->dwBytesPerPixel + lolo.blt_y * lolo.local_7->dwPitch + lolo.pDst
						);//some bitblt(2)?
					}
				}//end for
			} else {
				//-- blit --
				lolo.blt_x = bp08->dwView_x0;
				lolo.blt_y = bp08->dwView_y0;
				lolo.blt_width = bp08->dwView_width;
				lolo.blt_height = bp08->dwView_height;
#ifdef TRY_32BPP
				lolo.local_7->dwBytesPerPixel = 2;
#endif
#if 1	//original
				C_0069BEFB(
					lolo.blt_width * lolo.local_7->dwBytesPerPixel,
					lolo.blt_height,
					lolo.local_1->f_00024 - lolo.blt_width * lolo.local_1->f_00000.f_0c,
					lolo.local_7->dwPitch - lolo.blt_width * lolo.local_7->dwBytesPerPixel,
					lolo.blt_x * lolo.local_1->f_00000.f_0c + lolo.blt_y * lolo.local_1->f_00024 + lolo.pSrc,
					lolo.blt_x * lolo.local_7->dwBytesPerPixel + lolo.blt_y * lolo.local_7->dwPitch + lolo.pDst
				);//some bitblt(2)?
#else	//by joe: to "view" the depth buffer
				//dest buffer RGB_565:[rrrrr gggggg bbbbb]
				unsigned short *pDst = (unsigned short *)lolo.pDst;
				unsigned *pSrc = (unsigned *)lolo.local_1->f_00034->buffer;
				int src_incr = lolo.local_1->f_00034->pitch / lolo.local_1->f_00034->byte_per_pixel;
				float z_offset = (float)lolo.local_1->f_00034->counter * lolo.local_1->f_00000.f_1c;
				for(int i = 0; i < lolo.blt_height; i ++) {
					for(int j = 0; j < lolo.blt_width; j ++) {
						float depth = ((float)pSrc[j] - z_offset + 1) / (float)lolo.local_1->f_00000.f_1c;
						if(depth < 0 || depth > 1.0) {
							//0xf81f is transparent on the primary buffer?
							//use another color
							*pDst = 0x1f | (0 << 5) | (0x1e << 11);
							pDst ++;
							continue;
						}
						//-- --
						if(0) {
							unsigned alpha = (unsigned)((1.0f - depth) * (float)0x3f);
							*pDst = (alpha/2) | (alpha << 5) | ((alpha/2) << 11);
						} else {
							unsigned short col = (unsigned short)(depth * 65535.0);
							if(col == 0xf81f)
								col = 0;
							*pDst = col;
						}
						pDst ++;
					}
					pSrc += src_incr;
				}
#endif
			}
			g_drv_unlockSurface(1);
		}
	}
	if(0);
	C_00677067(bp08);//GRAPHIC_0_10:Flip
}

//sw:get rendering buffer?
//[for by movie.c]
int C_00681F6D(struct tSW_BufferInfo *bp08, struct t_aa0 *bp0c) {
	struct {
		int local_2;
		struct t_54a74 *local_1;
	}lolo;

	lolo.local_2 = 0;
	lolo.local_1 = bp0c->f_930;
	if(lolo.local_1) {
		bp08->dwPitch = lolo.local_1->f_00024;
		bp08->pBuffer = lolo.local_1->f_00028;
		lolo.local_2 = 1;
	}

	return lolo.local_2;
}

//sw:some init?
void C_00681FB1(void *bp08, struct t_aa0 *bp0c) {
	unsigned local_1;

	C_006600F2(sizeof(struct t_SW_TriangleStack) + 0x1000, bp08);//mem:ZeroMem
	local_1 = (unsigned)bp08;
	local_1 = ALIGN_buggy(local_1, 0x1000);
	bp0c->f_a44 = (struct t_SW_TriangleStack *)local_1;
}
