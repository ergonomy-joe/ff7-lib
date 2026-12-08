/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" -- more gradient

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
//compute one edge[unused]
void __006BBDC0(int bp08, int bp0c, struct t_SW_TriangleEdge *bp10, struct t_SW_Triangle *bp14, struct t_SW_Data *bp18) {
	bp10->f_20 = bp14->screen_coordinates[bp0c]->x - bp14->screen_coordinates[bp08]->x;
	bp10->height =
	bp10->positive_delta_y = bp14->screen_coordinates[bp0c]->pixel_y.integer - bp14->screen_coordinates[bp08]->pixel_y.integer;
	bp10->float_x_increment = bp10->f_20 * bp18->one_over_float[bp10->positive_delta_y];
	C_006BBC24(bp10->float_x_increment, &(bp10->x_increment));//float to fixed_32_32[optimized]?
}

//compute one edge
void C_006BBE3D(int bp08, int bp0c, struct t_SW_TriangleEdge *bp10, struct t_SW_Triangle *bp14, struct t_SW_Data *bp18) {
	bp10->delta_x = bp14->screen_coordinates[bp0c]->pixel_x.integer - bp14->screen_coordinates[bp08]->pixel_x.integer;
	bp10->height =
	bp10->positive_delta_y = bp14->screen_coordinates[bp0c]->pixel_y.integer - bp14->screen_coordinates[bp08]->pixel_y.integer;
	if(bp10->delta_x == 0) {
		bp10->float_x_increment = 0;
		bp10->x_increment.integer = 0;
		bp10->x_increment.decimal = 0;
	} else {
		if(bp10->delta_x >= 0)
			bp10->float_x_increment = bp18->int_to_float[bp10->delta_x] * bp18->one_over_float[bp10->positive_delta_y];
		else
			bp10->float_x_increment = - (bp18->int_to_float[-bp10->delta_x] * bp18->one_over_float[bp10->positive_delta_y]);
		C_006BBC24(bp10->float_x_increment, &(bp10->x_increment));//float to fixed_32_32[optimized]?
	}
}

//[TRIANGLE_Z]
void C_006BBF26(float bp08, float bp0c, struct t_SW_Gradient *bp10, struct t_SW_2DTriangle *bp14) {
	float local_1;

	local_1 = bp10->dz_dx * bp08 + bp10->dz_dy;
	C_006BBC24(bp0c, &(bp14->left_edge_z));//float to fixed_32_32[optimized]?
	bp14->left_edge_z.integer += bp14->constant_z;
	bp14->z = bp14->left_edge_z;
	C_006BBC24(local_1, &(bp14->left_edge_z_interpolation_increment));//float to fixed_32_32[optimized]?
}

//[TRIANGLE_R]
void C_006BBF8D(float bp08, float bp0c, struct t_SW_Gradient *bp10, struct t_SW_2DTriangle *bp14) {
	float local_1;

	local_1 = bp10->dr_dx * bp08 + bp10->dr_dy;
	C_006BBC24(bp0c, &(bp14->left_r));//float to fixed_32_32[optimized]?
	bp14->r = bp14->left_r;
	C_006BBC24(local_1, &(bp14->left_r_interpolation_increment));//float to fixed_32_32[optimized]?
}

//[TRIANGLE_G]
void C_006BBFF1(float bp08, float bp0c, struct t_SW_Gradient *bp10, struct t_SW_2DTriangle *bp14) {
	float local_1;

	local_1 = bp10->dg_dx * bp08 + bp10->dg_dy;
	C_006BBC24(bp0c, &(bp14->left_g));//float to fixed_32_32[optimized]?
	bp14->g = bp14->left_g;
	C_006BBC24(local_1, &(bp14->left_g_interpolation_increment));//float to fixed_32_32[optimized]?
}

//[TRIANGLE_B]
void C_006BC055(float bp08, float bp0c, struct t_SW_Gradient *bp10, struct t_SW_2DTriangle *bp14) {
	float local_1;

	local_1 = bp10->db_dx * bp08 + bp10->db_dy;
	C_006BBC24(bp0c, &(bp14->left_b));//float to fixed_32_32[optimized]?
	bp14->b = bp14->left_b;
	C_006BBC24(local_1, &(bp14->left_b_interpolation_increment));//float to fixed_32_32[optimized]?
}

//[TRIANGLE_U]
void C_006BC0B9(float bp08, float bp0c, struct t_SW_Gradient *bp10, struct t_SW_2DTriangle *bp14) {
	float local_1;

	local_1 = bp10->du_dx * bp08 + bp10->du_dy;
	C_006BBC24(bp0c, &(bp14->left_u));//float to fixed_32_32[optimized]?
	bp14->u = bp14->left_u;
	C_006BBC24(local_1, &(bp14->left_u_interpolation_increment));//float to fixed_32_32[optimized]?
}

//[TRIANGLE_V]
void C_006BC117(float bp08, float bp0c, struct t_SW_Gradient *bp10, struct t_SW_2DTriangle *bp14) {
	float local_1;

	local_1 = bp10->dv_dx * bp08 + bp10->dv_dy;
	C_006BBC24(bp0c, &(bp14->left_v));//float to fixed_32_32[optimized]?
	bp14->v = bp14->left_v;
	C_006BBC24(local_1, &(bp14->left_v_interpolation_increment));//float to fixed_32_32[optimized]?
}
