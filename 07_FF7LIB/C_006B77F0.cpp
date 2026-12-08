/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" -- clipping and conversion functions?

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
extern void C_0067F705(int, struct t_SW_Triangle *, struct t_aa0 *);//draw triangle[debug]
extern void C_006ACE26(unsigned, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Vertex *, int, struct t_SW_TriangleClip *);
extern void C_006ACF74(struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Vertex *, int, struct t_SW_TriangleClip *, struct t_SW_Data *);
////////////////////////////////////////
//[z]
void C_006B77F0(float delta_x/*bp08*/, float delta_y/*bp0c*/, struct t_SW_Gradient *bp10, struct t_SW_Vertex *bp14, struct t_SW_Vertex *bp18, struct t_SW_VertexRenderData *_p1c) {
	bp18->z = delta_x * bp10->dz_dx + bp14->z + delta_y * bp10->dz_dy;
}

//[u,v]
void C_006B7815(float delta_x/*bp08*/, float delta_y/*bp0c*/, struct t_SW_Gradient *bp10, struct t_SW_Vertex *bp14, struct t_SW_Vertex *bp18, struct t_SW_VertexRenderData *_p1c) {
	bp18->u = delta_x * bp10->du_dx + bp14->u + delta_y * bp10->du_dy;
	bp18->v = delta_x * bp10->dv_dx + bp14->v + delta_y * bp10->dv_dy;
}

//[r,g,b]
void C_006B785A(float delta_x/*bp08*/, float delta_y/*bp0c*/, struct t_SW_Gradient *bp10, struct t_SW_Vertex *bp14, struct t_SW_Vertex *bp18, struct t_SW_VertexRenderData *_p1c) {
	bp18->r = delta_x * bp10->dr_dx + bp14->r + delta_y * bp10->dr_dy;
	if(bp18->r < 0.0f)
		bp18->r = 0;
	if(bp18->r > 255.0f)
		bp18->r = 255.0f;
	bp18->g = delta_x * bp10->dg_dx + bp14->g + delta_y * bp10->dg_dy;
	if(bp18->g < 0.0f)
		bp18->g = 0;
	if(bp18->g > 255.0f)
		bp18->g = 255.0f;
	bp18->b = delta_x * bp10->db_dx + bp14->b + delta_y * bp10->db_dy;
	if(bp18->b < 0.0f)
		bp18->b = 0;
	if(bp18->b > 255.0f)
		bp18->b = 255.0f;
}

