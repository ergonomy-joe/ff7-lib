/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" -- initialize/setup/setup2 functions

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
extern void C_006BBE3D(int, int, struct t_SW_TriangleEdge *, struct t_SW_Triangle *, struct t_SW_Data *);//compute one edge
extern void C_006BC20E(struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Gradient *);//start gradient
extern float C_006BC29C(float, float, struct t_SW_Gradient *);//compute x gradient
extern float C_006BC2BB(float, float, struct t_SW_Gradient *);//compute y gradient
extern void C_006BC2E0(int, int *, struct t_SW_2DTriangle *);//compute some gradient?
extern void C_006BBF26(float, float, struct t_SW_Gradient *, struct t_SW_2DTriangle *);//[TRIANGLE_Z]
extern void C_006BBF8D(float, float, struct t_SW_Gradient *, struct t_SW_2DTriangle *);//[TRIANGLE_R]
extern void C_006BBFF1(float, float, struct t_SW_Gradient *, struct t_SW_2DTriangle *);//[TRIANGLE_G]
extern void C_006BC055(float, float, struct t_SW_Gradient *, struct t_SW_2DTriangle *);//[TRIANGLE_B]
extern void C_006BC0B9(float, float, struct t_SW_Gradient *, struct t_SW_2DTriangle *);//[TRIANGLE_U]
extern void C_006BC117(float, float, struct t_SW_Gradient *, struct t_SW_2DTriangle *);//[TRIANGLE_V]
////////////////////////////////////////
//sw:construct triangle's edges?
void C_006AD110(int top_index/*bp08*/, int bottom_index/*bp0c*/, struct t_SW_Triangle *bp10, struct t_SW_Data *bp14) {
	struct {
		int right_edge;//local_6
		int left_edge;//local_5
		struct t_SW_Vertex *pVBottom;//local_4
		struct t_SW_Vertex *pVTop;//local_3
		struct t_SW_Vertex *pVMiddle;//local_2
		int middle_index;//local_1
	}lolo;

	lolo.pVTop = bp10->screen_coordinates[top_index];
	lolo.pVBottom = bp10->screen_coordinates[bottom_index];
	lolo.middle_index = bp14->middle_vertex_table[bottom_index * 4 + top_index];
	lolo.pVMiddle = bp10->screen_coordinates[lolo.middle_index];
	if(lolo.pVTop->pixel_y.integer != lolo.pVMiddle->pixel_y.integer) {//else 006AD37D
		if(lolo.pVBottom->pixel_y.integer == lolo.pVMiddle->pixel_y.integer) {//else 006AD205
			//-----------------
			//-- FLAT BOTTOM --
			//-----------------
			lolo.left_edge = bp14->left_edge_vertex_table[top_index];
			lolo.right_edge = bp14->right_edge_vertex_table[top_index];
			bp10->total_left_edges = 1;
			bp10->left_edges[0].top_index = top_index;
			bp10->left_edges[0].bottom_index = lolo.left_edge;
			C_006BBE3D(top_index, lolo.left_edge, &(bp10->left_edges[0]), bp10, bp14);//compute one edge
			bp10->total_right_edges = 1;
			bp10->right_edges[0].top_index = top_index;
			bp10->right_edges[0].bottom_index = lolo.right_edge;
			C_006BBE3D(top_index, lolo.right_edge, &(bp10->right_edges[0]), bp10, bp14);//compute one edge
			//goto 006AD378
		} else {
			//------------------
			//-- general case --
			//------------------
			lolo.left_edge = bp14->left_edge_vertex_table[top_index];
			if(lolo.middle_index == lolo.left_edge) {//else 006AD2C9
				bp10->total_left_edges = 2;
				bp10->left_edges[0].top_index = top_index;
				bp10->left_edges[0].bottom_index = lolo.middle_index;
				bp10->left_edges[1].top_index = lolo.middle_index;
				bp10->left_edges[1].bottom_index = bottom_index;
				C_006BBE3D(top_index, lolo.middle_index, &(bp10->left_edges[0]), bp10, bp14);//compute one edge
				C_006BBE3D(lolo.middle_index, bottom_index, &(bp10->left_edges[1]), bp10, bp14);//compute one edge
				bp10->total_right_edges = 1;
				bp10->right_edges[0].top_index = top_index;
				bp10->right_edges[0].bottom_index = bottom_index;
				C_006BBE3D(top_index, bottom_index, &(bp10->right_edges[0]), bp10, bp14);//compute one edge
				//goto 006AD378
			} else {
				bp10->total_left_edges = 1;
				bp10->left_edges[0].top_index = top_index;
				bp10->left_edges[0].bottom_index = bottom_index;
				C_006BBE3D(top_index, bottom_index, &(bp10->left_edges[0]), bp10, bp14);//compute one edge
				bp10->total_right_edges = 2;
				bp10->right_edges[0].top_index = top_index;
				bp10->right_edges[0].bottom_index = lolo.middle_index;
				bp10->right_edges[1].top_index = lolo.middle_index;
				bp10->right_edges[1].bottom_index = bottom_index;
				C_006BBE3D(top_index, lolo.middle_index, &(bp10->right_edges[0]), bp10, bp14);//compute one edge
				C_006BBE3D(lolo.middle_index, bottom_index, &(bp10->right_edges[1]), bp10, bp14);//compute one edge
			}
		}
//006AD378	goto 006AD4A0
	} else {
		if(lolo.pVTop->pixel_x.integer == lolo.pVMiddle->pixel_x.integer) {
			//top and middle are the same
			bp10->total_left_edges = 0;
			bp10->total_right_edges = 0;
			//goto 006AD4A0
		} else {
			//--------------
			//-- FLAT TOP --
			//--------------
			if(lolo.pVTop->pixel_x.integer < lolo.pVMiddle->pixel_x.integer) {//else 006AD42A
				bp10->total_left_edges = 1;
				bp10->left_edges[0].top_index = top_index;
				bp10->left_edges[0].bottom_index = bottom_index;
				C_006BBE3D(top_index, bottom_index, &(bp10->left_edges[0]), bp10, bp14);//compute one edge
				bp10->total_right_edges = 1;
				bp10->right_edges[0].top_index = lolo.middle_index;
				bp10->right_edges[0].bottom_index = bottom_index;
				C_006BBE3D(lolo.middle_index, bottom_index, &(bp10->right_edges[0]), bp10, bp14);//compute one edge
				//goto 006AD4A0
			} else {
				bp10->total_left_edges = 1;
				bp10->left_edges[0].top_index = lolo.middle_index;
				bp10->left_edges[0].bottom_index = bottom_index;
				C_006BBE3D(lolo.middle_index, bottom_index, &(bp10->left_edges[0]), bp10, bp14);//compute one edge
				bp10->total_right_edges = 1;
				bp10->right_edges[0].top_index = top_index;
				bp10->right_edges[0].bottom_index = bottom_index;
				C_006BBE3D(top_index, bottom_index, &(bp10->right_edges[0]), bp10, bp14);//compute one edge
			}
		}
	}
}

