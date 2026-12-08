/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\psx.cpp"

#include "../ff7.h"

#include <math.h>

#define _CIcos cos
#define _CIsin sin
#define _CIatan2 atan2
#define _CItan tan
#define _CIatan atan
#define _CIsqrt sqrt
////////////////////////////////////////
struct t_local_60_or_5c {
	/*00*/float f_00;//distance from viewpoint to screen?
	/*04*/char __04[4];//padding?
	/*08*/double f_08;//FoV related?
	/*10*/struct MATRIX f_10;//constant matrix
	/*2e*/char __2e[2];//padding?
	/*30*/int dwCenterX,dwCenterY;
	/*38*/float fCenterX,fCenterY;
	/*40*/int f_40_unused,f_44_unused;//view x,y
	/*48*/int f_48;//LH/RH flag?
	/*4c*/tBGRA f_4c_unused;//BackColor[never read]
	/*50*/tBGRA f_50;//FarColor
	/*54*/float f_54;//"z" result of "RotTransPers_alternate"?
	/*58*/float f_58;//"rhw" result of "RotTransPers_alternate"?
	//int __5c;//padding?
};
////////////////////////////////////////
char D_00D8D488[0x1000];//psx:scratchpad//check
////////////////////////////////////////
struct t_local_60_or_5c D_0090AA90 = {
	1.0f,//distance from viewpoint to screen?
	{0},//padding?
	480.0,//FoV related?
	{0},//constant matrix
	{0},//padding?
	0, 0,//dwCenterX,dwCenterY
	0.0f, 0.0f,//fCenterX,fCenterY
	0, 0,//view x,y
	0,//LH/RH flag?
	{0},//BackColor[never read]
	{0},//FarColor
	0.0f,//"z" result of "RotTransPers"?
	0.0f //"w" result of "RotTransPers"?
	//0//padding?
};

struct t_local_60_or_5c *D_0090AAF0 = &D_0090AA90;
////////////////////////////////////////
/*00661000*/void *psx_getScratchAddr(int bp08) {
	//called with 0, 0x27, 0xc0, 
	return D_00D8D488 + bp08;
}

//psx:get current transformation?
struct MATRIX *C_0066100D() {
	return &(D_0090AAF0->f_10);
}

//psx:get FarColor
tBGRA C_0066101A() {
	return D_0090AAF0->f_50;
}

//psx:D_0090AAF0->f_54 "z"[after RotTransPers_alternate]?
float C_00661027() {
	return D_0090AAF0->f_54;
}

//psx:D_0090AAF0->f_58 "rhw"[after RotTransPers_alternate]?
float C_00661034() {
	return D_0090AAF0->f_58;
}

//[local]short to float
float C_00661041(short bp08) {
	return (float)bp08;
}

//psx:svector to float(1)
void C_00661053(struct SVECTOR *bp08, LPD3DVECTOR bp0c) {
	bp0c->x = C_00661041(bp08->vx);//[local]short to float
	bp0c->y = C_00661041(bp08->vy);//[local]short to float
	bp0c->z = C_00661041(bp08->vz);//[local]short to float
}

//[local]svector to float(2)
void C_00661098(struct SVECTOR *bp08, LPD3DVECTOR bp0c) {
	bp0c->x = bp08->vx;
	bp0c->y = bp08->vy;
	bp0c->z = bp08->vz;
}

//[local]int to float
float C_006610D9(int bp08) {
	return (float)bp08;
}

//psx:vector int to float
void C_006610E1(struct VECTOR *bp08, LPD3DVECTOR bp0c) {
	bp0c->x = C_006610D9(bp08->vx);//[local]int to float
	bp0c->y = C_006610D9(bp08->vy);//[local]int to float
	bp0c->z = C_006610D9(bp08->vz);//[local]int to float
}

//[local]vector fixed to float
void C_00661123(struct VECTOR *bp08, LPD3DVECTOR bp0c) {
	bp0c->x = bp08->vx / 4096.0f;
	bp0c->y = bp08->vy / 4096.0f;
	bp0c->z = bp08->vz / 4096.0f;
}

//[local]vector float to fixed
void C_0066115C(struct VECTOR *bp08, LPD3DVECTOR bp0c) {
	bp08->vx = (int)(bp0c->x * 4096.0f);
	bp08->vy = (int)(bp0c->y * 4096.0f);
	bp08->vz = (int)(bp0c->z * 4096.0f);
}

//psx:vector float to int
void C_006611A4(struct VECTOR *bp08, LPD3DVECTOR bp0c) {
	bp08->vx = (int)bp0c->x;
	bp08->vy = (int)bp0c->y;
	bp08->vz = (int)bp0c->z;
}

//[local]scale PSX to D3D?
float C_006611DA(int bp08) {
	return (float)bp08 / 1.0f;
}

//[local]scale D3D to PSX?
int C_006611E8(float bp08) {
	return (int)(bp08 * 1.0f);
}

/*
	+---+---+---+---+
	|_00|_01|_02| 0 |
	+---+---+---+---+
	|_10|_11|_12| 0 |
	+---+---+---+---+
	|_20|_21|_22| 0 |
	+---+---+---+---+
	| Tx| Ty| Tz| 1 |
	+---+---+---+---+
*/
//psx:transformation to D3DMATRIX(1)
void C_006611FB(struct MATRIX *bp08, LPD3DMATRIX bp0c) {
	bp0c->_11 = (float)bp08->m[0][0] / 4096.0f;
	bp0c->_12 = (float)bp08->m[0][1] / 4096.0f;
	bp0c->_13 = (float)bp08->m[0][2] / 4096.0f;
	bp0c->_14 = 0.0f;

	bp0c->_21 = (float)bp08->m[1][0] / 4096.0f;
	bp0c->_22 = (float)bp08->m[1][1] / 4096.0f;
	bp0c->_23 = (float)bp08->m[1][2] / 4096.0f;
	bp0c->_24 = 0.0f;

	bp0c->_31 = (float)bp08->m[2][0] / 4096.0f;
	bp0c->_32 = (float)bp08->m[2][1] / 4096.0f;
	bp0c->_33 = (float)bp08->m[2][2] / 4096.0f;
	bp0c->_34 = 0.0f;

	//
	//
	//

	bp0c->_41 = C_006611DA(bp08->t[0]);//[local]scale PSX to D3D?
	bp0c->_42 = C_006611DA(bp08->t[1]);//[local]scale PSX to D3D?
	bp0c->_43 = C_006611DA(bp08->t[2]);//[local]scale PSX to D3D?
	bp0c->_44 = 1.0f;
}

/*
+---+---+---+
|_11|_12|_13|
+---+---+---+
|_21|_22|_23| Rotation
+---+---+---+
|_31|_32|_33|
+---+---+---+

+---+---+---+
|_41|_42|_43| Translation
+---+---+---+
*/
//psx:D3DMATRIX to transformation(1)
void C_0066134B(struct MATRIX *bp08, LPD3DMATRIX bp0c) {
	bp08->m[0][0] = (short)(bp0c->_11 * 4096.0f);
	bp08->m[0][1] = (short)(bp0c->_12 * 4096.0f);
	bp08->m[0][2] = (short)(bp0c->_13 * 4096.0f);

	bp08->m[1][0] = (short)(bp0c->_21 * 4096.0f);
	bp08->m[1][1] = (short)(bp0c->_22 * 4096.0f);
	bp08->m[1][2] = (short)(bp0c->_23 * 4096.0f);

	bp08->m[2][0] = (short)(bp0c->_31 * 4096.0f);
	bp08->m[2][1] = (short)(bp0c->_32 * 4096.0f);
	bp08->m[2][2] = (short)(bp0c->_33 * 4096.0f);

	bp08->t[0] = C_006611E8(bp0c->_41);//[local]scale D3D to PSX?
	bp08->t[1] = C_006611E8(bp0c->_42);//[local]scale D3D to PSX?
	bp08->t[2] = C_006611E8(bp0c->_43);//[local]scale D3D to PSX?
}

/*
	+---+---+---+---+
	|_00|_01|_02| Tx|
	+---+---+---+---+
	|_10|_11|_12| Ty|
	+---+---+---+---+
	|_20|_21|_22| Tz|
	+---+---+---+---+
	| 0 | 0 | 0 | 1 |
	+---+---+---+---+
*/
//psx:transformation to D3DMATRIX(2)
void C_00661465(struct MATRIX *bp08, LPD3DMATRIX bp0c) {
	bp0c->_11 = (float)bp08->m[0][0] / 4096.0f;
	bp0c->_12 = (float)bp08->m[0][1] / 4096.0f;
	bp0c->_13 = (float)bp08->m[0][2] / 4096.0f;
	//

	bp0c->_21 = (float)bp08->m[1][0] / 4096.0f;
	bp0c->_22 = (float)bp08->m[1][1] / 4096.0f;
	bp0c->_23 = (float)bp08->m[1][2] / 4096.0f;
	//

	bp0c->_31 = (float)bp08->m[2][0] / 4096.0f;
	bp0c->_32 = (float)bp08->m[2][1] / 4096.0f;
	bp0c->_33 = (float)bp08->m[2][2] / 4096.0f;
	//

	bp0c->_14 = C_006611DA(bp08->t[0]);//[local]scale PSX to D3D?
	bp0c->_24 = C_006611DA(bp08->t[1]);//[local]scale PSX to D3D?
	bp0c->_34 = C_006611DA(bp08->t[2]);//[local]scale PSX to D3D?

	bp0c->_41 = 0.0f;
	bp0c->_42 = 0.0f;
	bp0c->_43 = 0.0f;
	bp0c->_44 = 1.0f;
}