//[unused]clip_vertex_function
int __006B796D(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Vertex *bp10, struct t_SW_Vertex *bp14, struct t_SW_Data *bp18) {
	struct {
		float delta_x;//local_4
		float delta_y;//local_3
		struct t_aa0 *local_2;
		int local_1;
	}lolo;

	C_006BBC24(bp14->x, &(bp14->pixel_x));//float to fixed_32_32[optimized]?
	C_006BBC24(bp14->y, &(bp14->pixel_y));//float to fixed_32_32[optimized]?
	if(bp14->pixel_x.integer < 0)
		bp14->pixel_x.integer = 0;
	if(bp14->pixel_y.integer < 0)
		bp14->pixel_y.integer = 0;
	//-- --
	lolo.local_2 = C_00676578();
	lolo.local_1 = 0;
	if(bp14->pixel_x.integer < lolo.local_2->dwView_x0)
		lolo.local_1 = 1;
	if(bp14->pixel_x.integer > lolo.local_2->dwView_x1)
		lolo.local_1 = 1;
	if(bp14->pixel_y.integer < lolo.local_2->dwView_y0)
		lolo.local_1 = 1;
	if(bp14->pixel_y.integer > lolo.local_2->dwView_y1)
		lolo.local_1 = 1;
	//-- --
	bp14->x = bp18->int_to_float[bp14->pixel_x.integer];
	bp14->y = bp18->int_to_float[bp14->pixel_y.integer];
	lolo.delta_x = bp14->x - bp10->x;
	lolo.delta_y = bp14->y - bp10->y;
	C_006B77F0(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[z]
	C_006B7815(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[u,v]
	C_006B785A(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[r,g,b]
	bp14->color.bgra = bp0c->color;//???
	bp14->color.bgra = bp10->color.bgra;//???
	bp14->converted = 1;

	return lolo.local_1;
}

//clip_vertex_function[0]
void C_006B7B15(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Vertex *bp10, struct t_SW_Vertex *bp14, struct t_SW_Data *bp18) {
	struct {
		float delta_x;//local_2
		float delta_y;//local_1
	}lolo;

	C_006BBC24(bp14->x, &(bp14->pixel_x));//float to fixed_32_32[optimized]?
	C_006BBC24(bp14->y, &(bp14->pixel_y));//float to fixed_32_32[optimized]?
	if(bp14->pixel_x.integer < 0)
		bp14->pixel_x.integer = 0;
	if(bp14->pixel_y.integer < 0)
		bp14->pixel_y.integer = 0;
	bp14->x = bp18->int_to_float[bp14->pixel_x.integer];
	bp14->y = bp18->int_to_float[bp14->pixel_y.integer];
	lolo.delta_x = bp14->x - bp10->x;
	lolo.delta_y = bp14->y - bp10->y;
	C_006B77F0(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[z]
	//C_006B7815[u,v]
	//C_006B785A[r,g,b]
	bp14->color.bgra = bp10->color.bgra;
	bp14->converted = 1;
}

//clip_vertex_function[5]
void C_006B7BF3(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Vertex *bp10, struct t_SW_Vertex *bp14, struct t_SW_Data *bp18) {
	C_006BBC24(bp14->x, &(bp14->pixel_x));//float to fixed_32_32[optimized]?
	C_006BBC24(bp14->y, &(bp14->pixel_y));//float to fixed_32_32[optimized]?
	if(bp14->pixel_x.integer < 0)
		bp14->pixel_x.integer = 0;
	if(bp14->pixel_y.integer < 0)
		bp14->pixel_y.integer = 0;
	bp14->x = bp18->int_to_float[bp14->pixel_x.integer];
	bp14->y = bp18->int_to_float[bp14->pixel_y.integer];
	//delta_x
	//delta_y
	//C_006B77F0[z]
	//C_006B7815[u,v]
	//C_006B785A[r,g,b]
	bp14->color.bgra = bp10->color.bgra;
	bp14->converted = 1;
}

//clip_vertex_function[2]
void C_006B7C8A(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Vertex *bp10, struct t_SW_Vertex *bp14, struct t_SW_Data *bp18) {
	struct {
		float delta_x;//local_2
		float delta_y;//local_1
	}lolo;

	C_006BBC24(bp14->x, &(bp14->pixel_x));//float to fixed_32_32[optimized]?
	C_006BBC24(bp14->y, &(bp14->pixel_y));//float to fixed_32_32[optimized]?
	if(bp14->pixel_x.integer < 0)
		bp14->pixel_x.integer = 0;
	if(bp14->pixel_y.integer < 0)
		bp14->pixel_y.integer = 0;
	bp14->x = bp18->int_to_float[bp14->pixel_x.integer];
	bp14->y = bp18->int_to_float[bp14->pixel_y.integer];
	lolo.delta_x = bp14->x - bp10->x;
	lolo.delta_y = bp14->y - bp10->y;
	C_006B77F0(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[z]
	//C_006B7815[u,v]
	C_006B785A(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[r,g,b]
	bp14->color.bgra = bp0c->color;//???
	bp14->color.bgra = bp10->color.bgra;//???
	bp14->converted = 1;
}

//clip_vertex_function[7]
void C_006B7D9A(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Vertex *bp10, struct t_SW_Vertex *bp14, struct t_SW_Data *bp18) {
	struct {
		float delta_x;//local_2
		float delta_y;//local_1
	}lolo;

	C_006BBC24(bp14->x, &(bp14->pixel_x));//float to fixed_32_32[optimized]?
	C_006BBC24(bp14->y, &(bp14->pixel_y));//float to fixed_32_32[optimized]?
	if(bp14->pixel_x.integer < 0)
		bp14->pixel_x.integer = 0;
	if(bp14->pixel_y.integer < 0)
		bp14->pixel_y.integer = 0;
	bp14->x = bp18->int_to_float[bp14->pixel_x.integer];
	bp14->y = bp18->int_to_float[bp14->pixel_y.integer];
	lolo.delta_x = bp14->x - bp10->x;
	lolo.delta_y = bp14->y - bp10->y;
	//C_006B77F0[z]
	//C_006B7815[u,v]
	C_006B785A(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[r,g,b]
	bp14->color.bgra = bp0c->color;//???
	bp14->color.bgra = bp10->color.bgra;//???
	bp14->converted = 1;
}

//clip_vertex_function[]
void C_006B7E84(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Vertex *bp10, struct t_SW_Vertex *bp14, struct t_SW_Data *bp18) {
	struct {
		float delta_x;//local_2
		float delta_y;//local_1
	}lolo;

	C_006BBC24(bp14->x, &(bp14->pixel_x));//float to fixed_32_32[optimized]?
	C_006BBC24(bp14->y, &(bp14->pixel_y));//float to fixed_32_32[optimized]?
	if(bp14->pixel_x.integer < 0)
		bp14->pixel_x.integer = 0;
	if(bp14->pixel_y.integer < 0)
		bp14->pixel_y.integer = 0;
	bp14->x = bp18->int_to_float[bp14->pixel_x.integer];
	bp14->y = bp18->int_to_float[bp14->pixel_y.integer];
	lolo.delta_x = bp14->x - bp10->x;
	lolo.delta_y = bp14->y - bp10->y;
	C_006B77F0(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[z]
	C_006B7815(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[u,v]
	//C_006B785A[r,g,b]
	//
	bp14->color.bgra = bp10->color.bgra;
	bp14->converted = 1;
}

//clip_vertex_function[]
void C_006B7F88(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Vertex *bp10, struct t_SW_Vertex *bp14, struct t_SW_Data *bp18) {
	struct {
		float delta_x;//local_2
		float delta_y;//local_1
	}lolo;

	C_006BBC24(bp14->x, &(bp14->pixel_x));//float to fixed_32_32[optimized]?
	C_006BBC24(bp14->y, &(bp14->pixel_y));//float to fixed_32_32[optimized]?
	if(bp14->pixel_x.integer < 0)
		bp14->pixel_x.integer = 0;
	if(bp14->pixel_y.integer < 0)
		bp14->pixel_y.integer = 0;
	bp14->x = bp18->int_to_float[bp14->pixel_x.integer];
	bp14->y = bp18->int_to_float[bp14->pixel_y.integer];
	lolo.delta_x = bp14->x - bp10->x;
	lolo.delta_y = bp14->y - bp10->y;
	//C_006B77F0[z]
	C_006B7815(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[u,v]
	//C_006B785A[r,g,b]
	//
	bp14->color.bgra = bp10->color.bgra;
	bp14->converted = 1;
}

//clip_vertex_function[4]
void C_006B8066(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Vertex *bp10, struct t_SW_Vertex *bp14, struct t_SW_Data *bp18) {
	struct {
		float delta_x;//local_2
		float delta_y;//local_1
	}lolo;

	C_006BBC24(bp14->x, &(bp14->pixel_x));//float to fixed_32_32[optimized]?
	C_006BBC24(bp14->y, &(bp14->pixel_y));//float to fixed_32_32[optimized]?
	if(bp14->pixel_x.decimal & 0x80000000)
		bp14->pixel_x.integer ++;
	if(bp14->pixel_y.decimal & 0x80000000)
		bp14->pixel_y.integer ++;
	if(bp14->pixel_x.integer < 0)
		bp14->pixel_x.integer = 0;
	if(bp14->pixel_y.integer < 0)
		bp14->pixel_y.integer = 0;
	bp14->x = bp18->int_to_float[bp14->pixel_x.integer];
	bp14->y = bp18->int_to_float[bp14->pixel_y.integer];
	lolo.delta_x = bp14->x - bp10->x;
	lolo.delta_y = bp14->y - bp10->y;
	C_006B77F0(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[z]
	C_006B7815(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[u,v]
	//C_006B785A[r,g,b]
	//
	bp14->color.bgra = bp10->color.bgra;
	bp14->converted = 1;
}

//clip_vertex_function[9]
void C_006B81A7(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Vertex *bp10, struct t_SW_Vertex *bp14, struct t_SW_Data *bp18) {
	struct {
		float delta_x;//local_2
		float delta_y;//local_1
	}lolo;

	C_006BBC24(bp14->x, &(bp14->pixel_x));//float to fixed_32_32[optimized]?
	C_006BBC24(bp14->y, &(bp14->pixel_y));//float to fixed_32_32[optimized]?
	if(bp14->pixel_x.decimal & 0x80000000)
		bp14->pixel_x.integer ++;
	if(bp14->pixel_y.decimal & 0x80000000)
		bp14->pixel_y.integer ++;
	if(bp14->pixel_x.integer < 0)
		bp14->pixel_x.integer = 0;
	if(bp14->pixel_y.integer < 0)
		bp14->pixel_y.integer = 0;
	bp14->x = bp18->int_to_float[bp14->pixel_x.integer];
	bp14->y = bp18->int_to_float[bp14->pixel_y.integer];
	lolo.delta_x = bp14->x - bp10->x;
	lolo.delta_y = bp14->y - bp10->y;
	//C_006B77F0[z]
	C_006B7815(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[u,v]
	//C_006B785A[r,g,b]
	//
	bp14->color.bgra = bp10->color.bgra;
	bp14->converted = 1;
}

//clip_vertex_function[SWRENDERFLAG_15]
void C_006B82C2(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Vertex *bp10, struct t_SW_Vertex *bp14, struct t_SW_Data *bp18) {
	struct {
		float delta_x;//local_2
		float delta_y;//local_1
	}lolo;

	C_006BBC24(bp14->x, &(bp14->pixel_x));//float to fixed_32_32[optimized]?
	C_006BBC24(bp14->y, &(bp14->pixel_y));//float to fixed_32_32[optimized]?
	lolo.delta_x = bp14->x - bp10->x;
	lolo.delta_y = bp14->y - bp10->y;
	if(bp14->pixel_x.decimal & 0x80000000)
		bp14->pixel_x.integer ++;
	if(bp14->pixel_y.decimal & 0x80000000)
		bp14->pixel_y.integer ++;
	if(bp14->pixel_x.integer < 0)
		bp14->pixel_x.integer = 0;
	if(bp14->pixel_y.integer < 0)
		bp14->pixel_y.integer = 0;
	bp14->x = bp18->int_to_float[bp14->pixel_x.integer];
	bp14->y = bp18->int_to_float[bp14->pixel_y.integer];
	C_006B77F0(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[z]
	C_006B7815(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[u,v]
	//C_006B785A[r,g,b]
	//
	bp14->color.bgra = bp10->color.bgra;
	bp14->converted = 1;
}

//clip_vertex_function[SWRENDERFLAG_15]
void C_006B8404(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Vertex *bp10, struct t_SW_Vertex *bp14, struct t_SW_Data *bp18) {
	struct {
		float delta_x;//local_2
		float delta_y;//local_1
	}lolo;

	C_006BBC24(bp14->x, &(bp14->pixel_x));//float to fixed_32_32[optimized]?
	C_006BBC24(bp14->y, &(bp14->pixel_y));//float to fixed_32_32[optimized]?
	lolo.delta_x = bp14->x - bp10->x;
	lolo.delta_y = bp14->y - bp10->y;
	if(bp14->pixel_x.decimal & 0x80000000)
		bp14->pixel_x.integer ++;
	if(bp14->pixel_y.decimal & 0x80000000)
		bp14->pixel_y.integer ++;
	if(bp14->pixel_x.integer < 0)
		bp14->pixel_x.integer = 0;
	if(bp14->pixel_y.integer < 0)
		bp14->pixel_y.integer = 0;
	bp14->x = bp18->int_to_float[bp14->pixel_x.integer];
	bp14->y = bp18->int_to_float[bp14->pixel_y.integer];
	//C_006B77F0[z]
	C_006B7815(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[u,v]
	//C_006B785A[r,g,b]
	//
	bp14->color.bgra = bp10->color.bgra;
	bp14->converted = 1;
}

//clip_vertex_function[1/3]
void C_006B8520(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Vertex *bp10, struct t_SW_Vertex *bp14, struct t_SW_Data *bp18) {
	struct {
		float delta_x;//local_2
		float delta_y;//local_1
	}lolo;

	C_006BBC24(bp14->x, &(bp14->pixel_x));//float to fixed_32_32[optimized]?
	C_006BBC24(bp14->y, &(bp14->pixel_y));//float to fixed_32_32[optimized]?
	if(bp14->pixel_x.integer < 0)
		bp14->pixel_x.integer = 0;
	if(bp14->pixel_y.integer < 0)
		bp14->pixel_y.integer = 0;
	bp14->x = bp18->int_to_float[bp14->pixel_x.integer];
	bp14->y = bp18->int_to_float[bp14->pixel_y.integer];
	lolo.delta_x = bp14->x - bp10->x;
	lolo.delta_y = bp14->y - bp10->y;
	C_006B77F0(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[z]
	//C_006B7815[u,v]
	C_006B785A(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[r,g,b]
	//
	bp14->color.bgra = bp10->color.bgra;
	bp14->converted = 1;
}

//clip_vertex_function[6/8]
void C_006B8624(struct t_SW_Gradient *bp08, struct t_SW_2DTriangle *bp0c, struct t_SW_Vertex *bp10, struct t_SW_Vertex *bp14, struct t_SW_Data *bp18) {
	struct {
		float delta_x;//local_2
		float delta_y;//local_1
	}lolo;

	C_006BBC24(bp14->x, &(bp14->pixel_x));//float to fixed_32_32[optimized]?
	C_006BBC24(bp14->y, &(bp14->pixel_y));//float to fixed_32_32[optimized]?
	if(bp14->pixel_x.integer < 0)
		bp14->pixel_x.integer = 0;
	if(bp14->pixel_y.integer < 0)
		bp14->pixel_y.integer = 0;
	bp14->x = bp18->int_to_float[bp14->pixel_x.integer];
	bp14->y = bp18->int_to_float[bp14->pixel_y.integer];
	lolo.delta_x = bp14->x - bp10->x;
	lolo.delta_y = bp14->y - bp10->y;
	//C_006B77F0[z]
	//C_006B7815[u,v]
	C_006B785A(lolo.delta_x, lolo.delta_y, bp08, bp10, bp14, bp18->vertex_render_data);//[r,g,b]
	//
	bp14->color.bgra = bp10->color.bgra;
	bp14->converted = 1;
}

//unused vertex_conversion_function?
void __006B8702(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	struct {
		tBGRA *local_3;
		struct t_dx_rend_vertex_20 *local_2;
		struct t_SW_VertexRenderData *local_1;
	}lolo;

	if(bp08->converted == 0) {
		lolo.local_1 = bp0c->vertex_render_data;
		bp08->converted = 1;
		lolo.local_2 = bp08->vertex_pointer;
		//x
		//y
		bp08->z *= lolo.local_1->z_resolution;
		bp08->u = lolo.local_2->tu * lolo.local_1->float_texture_width;
		bp08->v = lolo.local_2->tv * lolo.local_1->float_texture_height;
		lolo.local_3 = &(lolo.local_2->color);
		bp08->r = bp0c->int_to_float[lolo.local_3->c.r];
		bp08->g = bp0c->int_to_float[lolo.local_3->c.g];
		bp08->b = bp0c->int_to_float[lolo.local_3->c.b];
		bp08->color.bgra = lolo.local_3->bgra;
	}
}

//vertex_conversion_function[0/2]
void C_006B87C9(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	struct {
		tBGRA *local_3;
		struct t_dx_rend_vertex_20 *local_2;
		struct t_SW_VertexRenderData *local_1;
	}lolo;

	if(bp08->converted == 0) {
		lolo.local_1 = bp0c->vertex_render_data;
		bp08->converted = 1;
		lolo.local_2 = bp08->vertex_pointer;
		//x
		//y
		bp08->z *= lolo.local_1->z_resolution;
		//u
		//v
		lolo.local_3 = &(lolo.local_2->color);
		//r
		//g
		//b
		bp08->color.bgra = lolo.local_3->bgra;
	}
}

//vertex_conversion_function[5/7]
void C_006B8821(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	struct {
		tBGRA *local_3;
		struct t_dx_rend_vertex_20 *local_2;
		struct t_SW_VertexRenderData *local_1;
	}lolo;

	if(bp08->converted == 0) {
		lolo.local_1 = bp0c->vertex_render_data;
		bp08->converted = 1;
		lolo.local_2 = bp08->vertex_pointer;
		//x
		//y
		//z
		//u
		//v
		lolo.local_3 = &(lolo.local_2->color);
		//r
		//g
		//b
		bp08->color.bgra = lolo.local_3->bgra;
	}
}

//vertex_conversion_function[4]
void C_006B8867(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	struct {
		tBGRA *local_3;
		struct t_dx_rend_vertex_20 *local_2;
		struct t_SW_VertexRenderData *local_1;
	}lolo;

	if(bp08->converted == 0) {
		lolo.local_1 = bp0c->vertex_render_data;
		bp08->converted = 1;
		lolo.local_2 = bp08->vertex_pointer;
		//x
		//y
		bp08->z *= lolo.local_1->z_resolution;
		bp08->u = lolo.local_2->tu * lolo.local_1->float_texture_width;
		bp08->v = lolo.local_2->tv * lolo.local_1->float_texture_height;
		lolo.local_3 = &(lolo.local_2->color);
		//r
		//g
		//b
		bp08->color.bgra = lolo.local_3->bgra;
	}
}

//vertex_conversion_function[9]
void C_006B88E3(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	struct {
		tBGRA *local_3;
		struct t_dx_rend_vertex_20 *local_2;
		struct t_SW_VertexRenderData *local_1;
	}lolo;

	if(bp08->converted == 0) {
		lolo.local_1 = bp0c->vertex_render_data;
		bp08->converted = 1;
		lolo.local_2 = bp08->vertex_pointer;
		//x
		//y
		//z
		bp08->u = lolo.local_2->tu * lolo.local_1->float_texture_width;
		bp08->v = lolo.local_2->tv * lolo.local_1->float_texture_height;
		lolo.local_3 = &(lolo.local_2->color);
		//r
		//g
		//b
		bp08->color.bgra = lolo.local_3->bgra;
	}
}

//vertex_conversion_function[1/3]
void C_006B894D(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	struct {
		tBGRA *local_3;
		struct t_dx_rend_vertex_20 *local_2;
		struct t_SW_VertexRenderData *local_1;
	}lolo;

	if(bp08->converted == 0) {
		lolo.local_1 = bp0c->vertex_render_data;
		bp08->converted = 1;
		lolo.local_2 = bp08->vertex_pointer;
		//x
		//y
		bp08->z *= lolo.local_1->z_resolution;
		//u
		//v
		lolo.local_3 = &(lolo.local_2->color);
		bp08->r = bp0c->int_to_float[lolo.local_3->c.r];
		bp08->g = bp0c->int_to_float[lolo.local_3->c.g];
		bp08->b = bp0c->int_to_float[lolo.local_3->c.b];
		bp08->color.bgra = lolo.local_3->bgra;
	}
}

//vertex_conversion_function[6/8]
void C_006B89F0(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	struct {
		tBGRA *local_3;
		struct t_dx_rend_vertex_20 *local_2;
		struct t_SW_VertexRenderData *local_1;
	}lolo;

	if(bp08->converted == 0) {
		lolo.local_1 = bp0c->vertex_render_data;
		bp08->converted = 1;
		lolo.local_2 = bp08->vertex_pointer;
		//x
		//y
		//z
		//u
		//v
		lolo.local_3 = &(lolo.local_2->color);
		bp08->r = bp0c->int_to_float[lolo.local_3->c.r];
		bp08->g = bp0c->int_to_float[lolo.local_3->c.g];
		bp08->b = bp0c->int_to_float[lolo.local_3->c.b];
		bp08->color.bgra = lolo.local_3->bgra;
	}
}

//[local]
void C_006B8A7D(struct t_SW_Vertex *bp08, struct t_SW_VertexRenderData *bp0c, struct t_SW_TriangleTypeData *_p10, struct t_SW_Data *bp14) {
	struct {
		struct tVECTOR_F4 local_5;
		struct t_aa0 *local_1;
	}lolo;

	if(bp08->visible == 0 && bp08->converted == 0) {
		lolo.local_1 = C_00676578();
		fast_multVectorByTransform(&(lolo.local_1->f_890), &(bp08->view), &lolo.local_5);
		C_0067BAB4(&lolo.local_5, bp08);//dx_mat:homogenize vector(3)
		bp08->visible = 0;
		bp08->converted = 0;
		bp08->clip = 0;
		C_006BBC24(bp08->x, &(bp08->pixel_x));//float to fixed_32_32[optimized]?
		C_006BBC24(bp08->y, &(bp08->pixel_y));//float to fixed_32_32[optimized]?
		if(bp08->pixel_x.integer < bp0c->view_pixel_x)
			bp08->clip |= BIT(CLIP_LEFT);
		if(bp08->pixel_x.integer > bp0c->view_pixel_right)
			bp08->clip |= BIT(CLIP_RIGHT);
		if(bp08->pixel_y.integer < bp0c->view_pixel_y)
			bp08->clip |= BIT(CLIP_TOP);
		if(bp08->pixel_y.integer > bp0c->view_pixel_bottom)
			bp08->clip |= BIT(CLIP_BOTTOM);
		if(bp08->clip == 0) {
			bp08->x = bp14->int_to_float[bp08->pixel_x.integer];
			bp08->y = bp14->int_to_float[bp08->pixel_y.integer];
			bp08->visible = 1;
		}
		bp08->converted = 1;
		bp08->z *= bp0c->z_resolution;
		bp08->u *= bp0c->float_texture_width;
		bp08->v *= bp0c->float_texture_height;
	}
}

int D_00919800[8 * 3] = {
	0, 1, 2,
	2, 3, 0,
	3, 4, 0,
	4, 5, 0,
	5, 6, 0,
	6, 7, 0,
	7, 8, 0,
	8, 9, 0
};

//some palette?
unsigned __00919860[8] = {
	0xffe0,//red and green[~0x001f:no blue]
	0x07ff,//green and blue[~0xf800:no read]
	0xf81f,//red and blue[0x07e0:no green]
	0x0000,//black[0xffff]
	0xffff,//white
	0xf800,//red
	0x07e0,//green
	0x001f //blue
};

//(recursive)
void C_006B8C11(int bp08, int no_cull/*bp0c*/, struct t_SW_Vertex *pVert_1/*bp10*/, struct t_SW_Vertex *pVert_2/*bp14*/, struct t_SW_Vertex *pVert_3/*bp18*/, struct t_SW_TriangleTypeData *_p1c, struct t_SW_Data *bp20) {
	struct {
		struct t_SW_2DTriangle *local_8;
		struct t_SW_TriangleTypeData *local_7;
		struct t_SW_Triangle *local_6;
		struct t_SW_VertexRenderData *local_5;
		struct t_SW_Gradient *local_4;
		unsigned or_clip;//local_3
		struct t_aa0 *local_2;
		unsigned and_clip;//local_1
	}lolo;

	lolo.local_2 = C_00676578();
	lolo.and_clip = pVert_1->clip & pVert_2->clip & pVert_3->clip;
	if(lolo.and_clip)
		return;
	lolo.local_4 = &(bp20->gradient);
	lolo.local_6 = &(bp20->sw_triangle);
	lolo.local_7 = &(bp20->triangle_type_data);
	lolo.local_8 = bp20->f_00188;
	lolo.local_5 = bp20->vertex_render_data;
	lolo.or_clip = pVert_1->clip | pVert_2->clip | pVert_3->clip;
	if(lolo.or_clip & (BIT(CLIP_8) | BIT(CLIP_FAR) | BIT(CLIP_NEAR))) {//else 006B8FC1
		struct {
			int *pIndices;//local_16
			int i;//local_15
			struct t_SW_Vertex *local_14;
			tBGRA *local_13;
			tBGRA *local_12;
			tBGRA *local_11;
			struct t_SW_TriangleClip *local_10;
			int dwCount;//local_9
		}lolo2;

		if(bp08) {//else 006B8FBC
			lolo2.local_10 = &(bp20->triangle_clip_z);
			//-- --
			if(pVert_1->visible == 0) {//else 006B8D45
				pVert_1->u = pVert_1->vertex_pointer->tu;
				pVert_1->v = pVert_1->vertex_pointer->tv;
				lolo2.local_11 = &(pVert_1->vertex_pointer->color);
				pVert_1->r = bp20->int_to_float[lolo2.local_11->c.r];
				pVert_1->g = bp20->int_to_float[lolo2.local_11->c.g];
				pVert_1->b = bp20->int_to_float[lolo2.local_11->c.b];
				pVert_1->color.bgra = lolo2.local_11->bgra;
				pVert_1->converted = 0;
			}
			if(pVert_2->visible == 0) {//else 006B8DD8
				pVert_2->u = pVert_2->vertex_pointer->tu;
				pVert_2->v = pVert_2->vertex_pointer->tv;
				lolo2.local_12 = &(pVert_2->vertex_pointer->color);
				pVert_2->r = bp20->int_to_float[lolo2.local_12->c.r];
				pVert_2->g = bp20->int_to_float[lolo2.local_12->c.g];
				pVert_2->b = bp20->int_to_float[lolo2.local_12->c.b];
				pVert_2->color.bgra = lolo2.local_12->bgra;
				pVert_2->converted = 0;
			}
			if(pVert_3->visible == 0) {//else 006B8E6B
				pVert_3->u = pVert_3->vertex_pointer->tu;
				pVert_3->v = pVert_3->vertex_pointer->tv;
				lolo2.local_13 = &(pVert_3->vertex_pointer->color);
				pVert_3->r = bp20->int_to_float[lolo2.local_13->c.r];
				pVert_3->g = bp20->int_to_float[lolo2.local_13->c.g];
				pVert_3->b = bp20->int_to_float[lolo2.local_13->c.b];
				pVert_3->color.bgra = lolo2.local_13->bgra;
				pVert_3->converted = 0;
			}
			//-- --
			if(lolo.or_clip & BIT(CLIP_8))
				C_006ACF74(pVert_1, pVert_2, pVert_3, CLIP_NEAR, lolo2.local_10, bp20);
			else if(lolo.or_clip & BIT(CLIP_FAR))
				C_006ACF74(pVert_1, pVert_2, pVert_3, CLIP_FAR, lolo2.local_10, bp20);
			else
				C_006ACF74(pVert_1, pVert_2, pVert_3, CLIP_NEAR, lolo2.local_10, bp20);
			//-- --
			lolo2.dwCount = lolo2.local_10->f_12ec;
			if(lolo2.dwCount >= 3) {//else 006B8FBC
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
				for(lolo2.i = 0; lolo2.i < lolo2.dwCount; lolo2.i ++) {
					lolo2.local_14 = lolo2.local_10->f_12f0[lolo2.i];
					//
					//
					//
					//
					C_006B8A7D(lolo2.local_14, lolo.local_5, &(bp20->triangle_type_data), bp20);
					//
				}//end for
				lolo2.pIndices = D_00919800;
				for(lolo2.i = lolo2.dwCount - 2; lolo2.i > 0; lolo2.i --) {
					C_006B8C11(0, no_cull, lolo2.local_10->f_12f0[lolo2.pIndices[0]], lolo2.local_10->f_12f0[lolo2.pIndices[1]], lolo2.local_10->f_12f0[lolo2.pIndices[2]], lolo.local_7, bp20);
					lolo2.pIndices += 3;
				}//end for
			}
		}
//006B8FBC goto 006B91ED
	} else {
		struct {
			int *pIndices;//local_31
			struct t_SW_Vertex *local_30;
			int i;//local_29
			struct t_SW_Vertex *local_28[8];//bp_70
			int dwCount;//local_20
			struct t_SW_TriangleClip *local_19;
			struct t_SW_Vertex *local_18;
			int dwIsVisible;//local_17
		}lolo2;

		if(CHECK_TRIANGLE_ORIENTATION(pVert_1, pVert_2, pVert_3)) {
			lolo2.dwIsVisible = 1;
		} else if(no_cull) {
			SWAP(pVert_1, pVert_3, lolo2.local_18);
			lolo2.dwIsVisible = 1;
		} else {
			lolo2.dwIsVisible = 0;
		}
		if(lolo2.dwIsVisible) {//else 006B91ED
			//-- (for debug) --
			if(0) {
				lolo.local_6->screen_coordinates[0] = pVert_1;
				lolo.local_6->screen_coordinates[1] = pVert_2;
				lolo.local_6->screen_coordinates[2] = pVert_3;
				C_0067F705(0xffff, lolo.local_6, lolo.local_2);//draw triangle[debug]
			}
			//-- --
			lolo2.local_19 = &(bp20->triangle_clip);
			//-- --
			C_006ACE26(lolo.or_clip, pVert_1, pVert_2, pVert_3, CLIP_BOTTOM, lolo2.local_19);
			//-- --
			lolo2.dwCount = lolo2.local_19->f_12ec;
			if(lolo2.dwCount >= 3) {//else 006B91ED
				lolo.local_6->screen_coordinates[0] = pVert_1;
				lolo.local_6->screen_coordinates[1] = pVert_2;
				lolo.local_6->screen_coordinates[2] = pVert_3;
				if(pVert_1->visible == 0)
					lolo.local_7->vertex_conversion_function(pVert_1, bp20);
				if(pVert_2->visible == 0)
					lolo.local_7->vertex_conversion_function(pVert_2, bp20);
				if(pVert_3->visible == 0)
					lolo.local_7->vertex_conversion_function(pVert_3, bp20);
				lolo.local_7->initialize_function(lolo.local_4, lolo.local_8, lolo.local_6);
				for(lolo2.i = 0; lolo2.i < lolo2.dwCount; lolo2.i ++) {
					lolo2.local_30 = lolo2.local_19->f_12f0[lolo2.i];
					if(lolo2.local_30->visible) {
						lolo2.local_28[lolo2.i] = lolo2.local_30;
					} else {
						lolo.local_7->clip_vertex_function(lolo.local_4, lolo.local_8, pVert_1, lolo2.local_30, bp20);
						lolo2.local_28[lolo2.i] = lolo2.local_30;
					}
				}//end for
				lolo2.pIndices = D_00919800;
				for(lolo2.i = lolo2.dwCount - 2; lolo2.i > 0; lolo2.i --) {
					lolo.local_7->draw_triangle_function(lolo2.local_28[lolo2.pIndices[0]], lolo2.local_28[lolo2.pIndices[1]], lolo2.local_28[lolo2.pIndices[2]], lolo.local_7, bp20);
					lolo2.pIndices += 3;
				}//end for
			}
		}
	}
}