//attach color-buffer?
void C_006AD4A4(struct t_SW_2DTriangle *bp08, struct t_aa0 *bp0c) {
	struct t_54a74 *local_1;
	
	local_1 = C_00666B96(bp0c);//get "struct t_aa0:f_930"
	if(local_1) {//else 006AD521
		if(local_1->f_00000.f_10) {
			bp08->pitch = local_1->f_00024;
			bp08->screen_start = local_1->f_00028;
		} else if(local_1->f_00000.f_08) {
			bp08->pitch = local_1->f_00024;
			bp08->screen_start = local_1->f_00028;
		} else {
			bp08->pitch = bp0c->f_79c.dwPitch;
			bp08->screen_start = bp0c->f_79c.pPixels;
		}
	}
	bp08->red_table = bp0c->f_a34;
	bp08->green_table = bp0c->f_a38;
	bp08->blue_table = bp0c->f_a3c;

	bp08->divide_by_three = local_1->f_00038.divide_by_three;
	bp08->dx_table_address_start = local_1->f_00038.dx_table;
	bp08->pixel_to_rgb_table = local_1->f_00038.pixel_to_rgb_table;
	bp08->alpha_table = local_1->f_00038.alpha_table;
}

//attach z-buffer
void C_006AD5A1(struct t_ZBuffer *bp08, struct t_SW_2DTriangle *bp0c) {
	bp0c->z_pitch = bp08->pitch;
	bp0c->z_start = bp08->buffer;
}

//alpha "hack"?
void C_006AD5BE(struct t_SW_2DTriangle *bp08) {
	struct {
		struct t_aa0 *local_2;
		unsigned char *local_1;
	}lolo;

	//-- unused ? --
	lolo.local_1 = bp08->alpha_table + bp08->rgba_color.c.a * 0x100;
	bp08->rgba_color.c.r = lolo.local_1[bp08->rgba_color.c.r];
	bp08->rgba_color.c.g = lolo.local_1[bp08->rgba_color.c.g];
	bp08->rgba_color.c.b = lolo.local_1[bp08->rgba_color.c.b];
	bp08->color = bp08->red_table[bp08->rgba_color.c.r] | bp08->green_table[bp08->rgba_color.c.g] | bp08->blue_table[bp08->rgba_color.c.b];
	lolo.local_2 = C_00676578();
	bp08->color ^= lolo.local_2->f_79c.dwAlphaMask;
	//-- --
	//hack:uses [u] as alpha channel?
	bp08->u.integer = 0xff - bp08->rgba_color.c.a;
}

//initialize_function[5]
void C_006AD6B4(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Triangle *bp10) {
	bp0c->color = C_00686351(bp10->screen_coordinates[0]->color, C_00676578());//dx_graph:BGRA to "system" palette?
}

//initialize_function[0]
void C_006AD6D6(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Triangle *bp10) {
	struct {
		struct t_SW_Vertex *pVertex1;//local_5
		float fDelta_2;//local_4
		struct t_SW_Vertex *pVertex0;//local_3
		struct t_SW_Vertex *pVertex2;//local_2
		float fDelta_1;//local_1
		//
	}lolo;

	lolo.pVertex0 = bp10->screen_coordinates[0];
	lolo.pVertex1 = bp10->screen_coordinates[1];
	lolo.pVertex2 = bp10->screen_coordinates[2];
	C_006BC20E(lolo.pVertex0, lolo.pVertex1, lolo.pVertex2, bp08);//start gradient
	//-- --
	bp0c->color = C_00686351(lolo.pVertex0->color, C_00676578());//dx_graph:BGRA to "system" palette?
	//[z]
	lolo.fDelta_1 = lolo.pVertex1->z - lolo.pVertex0->z;
	lolo.fDelta_2 = lolo.pVertex2->z - lolo.pVertex0->z;
	bp08->dz_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->dz_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	C_006BBC24(bp08->dz_dx, &(bp0c->dz));//float to fixed_32_32[optimized]?
	//-- --
	//
	//
}

//initialize_function[]
void C_006AD795(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Triangle *bp10) {
	struct {
		struct t_SW_Vertex *pVertex1;//local_5
		float fDelta_2;//local_4
		struct t_SW_Vertex *pVertex0;//local_3
		struct t_SW_Vertex *pVertex2;//local_2
		float fDelta_1;//local_1
		//
	}lolo;

	lolo.pVertex0 = bp10->screen_coordinates[0];
	lolo.pVertex1 = bp10->screen_coordinates[1];
	lolo.pVertex2 = bp10->screen_coordinates[2];
	C_006BC20E(lolo.pVertex0, lolo.pVertex1, lolo.pVertex2, bp08);//start gradient
	//-- --
	bp0c->color = C_00686351(lolo.pVertex0->color, C_00676578());//dx_graph:BGRA to "system" palette?
	//[z]
	lolo.fDelta_1 = lolo.pVertex1->z - lolo.pVertex0->z;
	lolo.fDelta_2 = lolo.pVertex2->z - lolo.pVertex0->z;
	bp08->dz_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->dz_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	C_006BBC24(bp08->dz_dx, &(bp0c->dz));//float to fixed_32_32[optimized]?
	//-- --
	bp0c->rgba_color.bgra = lolo.pVertex0->color.bgra;
	C_006AD5BE(bp0c);//alpha "hack"?
}

//initialize_function[7]
void C_006AD86F(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Triangle *bp10) {
	struct {
		struct t_SW_Vertex *pVertex1;//local_4
		//
		struct t_SW_Vertex *pVertex0;//local_3
		struct t_SW_Vertex *pVertex2;//local_2
		//
		tBGRA local_1;
	}lolo;

	lolo.pVertex0 = bp10->screen_coordinates[0];
	lolo.pVertex1 = bp10->screen_coordinates[1];
	lolo.pVertex2 = bp10->screen_coordinates[2];
	//
	//-- --
	lolo.local_1.c.r = bp0c->divide_by_three[lolo.pVertex0->color.c.r + lolo.pVertex1->color.c.r + lolo.pVertex2->color.c.r];
	lolo.local_1.c.g = bp0c->divide_by_three[lolo.pVertex0->color.c.g + lolo.pVertex1->color.c.g + lolo.pVertex2->color.c.g];
	lolo.local_1.c.b = bp0c->divide_by_three[lolo.pVertex0->color.c.b + lolo.pVertex1->color.c.b + lolo.pVertex2->color.c.b];
	lolo.local_1.c.a = 0xff;
	bp0c->color = C_00686351(lolo.local_1, C_00676578());//dx_graph:BGRA to "system" palette?
	//[z]
	//
	//
	//
	//
	//
	//-- --
}