/*
+---+---+---+
|_11|_12|_13|
+---+---+---+
|_21|_22|_23| Rotation
+---+---+---+
|_31|_32|_33|
+---+---+---+

+---+---+---+
|_14|_24|_34| Translation
+---+---+---+
*/
//[local]D3DMATRIX to transformation(2)
void C_006615B5(struct MATRIX *bp08, LPD3DMATRIX bp0c) {
	bp08->m[0][0] = (short)(bp0c->_11 * 4096.0f);
	bp08->m[0][1] = (short)(bp0c->_12 * 4096.0f);
	bp08->m[0][2] = (short)(bp0c->_13 * 4096.0f);

	bp08->m[1][0] = (short)(bp0c->_21 * 4096.0f);
	bp08->m[1][1] = (short)(bp0c->_22 * 4096.0f);
	bp08->m[1][2] = (short)(bp0c->_23 * 4096.0f);

	bp08->m[2][0] = (short)(bp0c->_31 * 4096.0f);
	bp08->m[2][1] = (short)(bp0c->_32 * 4096.0f);
	bp08->m[2][2] = (short)(bp0c->_33 * 4096.0f);

	bp08->t[0] = C_006611E8(bp0c->_14);//[local]scale D3D to PSX?
	bp08->t[1] = C_006611E8(bp0c->_24);//[local]scale D3D to PSX?
	bp08->t[2] = C_006611E8(bp0c->_34);//[local]scale D3D to PSX?
}

/*
+---+---+---+
|_11|_21|_31|
+---+---+---+
|_12|_22|_32| Rotation
+---+---+---+
|_13|_23|_33|
+---+---+---+

+---+---+---+
|_41|_42|_43| Translation
+---+---+---+
*/
//psx:D3DMATRIX to transformation(3)
void C_006616CF(struct MATRIX *bp08, LPD3DMATRIX bp0c) {
	bp08->m[0][0] = (short)(bp0c->_11 * 4096.0f);
	bp08->m[0][1] = (short)(bp0c->_21 * 4096.0f);
	bp08->m[0][2] = (short)(bp0c->_31 * 4096.0f);

	bp08->m[1][0] = (short)(bp0c->_12 * 4096.0f);
	bp08->m[1][1] = (short)(bp0c->_22 * 4096.0f);
	bp08->m[1][2] = (short)(bp0c->_32 * 4096.0f);

	bp08->m[2][0] = (short)(bp0c->_13 * 4096.0f);
	bp08->m[2][1] = (short)(bp0c->_23 * 4096.0f);
	bp08->m[2][2] = (short)(bp0c->_33 * 4096.0f);

	bp08->t[0] = C_006611E8(bp0c->_41);//[local]scale D3D to PSX?
	bp08->t[1] = C_006611E8(bp0c->_42);//[local]scale D3D to PSX?
	bp08->t[2] = C_006611E8(bp0c->_43);//[local]scale D3D to PSX?
}

/*
	+---+---+---+---+
	|_00|_10|_20| 0 |
	+---+---+---+---+
	|_01|_11|_21| 0 |
	+---+---+---+---+
	|_02|_12|_22| 0 |
	+---+---+---+---+
	| Tx| Ty| Tz| 1 |
	+---+---+---+---+
*/
//psx:transformation to D3DMATRIX(3)
void C_006617E9(struct MATRIX *bp08, LPD3DMATRIX bp0c) {
	bp0c->_11 = (float)bp08->m[0][0] / 4096.0f;
	bp0c->_12 = (float)bp08->m[1][0] / 4096.0f;
	bp0c->_13 = (float)bp08->m[2][0] / 4096.0f;
	bp0c->_14 = 0.0f;

	bp0c->_21 = (float)bp08->m[0][1] / 4096.0f;
	bp0c->_22 = (float)bp08->m[1][1] / 4096.0f;
	bp0c->_23 = (float)bp08->m[2][1] / 4096.0f;
	bp0c->_24 = 0.0f;

	bp0c->_31 = (float)bp08->m[0][2] / 4096.0f;
	bp0c->_32 = (float)bp08->m[1][2] / 4096.0f;
	bp0c->_33 = (float)bp08->m[2][2] / 4096.0f;
	bp0c->_34 = 0.0f;

	//
	//
	//

	bp0c->_41 = C_006611DA(bp08->t[0]);//[local]scale PSX to D3D?
	bp0c->_42 = C_006611DA(bp08->t[1]);//[local]scale PSX to D3D?
	bp0c->_43 = C_006611DA(bp08->t[2]);//[local]scale PSX to D3D?
	bp0c->_44 = 1.0f;
}

//psx:identity
void C_00661939(struct MATRIX *bp08) {
	C_006600F2(sizeof(struct MATRIX), bp08);//mem:ZeroMem
	bp08->m[0][0] = 0x1000;
	bp08->m[1][1] = 0x1000;
	bp08->m[2][2] = 0x1000;
}

//psx:set LH/RH flag?
void C_00661966(int bp08) {
	D_0090AAF0->f_48 = bp08;
}

/*00661976*/void psx_SetGeomOffset(int ofx/*bp08*/, int ofy/*bp0c*/) {
	D_0090AAF0->dwCenterX = ofx;
	D_0090AAF0->dwCenterY = ofy;
	//-- --
	D_0090AAF0->fCenterX = (float)ofx;
	D_0090AAF0->fCenterY = (float)ofy;
}

//psx:D_0090AAF0->f_08 = (double)?
void C_006619AA(double bp08) {
	D_0090AAF0->f_08 = bp08;
}

double __006619C0(double bp08, double bp10) {
	return bp08 / (_CItan(dx_mat_degreeToRadian((float)bp10) / 2.0) * 2.0);
}

//[local]compute field of view?
double C_006619EE(double bp08, double bp10) {
	return dx_mat_radianToDegree((float)(_CIatan(bp08 / (2.0 * bp10)) * 2.0));
}

/*00661A1C*/void psx_SetGeomScreen(int h/*bp08*/) {
	struct {
		struct t_aa0 *local_2;
		int local_1;
	}lolo;

	D_0090AAF0->f_00 = (float)h;
	lolo.local_1 = 1;
	if(h) {
		lolo.local_2 = C_00676578();
		if(lolo.local_2) {
			lolo.local_2->fFOV = (float)C_006619EE(D_0090AAF0->f_08, D_0090AAF0->f_00);//[local]compute field of view?
			C_0067CCDE(lolo.local_2->fFOV, lolo.local_2->fNear, lolo.local_2->fFar, lolo.local_2->f_9a8, lolo.local_2->f_9ac, (float)lolo.local_2->dwView_width, (float)lolo.local_2->dwView_height, lolo.local_2);//dx_mat:projection matrix related?
			lolo.local_1 = 0;
		}
	}
	if(lolo.local_1)
		D_0090AAF0->f_00 = 1.0f;
}

/*00661AF1*/void psx_ReadGeomOffset(int *ofx/*bp08*/, int *ofy/*bp0c*/) {
	*ofx = D_0090AAF0->dwCenterX;
	*ofy = D_0090AAF0->dwCenterY;
}

/*00661B12*/int psx_ReadGeomScreen() {
	return (int)D_0090AAF0->f_00;
}

/*00661B23*/void psx_SetGeomOffset_0(int dwX/*bp08*/, int dwY/*bp0c*/) {
	struct t_aa0 *local_1;

	local_1 = C_00676578();
	if(local_1) {
		//-- --
		D_0090AAF0->f_40_unused = dwX;
		D_0090AAF0->f_44_unused = dwY;
		//-- --
		local_1->f_9a8 = (float)dwX;
		local_1->f_9ac = (float)dwY;
	}
}

/*00661B68*/void psx_SetGeomOffset_alt(int dwX/*bp08*/, int dwY/*bp0c*/) {
	struct t_aa0 *local_1;

	local_1 = C_00676578();
	if(local_1) {
		psx_SetGeomOffset_0(dwX, dwY);//psx:SetGeomOffset[alt2]
		C_0067CCDE(local_1->fFOV, local_1->fNear, local_1->fFar, local_1->f_9a8, local_1->f_9ac, (float)local_1->dwView_width, (float)local_1->dwView_height, local_1);//dx_mat:projection matrix related?
	}
}

//psx:read view x,y[uncalled]?
void __00661BE6(int *bp08, int *bp0c) {
	*bp08 = D_0090AAF0->f_40_unused;
	*bp0c = D_0090AAF0->f_44_unused;
}

/*00661C07*/struct VECTOR *psx_ApplyMatrix(struct MATRIX *bp08, struct SVECTOR *bp0c, struct VECTOR *bp10) {
	struct {
		D3DVECTOR local_22;
		D3DMATRIX local_19;
		D3DVECTOR local_3;
	}lolo;

	C_00661098(bp0c, &lolo.local_22);//[local]svector to float(2)
	if(D_0090AAF0->f_48) {
		C_00661465(bp08, &lolo.local_19);//psx:transformation to D3DMATRIX(2)
		fast_multRotByVector(&lolo.local_19, &lolo.local_22, &lolo.local_3);
	} else {
		C_006611FB(bp08, &lolo.local_19);//psx:transformation to D3DMATRIX(1)
		fast_multVectorByRot(&lolo.local_19, &lolo.local_22, &lolo.local_3);
	}
	bp10->vx = (int)lolo.local_3.x;
	bp10->vy = (int)lolo.local_3.y;
	bp10->vz = (int)lolo.local_3.z;

	return bp10;
}

