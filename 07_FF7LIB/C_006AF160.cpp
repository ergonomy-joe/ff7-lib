/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" -- creates "c:/lib/h/graphics/sw/offset.hpp" file

#include "../ff7.h"
#include "sw.h"

#include <stddef.h>
////////////////////////////////////////
char D_00917D88[] = "\n";
char D_00917D90[] = "ERROR: OFFSET \x7 \n";
////////////////////////////////////////
//make define string(1)?
void C_006AF160(const char *bp08, int bp0c, char *bp10) {
	sprintf(bp10, "#define %s %d \n", bp08, bp0c);
}

//make define string(2)?
void C_006AF17E(const char *bp08, int bp0c, char *bp10) {
	sprintf(bp10, "#define %s %d \n", bp08, bp0c);
}

//[unused]produce Header files
void __006AF19C() {
	struct {
		struct t_dx_dbg_14 *local_52;
		const char *local_51;
		char local_50[200];
	}lolo;

	lolo.local_51 = "c:/lib/h/graphics/sw/offset.hpp";
	_unlink(lolo.local_51);
	lolo.local_52 = dx_dbg_fopen(lolo.local_51);
	if(lolo.local_52) {//else 006B1CA0
		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("APPLICATION_GRAPHICS_PITCH_OFFSET", offsetof(struct t_aa0, f_79c.dwPitch)/*0x7a4*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("APPLICATION_GRAPHICS_PIXEL_ADDRESS_OFFSET", offsetof(struct t_aa0, f_79c.pPixels)/*0x7a8*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);
	
		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("BYTE_RGBA_COLOR_RED_OFFSET",   offsetof(tBGRA, c.r), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("BYTE_RGBA_COLOR_GREEN_OFFSET", offsetof(tBGRA, c.g), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("BYTE_RGBA_COLOR_BLUE_OFFSET",  offsetof(tBGRA, c.b), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("BYTE_RGBA_COLOR_ALPHA_OFFSET", offsetof(tBGRA, c.a), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);

		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("FP_32_DECIMAL_OFFSET", offsetof(struct tFP_32, decimal), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("FP_32_INTEGER_OFFSET", offsetof(struct tFP_32, integer), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);

		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("MATRIX_11", offsetof(D3DMATRIX, _11), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("MATRIX_12", offsetof(D3DMATRIX, _12), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("MATRIX_13", offsetof(D3DMATRIX, _13), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("MATRIX_14", offsetof(D3DMATRIX, _14), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("MATRIX_21", offsetof(D3DMATRIX, _21), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("MATRIX_22", offsetof(D3DMATRIX, _22), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("MATRIX_23", offsetof(D3DMATRIX, _23), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("MATRIX_24", offsetof(D3DMATRIX, _24), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("MATRIX_31", offsetof(D3DMATRIX, _31), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("MATRIX_32", offsetof(D3DMATRIX, _32), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("MATRIX_33", offsetof(D3DMATRIX, _33), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("MATRIX_34", offsetof(D3DMATRIX, _34), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("MATRIX_41", offsetof(D3DMATRIX, _41), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("MATRIX_42", offsetof(D3DMATRIX, _42), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("MATRIX_43", offsetof(D3DMATRIX, _43), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("MATRIX_44", offsetof(D3DMATRIX, _44), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);

		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("GRADIENT_DELTA_X_21", offsetof(struct t_SW_Gradient, delta_x_21)/*0x00*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DELTA_X_31", offsetof(struct t_SW_Gradient, delta_x_31)/*0x04*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DELTA_Y_21", offsetof(struct t_SW_Gradient, delta_y_21)/*0x08*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DELTA_Y_31", offsetof(struct t_SW_Gradient, delta_y_31)/*0x0c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_X_GRADIENT_FACTOR", offsetof(struct t_SW_Gradient, x_gradient_factor)/*0x10*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_Y_GRADIENT_FACTOR", offsetof(struct t_SW_Gradient, y_gradient_factor)/*0x14*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_UNUSED_1", offsetof(struct t_SW_Gradient, unused_1)/*0x18*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_UNUSED_2", offsetof(struct t_SW_Gradient, unused_2)/*0x1c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DZ_DX", offsetof(struct t_SW_Gradient, dz_dx)/*0x20*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DI_DX", offsetof(struct t_SW_Gradient, di_dx)/*0x24*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DR_DX", offsetof(struct t_SW_Gradient, dr_dx)/*0x28*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DG_DX", offsetof(struct t_SW_Gradient, dg_dx)/*0x2c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DB_DX", offsetof(struct t_SW_Gradient, db_dx)/*0x30*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DU_DX", offsetof(struct t_SW_Gradient, du_dx)/*0x34*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DV_DX", offsetof(struct t_SW_Gradient, dv_dx)/*0x38*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DW_DX", offsetof(struct t_SW_Gradient, dw_dx)/*0x3c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DZ_DY", offsetof(struct t_SW_Gradient, dz_dy)/*0x40*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DI_DY", offsetof(struct t_SW_Gradient, di_dy)/*0x44*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DR_DY", offsetof(struct t_SW_Gradient, dr_dy)/*0x48*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DG_DY", offsetof(struct t_SW_Gradient, dg_dy)/*0x4c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DB_DY", offsetof(struct t_SW_Gradient, db_dy)/*0x50*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DU_DY", offsetof(struct t_SW_Gradient, du_dy)/*0x54*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DV_DY", offsetof(struct t_SW_Gradient, dv_dy)/*0x58*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("GRADIENT_DW_DY", offsetof(struct t_SW_Gradient, dw_dy)/*0x5c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);

		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("TRIANGLE_PIXEL_TOTAL_OFFSET", offsetof(struct t_SW_2DTriangle, pixel_total)/*0x000*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_PITCH_OFFSET", offsetof(struct t_SW_2DTriangle, pitch)/*0x004*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_SCREEN_START", offsetof(struct t_SW_2DTriangle, screen_start)/*0x008*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_Y_START", offsetof(struct t_SW_2DTriangle, y_start)/*0x00c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_HEIGHT", offsetof(struct t_SW_2DTriangle, height)/*0x010*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_COLOR", offsetof(struct t_SW_2DTriangle, color)/*0x014*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_X_DECIMAL", offsetof(struct t_SW_2DTriangle, left_x.decimal)/*0x018*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_X_INTEGER", offsetof(struct t_SW_2DTriangle, left_x.integer)/*0x01c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_X_DECIMAL_INTERPOLATION_INCREMENT", offsetof(struct t_SW_2DTriangle, left_x_interpolation_increment.decimal)/*0x020*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_X_INTEGER_INTERPOLATION_INCREMENT", offsetof(struct t_SW_2DTriangle, left_x_interpolation_increment.integer)/*0x024*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_RIGHT_X_DECIMAL", offsetof(struct t_SW_2DTriangle, right_x.decimal)/*0x028*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_RIGHT_X_INTEGER", offsetof(struct t_SW_2DTriangle, right_x.integer)/*0x02c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_RIGHT_X_DECIMAL_INTERPOLATION_INCREMENT", offsetof(struct t_SW_2DTriangle, right_x_interpolation_increment.decimal)/*0x030*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_RIGHT_X_INTEGER_INTERPOLATION_INCREMENT", offsetof(struct t_SW_2DTriangle, right_x_interpolation_increment.integer)/*0x034*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_SCREEN_START_LINE_ADDRESS_OFFSET", offsetof(struct t_SW_2DTriangle, screen_start_line_address)/*0x038*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("TRIANGLE_Z_PITCH", offsetof(struct t_SW_2DTriangle, z_pitch)/*0x03c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_Z_START", offsetof(struct t_SW_2DTriangle, z_start)/*0x040*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_EDGE_Z_DECIMAL", offsetof(struct t_SW_2DTriangle, left_edge_z.decimal)/*0x044*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_EDGE_Z_INTEGER", offsetof(struct t_SW_2DTriangle, left_edge_z.integer)/*0x048*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_EDGE_Z_DECIMAL_INTERPOLATION_INCREMENT", offsetof(struct t_SW_2DTriangle, left_edge_z_interpolation_increment.decimal)/*0x04c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_EDGE_Z_INTEGER_INTERPOLATION_INCREMENT", offsetof(struct t_SW_2DTriangle, left_edge_z_interpolation_increment.integer)/*0x050*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_Z_DECIMAL", offsetof(struct t_SW_2DTriangle, z.decimal)/*0x054*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_Z_INTEGER", offsetof(struct t_SW_2DTriangle, z.integer)/*0x058*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_DZ_DX_DECIMAL", offsetof(struct t_SW_2DTriangle, dz.decimal)/*0x05c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_DZ_DX_INTEGER", offsetof(struct t_SW_2DTriangle, dz.integer)/*0x060*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_Z_LINE_START", offsetof(struct t_SW_2DTriangle, z_line_start)/*0x064*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("TRIANGLE_PIXEL_WIDTH", offsetof(struct t_SW_2DTriangle, pixel_width)/*0x068*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("TRIANGLE_R_DECIMAL", offsetof(struct t_SW_2DTriangle, r.decimal)/*0x08c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_R_INTEGER", offsetof(struct t_SW_2DTriangle, r.integer)/*0x090*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_DR_DX_DECIMAL", offsetof(struct t_SW_2DTriangle, dr_dx.decimal)/*0x094*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_DR_DX_INTEGER", offsetof(struct t_SW_2DTriangle, dr_dx.integer)/*0x098*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_G_DECIMAL", offsetof(struct t_SW_2DTriangle, g.decimal)/*0x09c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_G_INTEGER", offsetof(struct t_SW_2DTriangle, g.integer)/*0x0a0*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_DG_DX_DECIMAL", offsetof(struct t_SW_2DTriangle, dg_dx.decimal)/*0x0a4*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_DG_DX_INTEGER", offsetof(struct t_SW_2DTriangle, dg_dx.integer)/*0x0a8*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_B_DECIMAL", offsetof(struct t_SW_2DTriangle, b.decimal)/*0x0ac*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_B_INTEGER", offsetof(struct t_SW_2DTriangle, b.integer)/*0x0b0*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_DB_DX_DECIMAL", offsetof(struct t_SW_2DTriangle, db_dx.decimal)/*0x0b4*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_DB_DX_INTEGER", offsetof(struct t_SW_2DTriangle, db_dx.integer)/*0x0b8*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_R_DECIMAL", offsetof(struct t_SW_2DTriangle, left_r.decimal)/*0x0bc*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_R_INTEGER", offsetof(struct t_SW_2DTriangle, left_r.integer)/*0x0c0*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_R_DECIMAL_INTERPOLATION_INCREMENT", offsetof(struct t_SW_2DTriangle, left_r_interpolation_increment.decimal)/*0x0c4*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_R_INTEGER_INTERPOLATION_INCREMENT", offsetof(struct t_SW_2DTriangle, left_r_interpolation_increment.integer)/*0x0c8*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_G_DECIMAL", offsetof(struct t_SW_2DTriangle, left_g.decimal)/*0x0cc*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_G_INTEGER", offsetof(struct t_SW_2DTriangle, left_g.integer)/*0x0d0*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_G_DECIMAL_INTERPOLATION_INCREMENT", offsetof(struct t_SW_2DTriangle, left_g_interpolation_increment.decimal)/*0x0d4*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_G_INTEGER_INTERPOLATION_INCREMENT", offsetof(struct t_SW_2DTriangle, left_g_interpolation_increment.integer)/*0x0d8*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_B_DECIMAL", offsetof(struct t_SW_2DTriangle, left_b.decimal)/*0x0dc*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_B_INTEGER", offsetof(struct t_SW_2DTriangle, left_b.integer)/*0x0e0*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_B_DECIMAL_INTERPOLATION_INCREMENT", offsetof(struct t_SW_2DTriangle, left_b_interpolation_increment.decimal)/*0x0e4*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_B_INTEGER_INTERPOLATION_INCREMENT", offsetof(struct t_SW_2DTriangle, left_b_interpolation_increment.integer)/*0x0e8*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("TRIANGLE_U_DECIMAL", offsetof(struct t_SW_2DTriangle, u.decimal)/*0x06c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_U_INTEGER", offsetof(struct t_SW_2DTriangle, u.integer)/*0x070*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_DU_DX_DECIMAL", offsetof(struct t_SW_2DTriangle, du_dx.decimal)/*0x074*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_DU_DX_INTEGER", offsetof(struct t_SW_2DTriangle, du_dx.integer)/*0x078*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_V_DECIMAL", offsetof(struct t_SW_2DTriangle, v.decimal)/*0x07c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_V_INTEGER", offsetof(struct t_SW_2DTriangle, v.integer)/*0x080*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_DV_DX_DECIMAL", offsetof(struct t_SW_2DTriangle, dv_dx.decimal)/*0x084*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_DV_DX_INTEGER", offsetof(struct t_SW_2DTriangle, dv_dx.integer)/*0x088*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_U_DECIMAL", offsetof(struct t_SW_2DTriangle, left_u.decimal)/*0x0ec*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_U_INTEGER", offsetof(struct t_SW_2DTriangle, left_u.integer)/*0x0f0*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_U_DECIMAL_INTERPOLATION_INCREMENT", offsetof(struct t_SW_2DTriangle, left_u_interpolation_increment.decimal)/*0x0f4*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_U_INTEGER_INTERPOLATION_INCREMENT", offsetof(struct t_SW_2DTriangle, left_u_interpolation_increment.integer)/*0x0f8*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_V_DECIMAL", offsetof(struct t_SW_2DTriangle, left_v.decimal)/*0x0fc*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_V_INTEGER", offsetof(struct t_SW_2DTriangle, left_v.integer)/*0x100*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_V_DECIMAL_INTERPOLATION_INCREMENT", offsetof(struct t_SW_2DTriangle, left_v_interpolation_increment.decimal)/*0x104*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LEFT_V_INTEGER_INTERPOLATION_INCREMENT", offsetof(struct t_SW_2DTriangle, left_v_interpolation_increment.integer)/*0x108*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("TRIANGLE_TEXTURE_BIT_WIDTH", offsetof(struct t_SW_2DTriangle, texture_bit_width)/*0x10c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_TEXTURE_WIDTH_MASK", offsetof(struct t_SW_2DTriangle, texture_width_mask)/*0x110*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_TEXTURE_HEIGHT_MASK", offsetof(struct t_SW_2DTriangle, texture_height_mask)/*0x114*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_TEXTURE_ADDRESS", offsetof(struct t_SW_2DTriangle, texture_address)/*0x118*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_LINE_TEXTURE_ADDRESS", offsetof(struct t_SW_2DTriangle, line_texture_address)/*0x130*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_DX_TABLE_ADDRESS_START", offsetof(struct t_SW_2DTriangle, dx_table_address_start)/*0x134*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_DX_TABLE_ADDRESS", offsetof(struct t_SW_2DTriangle, dx_table_address)/*0x138*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_PALETTE_ADDRESS", offsetof(struct t_SW_2DTriangle, palette_address)/*0x11c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_SEMI_TRANSPARENT_PALETTE_ADDRESS", offsetof(struct t_SW_2DTriangle, semi_transparent_palette_address)/*0x120*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("TRIANGLE_RED_TABLE", offsetof(struct t_SW_2DTriangle, red_table)/*0x124*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_GREEN_TABLE", offsetof(struct t_SW_2DTriangle, green_table)/*0x128*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_BLUE_TABLE", offsetof(struct t_SW_2DTriangle, blue_table)/*0x12c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("TRIANGLE_HALF_COLOR_TABLE", offsetof(struct t_SW_2DTriangle, half_color_table)/*0x13c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_SATURATION_TABLE", offsetof(struct t_SW_2DTriangle, saturation_table)/*0x140*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("TRIANGLE_CONSTANT_Z", offsetof(struct t_SW_2DTriangle, constant_z)/*0x144*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_RGBA_COLOR", offsetof(struct t_SW_2DTriangle, rgba_color)/*0x14c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_PIXEL_TO_RGB_TABLE", offsetof(struct t_SW_2DTriangle, pixel_to_rgb_table)/*0x150*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_ALPHA_TABLE", offsetof(struct t_SW_2DTriangle, alpha_table)/*0x154*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_SAVE_ESP", offsetof(struct t_SW_2DTriangle, save_esp)/*0x158*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_ESP", offsetof(struct t_SW_2DTriangle, _esp_)/*0x15c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_ESP_STRUCTURE_OFFSET", offsetof(struct t_SW_2DTriangle, _esp_)/*0x15c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);

		C_006AF160("TRIANGLE_STACK_RED_TABLE", 0x168, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_STACK_GREEN_TABLE", 0x578, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_STACK_BLUE_TABLE", 0x988, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);

		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("VERTEX_X_OFFSET", 0x0, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_Y_OFFSET", 0x4, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_Z_OFFSET", 0x8, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_W_OFFSET", 0xc, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);

		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("SW_VERTEX_X_OFFSET", offsetof(struct t_SW_Vertex, x)/*0x00*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_Y_OFFSET", offsetof(struct t_SW_Vertex, y)/*0x04*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_Z_OFFSET", offsetof(struct t_SW_Vertex, z)/*0x08*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_W_OFFSET", offsetof(struct t_SW_Vertex, w)/*0x0c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_HW_OFFSET", offsetof(struct t_SW_Vertex, hw)/*0x10*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_VIEW_X", offsetof(struct t_SW_Vertex, view.x)/*0x14*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_VIEW_Y", offsetof(struct t_SW_Vertex, view.y)/*0x18*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_VIEW_Z", offsetof(struct t_SW_Vertex, view.z)/*0x1c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_VISIBLE", offsetof(struct t_SW_Vertex, visible)/*0x20*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_CLIP_OFFSET", offsetof(struct t_SW_Vertex, clip)/*0x24*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_PIXEL_X_DECIMAL", offsetof(struct t_SW_Vertex, pixel_x.decimal)/*0x28*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_PIXEL_X_INTEGER", offsetof(struct t_SW_Vertex, pixel_x.integer)/*0x2c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_PIXEL_Y_DECIMAL", offsetof(struct t_SW_Vertex, pixel_y.decimal)/*0x30*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_PIXEL_Y_INTEGER", offsetof(struct t_SW_Vertex, pixel_y.integer)/*0x34*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_VERTEX_POINTER", offsetof(struct t_SW_Vertex, vertex_pointer)/*0x38*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_CONVERTED", offsetof(struct t_SW_Vertex, converted)/*0x3c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_U_OFFSET", offsetof(struct t_SW_Vertex, u)/*0x40*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_V_OFFSET", offsetof(struct t_SW_Vertex, v)/*0x44*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_R_OFFSET", offsetof(struct t_SW_Vertex, r)/*0x48*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_G_OFFSET", offsetof(struct t_SW_Vertex, g)/*0x4c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_B_OFFSET", offsetof(struct t_SW_Vertex, b)/*0x50*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_VERTEX_COLOR_OFFSET", offsetof(struct t_SW_Vertex, color)/*0x54*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);

		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("VERTEX_RENDER_DATA_OR_CLIP", offsetof(struct t_SW_VertexRenderData, or_clip)/*0x00*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_RENDER_DATA_AND_CLIP", offsetof(struct t_SW_VertexRenderData, and_clip)/*0x04*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_RENDER_DATA_MAXIMUM_VERTICES", offsetof(struct t_SW_VertexRenderData, maximum_vertices)/*0x08*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_RENDER_DATA_SW_VERTEX_ARRAY", offsetof(struct t_SW_VertexRenderData, sw_vertex_array)/*0x0c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_RENDER_DATA_VIEW_PIXEL_X", offsetof(struct t_SW_VertexRenderData, view_pixel_x)/*0x14*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_RENDER_DATA_VIEW_PIXEL_Y", offsetof(struct t_SW_VertexRenderData, view_pixel_y)/*0x18*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_RENDER_DATA_VIEW_PIXEL_WIDTH", offsetof(struct t_SW_VertexRenderData, view_pixel_width)/*0x1c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_RENDER_DATA_VIEW_PIXEL_HEIGHT", offsetof(struct t_SW_VertexRenderData, view_pixel_height)/*0x20*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_RENDER_DATA_VIEW_PIXEL_RIGHT", offsetof(struct t_SW_VertexRenderData, view_pixel_right)/*0x24*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_RENDER_DATA_VIEW_PIXEL_BOTTOM", offsetof(struct t_SW_VertexRenderData, view_pixel_bottom)/*0x28*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_RENDER_DATA_WORLD_MATRIX", offsetof(struct t_SW_VertexRenderData, world_matrix)/*0x2c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_RENDER_DATA_SCREEN_MATRIX", offsetof(struct t_SW_VertexRenderData, screen_matrix)/*0x30*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_RENDER_DATA_Z_OFFSET", offsetof(struct t_SW_VertexRenderData, z_offset)/*0x34*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_RENDER_DATA_Z_RESOLUTION", offsetof(struct t_SW_VertexRenderData, z_resolution)/*0x38*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_RENDER_DATA_FLOAT_TEXTURE_WIDTH", offsetof(struct t_SW_VertexRenderData, float_texture_width)/*0x3c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("VERTEX_RENDER_DATA_FLOAT_TEXTURE_HEIGHT", offsetof(struct t_SW_VertexRenderData, float_texture_height)/*0x40*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);

		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("TRIANGLE_TYPE_DATA_TYPE", offsetof(struct t_SW_TriangleTypeData, type)/*0x00*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_TYPE_DATA_PALETTE", offsetof(struct t_SW_TriangleTypeData, palette)/*0x04*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_TYPE_DATA_COLOR_KEY", offsetof(struct t_SW_TriangleTypeData, color_key)/*0x08*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_TYPE_DATA_INITIALIZE_FUNCTION", offsetof(struct t_SW_TriangleTypeData, initialize_function)/*0x0c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_TYPE_DATA_SETUP_FUNCTION", offsetof(struct t_SW_TriangleTypeData, setup_function)/*0x10*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_TYPE_DATA_SETUP_FUNCTION_2", offsetof(struct t_SW_TriangleTypeData, setup_function_2)/*0x14*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_TYPE_DATA_DRAW_FUNCTION", offsetof(struct t_SW_TriangleTypeData, draw_function)/*0x18*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_TYPE_DATA_VISIBLE_VERTEX_CONVERSION_FUNCTION", offsetof(struct t_SW_TriangleTypeData, visible_vertex_conversion_function)/*0x1c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_TYPE_DATA_VERTEX_CONVERSION_FUNCTION", offsetof(struct t_SW_TriangleTypeData, vertex_conversion_function)/*0x20*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_TYPE_DATA_CLIP_VERTEX_FUNCTION", offsetof(struct t_SW_TriangleTypeData, clip_vertex_function)/*0x24*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_TYPE_DATA_DRAW_LINE_FUNCTION", offsetof(struct t_SW_TriangleTypeData, draw_line_function)/*0x28*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_TYPE_DATA_DRAW_TRIANGLE_FUNCTION", offsetof(struct t_SW_TriangleTypeData, draw_triangle_function)/*0x2c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_TYPE_DATA_DYNAMIC_POLYGON_DATA", offsetof(struct t_SW_TriangleTypeData, dynamic_polygon_data)/*0x30*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);

		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("TRIANGLE_EDGE_TOP_INDEX", offsetof(struct t_SW_TriangleEdge, top_index)/*0x00*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_EDGE_BOTTOM_INDEX", offsetof(struct t_SW_TriangleEdge, bottom_index)/*0x04*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_EDGE_DELTA_X",offsetof(struct t_SW_TriangleEdge, delta_x)/*0x08*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_EDGE_POSITIVE_DELTA_Y", offsetof(struct t_SW_TriangleEdge, positive_delta_y)/*0x0c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_EDGE_HEIGHT", offsetof(struct t_SW_TriangleEdge, height)/*0x10*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_EDGE_FLOAT_X_INCREMENT", offsetof(struct t_SW_TriangleEdge, float_x_increment)/*0x14*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("TRIANGLE_EDGE_X_INCREMENT", offsetof(struct t_SW_TriangleEdge, x_increment)/*0x18*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);

		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("SW_TRIANGLE_SCREEN_COORDINATES", offsetof(struct t_SW_Triangle, screen_coordinates)/*0x00*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_TRIANGLE_TOTAL_LEFT_EDGES", offsetof(struct t_SW_Triangle, total_left_edges)/*0x0c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_TRIANGLE_TOTAL_RIGHT_EDGES", offsetof(struct t_SW_Triangle, total_right_edges)/*0x10*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_TRIANGLE_LEFT_EDGES", offsetof(struct t_SW_Triangle, left_edges)/*0x14*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_TRIANGLE_RIGHT_EDGES", offsetof(struct t_SW_Triangle, right_edges)/*0x5c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_TRIANGLE_MAXIMUM_SCAN_WIDTH", offsetof(struct t_SW_Triangle, maximum_scan_width)/*0xa4*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_TRIANGLE_COLOR_KEY_16", offsetof(struct t_SW_Triangle, color_key_16)/*0xa8*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);

		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF160("SW_DATA_LEFT_EDGE_VERTEX_TABLE", offsetof(struct t_SW_Data, left_edge_vertex_table)/*0x00000*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_DATA_RIGHT_EDGE_VERTEX_TABLE", offsetof(struct t_SW_Data, right_edge_vertex_table)/*0x0000c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_DATA_MIDDLE_VERTEX_TABLE", offsetof(struct t_SW_Data, middle_vertex_table)/*0x00018*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_DATA_SW_TRIANGLE", offsetof(struct t_SW_Data, sw_triangle)/*0x00048*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_DATA_GRADIENT", offsetof(struct t_SW_Data, gradient)/*0x000f4*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_DATA_TRIANGLE_TYPE_DATA", offsetof(struct t_SW_Data, triangle_type_data)/*0x00154*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_DATA_VERTEX_RENDER_DATA", offsetof(struct t_SW_Data, vertex_render_data)/*0x0018c*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_DATA_TRIANGLE_CLIP", offsetof(struct t_SW_Data, triangle_clip)/*0x00190*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_DATA_TRIANGLE_CLIP_Z", offsetof(struct t_SW_Data, triangle_clip_z)/*0x01484*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_DATA_SCREEN_MATRIX", offsetof(struct t_SW_Data, screen_matrix)/*0x02778*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_DATA_INT_TO_FLOAT", offsetof(struct t_SW_Data, int_to_float)/*0x027b8*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_DATA_ONE_OVER_FLOAT", offsetof(struct t_SW_Data, one_over_float)/*0x031bc*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_DATA_DX_TABLE", offsetof(struct t_SW_Data, dx_table)/*0x03bc0*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_DATA_DIVIDE_BY_THREE", offsetof(struct t_SW_Data, divide_by_three)/*0x045c4*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_DATA_PIXEL_TO_RGB_TABLE", offsetof(struct t_SW_Data, pixel_to_rgb_table)/*0x048c4*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF160("SW_DATA_ALPHA_TABLE", offsetof(struct t_SW_Data, alpha_table)/*0x448c4*/, lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);

		dx_dbg_fputs(D_00917D88, lolo.local_52);
		C_006AF17E("SW_VERTEX_SIZE", sizeof(struct t_SW_Vertex), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		C_006AF17E("D3D_VERTEX_SIZE", sizeof(D3DVERTEX), lolo.local_50); dx_dbg_fputs(lolo.local_50, lolo.local_52);
		dx_dbg_fputs(D_00917D88, lolo.local_52);

		dx_dbg_fputs(D_00917D88, lolo.local_52);
		dx_dbg_fclose(lolo.local_52);
	}
//006B1CA0
}

//<debug purpose>?
void C_006B1CA4() {
	if(0)
		dx_dbg_puts(D_00917D90);
	if(0)
		dx_dbg_puts(D_00917D90);
	if(0)
		dx_dbg_puts(D_00917D90);
	if(0)
		dx_dbg_puts(D_00917D90);
	if(0)
		dx_dbg_puts(D_00917D90);
	if(0)
		dx_dbg_puts(D_00917D90);
	if(0)
		dx_dbg_puts(D_00917D90);
	if(0)
		dx_dbg_puts(D_00917D90);
	if(0)
		dx_dbg_puts(D_00917D90);
}
