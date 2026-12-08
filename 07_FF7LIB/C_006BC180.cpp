/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" -- gradient related

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
//[unused]start gradient
void __006BC180(struct t_SW_Vertex *pVert_1/*bp08*/, struct t_SW_Vertex *pVert_2/*bp0c*/, struct t_SW_Vertex *pVert_3/*bp10*/, struct t_SW_Gradient *bp14) {
	float local_2;
	float local_1;

	bp14->delta_x_21 = pVert_2->x - pVert_1->x;
	bp14->delta_x_31 = pVert_3->x - pVert_1->x;
	bp14->delta_y_21 = pVert_2->y - pVert_1->y;
	bp14->delta_y_31 = pVert_3->y - pVert_1->y;
	local_1 = bp14->delta_x_21 * bp14->delta_y_31;
	local_2 = bp14->delta_x_31 * bp14->delta_y_21;
	bp14->x_gradient_factor = 1.0f / (local_1 - local_2);
	bp14->y_gradient_factor = 1.0f / (local_2 - local_1);
}

//start gradient
void C_006BC20E(struct t_SW_Vertex *pVert_1/*bp08*/, struct t_SW_Vertex *pVert_2/*bp0c*/, struct t_SW_Vertex *pVert_3/*bp10*/, struct t_SW_Gradient *bp14) {
	float local_2;
	float local_1;

	bp14->delta_x_21 = pVert_2->x - pVert_1->x;
	bp14->delta_x_31 = pVert_3->x - pVert_1->x;
	bp14->delta_y_21 = pVert_2->y - pVert_1->y;
	bp14->delta_y_31 = pVert_3->y - pVert_1->y;
	local_1 = bp14->delta_x_21 * bp14->delta_y_31;
	local_2 = bp14->delta_x_31 * bp14->delta_y_21;
	bp14->x_gradient_factor = 1.0f / (local_1 - local_2);
	bp14->y_gradient_factor = 1.0f / (local_2 - local_1);
}

//compute x gradient
float C_006BC29C(float bp08, float bp0c, struct t_SW_Gradient *bp10) {
	return (bp08 * bp10->delta_y_31 - bp0c * bp10->delta_y_21) * bp10->x_gradient_factor;
}

//compute y gradient
float C_006BC2BB(float bp08, float bp0c, struct t_SW_Gradient *bp10) {
	return (bp08 * bp10->delta_x_31 - bp0c * bp10->delta_x_21) * bp10->y_gradient_factor;
}