/*00661CA3*/struct VECTOR *psx_ApplyMatrixLV(struct MATRIX *bp08, struct VECTOR *bp0c, struct VECTOR *bp10) {
	struct {
		D3DVECTOR local_22;
		D3DMATRIX local_19;
		D3DVECTOR local_3;
	}lolo;

	C_006610E1(bp0c, &lolo.local_22);//psx:vector int to float
	if(D_0090AAF0->f_48) {
		C_00661465(bp08, &lolo.local_19);//psx:transformation to D3DMATRIX(2)
		fast_multRotByVector(&lolo.local_19, &lolo.local_22, &lolo.local_3);
	} else {
		C_006611FB(bp08, &lolo.local_19);//psx:transformation to D3DMATRIX(1)
		fast_multVectorByRot(&lolo.local_19, &lolo.local_22, &lolo.local_3);
	}
	bp10->vx = (int)lolo.local_3.x;
	bp10->vy = (int)lolo.local_3.y;
	bp10->vz = (int)lolo.local_3.z;

	return bp10;
}

/*00661D3F*/struct SVECTOR *psx_ApplyMatrixSV(struct MATRIX *bp08, struct SVECTOR *bp0c, struct SVECTOR *bp10) {
	struct {
		D3DVECTOR local_22;
		D3DMATRIX local_19;
		D3DVECTOR local_3;
	}lolo;

	C_00661098(bp0c, &lolo.local_22);//[local]svector to float(2)
	if(D_0090AAF0->f_48) {
		C_00661465(bp08, &lolo.local_19);//psx:transformation to D3DMATRIX(2)
		fast_multRotByVector(&lolo.local_19, &lolo.local_22, &lolo.local_3);
	} else {
		C_006611FB(bp08, &lolo.local_19);//psx:transformation to D3DMATRIX(1)
		fast_multVectorByRot(&lolo.local_19, &lolo.local_22, &lolo.local_3);
	}
	bp10->vx = (short)lolo.local_3.x;
	bp10->vy = (short)lolo.local_3.y;
	bp10->vz = (short)lolo.local_3.z;

	return bp10;
}

/*00661DDE*/struct VECTOR *psx_ApplyRotMatrix(struct SVECTOR *bp08, struct VECTOR *bp0c) {
	struct {
		D3DVECTOR local_22;
		D3DMATRIX local_19;
		D3DVECTOR local_3;
	}lolo;

	C_00661053(bp08, &lolo.local_22);//psx:svector to float(1)
	if(D_0090AAF0->f_48) {
		C_00661465(&(D_0090AAF0->f_10), &lolo.local_19);//psx:transformation to D3DMATRIX(2)
		fast_multRotByVector(&lolo.local_19, &lolo.local_22, &lolo.local_3);
	} else {
		C_006611FB(&(D_0090AAF0->f_10), &lolo.local_19);//psx:transformation to D3DMATRIX(1)
		fast_multVectorByRot(&lolo.local_19, &lolo.local_22, &lolo.local_3);
	}
	bp0c->vx = (int)lolo.local_3.x;
	bp0c->vy = (int)lolo.local_3.y;
	bp0c->vz = (int)lolo.local_3.z;

	return bp0c;
}

/*00661E85*/struct MATRIX *psx_CompMatrix(struct MATRIX *bp08, struct MATRIX *bp0c, struct MATRIX *bp10) {
	struct {
		D3DMATRIX local_48;
		D3DMATRIX local_32;
		D3DMATRIX local_16;
	}lolo;

	if(D_0090AAF0->f_48) {
		C_00661465(bp08, &lolo.local_48);//psx:transformation to D3DMATRIX(2)
		C_00661465(bp0c, &lolo.local_32);//psx:transformation to D3DMATRIX(2)
		//
		fast_MatrixMultiplication4x4(&lolo.local_48, &lolo.local_32, &lolo.local_16);
		//
		//
		//
		C_006615B5(bp10, &lolo.local_16);//[local]D3DMATRIX to transformation(2)
	} else {
		C_006611FB(bp08, &lolo.local_48);//psx:transformation to D3DMATRIX(1)
		C_006611FB(bp0c, &lolo.local_32);//psx:transformation to D3DMATRIX(1)
		//
		fast_MatrixMultiplication4x4(&lolo.local_48, &lolo.local_32, &lolo.local_16);
		//
		//
		//
		C_0066134B(bp10, &lolo.local_16);//psx:D3DMATRIX to transformation(1)
	}

	return bp10;
}

/*00661F36*/struct MATRIX *psx_MulMatrix(struct MATRIX *bp08, struct MATRIX *bp0c) {
	struct {
		D3DMATRIX local_48;
		D3DMATRIX local_32;
		D3DMATRIX local_16;
	}lolo;

	if(D_0090AAF0->f_48) {
		C_00661465(bp08, &lolo.local_48);//psx:transformation to D3DMATRIX(2)
		C_00661465(bp0c, &lolo.local_32);//psx:transformation to D3DMATRIX(2)
		fast_MatrixResetTrans(&lolo.local_16);
		fast_MatrixMultiplication3x3(&lolo.local_48, &lolo.local_32, &lolo.local_16);
		lolo.local_16._14 = (float)bp08->t[0];
		lolo.local_16._24 = (float)bp08->t[1];
		lolo.local_16._34 = (float)bp08->t[2];
		C_006615B5(bp08, &lolo.local_16);//[local]D3DMATRIX to transformation(2)
	} else {
		C_006611FB(bp08, &lolo.local_48);//psx:transformation to D3DMATRIX(1)
		C_006611FB(bp0c, &lolo.local_32);//psx:transformation to D3DMATRIX(1)
		fast_MatrixResetTrans(&lolo.local_16);
		fast_MatrixMultiplication3x3(&lolo.local_48, &lolo.local_32, &lolo.local_16);
		lolo.local_16._41 = (float)bp08->t[0];
		lolo.local_16._42 = (float)bp08->t[1];
		lolo.local_16._43 = (float)bp08->t[2];
		C_0066134B(bp08, &lolo.local_16);//psx:D3DMATRIX to transformation(1)
	}

	return bp08;
}

/*00662035*/struct MATRIX *psx_MulMatrix0(struct MATRIX *bp08, struct MATRIX *bp0c, struct MATRIX *bp10) {
	struct {
		D3DMATRIX local_48;
		D3DMATRIX local_32;
		D3DMATRIX local_16;
	}lolo;

	if(D_0090AAF0->f_48) {
		C_00661465(bp08, &lolo.local_48);//psx:transformation to D3DMATRIX(2)
		C_00661465(bp0c, &lolo.local_32);//psx:transformation to D3DMATRIX(2)
		fast_MatrixResetTrans(&lolo.local_16);
		fast_MatrixMultiplication3x3(&lolo.local_48, &lolo.local_32, &lolo.local_16);
		lolo.local_16._14 = (float)bp10->t[0];
		lolo.local_16._24 = (float)bp10->t[1];
		lolo.local_16._34 = (float)bp10->t[2];
		C_006615B5(bp10, &lolo.local_16);//[local]D3DMATRIX to transformation(2)
	} else {
		C_006611FB(bp08, &lolo.local_48);//psx:transformation to D3DMATRIX(1)
		C_006611FB(bp0c, &lolo.local_32);//psx:transformation to D3DMATRIX(1)
		fast_MatrixResetTrans(&lolo.local_16);
		fast_MatrixMultiplication3x3(&lolo.local_48, &lolo.local_32, &lolo.local_16);
		lolo.local_16._41 = (float)bp10->t[0];
		lolo.local_16._42 = (float)bp10->t[1];
		lolo.local_16._43 = (float)bp10->t[2];
		C_0066134B(bp10, &lolo.local_16);//psx:D3DMATRIX to transformation(1)
	}

	return bp10;
}

/*00662134*/struct MATRIX *psx_MulMatrix2(struct MATRIX *bp08, struct MATRIX *bp0c) {
	struct {
		D3DMATRIX local_48;
		D3DMATRIX local_32;
		D3DMATRIX local_16;
	}lolo;

	if(D_0090AAF0->f_48) {
		C_00661465(bp08, &lolo.local_48);//psx:transformation to D3DMATRIX(2)
		C_00661465(bp0c, &lolo.local_32);//psx:transformation to D3DMATRIX(2)
		fast_MatrixResetTrans(&lolo.local_16);
		fast_MatrixMultiplication3x3(&lolo.local_48, &lolo.local_32, &lolo.local_16);
		lolo.local_16._14 = (float)bp0c->t[0];
		lolo.local_16._24 = (float)bp0c->t[1];
		lolo.local_16._34 = (float)bp0c->t[2];
		C_006615B5(bp0c, &lolo.local_16);//[local]D3DMATRIX to transformation(2)
	} else {
		C_006611FB(bp08, &lolo.local_48);//psx:transformation to D3DMATRIX(1)
		C_006611FB(bp0c, &lolo.local_32);//psx:transformation to D3DMATRIX(1)
		fast_MatrixResetTrans(&lolo.local_16);
		fast_MatrixMultiplication3x3(&lolo.local_48, &lolo.local_32, &lolo.local_16);
		lolo.local_16._41 = (float)bp0c->t[0];
		lolo.local_16._42 = (float)bp0c->t[1];
		lolo.local_16._43 = (float)bp0c->t[2];
		C_0066134B(bp0c, &lolo.local_16);//psx:D3DMATRIX to transformation(1)
	}

	return bp0c;
}