//initialize_function[2]
void C_006AD930(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Triangle *bp10) {
	struct {
		struct t_SW_Vertex *pVertex1;//local_6
		float fDelta_2;//local_5
		struct t_SW_Vertex *pVertex0;//local_4
		struct t_SW_Vertex *pVertex2;//local_3
		float fDelta_1;//local_2
		tBGRA local_1;
	}lolo;

	lolo.pVertex0 = bp10->screen_coordinates[0];
	lolo.pVertex1 = bp10->screen_coordinates[1];
	lolo.pVertex2 = bp10->screen_coordinates[2];
	C_006BC20E(lolo.pVertex0, lolo.pVertex1, lolo.pVertex2, bp08);//start gradient
	//-- --
	lolo.local_1.c.r = bp0c->divide_by_three[lolo.pVertex0->color.c.r + lolo.pVertex1->color.c.r + lolo.pVertex2->color.c.r];
	lolo.local_1.c.g = bp0c->divide_by_three[lolo.pVertex0->color.c.g + lolo.pVertex1->color.c.g + lolo.pVertex2->color.c.g];
	lolo.local_1.c.b = bp0c->divide_by_three[lolo.pVertex0->color.c.b + lolo.pVertex1->color.c.b + lolo.pVertex2->color.c.b];
	lolo.local_1.c.a = 0xff;
	bp0c->color = C_00686351(lolo.local_1, C_00676578());//dx_graph:BGRA to "system" palette?
	//[z]
	lolo.fDelta_1 = lolo.pVertex1->z - lolo.pVertex0->z;
	lolo.fDelta_2 = lolo.pVertex2->z - lolo.pVertex0->z;
	bp08->dz_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->dz_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	C_006BBC24(bp08->dz_dx, &(bp0c->dz));//float to fixed_32_32[optimized]?
	//-- --
}

//initialize_function[9]
void C_006ADA71(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Triangle *bp10) {
	struct {
		struct t_SW_Vertex *pVertex1;//local_5
		float fDelta_2;//local_4
		struct t_SW_Vertex *pVertex0;//local_3
		struct t_SW_Vertex *pVertex2;//local_2
		float fDelta_1;//local_1
		//
	}lolo;

	lolo.pVertex0 = bp10->screen_coordinates[0];
	lolo.pVertex1 = bp10->screen_coordinates[1];
	lolo.pVertex2 = bp10->screen_coordinates[2];
	C_006BC20E(lolo.pVertex0, lolo.pVertex1, lolo.pVertex2, bp08);//start gradient
	//[z]
	//
	//
	//
	//
	//
	//[u,v]
	lolo.fDelta_1 = lolo.pVertex1->u - lolo.pVertex0->u;
	lolo.fDelta_2 = lolo.pVertex2->u - lolo.pVertex0->u;
	bp08->du_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->du_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	lolo.fDelta_1 = lolo.pVertex1->v - lolo.pVertex0->v;
	lolo.fDelta_2 = lolo.pVertex2->v - lolo.pVertex0->v;
	bp08->dv_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->dv_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	C_006BBC24(bp08->du_dx, &(bp0c->du_dx));//float to fixed_32_32[optimized]?
	C_006BBC24(bp08->dv_dx, &(bp0c->dv_dx));//float to fixed_32_32[optimized]?
	//-- --
	//
	bp0c->rgba_color.bgra = bp10->color_key_16;
}

//initialize_function[4]
void C_006ADB92(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Triangle *bp10) {
	struct {
		struct t_SW_Vertex *pVertex1;//local_5
		float fDelta_2;//local_4
		struct t_SW_Vertex *pVertex0;//local_3
		struct t_SW_Vertex *pVertex2;//local_2
		float fDelta_1;//local_1
		//
	}lolo;

	lolo.pVertex0 = bp10->screen_coordinates[0];
	lolo.pVertex1 = bp10->screen_coordinates[1];
	lolo.pVertex2 = bp10->screen_coordinates[2];
	C_006BC20E(lolo.pVertex0, lolo.pVertex1, lolo.pVertex2, bp08);//start gradient
	//[z]
	lolo.fDelta_1 = lolo.pVertex1->z - lolo.pVertex0->z;
	lolo.fDelta_2 = lolo.pVertex2->z - lolo.pVertex0->z;
	bp08->dz_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->dz_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	C_006BBC24(bp08->dz_dx, &(bp0c->dz));//float to fixed_32_32[optimized]?
	//[u,v]
	lolo.fDelta_1 = lolo.pVertex1->u - lolo.pVertex0->u;
	lolo.fDelta_2 = lolo.pVertex2->u - lolo.pVertex0->u;
	bp08->du_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->du_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	lolo.fDelta_1 = lolo.pVertex1->v - lolo.pVertex0->v;
	lolo.fDelta_2 = lolo.pVertex2->v - lolo.pVertex0->v;
	bp08->dv_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->dv_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	C_006BBC24(bp08->du_dx, &(bp0c->du_dx));//float to fixed_32_32[optimized]?
	C_006BBC24(bp08->dv_dx, &(bp0c->dv_dx));//float to fixed_32_32[optimized]?
	//-- --
	//
	bp0c->rgba_color.bgra = bp10->color_key_16;
}