/*00662233*/struct MATRIX *psx_MulRotMatrix(struct MATRIX *bp08) {
	struct {
		D3DMATRIX local_48;
		D3DMATRIX local_32;
		D3DMATRIX local_16;
	}lolo;

	if(D_0090AAF0->f_48) {
		C_00661465(&(D_0090AAF0->f_10), &lolo.local_48);//psx:transformation to D3DMATRIX(2)
		C_00661465(bp08, &lolo.local_32);//psx:transformation to D3DMATRIX(2)
		fast_MatrixResetTrans(&lolo.local_16);
		fast_MatrixMultiplication3x3(&lolo.local_48, &lolo.local_32, &lolo.local_16);
		lolo.local_16._14 = (float)bp08->t[0];
		lolo.local_16._24 = (float)bp08->t[1];
		lolo.local_16._34 = (float)bp08->t[2];
		C_006615B5(bp08, &lolo.local_16);//[local]D3DMATRIX to transformation(2)
	} else {
		C_006611FB(&(D_0090AAF0->f_10), &lolo.local_48);//psx:transformation to D3DMATRIX(1)
		C_006611FB(bp08, &lolo.local_32);//psx:transformation to D3DMATRIX(1)
		fast_MatrixResetTrans(&lolo.local_16);
		fast_MatrixMultiplication3x3(&lolo.local_48, &lolo.local_32, &lolo.local_16);
		lolo.local_16._41 = (float)bp08->t[0];
		lolo.local_16._42 = (float)bp08->t[1];
		lolo.local_16._43 = (float)bp08->t[2];
		C_0066134B(bp08, &lolo.local_16);//psx:D3DMATRIX to transformation(1)
	}

	return bp08;
}

/*0066233D*/struct MATRIX *psx_MulRotMatrix0(struct MATRIX *bp08, struct MATRIX *bp0c) {
	struct {
		D3DMATRIX local_48;
		D3DMATRIX local_32;
		D3DMATRIX local_16;
	}lolo;

	if(D_0090AAF0->f_48) {
		C_00661465(&(D_0090AAF0->f_10), &lolo.local_48);//psx:transformation to D3DMATRIX(2)
		C_00661465(bp08, &lolo.local_32);//psx:transformation to D3DMATRIX(2)
		fast_MatrixResetTrans(&lolo.local_16);
		fast_MatrixMultiplication3x3(&lolo.local_48, &lolo.local_32, &lolo.local_16);
		lolo.local_16._14 = (float)bp0c->t[0];
		lolo.local_16._24 = (float)bp0c->t[1];
		lolo.local_16._34 = (float)bp0c->t[2];
		C_006615B5(bp0c, &lolo.local_16);//[local]D3DMATRIX to transformation(2)
	} else {
		C_006611FB(&(D_0090AAF0->f_10), &lolo.local_48);//psx:transformation to D3DMATRIX(1)
		C_006611FB(bp08, &lolo.local_32);//psx:transformation to D3DMATRIX(1)
		fast_MatrixResetTrans(&lolo.local_16);
		fast_MatrixMultiplication3x3(&lolo.local_48, &lolo.local_32, &lolo.local_16);
		lolo.local_16._41 = (float)bp0c->t[0];
		lolo.local_16._42 = (float)bp0c->t[1];
		lolo.local_16._43 = (float)bp0c->t[2];
		C_0066134B(bp0c, &lolo.local_16);//psx:D3DMATRIX to transformation(1)
	}

	return bp0c;
}

/*00662447*/void psx_PopMatrix() {
	struct {
		void *local_3;
		struct MATRIX *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.local_1) {
		lolo.local_3 = C_006A2A22(lolo.local_1->f_918); lolo.local_2 = (struct MATRIX *)lolo.local_3;//stack:pop
		if(lolo.local_2)
			D_0090AAF0->f_10 = *lolo.local_2;
	}
}

/*00662499*/void psx_PushMatrix() {
	struct {
		void *local_3;
		struct MATRIX *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.local_1) {
		C_006A29E4(lolo.local_1->f_918);//stack:push
		lolo.local_3 = C_006A2A73(lolo.local_1->f_918); lolo.local_2 = (struct MATRIX *)lolo.local_3;//stack:peek
		if(lolo.local_2)
			*lolo.local_2 = D_0090AAF0->f_10;
	}
}

/*006624FD*/int psx_rcos(int bp08) {
	return (int)(_CIcos(dx_mat_degreeToRadian(bp08 * (360.0f / 4096.0f))) * 4096.0);
}

int __00662527(int bp08) {
	return psx_rcos(bp08);
}

/*00662538*/int psx_rsin(int bp08) {
	return (int)(_CIsin(dx_mat_degreeToRadian(bp08 * (360.0f / 4096.0f))) * 4096.0);
}

int __00662562(int bp08) {
	return psx_rsin(bp08);
}

/*00662573*/int psx_ratan2(int bp08, int bp0c) {
#pragma pack(1)
	struct {
		int local_3;
		double local_2;
	}lolo;
#pragma pack()

	lolo.local_2 = _CIatan2((double)bp08, (double)bp0c);
	lolo.local_3 = (int)(dx_mat_radianToDegree((float)lolo.local_2) * (4096.0f / 360.0f));

	return lolo.local_3;
}

/*006625AB*/struct MATRIX *psx_RotMatrixX(int bp08, struct MATRIX *bp0c) {
	struct {
		D3DMATRIX local_48;
		D3DMATRIX local_32;
		D3DMATRIX local_16;
	}lolo;

	if(D_0090AAF0->f_48) {
		C_00661465(bp0c, &lolo.local_48);//psx:transformation to D3DMATRIX(2)
		C_0067BF2B(bp08 * (360.0f / 4096.0f), &lolo.local_32);//dx_mat:x_rotate(2)
		fast_MatrixMultiplication3x3(&lolo.local_32, &lolo.local_48, &lolo.local_16);
		fast_MatrixResetTrans(&lolo.local_16);
		lolo.local_16._14 = (float)bp0c->t[0];
		lolo.local_16._24 = (float)bp0c->t[1];
		lolo.local_16._34 = (float)bp0c->t[2];
		C_006615B5(bp0c, &lolo.local_16);//[local]D3DMATRIX to transformation(2)
	} else {
		C_006611FB(bp0c, &lolo.local_48);//psx:transformation to D3DMATRIX(1)
		C_0067BE13(bp08 * (360.0f / 4096.0f), &lolo.local_32);//dx_mat:x_rotate(1)
		fast_MatrixMultiplication3x3(&lolo.local_48, &lolo.local_32, &lolo.local_16);
		fast_MatrixResetTrans(&lolo.local_16);
		lolo.local_16._41 = (float)bp0c->t[0];
		lolo.local_16._42 = (float)bp0c->t[1];
		lolo.local_16._43 = (float)bp0c->t[2];
		C_0066134B(bp0c, &lolo.local_16);//psx:D3DMATRIX to transformation(1)
	}

	return bp0c;
}

/*006626BC*/struct MATRIX *psx_RotMatrixY(int bp08, struct MATRIX *bp0c) {
	struct {
		D3DMATRIX local_48;
		D3DMATRIX local_32;
		D3DMATRIX local_16;
	}lolo;

	if(D_0090AAF0->f_48) {
		C_00661465(bp0c, &lolo.local_48);//psx:transformation to D3DMATRIX(2)
		C_0067BF89(bp08 * (360.0f / 4096.0f), &lolo.local_32);//dx_mat:y_rotate(2)
		fast_MatrixMultiplication3x3(&lolo.local_32, &lolo.local_48, &lolo.local_16);
		fast_MatrixResetTrans(&lolo.local_16);
		lolo.local_16._14 = (float)bp0c->t[0];
		lolo.local_16._24 = (float)bp0c->t[1];
		lolo.local_16._34 = (float)bp0c->t[2];
		C_006615B5(bp0c, &lolo.local_16);//[local]D3DMATRIX to transformation(2)
	} else {
		C_006611FB(bp0c, &lolo.local_48);//psx:transformation to D3DMATRIX(1)
		C_0067BE71(bp08 * (360.0f / 4096.0f), &lolo.local_32);//dx_mat:y_rotate(1)
		fast_MatrixMultiplication3x3(&lolo.local_48, &lolo.local_32, &lolo.local_16);
		fast_MatrixResetTrans(&lolo.local_16);
		lolo.local_16._41 = (float)bp0c->t[0];
		lolo.local_16._42 = (float)bp0c->t[1];
		lolo.local_16._43 = (float)bp0c->t[2];
		C_0066134B(bp0c, &lolo.local_16);//psx:D3DMATRIX to transformation(1)
	}

	return bp0c;
}

/*006627CD*/struct MATRIX *psx_RotMatrixZ(int bp08, struct MATRIX *bp0c) {
	struct {
		D3DMATRIX local_48;
		D3DMATRIX local_32;
		D3DMATRIX local_16;
	}lolo;

	if(D_0090AAF0->f_48) {
		C_00661465(bp0c, &lolo.local_48);//psx:transformation to D3DMATRIX(2)
		C_0067BFE6(bp08 * (360.0f / 4096.0f), &lolo.local_32);//dx_mat:z_rotate(2)
		fast_MatrixMultiplication3x3(&lolo.local_32, &lolo.local_48, &lolo.local_16);
		fast_MatrixResetTrans(&lolo.local_16);
		lolo.local_16._14 = (float)bp0c->t[0];
		lolo.local_16._24 = (float)bp0c->t[1];
		lolo.local_16._34 = (float)bp0c->t[2];
		C_006615B5(bp0c, &lolo.local_16);//[local]D3DMATRIX to transformation(2)
	} else {
		C_006611FB(bp0c, &lolo.local_48);//psx:transformation to D3DMATRIX(1)
		C_0067BECE(bp08 * (360.0f / 4096.0f), &lolo.local_32);//dx_mat:z_rotate(1)
		fast_MatrixMultiplication3x3(&lolo.local_48, &lolo.local_32, &lolo.local_16);
		fast_MatrixResetTrans(&lolo.local_16);
		lolo.local_16._41 = (float)bp0c->t[0];
		lolo.local_16._42 = (float)bp0c->t[1];
		lolo.local_16._43 = (float)bp0c->t[2];
		C_0066134B(bp0c, &lolo.local_16);//psx:D3DMATRIX to transformation(1)
	}

	return bp0c;
}

//_XYZ
/*006628DE*/struct MATRIX *psx_RotMatrix(struct SVECTOR *bp08, struct MATRIX *bp0c) {
	struct {
		D3DMATRIX pMatRotXY;//local_80
		D3DMATRIX pMatRotX;//local_64
		D3DMATRIX pMatRotZ;//local_48
		D3DMATRIX pMatRotXYZ;//local_32
		D3DMATRIX pMatRotY;//local_16
	}lolo;

	if(D_0090AAF0->f_48) {
		C_0067BF2B(bp08->vx * (360.0f / 4096.0f), &lolo.pMatRotX);//dx_mat:x_rotate(2)
		C_0067BF89(bp08->vy * (360.0f / 4096.0f), &lolo.pMatRotY);//dx_mat:y_rotate(2)
		C_0067BFE6(bp08->vz * (360.0f / 4096.0f), &lolo.pMatRotZ);//dx_mat:z_rotate(2)
		fast_MatrixMultiplication3x3(&lolo.pMatRotX, &lolo.pMatRotY, &lolo.pMatRotXY);
		fast_MatrixMultiplication3x3(&lolo.pMatRotXY, &lolo.pMatRotZ, &lolo.pMatRotXYZ);
		fast_MatrixResetTrans(&lolo.pMatRotXYZ);
		lolo.pMatRotXYZ._14 = (float)bp0c->t[0];
		lolo.pMatRotXYZ._24 = (float)bp0c->t[1];
		lolo.pMatRotXYZ._34 = (float)bp0c->t[2];
		C_006615B5(bp0c, &lolo.pMatRotXYZ);//[local]D3DMATRIX to transformation(2)
	} else {
		C_0067BE13(bp08->vx * (360.0f / 4096.0f), &lolo.pMatRotX);//dx_mat:x_rotate(1)
		C_0067BE71(bp08->vy * (360.0f / 4096.0f), &lolo.pMatRotY);//dx_mat:y_rotate(1)
		C_0067BECE(bp08->vz * (360.0f / 4096.0f), &lolo.pMatRotZ);//dx_mat:z_rotate(1)
		fast_MatrixMultiplication3x3(&lolo.pMatRotX, &lolo.pMatRotY, &lolo.pMatRotXY);
		fast_MatrixMultiplication3x3(&lolo.pMatRotXY, &lolo.pMatRotZ, &lolo.pMatRotXYZ);
		fast_MatrixResetTrans(&lolo.pMatRotXYZ);
		lolo.pMatRotXYZ._41 = (float)bp0c->t[0];
		lolo.pMatRotXYZ._42 = (float)bp0c->t[1];
		lolo.pMatRotXYZ._43 = (float)bp0c->t[2];
		C_0066134B(bp0c, &lolo.pMatRotXYZ);//psx:D3DMATRIX to transformation(1)
	}

	return bp0c;
}

/*00662AD8*/struct MATRIX *psx_RotMatrixYXZ(struct SVECTOR *bp08, struct MATRIX *bp0c) {
	struct {
		D3DMATRIX pMatRotYX;//local_80
		D3DMATRIX pMatRotX;//local_64
		D3DMATRIX pMatRotZ;//local_48
		D3DMATRIX pMatRotYXZ;//local_32
		D3DMATRIX pMatRotY;//local_16
	}lolo;

	if(D_0090AAF0->f_48) {
		C_0067BF2B(bp08->vx * (360.0f / 4096.0f), &lolo.pMatRotX);//dx_mat:x_rotate(2)
		C_0067BF89(bp08->vy * (360.0f / 4096.0f), &lolo.pMatRotY);//dx_mat:y_rotate(2)
		C_0067BFE6(bp08->vz * (360.0f / 4096.0f), &lolo.pMatRotZ);//dx_mat:z_rotate(2)
		fast_MatrixMultiplication3x3(&lolo.pMatRotY, &lolo.pMatRotX, &lolo.pMatRotYX);
		fast_MatrixMultiplication3x3(&lolo.pMatRotYX, &lolo.pMatRotZ, &lolo.pMatRotYXZ);
		fast_MatrixResetTrans(&lolo.pMatRotYXZ);
		lolo.pMatRotYXZ._14 = (float)bp0c->t[0];
		lolo.pMatRotYXZ._24 = (float)bp0c->t[1];
		lolo.pMatRotYXZ._34 = (float)bp0c->t[2];
		C_006615B5(bp0c, &lolo.pMatRotYXZ);//[local]D3DMATRIX to transformation(2)
	} else {
		C_0067BE13(bp08->vx * (360.0f / 4096.0f), &lolo.pMatRotX);//dx_mat:x_rotate(1)
		C_0067BE71(bp08->vy * (360.0f / 4096.0f), &lolo.pMatRotY);//dx_mat:y_rotate(1)
		C_0067BECE(bp08->vz * (360.0f / 4096.0f), &lolo.pMatRotZ);//dx_mat:z_rotate(1)
		fast_MatrixMultiplication3x3(&lolo.pMatRotY, &lolo.pMatRotX, &lolo.pMatRotYX);
		fast_MatrixMultiplication3x3(&lolo.pMatRotYX, &lolo.pMatRotZ, &lolo.pMatRotYXZ);
		fast_MatrixResetTrans(&lolo.pMatRotYXZ);
		lolo.pMatRotYXZ._41 = (float)bp0c->t[0];
		lolo.pMatRotYXZ._42 = (float)bp0c->t[1];
		lolo.pMatRotYXZ._43 = (float)bp0c->t[2];
		C_0066134B(bp0c, &lolo.pMatRotYXZ);//psx:D3DMATRIX to transformation(1)
	}

	return bp0c;
}

/*00662CD2*/struct MATRIX *psx_RotMatrixZYX(struct SVECTOR *bp08, struct MATRIX *bp0c) {
	struct {
		D3DMATRIX pMatRotZY;//local_80
		D3DMATRIX pMatRotX;//local_64
		D3DMATRIX pMatRotZ;//local_48
		D3DMATRIX pMatRotZYX;//local_32
		D3DMATRIX pMatRotY;//local_16
	}lolo;

	if(D_0090AAF0->f_48) {
		C_0067BF2B(bp08->vx * (360.0f / 4096.0f), &lolo.pMatRotX);//dx_mat:x_rotate(2)
		C_0067BF89(bp08->vy * (360.0f / 4096.0f), &lolo.pMatRotY);//dx_mat:y_rotate(2)
		C_0067BFE6(bp08->vz * (360.0f / 4096.0f), &lolo.pMatRotZ);//dx_mat:z_rotate(2)
		fast_MatrixMultiplication3x3(&lolo.pMatRotZ, &lolo.pMatRotY, &lolo.pMatRotZY);
		fast_MatrixMultiplication3x3(&lolo.pMatRotZY, &lolo.pMatRotX, &lolo.pMatRotZYX);
		fast_MatrixResetTrans(&lolo.pMatRotZYX);
		lolo.pMatRotZYX._14 = (float)bp0c->t[0];
		lolo.pMatRotZYX._24 = (float)bp0c->t[1];
		lolo.pMatRotZYX._34 = (float)bp0c->t[2];
		C_006615B5(bp0c, &lolo.pMatRotZYX);//[local]D3DMATRIX to transformation(2)
	} else {
		C_0067BE13(bp08->vx * (360.0f / 4096.0f), &lolo.pMatRotX);//dx_mat:x_rotate(1)
		C_0067BE71(bp08->vy * (360.0f / 4096.0f), &lolo.pMatRotY);//dx_mat:y_rotate(1)
		C_0067BECE(bp08->vz * (360.0f / 4096.0f), &lolo.pMatRotZ);//dx_mat:z_rotate(1)
		fast_MatrixMultiplication3x3(&lolo.pMatRotZ, &lolo.pMatRotY, &lolo.pMatRotZY);
		fast_MatrixMultiplication3x3(&lolo.pMatRotZY, &lolo.pMatRotX, &lolo.pMatRotZYX);
		fast_MatrixResetTrans(&lolo.pMatRotZYX);
		lolo.pMatRotZYX._41 = (float)bp0c->t[0];
		lolo.pMatRotZYX._42 = (float)bp0c->t[1];
		lolo.pMatRotZYX._43 = (float)bp0c->t[2];
		C_0066134B(bp0c, &lolo.pMatRotZYX);//psx:D3DMATRIX to transformation(1)
	}

	return bp0c;
}

/*00662ECC*/void psx_RotTrans(struct SVECTOR *bp08, struct VECTOR *bp0c, int *bp10) {
	struct {
		D3DVECTOR local_22;
		D3DMATRIX local_19;
		D3DVECTOR local_3;
	}lolo;

	if(D_0090AAF0->f_48) {
		C_00661465(&(D_0090AAF0->f_10), &lolo.local_19);//psx:transformation to D3DMATRIX(2)
		C_00661098(bp08, &lolo.local_22);//[local]svector to float(2)
		fast_multRotByVector(&lolo.local_19, &lolo.local_22, &lolo.local_3);
	} else {
		C_006611FB(&(D_0090AAF0->f_10), &lolo.local_19);//psx:transformation to D3DMATRIX(1)
		C_00661098(bp08, &lolo.local_22);//[local]svector to float(2)
		fast_multVectorByRot(&lolo.local_19, &lolo.local_22, &lolo.local_3);
	}
	bp0c->vx = (int)lolo.local_3.x + D_0090AAF0->f_10.t[0];
	bp0c->vy = (int)lolo.local_3.y + D_0090AAF0->f_10.t[1];
	bp0c->vz = (int)lolo.local_3.z + D_0090AAF0->f_10.t[2];

	*bp10 = 0;
}