//[unused]initialize_function
void __006ADD1B(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Triangle *bp10) {
	struct {
		struct t_SW_Vertex *pVertex1;//local_5
		float fDelta_2;//local_4
		struct t_SW_Vertex *pVertex0;//local_3
		struct t_SW_Vertex *pVertex2;//local_2
		float fDelta_1;//local_1
		//
	}lolo;

	lolo.pVertex0 = bp10->screen_coordinates[0];
	lolo.pVertex1 = bp10->screen_coordinates[1];
	lolo.pVertex2 = bp10->screen_coordinates[2];
	C_006BC20E(lolo.pVertex0, lolo.pVertex1, lolo.pVertex2, bp08);//start gradient
	//[z]
	lolo.fDelta_1 = lolo.pVertex1->z - lolo.pVertex0->z;
	lolo.fDelta_2 = lolo.pVertex2->z - lolo.pVertex0->z;
	bp08->dz_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->dz_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	C_006BBC24(bp08->dz_dx, &(bp0c->dz));//float to fixed_32_32[optimized]?
	//[u,v]
	lolo.fDelta_1 = lolo.pVertex1->u - lolo.pVertex0->u;
	lolo.fDelta_2 = lolo.pVertex2->u - lolo.pVertex0->u;
	bp08->du_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->du_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	lolo.fDelta_1 = lolo.pVertex1->v - lolo.pVertex0->v;
	lolo.fDelta_2 = lolo.pVertex2->v - lolo.pVertex0->v;
	bp08->dv_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->dv_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	C_006BBC24(bp08->du_dx, &(bp0c->du_dx));//float to fixed_32_32[optimized]?
	C_006BBC24(bp08->dv_dx, &(bp0c->dv_dx));//float to fixed_32_32[optimized]?
	//-- --
	C_006BC2E0(bp10->maximum_scan_width, bp0c->dx_table_address_start, bp0c);//compute some gradient?
	bp0c->rgba_color.bgra = bp10->color_key_16;
}

//initialize_function[6/8]
void C_006ADEC4(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Triangle *bp10) {
	struct {
		struct t_SW_Vertex *pVertex1;//local_5
		float fDelta_2;//local_4
		struct t_SW_Vertex *pVertex0;//local_3
		struct t_SW_Vertex *pVertex2;//local_2
		float fDelta_1;//local_1
		//
	}lolo;

	lolo.pVertex0 = bp10->screen_coordinates[0];
	lolo.pVertex1 = bp10->screen_coordinates[1];
	lolo.pVertex2 = bp10->screen_coordinates[2];
	C_006BC20E(lolo.pVertex0, lolo.pVertex1, lolo.pVertex2, bp08);//start gradient
	//[z]
	//
	//
	//
	//
	//
	//[r,g,b]
	lolo.fDelta_1 = lolo.pVertex1->r - lolo.pVertex0->r;
	lolo.fDelta_2 = lolo.pVertex2->r - lolo.pVertex0->r;
	bp08->dr_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->dr_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	lolo.fDelta_1 = lolo.pVertex1->g - lolo.pVertex0->g;
	lolo.fDelta_2 = lolo.pVertex2->g - lolo.pVertex0->g;
	bp08->dg_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->dg_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	lolo.fDelta_1 = lolo.pVertex1->b - lolo.pVertex0->b;
	lolo.fDelta_2 = lolo.pVertex2->b - lolo.pVertex0->b;
	bp08->db_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->db_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	C_006BBC24(bp08->dr_dx, &(bp0c->dr_dx));//float to fixed_32_32[optimized]?
	C_006BBC24(bp08->dg_dx, &(bp0c->dg_dx));//float to fixed_32_32[optimized]?
	C_006BBC24(bp08->db_dx, &(bp0c->db_dx));//float to fixed_32_32[optimized]?
	//-- --
}