/*00662FA3*/void psx_RotTransSV(struct SVECTOR *bp08, struct SVECTOR *bp0c, int *bp10) {
	struct {
		D3DVECTOR local_22;
		D3DMATRIX local_19;
		D3DVECTOR local_3;
	}lolo;

	if(D_0090AAF0->f_48) {
		C_00661465(&(D_0090AAF0->f_10), &lolo.local_19);//psx:transformation to D3DMATRIX(2)
		C_00661098(bp08, &lolo.local_22);//[local]svector to float(2)
		fast_multRotByVector(&lolo.local_19, &lolo.local_22, &lolo.local_3);
	} else {
		C_006611FB(&(D_0090AAF0->f_10), &lolo.local_19);//psx:transformation to D3DMATRIX(1)
		C_00661098(bp08, &lolo.local_22);//[local]svector to float(2)
		fast_multVectorByRot(&lolo.local_19, &lolo.local_22, &lolo.local_3);
	}
	bp0c->vx = (int)lolo.local_3.x + D_0090AAF0->f_10.t[0];
	bp0c->vy = (int)lolo.local_3.y + D_0090AAF0->f_10.t[1];
	bp0c->vz = (int)lolo.local_3.z + D_0090AAF0->f_10.t[2];

	*bp10 = 0;
}

/*0066307D*/int psx_RotTransPers(struct SVECTOR *bp08, int *bp0c/*sxy*/, int *bp10/*p:depth cueing?*/, int *bp14/*flag*/) {
	struct {
		D3DVECTOR local_26;
		D3DMATRIX local_23;
		float fResZ;//local_7
		float fResY;//local_6
		float fResX;//local_5
		int dwRet;
		D3DVECTOR local_3;
	}lolo;

	C_00661098(bp08, &lolo.local_26);//[local]svector to float(2)
	C_00661465(&(D_0090AAF0->f_10), &lolo.local_23);//psx:transformation to D3DMATRIX(2)
	//
	fast_multRotByVector(&lolo.local_23, &lolo.local_26, &lolo.local_3);
	lolo.fResX = D_0090AAF0->f_10.t[0] + lolo.local_3.x;
	lolo.fResY = D_0090AAF0->f_10.t[1] + lolo.local_3.y;
	lolo.fResZ = D_0090AAF0->f_10.t[2] + lolo.local_3.z;
	if(lolo.fResZ != 0.0f) {
		((short *)bp0c)[0] = (short)((lolo.fResX * D_0090AAF0->f_00) / lolo.fResZ + D_0090AAF0->fCenterX);
		((short *)bp0c)[1] = (short)((lolo.fResY * D_0090AAF0->f_00) / lolo.fResZ + D_0090AAF0->fCenterY);
		//
		//
		lolo.dwRet = (int)(lolo.fResZ * 0.25);
	} else {
		lolo.dwRet = 0;
	}
	*bp10 = 0;
	*bp14 = 0;

	return lolo.dwRet;
}

//psx:...[called by ad_data.cpp only]
void C_0066316F(int dwX/*bp08*/, int dwY/*bp0c*/, int dwZ/*bp10*/, struct MATRIX *bp14, LPD3DVECTOR bp18, struct SVECTOR *bp1c) {
	struct {
		//D3DMATRIX local_38;
		D3DVECTOR local_22;
		D3DMATRIX local_19;
		float fZ;//local_3
		float fY;//local_2
		float fX;//local_1
	}lolo;

	lolo.fZ = (float)(dwZ * 4);
	lolo.fX = (dwX - D_0090AAF0->fCenterX) * lolo.fZ / D_0090AAF0->f_00;
	lolo.fY = (dwY - D_0090AAF0->fCenterY) * lolo.fZ / D_0090AAF0->f_00;
	lolo.local_22.x = lolo.fX - bp14->t[0];
	lolo.local_22.y = lolo.fY - bp14->t[1];
	lolo.local_22.z = lolo.fZ - bp14->t[2];
	C_00661465(bp14, &lolo.local_19);//psx:transformation to D3DMATRIX(2)
	if(0) {
		D3DMATRIX local_38;

		C_0067D80A(&lolo.local_19, &local_38);//dx_mat:compute matrix inverse
		fast_multRotByVector(&local_38, &lolo.local_22, bp18);
	} else {
		C_0067C383(&lolo.local_19);//dx_mat:transpose matrix 4x4[no copy]
		fast_multRotByVector(&lolo.local_19, &lolo.local_22, bp18);
	}
	//-- integer result[unused] --
	bp1c->vx = (short)bp18->x;
	bp1c->vy = (short)bp18->y;
	bp1c->vz = (short)bp18->z;
}

/*0066327E*/int psx_RotTransPers_alt(struct SVECTOR *bp08, int *bp0c/*sxy*/, int *bp10/*p:depth cueing?*/, int *bp14/*flag*/) {
	struct {
		D3DVECTOR local_28;
		D3DMATRIX local_25;
		struct tVECTOR_F4 local_9;
		//
		//
		int dwRet;
		struct tVECTOR_F4 local_4;
	}lolo;

	//
	C_006617E9(&(D_0090AAF0->f_10), &lolo.local_25);//psx:transformation to D3DMATRIX(3)
	C_00661098(bp08, &lolo.local_28);//[local]svector to float(2)
	//
	//
	//
	//
	if(C_0067CE9D(&lolo.local_25, &lolo.local_28, &lolo.local_4, &lolo.local_9)) {
		((short *)bp0c)[0] = (short)lolo.local_9.x;
		((short *)bp0c)[1] = (short)lolo.local_9.y;
		D_0090AAF0->f_54 = lolo.local_9.z;
		D_0090AAF0->f_58 = lolo.local_9.w;
		lolo.dwRet = (int)(lolo.local_4.z * 0.25);
	} else {
		lolo.dwRet = 0;
	}
	*bp10 = 0;
	*bp14 = 0;

	return lolo.dwRet;
}

/*0066332E*/void psx_SetBackColor(unsigned char rbk/*bp08*/, unsigned char gbk/*bp0c*/, unsigned char bbk/*bp10*/) {
	D_0090AAF0->f_4c_unused.c.r = rbk;
	D_0090AAF0->f_4c_unused.c.g = gbk;
	D_0090AAF0->f_4c_unused.c.b = bbk;
	D_0090AAF0->f_4c_unused.c.a = 0xff;
}

/*0066335F*/void psx_SetFarColor(int rfc/*bp08*/, int gfc/*bp0c*/, int bfc/*bp10*/) {
	D_0090AAF0->f_50.c.r = rfc;
	D_0090AAF0->f_50.c.g = gfc;
	D_0090AAF0->f_50.c.b = bfc;
	D_0090AAF0->f_50.c.a = 0xff;
}

/*
     [0] [1] [2]
      x   x   x
    +---+---+---+---+
    |   |   |   |///|
    +---+---+---+---+
    |   |   |   |///|
    +---+---+---+---+
    |   |   |   |///|
    +---+---+---+---+
    |///|///|///|///|
    +---+---+---+---+
*/
/*00663390*/struct MATRIX *psx_ScaleMatrix(struct MATRIX *bp08, struct VECTOR *bp0c) {
	struct {
		D3DVECTOR local_19;
		D3DMATRIX local_16;
	}lolo;

	if(D_0090AAF0->f_48) {
		C_00661465(bp08, &lolo.local_16);//psx:transformation to D3DMATRIX(2)
		C_00661123(bp0c, &lolo.local_19);//[local]vector fixed to float
		lolo.local_16._11 *= lolo.local_19.x; lolo.local_16._21 *= lolo.local_19.x; lolo.local_16._31 *= lolo.local_19.x;
		lolo.local_16._12 *= lolo.local_19.y; lolo.local_16._22 *= lolo.local_19.y; lolo.local_16._32 *= lolo.local_19.y;
		lolo.local_16._13 *= lolo.local_19.z; lolo.local_16._23 *= lolo.local_19.z; lolo.local_16._33 *= lolo.local_19.z;
		C_006615B5(bp08, &lolo.local_16);//[local]D3DMATRIX to transformation(2)
	} else {
		C_006611FB(bp08, &lolo.local_16);//psx:transformation to D3DMATRIX(1)
		C_00661123(bp0c, &lolo.local_19);//[local]vector fixed to float
		lolo.local_16._11 *= lolo.local_19.x; lolo.local_16._21 *= lolo.local_19.x; lolo.local_16._31 *= lolo.local_19.x;
		lolo.local_16._12 *= lolo.local_19.y; lolo.local_16._22 *= lolo.local_19.y; lolo.local_16._32 *= lolo.local_19.y;
		lolo.local_16._13 *= lolo.local_19.z; lolo.local_16._23 *= lolo.local_19.z; lolo.local_16._33 *= lolo.local_19.z;
		C_0066134B(bp08, &lolo.local_16);//psx:D3DMATRIX to transformation(1)
	}

	return bp08;
}

/*
    +---+---+---+---+
[0]x|   |   |   |///|
    +---+---+---+---+
[1]x|   |   |   |///|
    +---+---+---+---+
[2]x|   |   |   |///|
    +---+---+---+---+
    |///|///|///|///|
    +---+---+---+---+
*/
/*006634B3*/struct MATRIX *psx_ScaleMatrixL(struct MATRIX *bp08, struct VECTOR *bp0c) {
	struct {
		D3DVECTOR local_19;
		D3DMATRIX local_16;
	}lolo;

	if(D_0090AAF0->f_48) {
		C_00661465(bp08, &lolo.local_16);//psx:transformation to D3DMATRIX(2)
		C_00661123(bp0c, &lolo.local_19);//[local]vector fixed to float
		lolo.local_16._11 *= lolo.local_19.x; lolo.local_16._12 *= lolo.local_19.x; lolo.local_16._13 *= lolo.local_19.x;
		lolo.local_16._21 *= lolo.local_19.y; lolo.local_16._22 *= lolo.local_19.y; lolo.local_16._23 *= lolo.local_19.y;
		lolo.local_16._31 *= lolo.local_19.z; lolo.local_16._32 *= lolo.local_19.z; lolo.local_16._33 *= lolo.local_19.z;
		C_006615B5(bp08, &lolo.local_16);//[local]D3DMATRIX to transformation(2)
	} else {
		C_006611FB(bp08, &lolo.local_16);//psx:transformation to D3DMATRIX(1)
		C_00661123(bp0c, &lolo.local_19);//[local]vector fixed to float
		lolo.local_16._11 *= lolo.local_19.x; lolo.local_16._12 *= lolo.local_19.x; lolo.local_16._13 *= lolo.local_19.x;
		lolo.local_16._21 *= lolo.local_19.y; lolo.local_16._22 *= lolo.local_19.y; lolo.local_16._23 *= lolo.local_19.y;
		lolo.local_16._31 *= lolo.local_19.z; lolo.local_16._32 *= lolo.local_19.z; lolo.local_16._33 *= lolo.local_19.z;
		C_0066134B(bp08, &lolo.local_16);//psx:D3DMATRIX to transformation(1)
	}

	return bp08;
}

/*006635D6*/void psx_ReadRotMatrix(struct MATRIX *bp08) {
	bp08->m[0][0] = D_0090AAF0->f_10.m[0][0]; bp08->m[0][1] = D_0090AAF0->f_10.m[0][1]; bp08->m[0][2] = D_0090AAF0->f_10.m[0][2];
	bp08->m[1][0] = D_0090AAF0->f_10.m[1][0]; bp08->m[1][1] = D_0090AAF0->f_10.m[1][1]; bp08->m[1][2] = D_0090AAF0->f_10.m[1][2];
	bp08->m[2][0] = D_0090AAF0->f_10.m[2][0]; bp08->m[2][1] = D_0090AAF0->f_10.m[2][1]; bp08->m[2][2] = D_0090AAF0->f_10.m[2][2];
}

/*00663673*/void psx_SetRotMatrix(struct MATRIX *bp08) {
	D_0090AAF0->f_10.m[0][0] = bp08->m[0][0]; D_0090AAF0->f_10.m[0][1] = bp08->m[0][1]; D_0090AAF0->f_10.m[0][2] = bp08->m[0][2];
	D_0090AAF0->f_10.m[1][0] = bp08->m[1][0]; D_0090AAF0->f_10.m[1][1] = bp08->m[1][1]; D_0090AAF0->f_10.m[1][2] = bp08->m[1][2];
	D_0090AAF0->f_10.m[2][0] = bp08->m[2][0]; D_0090AAF0->f_10.m[2][1] = bp08->m[2][1]; D_0090AAF0->f_10.m[2][2] = bp08->m[2][2];
}

/*00663707*/void psx_SetTransMatrix(struct MATRIX *bp08) {
	D_0090AAF0->f_10.t[0] = bp08->t[0];
	D_0090AAF0->f_10.t[1] = bp08->t[1];
	D_0090AAF0->f_10.t[2] = bp08->t[2];
}

/*00663736*/int psx_SquareRoot0(int bp08) {
	return (int)_CIsqrt((double)bp08);
}

/*00663748*/int psx_SquareRoot12(int bp08) {
	return (int)(_CIsqrt(bp08 / 4096.0f) * 4096.0);
}

/*00663766*/struct MATRIX *psx_TransMatrix(struct MATRIX *bp08, struct VECTOR *bp0c) {
	bp08->t[0] = bp0c->vx;
	bp08->t[1] = bp0c->vy;
	bp08->t[2] = bp0c->vz;

	return bp08;
}

/*00663791*/struct MATRIX *psx_TransposeMatrix(struct MATRIX *bp08, struct MATRIX *bp0c) {
	struct MATRIX local_8;

	local_8 = *bp08;
	bp0c->m[0][0] = local_8.m[0][0]; bp0c->m[0][1] = local_8.m[1][0]; bp0c->m[0][2] = local_8.m[2][0];
	bp0c->m[1][0] = local_8.m[0][1]; bp0c->m[1][1] = local_8.m[1][1]; bp0c->m[1][2] = local_8.m[2][1];
	bp0c->m[2][0] = local_8.m[0][2]; bp0c->m[2][1] = local_8.m[1][2]; bp0c->m[2][2] = local_8.m[2][2];

	return bp0c;
}

//psx:TransposeMatrix()+TransMatrix()[for chocobo]
struct MATRIX *C_00663813(struct MATRIX *bp08, struct MATRIX *bp0c) {
	struct MATRIX local_8;

	//-- psx_TransposeMatrix --
	local_8 = *bp08;
	bp0c->m[0][0] = local_8.m[0][0]; bp0c->m[0][1] = local_8.m[1][0]; bp0c->m[0][2] = local_8.m[2][0];
	bp0c->m[1][0] = local_8.m[0][1]; bp0c->m[1][1] = local_8.m[1][1]; bp0c->m[1][2] = local_8.m[2][1];
	bp0c->m[2][0] = local_8.m[0][2]; bp0c->m[2][1] = local_8.m[1][2]; bp0c->m[2][2] = local_8.m[2][2];
	//-- psx_TransMatrix --
	bp0c->t[0] = local_8.t[0];
	bp0c->t[1] = local_8.t[1];
	bp0c->t[2] = local_8.t[2];

	return bp0c;
}

/*006638B0*/int psx_VectorNormal(struct VECTOR *bp08, struct VECTOR *bp0c) {
	struct {
		float fZ;//local_5
		float fY;//local_4
		float fLenInv;//local_3
		float fX;//local_2
		float fResult;//local_1
	}lolo;

	lolo.fX = (float)bp08->vx;
	lolo.fY = (float)bp08->vy;
	lolo.fZ = (float)bp08->vz;
	lolo.fLenInv =
	lolo.fResult = lolo.fX * lolo.fX + lolo.fY * lolo.fY + lolo.fZ * lolo.fZ;
	lolo.fLenInv = _CIsqrt(lolo.fLenInv);
	if(lolo.fLenInv > 0.0f) {
		lolo.fLenInv = 4096.0f / lolo.fLenInv;
		bp0c->vx = (int)(lolo.fX * lolo.fLenInv);
		bp0c->vy = (int)(lolo.fY * lolo.fLenInv);
		bp0c->vz = (int)(lolo.fZ * lolo.fLenInv);
	} else {
		bp0c->vx = 0;
		bp0c->vy = 0;
		bp0c->vz = 0;
	}

	return (int)lolo.fResult;
}

/*00663973*/int psx_VectorNormalS(struct VECTOR *bp08, struct SVECTOR *bp0c) {
	struct {
		float fZ;//local_5
		float fY;//local_4
		float fLenInv;//local_3
		float fX;//local_2
		float fResult;//local_1
	}lolo;

	lolo.fX = (float)bp08->vx;
	lolo.fY = (float)bp08->vy;
	lolo.fZ = (float)bp08->vz;
	lolo.fLenInv =
	lolo.fResult = lolo.fX * lolo.fX + lolo.fY * lolo.fY + lolo.fZ * lolo.fZ;
	lolo.fLenInv = _CIsqrt(lolo.fLenInv);
	if(lolo.fLenInv > 0.0f) {
		lolo.fLenInv = 1.0f / lolo.fLenInv;
		bp0c->vx = (short)(lolo.fX * lolo.fLenInv * 4096.0f);
		bp0c->vy = (short)(lolo.fY * lolo.fLenInv * 4096.0f);
		bp0c->vz = (short)(lolo.fZ * lolo.fLenInv * 4096.0f);
	} else {
		bp0c->vx = 0;
		bp0c->vy = 0;
		bp0c->vz = 0;
	}

	return (int)lolo.fResult;
}

/*00663A48*/int psx_VectorNormalSS(struct SVECTOR *bp08, struct SVECTOR *bp0c) {
	struct {
		float fZ;//local_5
		float fY;//local_4
		float fLenInv;//local_3
		float fX;//local_2
		float fResult;//local_1
	}lolo;

	lolo.fX = (float)bp08->vx;
	lolo.fY = (float)bp08->vy;
	lolo.fZ = (float)bp08->vz;
	lolo.fLenInv = 
	lolo.fResult = lolo.fX * lolo.fX + lolo.fY * lolo.fY + lolo.fZ * lolo.fZ;
	lolo.fLenInv = _CIsqrt(lolo.fLenInv);
	if(lolo.fLenInv > 0.0f) {
		lolo.fLenInv = 1.0f / lolo.fLenInv;
		bp0c->vx = (short)(lolo.fX * lolo.fLenInv * 4096.0f);
		bp0c->vy = (short)(lolo.fY * lolo.fLenInv * 4096.0f);
		bp0c->vz = (short)(lolo.fZ * lolo.fLenInv * 4096.0f);
	} else {
		bp0c->vx = 0;
		bp0c->vy = 0;
		bp0c->vz = 0;
	}

	return (int)lolo.fResult;
}

/*00663B32*/void psx_OuterProduct0(struct VECTOR *bp08, struct VECTOR *bp0c, struct VECTOR *bp10) {
	struct {
		D3DVECTOR local_9;
		D3DVECTOR local_6;
		D3DVECTOR local_3;
	}lolo;

	C_006610E1(bp08, &lolo.local_9);//psx:vector int to float
	C_006610E1(bp0c, &lolo.local_3);//psx:vector int to float
	lolo.local_6.x = lolo.local_9.y * lolo.local_3.z - lolo.local_9.z * lolo.local_3.y;
	lolo.local_6.y = lolo.local_9.z * lolo.local_3.x - lolo.local_9.x * lolo.local_3.z;
	lolo.local_6.z = lolo.local_9.x * lolo.local_3.y - lolo.local_9.y * lolo.local_3.x;
	C_006611A4(bp10, &lolo.local_6);//psx:vector float to int
}