//initialize_function[1/3]
void C_006AE041(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Triangle *bp10) {
	struct {
		struct t_SW_Vertex *pVertex1;//local_5
		float fDelta_2;//local_4
		struct t_SW_Vertex *pVertex0;//local_3
		struct t_SW_Vertex *pVertex2;//local_2
		float fDelta_1;//local_1
		//
	}lolo;

	lolo.pVertex0 = bp10->screen_coordinates[0];
	lolo.pVertex1 = bp10->screen_coordinates[1];
	lolo.pVertex2 = bp10->screen_coordinates[2];
	C_006BC20E(lolo.pVertex0, lolo.pVertex1, lolo.pVertex2, bp08);//start gradient
	//[z]
	lolo.fDelta_1 = lolo.pVertex1->z - lolo.pVertex0->z;
	lolo.fDelta_2 = lolo.pVertex2->z - lolo.pVertex0->z;
	bp08->dz_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->dz_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	C_006BBC24(bp08->dz_dx, &(bp0c->dz));//float to fixed_32_32[optimized]?
	//[r,g,b]
	lolo.fDelta_1 = lolo.pVertex1->r - lolo.pVertex0->r;
	lolo.fDelta_2 = lolo.pVertex2->r - lolo.pVertex0->r;
	bp08->dr_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->dr_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	lolo.fDelta_1 = lolo.pVertex1->g - lolo.pVertex0->g;
	lolo.fDelta_2 = lolo.pVertex2->g - lolo.pVertex0->g;
	bp08->dg_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->dg_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	lolo.fDelta_1 = lolo.pVertex1->b - lolo.pVertex0->b;
	lolo.fDelta_2 = lolo.pVertex2->b - lolo.pVertex0->b;
	bp08->db_dx = C_006BC29C(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute x gradient
	bp08->db_dy = C_006BC2BB(lolo.fDelta_1, lolo.fDelta_2, bp08);//compute y gradient
	C_006BBC24(bp08->dr_dx, &(bp0c->dr_dx));//float to fixed_32_32[optimized]?
	C_006BBC24(bp08->dg_dx, &(bp0c->dg_dx));//float to fixed_32_32[optimized]?
	C_006BBC24(bp08->db_dx, &(bp0c->db_dx));//float to fixed_32_32[optimized]?
	//-- --
}

//setup_function[5/7]
int C_006AE226(struct t_SW_2DTriangle *bp08, struct t_SW_Triangle *bp0c, struct t_SW_Gradient *bp10) {
	struct {
		struct t_SW_TriangleEdge *pEdgeL;//local_4
		struct t_SW_TriangleEdge *pEdgeR;//local_3
		int local_2;
		struct t_SW_Vertex *local_1;
	}lolo;

	//-- --
	lolo.pEdgeL = &(bp0c->left_edges[0]);
	lolo.pEdgeR = &(bp0c->right_edges[0]);
	if(lolo.pEdgeL->height == lolo.pEdgeR->height) {
		bp08->height = lolo.pEdgeL->height;
		lolo.local_2 = 0;
	} else if(lolo.pEdgeL->height > lolo.pEdgeR->height) {
		bp08->height = lolo.pEdgeR->height;
		lolo.local_2 = 2;
	} else {
		bp08->height = lolo.pEdgeL->height;
		lolo.local_2 = 1;
	}
	//-- --
	lolo.local_1 = bp0c->screen_coordinates[lolo.pEdgeL->top_index];
	//z
	//r
	//g
	//b
	//u
	//v
	bp08->y_start = lolo.local_1->pixel_y.integer;
	bp08->left_x.decimal = 0;
	bp08->left_x.integer = lolo.local_1->pixel_x.integer;
	bp08->left_x_interpolation_increment.decimal = lolo.pEdgeL->x_increment.decimal;
	bp08->left_x_interpolation_increment.integer = lolo.pEdgeL->x_increment.integer;
	lolo.local_1 = bp0c->screen_coordinates[lolo.pEdgeR->top_index];
	bp08->right_x.decimal = 0;
	bp08->right_x.integer = lolo.local_1->pixel_x.integer;
	bp08->right_x_interpolation_increment.decimal = lolo.pEdgeR->x_increment.decimal;
	bp08->right_x_interpolation_increment.integer = lolo.pEdgeR->x_increment.integer;

	return lolo.local_2;
}

//setup_function2[5/7]
void C_006AE322(int bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Triangle *bp10, struct t_SW_Gradient *bp14) {
	struct {
		struct t_SW_TriangleEdge *pEdgeR;//local_3
		struct t_SW_TriangleEdge *pEdgeL;//local_2
		struct t_SW_Vertex *local_1;
	}lolo;

	if(bp08 == 1) {
		lolo.pEdgeL = &(bp10->left_edges[1]);
		bp0c->height = lolo.pEdgeL->height;
		lolo.local_1 = bp10->screen_coordinates[lolo.pEdgeL->top_index];
		bp0c->y_start = lolo.local_1->pixel_y.integer;
		bp0c->left_x.decimal = 0;
		bp0c->left_x.integer = lolo.local_1->pixel_x.integer;
		bp0c->left_x_interpolation_increment.decimal = lolo.pEdgeL->x_increment.decimal;
		bp0c->left_x_interpolation_increment.integer = lolo.pEdgeL->x_increment.integer;
		//z
		//r
		//g
		//b
		//u
		//v
	} else {
		lolo.pEdgeR = &(bp10->right_edges[1]);
		bp0c->height = lolo.pEdgeR->height;
		lolo.local_1 = bp10->screen_coordinates[lolo.pEdgeR->top_index];
		bp0c->y_start = lolo.local_1->pixel_y.integer;
		bp0c->right_x.decimal = 0;
		bp0c->right_x.integer = lolo.local_1->pixel_x.integer;
		bp0c->right_x_interpolation_increment.decimal = lolo.pEdgeR->x_increment.decimal;
		bp0c->right_x_interpolation_increment.integer = lolo.pEdgeR->x_increment.integer;
	}
}

//setup_function[6/8]
int C_006AE3F0(struct t_SW_2DTriangle *bp08, struct t_SW_Triangle *bp0c, struct t_SW_Gradient *bp10) {
	struct {
		struct t_SW_TriangleEdge *pEdgeL;//local_4
		struct t_SW_TriangleEdge *pEdgeR;//local_3
		int local_2;
		struct t_SW_Vertex *local_1;
	}lolo;

	//-- --
	lolo.pEdgeL = &(bp0c->left_edges[0]);
	lolo.pEdgeR = &(bp0c->right_edges[0]);
	if(lolo.pEdgeL->height == lolo.pEdgeR->height) {
		bp08->height = lolo.pEdgeL->height;
		lolo.local_2 = 0;
	} else if(lolo.pEdgeL->height > lolo.pEdgeR->height) {
		bp08->height = lolo.pEdgeR->height;
		lolo.local_2 = 2;
	} else {
		bp08->height = lolo.pEdgeL->height;
		lolo.local_2 = 1;
	}
	//-- --
	lolo.local_1 = bp0c->screen_coordinates[lolo.pEdgeL->top_index];
	//z
	C_006BBF8D(lolo.pEdgeL->float_x_increment, lolo.local_1->r, bp10, bp08);//[TRIANGLE_R]
	C_006BBFF1(lolo.pEdgeL->float_x_increment, lolo.local_1->g, bp10, bp08);//[TRIANGLE_G]
	C_006BC055(lolo.pEdgeL->float_x_increment, lolo.local_1->b, bp10, bp08);//[TRIANGLE_B]
	//u
	//v
	bp08->y_start = lolo.local_1->pixel_y.integer;
	bp08->left_x.decimal = 0;
	bp08->left_x.integer = lolo.local_1->pixel_x.integer;
	bp08->left_x_interpolation_increment.decimal = lolo.pEdgeL->x_increment.decimal;
	bp08->left_x_interpolation_increment.integer = lolo.pEdgeL->x_increment.integer;
	lolo.local_1 = bp0c->screen_coordinates[lolo.pEdgeR->top_index];
	bp08->right_x.decimal = 0;
	bp08->right_x.integer = lolo.local_1->pixel_x.integer;
	bp08->right_x_interpolation_increment.decimal = lolo.pEdgeR->x_increment.decimal;
	bp08->right_x_interpolation_increment.integer = lolo.pEdgeR->x_increment.integer;

	return lolo.local_2;
}

//setup_function2[6/8]
void C_006AE546(int bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Triangle *bp10, struct t_SW_Gradient *bp14) {
	struct {
		struct t_SW_TriangleEdge *pEdgeR;//local_3
		struct t_SW_TriangleEdge *pEdgeL;//local_2
		struct t_SW_Vertex *local_1;
	}lolo;

	if(bp08 == 1) {
		lolo.pEdgeL = &(bp10->left_edges[1]);
		bp0c->height = lolo.pEdgeL->height;
		lolo.local_1 = bp10->screen_coordinates[lolo.pEdgeL->top_index];
		bp0c->y_start = lolo.local_1->pixel_y.integer;
		bp0c->left_x.decimal = 0;
		bp0c->left_x.integer = lolo.local_1->pixel_x.integer;
		bp0c->left_x_interpolation_increment.decimal = lolo.pEdgeL->x_increment.decimal;
		bp0c->left_x_interpolation_increment.integer = lolo.pEdgeL->x_increment.integer;
		C_006BBF26(lolo.pEdgeL->float_x_increment, lolo.local_1->z, bp14, bp0c);//[TRIANGLE_Z]
		C_006BBF8D(lolo.pEdgeL->float_x_increment, lolo.local_1->r, bp14, bp0c);//[TRIANGLE_R]
		C_006BBFF1(lolo.pEdgeL->float_x_increment, lolo.local_1->g, bp14, bp0c);//[TRIANGLE_G]
		C_006BC055(lolo.pEdgeL->float_x_increment, lolo.local_1->b, bp14, bp0c);//[TRIANGLE_B]
		//u
		//v
	} else {
		lolo.pEdgeR = &(bp10->right_edges[1]);
		bp0c->height = lolo.pEdgeR->height;
		lolo.local_1 = bp10->screen_coordinates[lolo.pEdgeR->top_index];
		bp0c->y_start = lolo.local_1->pixel_y.integer;
		bp0c->right_x.decimal = 0;
		bp0c->right_x.integer = lolo.local_1->pixel_x.integer;
		bp0c->right_x_interpolation_increment.decimal = lolo.pEdgeR->x_increment.decimal;
		bp0c->right_x_interpolation_increment.integer = lolo.pEdgeR->x_increment.integer;
	}
}

//setup_function[9]
int C_006AE690(struct t_SW_2DTriangle *bp08, struct t_SW_Triangle *bp0c, struct t_SW_Gradient *bp10) {
	struct {
		struct t_SW_TriangleEdge *pEdgeL;//local_4
		struct t_SW_TriangleEdge *pEdgeR;//local_3
		int local_2;
		struct t_SW_Vertex *local_1;
	}lolo;

	//-- --
	lolo.pEdgeL = &(bp0c->left_edges[0]);
	lolo.pEdgeR = &(bp0c->right_edges[0]);
	if(lolo.pEdgeL->height == lolo.pEdgeR->height) {
		bp08->height = lolo.pEdgeL->height;
		lolo.local_2 = 0;
	} else if(lolo.pEdgeL->height > lolo.pEdgeR->height) {
		bp08->height = lolo.pEdgeR->height;
		lolo.local_2 = 2;
	} else {
		bp08->height = lolo.pEdgeL->height;
		lolo.local_2 = 1;
	}
	//-- --
	lolo.local_1 = bp0c->screen_coordinates[lolo.pEdgeL->top_index];
	//z
	//r
	//g
	//b
	C_006BC0B9(lolo.pEdgeL->float_x_increment, lolo.local_1->u, bp10, bp08);//[TRIANGLE_U]
	C_006BC117(lolo.pEdgeL->float_x_increment, lolo.local_1->v, bp10, bp08);//[TRIANGLE_V]
	bp08->y_start = lolo.local_1->pixel_y.integer;
	bp08->left_x.decimal = 0;
	bp08->left_x.integer = lolo.local_1->pixel_x.integer;
	bp08->left_x_interpolation_increment.decimal = lolo.pEdgeL->x_increment.decimal;
	bp08->left_x_interpolation_increment.integer = lolo.pEdgeL->x_increment.integer;
	lolo.local_1 = bp0c->screen_coordinates[lolo.pEdgeR->top_index];
	bp08->right_x.decimal = 0;
	bp08->right_x.integer = lolo.local_1->pixel_x.integer;
	bp08->right_x_interpolation_increment.decimal = lolo.pEdgeR->x_increment.decimal;
	bp08->right_x_interpolation_increment.integer = lolo.pEdgeR->x_increment.integer;

	return lolo.local_2;
}

//setup_function2[9]
void C_006AE7C8(int bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Triangle *bp10, struct t_SW_Gradient *bp14) {
	struct {
		struct t_SW_TriangleEdge *pEdgeR;//local_3
		struct t_SW_TriangleEdge *pEdgeL;//local_2
		struct t_SW_Vertex *local_1;
	}lolo;

	if(bp08 == 1) {
		lolo.pEdgeL = &(bp10->left_edges[1]);
		bp0c->height = lolo.pEdgeL->height;
		lolo.local_1 = bp10->screen_coordinates[lolo.pEdgeL->top_index];
		bp0c->y_start = lolo.local_1->pixel_y.integer;
		bp0c->left_x.decimal = 0;
		bp0c->left_x.integer = lolo.local_1->pixel_x.integer;
		bp0c->left_x_interpolation_increment.decimal = lolo.pEdgeL->x_increment.decimal;
		bp0c->left_x_interpolation_increment.integer = lolo.pEdgeL->x_increment.integer;
		//z
		//r
		//g
		//b
		C_006BC0B9(lolo.pEdgeL->float_x_increment, lolo.local_1->u, bp14, bp0c);//[TRIANGLE_U]
		C_006BC117(lolo.pEdgeL->float_x_increment, lolo.local_1->v, bp14, bp0c);//[TRIANGLE_V]
	} else {
		lolo.pEdgeR = &(bp10->right_edges[1]);
		bp0c->height = lolo.pEdgeR->height;
		lolo.local_1 = bp10->screen_coordinates[lolo.pEdgeR->top_index];
		bp0c->y_start = lolo.local_1->pixel_y.integer;
		bp0c->right_x.decimal = 0;
		bp0c->right_x.integer = lolo.local_1->pixel_x.integer;
		bp0c->right_x_interpolation_increment.decimal = lolo.pEdgeR->x_increment.decimal;
		bp0c->right_x_interpolation_increment.integer = lolo.pEdgeR->x_increment.integer;
	}
}

//setup_function[0/2]
int C_006AE8D6(struct t_SW_2DTriangle *bp08, struct t_SW_Triangle *bp0c, struct t_SW_Gradient *bp10) {
	struct {
		struct t_SW_TriangleEdge *pEdgeL;//local_4
		struct t_SW_TriangleEdge *pEdgeR;//local_3
		int local_2;
		struct t_SW_Vertex *local_1;
	}lolo;

	//-- --
	lolo.pEdgeL = &(bp0c->left_edges[0]);
	lolo.pEdgeR = &(bp0c->right_edges[0]);
	if(lolo.pEdgeL->height == lolo.pEdgeR->height) {
		bp08->height = lolo.pEdgeL->height;
		lolo.local_2 = 0;
	} else if(lolo.pEdgeL->height > lolo.pEdgeR->height) {
		bp08->height = lolo.pEdgeR->height;
		lolo.local_2 = 2;
	} else {
		bp08->height = lolo.pEdgeL->height;
		lolo.local_2 = 1;
	}
	//-- --
	lolo.local_1 = bp0c->screen_coordinates[lolo.pEdgeL->top_index];
	C_006BBF26(lolo.pEdgeL->float_x_increment, lolo.local_1->z, bp10, bp08);//[TRIANGLE_Z]
	//r
	//g
	//b
	//u
	//v
	bp08->y_start = lolo.local_1->pixel_y.integer;
	bp08->left_x.decimal = 0;
	bp08->left_x.integer = lolo.local_1->pixel_x.integer;
	bp08->left_x_interpolation_increment.decimal = lolo.pEdgeL->x_increment.decimal;
	bp08->left_x_interpolation_increment.integer = lolo.pEdgeL->x_increment.integer;
	lolo.local_1 = bp0c->screen_coordinates[lolo.pEdgeR->top_index];
	bp08->right_x.decimal = 0;
	bp08->right_x.integer = lolo.local_1->pixel_x.integer;
	bp08->right_x_interpolation_increment.decimal = lolo.pEdgeR->x_increment.decimal;
	bp08->right_x_interpolation_increment.integer = lolo.pEdgeR->x_increment.integer;

	return lolo.local_2;
}

//setup_function2[0/2]
void C_006AE9F0(int bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Triangle *bp10, struct t_SW_Gradient *bp14) {
	struct {
		struct t_SW_TriangleEdge *pEdgeR;//local_3
		struct t_SW_TriangleEdge *pEdgeL;//local_2
		struct t_SW_Vertex *local_1;
	}lolo;

	if(bp08 == 1) {
		lolo.pEdgeL = &(bp10->left_edges[1]);
		bp0c->height = lolo.pEdgeL->height;
		lolo.local_1 = bp10->screen_coordinates[lolo.pEdgeL->top_index];
		bp0c->y_start = lolo.local_1->pixel_y.integer;
		bp0c->left_x.decimal = 0;
		bp0c->left_x.integer = lolo.local_1->pixel_x.integer;
		bp0c->left_x_interpolation_increment.decimal = lolo.pEdgeL->x_increment.decimal;
		bp0c->left_x_interpolation_increment.integer = lolo.pEdgeL->x_increment.integer;
		C_006BBF26(lolo.pEdgeL->float_x_increment, lolo.local_1->z, bp14, bp0c);//[TRIANGLE_Z]
		//r
		//g
		//b
		//u
		//v
	} else {
		lolo.pEdgeR = &(bp10->right_edges[1]);
		bp0c->height = lolo.pEdgeR->height;
		lolo.local_1 = bp10->screen_coordinates[lolo.pEdgeR->top_index];
		bp0c->y_start = lolo.local_1->pixel_y.integer;
		bp0c->right_x.decimal = 0;
		bp0c->right_x.integer = lolo.local_1->pixel_x.integer;
		bp0c->right_x_interpolation_increment.decimal = lolo.pEdgeR->x_increment.decimal;
		bp0c->right_x_interpolation_increment.integer = lolo.pEdgeR->x_increment.integer;
	}
}

//setup_function[1/3]
int C_006AEADC(struct t_SW_2DTriangle *bp08, struct t_SW_Triangle *bp0c, struct t_SW_Gradient *bp10) {
	struct {
		struct t_SW_TriangleEdge *pEdgeL;//local_4
		struct t_SW_TriangleEdge *pEdgeR;//local_3
		int local_2;
		struct t_SW_Vertex *local_1;
	}lolo;

	//-- --
	lolo.pEdgeL = &(bp0c->left_edges[0]);
	lolo.pEdgeR = &(bp0c->right_edges[0]);
	if(lolo.pEdgeL->height == lolo.pEdgeR->height) {
		bp08->height = lolo.pEdgeL->height;
		lolo.local_2 = 0;
	} else if(lolo.pEdgeL->height > lolo.pEdgeR->height) {
		bp08->height = lolo.pEdgeR->height;
		lolo.local_2 = 2;
	} else {
		bp08->height = lolo.pEdgeL->height;
		lolo.local_2 = 1;
	}
	//-- --
	lolo.local_1 = bp0c->screen_coordinates[lolo.pEdgeL->top_index];
	C_006BBF26(lolo.pEdgeL->float_x_increment, lolo.local_1->z, bp10, bp08);//[TRIANGLE_Z]
	C_006BBF8D(lolo.pEdgeL->float_x_increment, lolo.local_1->r, bp10, bp08);//[TRIANGLE_R]
	C_006BBFF1(lolo.pEdgeL->float_x_increment, lolo.local_1->g, bp10, bp08);//[TRIANGLE_G]
	C_006BC055(lolo.pEdgeL->float_x_increment, lolo.local_1->b, bp10, bp08);//[TRIANGLE_B]
	//u
	//v
	bp08->y_start = lolo.local_1->pixel_y.integer;
	bp08->left_x.decimal = 0;
	bp08->left_x.integer = lolo.local_1->pixel_x.integer;
	bp08->left_x_interpolation_increment.decimal = lolo.pEdgeL->x_increment.decimal;
	bp08->left_x_interpolation_increment.integer = lolo.pEdgeL->x_increment.integer;
	lolo.local_1 = bp0c->screen_coordinates[lolo.pEdgeR->top_index];
	bp08->right_x.decimal = 0;
	bp08->right_x.integer = lolo.local_1->pixel_x.integer;
	bp08->right_x_interpolation_increment.decimal = lolo.pEdgeR->x_increment.decimal;
	bp08->right_x_interpolation_increment.integer = lolo.pEdgeR->x_increment.integer;

	return lolo.local_2;
}

//setup_function2[1/3]
void C_006AEC50(int bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Triangle *bp10, struct t_SW_Gradient *bp14) {
	struct {
		struct t_SW_TriangleEdge *pEdgeR;//local_3
		struct t_SW_TriangleEdge *pEdgeL;//local_2
		struct t_SW_Vertex *local_1;
	}lolo;

	if(bp08 == 1) {
		lolo.pEdgeL = &(bp10->left_edges[1]);
		bp0c->height = lolo.pEdgeL->height;
		lolo.local_1 = bp10->screen_coordinates[lolo.pEdgeL->top_index];
		bp0c->y_start = lolo.local_1->pixel_y.integer;
		bp0c->left_x.decimal = 0;
		bp0c->left_x.integer = lolo.local_1->pixel_x.integer;
		bp0c->left_x_interpolation_increment.decimal = lolo.pEdgeL->x_increment.decimal;
		bp0c->left_x_interpolation_increment.integer = lolo.pEdgeL->x_increment.integer;
		C_006BBF26(lolo.pEdgeL->float_x_increment, lolo.local_1->z, bp14, bp0c);//[TRIANGLE_Z]
		C_006BBF8D(lolo.pEdgeL->float_x_increment, lolo.local_1->r, bp14, bp0c);//[TRIANGLE_R]
		C_006BBFF1(lolo.pEdgeL->float_x_increment, lolo.local_1->g, bp14, bp0c);//[TRIANGLE_G]
		C_006BC055(lolo.pEdgeL->float_x_increment, lolo.local_1->b, bp14, bp0c);//[TRIANGLE_B]
		//u
		//v
	} else {
		lolo.pEdgeR = &(bp10->right_edges[1]);
		bp0c->height = lolo.pEdgeR->height;
		lolo.local_1 = bp10->screen_coordinates[lolo.pEdgeR->top_index];
		bp0c->y_start = lolo.local_1->pixel_y.integer;
		bp0c->right_x.decimal = 0;
		bp0c->right_x.integer = lolo.local_1->pixel_x.integer;
		bp0c->right_x_interpolation_increment.decimal = lolo.pEdgeR->x_increment.decimal;
		bp0c->right_x_interpolation_increment.integer = lolo.pEdgeR->x_increment.integer;
	}
}

//setup_function[4]
int C_006AED9A(struct t_SW_2DTriangle *bp08, struct t_SW_Triangle *bp0c, struct t_SW_Gradient *bp10) {
	struct {
		struct t_SW_TriangleEdge *pEdgeL;//local_4
		struct t_SW_TriangleEdge *pEdgeR;//local_3
		int local_2;
		struct t_SW_Vertex *local_1;
	}lolo;

	//-- --
	lolo.pEdgeL = &(bp0c->left_edges[0]);
	lolo.pEdgeR = &(bp0c->right_edges[0]);
	if(lolo.pEdgeL->height == lolo.pEdgeR->height) {
		bp08->height = lolo.pEdgeL->height;
		lolo.local_2 = 0;
	} else if(lolo.pEdgeL->height > lolo.pEdgeR->height) {
		bp08->height = lolo.pEdgeR->height;
		lolo.local_2 = 2;
	} else {
		bp08->height = lolo.pEdgeL->height;
		lolo.local_2 = 1;
	}
	//-- --
	lolo.local_1 = bp0c->screen_coordinates[lolo.pEdgeL->top_index];
	C_006BBF26(lolo.pEdgeL->float_x_increment, lolo.local_1->z, bp10, bp08);//[TRIANGLE_Z]
	//r
	//g
	//b
	C_006BC0B9(lolo.pEdgeL->float_x_increment, lolo.local_1->u, bp10, bp08);//[TRIANGLE_U]
	C_006BC117(lolo.pEdgeL->float_x_increment, lolo.local_1->v, bp10, bp08);//[TRIANGLE_V]
	bp08->y_start = lolo.local_1->pixel_y.integer;
	bp08->left_x.decimal = 0;
	bp08->left_x.integer = lolo.local_1->pixel_x.integer;
	bp08->left_x_interpolation_increment.decimal = lolo.pEdgeL->x_increment.decimal;
	bp08->left_x_interpolation_increment.integer = lolo.pEdgeL->x_increment.integer;
	lolo.local_1 = bp0c->screen_coordinates[lolo.pEdgeR->top_index];
	bp08->right_x.decimal = 0;
	bp08->right_x.integer = lolo.local_1->pixel_x.integer;
	bp08->right_x_interpolation_increment.decimal = lolo.pEdgeR->x_increment.decimal;
	bp08->right_x_interpolation_increment.integer = lolo.pEdgeR->x_increment.integer;

	return lolo.local_2;
}

//setup_function2[4]
void C_006AEEF0(int bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Triangle *bp10, struct t_SW_Gradient *bp14) {
	struct {
		struct t_SW_TriangleEdge *pEdgeR;//local_3
		struct t_SW_TriangleEdge *pEdgeL;//local_2
		struct t_SW_Vertex *local_1;
	}lolo;

	if(bp08 == 1) {
		lolo.pEdgeL = &(bp10->left_edges[1]);
		bp0c->height = lolo.pEdgeL->height;
		lolo.local_1 = bp10->screen_coordinates[lolo.pEdgeL->top_index];
		bp0c->y_start = lolo.local_1->pixel_y.integer;
		bp0c->left_x.decimal = 0;
		bp0c->left_x.integer = lolo.local_1->pixel_x.integer;
		bp0c->left_x_interpolation_increment.decimal = lolo.pEdgeL->x_increment.decimal;
		bp0c->left_x_interpolation_increment.integer = lolo.pEdgeL->x_increment.integer;
		C_006BBF26(lolo.pEdgeL->float_x_increment, lolo.local_1->z, bp14, bp0c);//[TRIANGLE_Z]
		//r
		//g
		//b
		C_006BC0B9(lolo.pEdgeL->float_x_increment, lolo.local_1->u, bp14, bp0c);//[TRIANGLE_U]
		C_006BC117(lolo.pEdgeL->float_x_increment, lolo.local_1->v, bp14, bp0c);//[TRIANGLE_V]
	} else {
		lolo.pEdgeR = &(bp10->right_edges[1]);
		bp0c->height = lolo.pEdgeR->height;
		lolo.local_1 = bp10->screen_coordinates[lolo.pEdgeR->top_index];
		bp0c->y_start = lolo.local_1->pixel_y.integer;
		bp0c->right_x.decimal = 0;
		bp0c->right_x.integer = lolo.local_1->pixel_x.integer;
		bp0c->right_x_interpolation_increment.decimal = lolo.pEdgeR->x_increment.decimal;
		bp0c->right_x_interpolation_increment.integer = lolo.pEdgeR->x_increment.integer;
	}
}

//set texture infos(1)[sw]?
void C_006AF01C(struct tTextureObj *bp08, struct t_SW_2DTriangle *bp0c) {
	struct tTexHeader *local_1;
	
	local_1 = bp08->f_84;
	bp0c->texture_bit_width = C_00685DF0(local_1->f_3c.dwWidth);//dx_graph:first bit set in dword?
	bp0c->texture_width_mask = local_1->f_3c.dwWidth - 1;
	bp0c->texture_height_mask = local_1->f_3c.dwHeight - 1;
	if(local_1->f_d8)
		bp0c->texture_address = local_1->f_d8;
	else
		bp0c->texture_address = local_1->f_d4;
}

//set texture infos[sw]?
void C_006AF09E(struct tTextureObj *bp08, struct t_SW_2DTriangle *bp0c) {
	struct {
		int local_4;
		struct tTexHeader *local_3;
		struct tPalette *local_2;
		int local_1;
	}lolo;

	lolo.local_2 = bp08->f_8c;
	lolo.local_3 = bp08->f_84;
	bp0c->texture_bit_width = C_00685DF0(lolo.local_3->f_3c.dwWidth);//dx_graph:first bit set in dword?
	bp0c->texture_width_mask = lolo.local_3->f_3c.dwWidth - 1;
	bp0c->texture_height_mask = lolo.local_3->f_3c.dwHeight - 1;
	bp0c->texture_address = lolo.local_3->f_d4;
	lolo.local_4 = bp08->dwCurrentPaletteIndex;
	if(lolo.local_4 < 0)
		lolo.local_4 = 0;
	lolo.local_1 = lolo.local_4 * lolo.local_2->f_10;
	bp0c->palette_address = &(lolo.local_2->f_34[lolo.local_1]);
	bp0c->semi_transparent_palette_address = &(lolo.local_2->f_38[lolo.local_1]);
}