/*00663B9F*/void psx_OuterProduct12(struct VECTOR *bp08, struct VECTOR *bp0c, struct VECTOR *bp10) {
	struct {
		D3DVECTOR local_9;
		D3DVECTOR local_6;
		D3DVECTOR local_3;
	}lolo;

	C_00661123(bp08, &lolo.local_9);//[local]vector fixed to float
	C_00661123(bp0c, &lolo.local_3);//[local]vector fixed to float
	lolo.local_6.x = lolo.local_9.y * lolo.local_3.z - lolo.local_9.z * lolo.local_3.y;
	lolo.local_6.y = lolo.local_9.z * lolo.local_3.x - lolo.local_9.x * lolo.local_3.z;
	lolo.local_6.z = lolo.local_9.x * lolo.local_3.y - lolo.local_9.y * lolo.local_3.x;
	C_0066115C(bp10, &lolo.local_6);//[local]vector float to fixed
}

int __00663C0C(int bp08) {
	return bp08;
}

int __00663C14() {
	return 0;
}

//[battle]
/*00663C1B*/void psx_ResetGraph(int _p08) {
}

//[battle]
/*00663C20*/void psx_PadStop() {
}

//[battle]
/*00663C25*/void psx_StopCallback() {
}

//[battle]
/*00663C2A*/void psx_SystemError(/*try with "char"*/int _p08, int _p0c) {
}

//looks like "RotTrans"?
void __00663C2F(struct SVECTOR *bp08, struct VECTOR *bp0c, int *bp10) {
	struct {
		D3DVECTOR local_7;
		D3DVECTOR local_4;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	*bp10 = 0;
	C_00661053(bp08, &lolo.local_7);//psx:svector to float(1)
	fast_multVectorByRot(lolo.local_1->f_2fc, &lolo.local_7, &lolo.local_4);
	lolo.local_4.x += lolo.local_1->f_2fc->_41;
	lolo.local_4.y += lolo.local_1->f_2fc->_42;
	lolo.local_4.z += lolo.local_1->f_2fc->_43;
	C_006611A4(bp0c, &lolo.local_4);//psx:vector float to int
}

////////////////////////////////////////
//see render.cpp for functions looking like the ones below
////////////////////////////////////////

//looks like a smaller "struct t_render_14"
struct t_psx_0c {//size 0xc
	/*00*/unsigned short wFlags;
	/*02*/unsigned short wScaling;
	/*04*/const char *f_04;//.SPT file path?
	/*08*/const char *f_08;//texture or RSD file path?
};

//looks like a smaller "struct t_render_0c"
struct t_psx_08 {//size 8
	union {
		//-- struct t_psx_10::wFlag BIT(9) on --
		struct {
			/*00*/struct t_shp_30 *f_00;
			/*04*/struct t_dx_sfx_e0 *f_04;
		}type_1;
		//-- struct t_psx_10::wFlag BIT(9) off --
		struct {
			/*00*/struct t_rsd_0c *f_00;
			/*04*/struct t_rsd_0c *f_04;
		}type_2;
		//-- --
	};
};

//looks like a smaller "struct t_render_24"
struct t_psx_10 {//size 0x10
	/*00*/int dwCount;//for f_0c
	/*04*/const char *f_04;
	/*08*/struct t_psx_0c *f_08;
	/*0c*/struct t_psx_08 *f_0c;
};

//psx:release "struct t_psx_10 *"
void C_00663CBA(struct t_psx_10 *bp08) {
	struct {
		int i;//local_4
		struct t_psx_0c *local_3;
		struct t_psx_08 *local_2;
		struct t_aa0 *local_1;
	}lolo;

	if(bp08) {
		if(bp08->f_0c) {//else 00663D9F
			lolo.local_1 = C_00676578();
			lolo.local_3 = bp08->f_08;
			lolo.local_2 = bp08->f_0c;
			for(lolo.i = 0; lolo.i < bp08->dwCount; lolo.i ++) {
				if(lolo.local_3->wFlags & BIT(9)) {
					C_006A2E34(&(lolo.local_2->type_1.f_00));//shp:release SPT?
					C_00671082(&(lolo.local_2->type_1.f_04));//dx_sfx:release "struct t_dx_sfx_e0 **"
				} else {
					C_006746D3(&(lolo.local_2->type_2.f_00), lolo.local_1);//rsd:...
					if(lolo.local_3->wFlags & BIT(12))
						C_006746D3(&(lolo.local_2->type_2.f_04), lolo.local_1);//rsd:...
				}
				lolo.local_3 ++;
				lolo.local_2 ++;
			}
			mem_free(bp08->f_0c, __FF7FILE__, 0x696);
		}
		mem_free(bp08, __FF7FILE__, 0x699);
	}
}

void __00663DB9(struct t_psx_10 **bp08) {
	if(bp08 && *bp08) {
		C_00663CBA(*bp08);//psx:release "struct t_psx_10 *"
		*bp08 = 0;
	}
}

//psx:create "struct t_psx_10 *"
struct t_psx_10 *__00663DE3(const char *szDir/*bp08*/, int dwCount/*bp0c*/, struct t_psx_0c *bp10) {
	struct {
		int local_37;
		int i;//local_36
		struct t_rsd_74 *local_35;
		struct t_psx_0c *local_34;
		struct t_psx_08 *local_33;
		struct t_rsd_74 local_32;
		struct t_aa0 *local_3;
		int dwError;//local_2
		struct t_psx_10 *local_1;
	}lolo;

	lolo.dwError = 1;
	lolo.local_1 = (struct t_psx_10 *)mem_calloc(1, sizeof(struct t_psx_10), __FF7FILE__, 0x6ac);
	if(lolo.local_1) {//else 00664079
		lolo.local_1->f_04 = szDir;
		lolo.local_1->dwCount = dwCount;
		lolo.local_1->f_08 = bp10;
		lolo.local_1->f_0c = (struct t_psx_08 *)mem_calloc(lolo.local_1->dwCount, sizeof(struct t_psx_08), __FF7FILE__, 0x6b3);
		if(lolo.local_1->f_0c) {//else 00664079
			lolo.local_3 = C_00676578();
			lolo.local_35 = &lolo.local_32;


			C_0067455E(lolo.local_35);//rsd:init with blend mode 4?
			lolo.local_35->szDir = szDir;
			lolo.local_34 = bp10;
			lolo.local_33 = lolo.local_1->f_0c;
			for(lolo.i = 0; lolo.i < lolo.local_1->dwCount; lolo.i ++) {
				lolo.local_35->dwMtxCount = 0;
				if(lolo.local_34->wFlags & BIT(4))
					lolo.local_35->dwMtxCount = 1;
				//-- blend mode --
				lolo.local_35->fScaling = (float)lolo.local_34->wScaling;
				C_00674659(lolo.local_34->wFlags & 7, lolo.local_35);//rsd:set blend mode?
				//-- --
				if(lolo.local_34->wFlags & BIT(3))
					lolo.local_35->f_1c.f_00 = 1;
				//-- --
				if(lolo.local_34->wFlags & BIT(9)) {//else 00663FF0
					lolo.local_33->type_1.f_00 = C_006A2E56(lolo.local_34->f_04, lolo.local_35);//shp:open SPT file?
					if(lolo.local_34->wFlags & BIT(10))
						lolo.local_37 = 1;
					else
						lolo.local_37 = 0;
					lolo.local_33->type_1.f_04 = C_006710AC(lolo.local_37, DX_SFX_TYPE_0D, lolo.local_35, lolo.local_34->f_08, lolo.local_3->f_910);//dx_sfx:alloc/create?
				} else {
					lolo.local_33->type_2.f_00 = C_00674A0A(lolo.local_35, lolo.local_34->f_04, lolo.local_3);//rsd:load rsd data(2)?
					if(lolo.local_34->wFlags & BIT(12))
						lolo.local_33->type_2.f_04 = C_00674A0A(lolo.local_35, lolo.local_34->f_08, lolo.local_3);//rsd:load rsd data(2)?
				}
				lolo.local_34 ++;
				lolo.local_33 ++;
			}//end for
			lolo.dwError = 0;
		}
	}
	if(lolo.dwError) {
		C_00663CBA(lolo.local_1);//psx:release "struct t_psx_10 *"
		lolo.local_1 = 0;
	}

	return lolo.local_1;
}

void *__00664099(int bp08, struct t_psx_10 *bp0c) {
	void *local_1;

	local_1 = 0;
	if(bp0c && bp0c->f_0c)
		local_1 = bp0c->f_0c[bp08].type_1.f_00;//or type_2, hard to tell

	return local_1;
}

void *__006640C9(int bp08, struct t_psx_10 *bp0c) {
	void *local_1;

	local_1 = 0;
	if(bp0c && bp0c->f_0c)
		local_1 = bp0c->f_0c[bp08].type_1.f_04;//or type_2, hard to tell

	return local_1;
}

void *__006640FA(int bp08, struct t_psx_10 *bp0c) {
	void *local_1;

	local_1 = 0;
	if(bp0c && bp0c->f_0c)
		local_1 = bp0c->f_0c[bp08].type_2.f_00;//or type_1, hard to tell

	return local_1;
}

void *__0066412A(int bp08, struct t_psx_10 *bp0c) {
	void *local_1;

	local_1 = 0;
	if(bp0c && bp0c->f_0c)
		local_1 = bp0c->f_0c[bp08].type_2.f_04;//or type_1, hard to tell

	return local_1;
}
