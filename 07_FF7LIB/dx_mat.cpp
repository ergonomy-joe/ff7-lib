/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\dx_mat.cpp"

#include "../ff7.h"
#include "sw.h"

#include <math.h>
////////////////////////////////////////
#define M_PI 3.14159265359

#define _CIcos cos
#define _CIsin sin
#define _CItan tan
////////////////////////////////////////
//[local]
void C_0067A050(LPDIRECT3DMATERIAL bp08) {
	if(bp08)
		bp08->Release();
}

//dx_mat:release material?
void C_0067A067(LPDIRECT3DMATERIAL *bp08) {
	C_0067A050(*bp08);
	*bp08 = 0;
}

//dx_mat:create material?
LPDIRECT3DMATERIAL C_0067A083(struct t_aa0 *bp08) {
	LPDIRECT3DMATERIAL local_1;

	local_1 = 0;
	dx_dbg_Try(bp08->lpD3D->CreateMaterial(&local_1, 0), __FF7FILE__, 0x24);

	return local_1;
}

//dx_mat:release D3DMATERIAL
void __0067A0C3(LPD3DMATERIAL bp08) {
	if(bp08)
		mem_free(bp08, __FF7FILE__, 0x31);
}

//dx_mat:create D3DMATERIAL
LPD3DMATERIAL __0067A0E1() {
	LPD3DMATERIAL local_1;

	local_1 = (LPD3DMATERIAL)mem_calloc(1, sizeof(D3DMATERIAL), __FF7FILE__, 0x39);
	if(local_1) {
		local_1->dwSize = sizeof(D3DMATERIAL);
		local_1->dwRampSize = 1;
	}

	return local_1;
}

//dx_mat:set some D3DMATERIAL content?
//[called with param "1" only]
void C_0067A11B(int bp08, struct fBGRA *bp0c, D3DMATERIAL *bp10) {
	D3DCOLORVALUE *local_1;

	if(bp10) {
		local_1 = 0;
		switch(bp08) {
			case 0: local_1 = &(bp10->ambient); break;
			case 1: local_1 = &(bp10->diffuse); break;
			case 2: local_1 = &(bp10->specular); break;
			case 3: local_1 = &(bp10->emissive); break;
		}//end switch
		if(local_1) {
			local_1->r = (double)bp0c->r;//?
			local_1->g = (double)bp0c->g;//?
			local_1->b = bp0c->b;
			local_1->a = (double)bp0c->a;//?
		}
	}
}

//dx_mat:release "struct tRenderState"
void C_0067A1B6(struct tRenderState *bp08) {
	if(bp08)
		mem_free(bp08, __FF7FILE__, 0x6b);
}

//dx_mat:alloc/init "struct tRenderState"
struct tRenderState *C_0067A1D4() {
	struct tRenderState *local_1;

	local_1 = (struct tRenderState *)mem_calloc(1, sizeof(struct tRenderState), __FF7FILE__, 0x73);
	if(local_1) {
		local_1->f_00 = 1;
		local_1->f_04 = 1;
		local_1->f_0c = 0xffffffff;//all flags on?
		local_1->dwD3DShadeMode = D3DSHADE_GOURAUD;
		local_1->f_28 = 0xffffffff;
		local_1->dwSrcBlend = D3DBLEND_ONE;
		local_1->dwDstBlend = D3DBLEND_ZERO;
		local_1->f_3c = 2;
		local_1->dwBlendMode = BLEND_MODE_4;
	}

	return local_1;
}

/*0067A254*/float dx_mat_degreeToRadian(float bp08) {
	return bp08 * (M_PI / 180.0);
}

/*0067A268*/float dx_mat_radianToDegree(float bp08) {
	return bp08 * (180.0 / M_PI);
}

//dx_mat:"IDirect3DDevice::DeleteMatrix"
void C_0067A27C(D3DMATRIXHANDLE bp08, struct t_aa0 *bp0c) {
	if(bp08 && bp0c && bp0c->lpD3DDevice)
		dx_dbg_Try(bp0c->lpD3DDevice->DeleteMatrix(bp08), __FF7FILE__, 0xa3);
}

//dx_mat:"IDirect3DDevice::CreateMatrix"
D3DMATRIXHANDLE C_0067A2C8(struct t_aa0 *bp08) {
	D3DMATRIXHANDLE local_1;

	local_1 = 0;
	if(bp08 && bp08->lpD3DDevice)
		dx_dbg_Try(bp08->lpD3DDevice->CreateMatrix(&local_1), __FF7FILE__, 0xb2);

	return local_1;
}

//dx_mat:"IDirect3DDevice::SetMatrix"
void C_0067A31B(LPD3DMATRIX bp08, D3DMATRIXHANDLE bp0c,  struct t_aa0 *bp10) {
	if(bp08 && bp0c && bp10)
		dx_dbg_Try(bp10->lpD3DDevice->SetMatrix(bp0c, bp08), __FF7FILE__, 0xcb);
}

//dx_mat:"IDirect3DDevice::GetMatrix"
void __0067A365(LPD3DMATRIX bp08, D3DMATRIXHANDLE bp0c,  struct t_aa0 *bp10) {
	if(bp08 && bp0c && bp10)
		dx_dbg_Try(bp10->lpD3DDevice->GetMatrix(bp0c, bp08), __FF7FILE__, 0xdf);
}

/*0067A3AF*/void dx_mat_D3DMATRIX_free(LPD3DMATRIX bp08) {
	if(bp08)
		mem_free(bp08, __FF7FILE__, 0xea);
}

//(size 0x40)
/*0067A3D0*/LPD3DMATRIX dx_mat_D3DMATRIX_alloc() {
	LPD3DMATRIX local_1;

	local_1 = (LPD3DMATRIX)mem_calloc(1, sizeof(D3DMATRIX), __FF7FILE__, 0xf2);
	if(local_1) {
		local_1->_11 = 1.0f;
		local_1->_22 = 1.0f;
		local_1->_33 = 1.0f;
		local_1->_44 = 1.0f;
	}

	return local_1;
}

#define MATRIX_11 0x00
#define MATRIX_12 0x04
#define MATRIX_13 0x08
//#define MATRIX_14 0x0c
#define MATRIX_21 0x10
#define MATRIX_22 0x14
#define MATRIX_23 0x18
//#define MATRIX_24 0x1c
#define MATRIX_31 0x20
#define MATRIX_32 0x24
#define MATRIX_33 0x28
//#define MATRIX_34 0x2c
//#define MATRIX_41 0x30
//#define MATRIX_42 0x34
//#define MATRIX_43 0x38
//#define MATRIX_44 0x3c

/*
                         bp0c
                   +---+---+---+---+
                   |_11|_12|_13|///|
                   +---+---+---+---+
                   |_21|_22|_23|///|
        X          +---+---+---+---+
                   |_31|_32|_33|///|
                   +---+---+---+---+
                   |///|///|///|///|
                   +---+---+---+---+
      bp08
+---+---+---+---+  +---+---+---+---+
|_11|_12|_13|///|  |   |   |   |///|
+---+---+---+---+  +---+---+---+---+
|_21|_22|_23|///|  |   |   |   |///|
+---+---+---+---+  +---+---+---+---+  bp10
|_31|_32|_33|///|  |   |   |   |///|
+---+---+---+---+  +---+---+---+---+
|///|///|///|///|  |///|///|///|///|
+---+---+---+---+  +---+---+---+---+
*/
//[see "fast_MatrixMultiplication3x3"]
/*__0067A421*/void dx_mat_MatrixMultiplication3x3(LPD3DMATRIX bp08, LPD3DMATRIX bp0c, LPD3DMATRIX bp10) {
	//~~ useless ~~
	__asm {
		MOV EAX,bp08
		MOV EBX,bp0c

		MOV ECX,MATRIX_11[EAX]	;bp08->_11
		MOV EDX,MATRIX_11[EBX]	;bp0c->_11
		MOV ECX,MATRIX_31[EAX]	;bp08->_31
		MOV EDX,MATRIX_31[EBX]	;bp0c->_31
	}
	//~~ ~~

	//bp10->_11 = bp08->_11 * bp0c->_11 + bp08->_12 * bp0c->_21 + bp08->_13 * bp0c->_31;
	//bp10->_12 = bp08->_11 * bp0c->_12 + bp08->_12 * bp0c->_22 + bp08->_13 * bp0c->_32;
	//bp10->_13 = bp08->_11 * bp0c->_13 + bp08->_12 * bp0c->_23 + bp08->_13 * bp0c->_33;
	//attempted optimization?
	__asm {
		MOV EAX,bp08
		MOV EBX,bp0c
		MOV EDX,bp10
		//_11
		FLD MATRIX_11[EAX]	;bp08->_11
		FMUL DWORD PTR MATRIX_11[EBX]	;bp0c->_11
		FLD MATRIX_12[EAX]	;bp08->_12
		FMUL DWORD PTR MATRIX_21[EBX]	;bp0c->_21
		FLD MATRIX_13[EAX]	;bp08->_13
		FMUL DWORD PTR MATRIX_31[EBX]	;bp0c->_31
		FXCH ST(2)
		FADDP ST(1),ST
		FLD MATRIX_11[EAX]	;bp08->_11
		FMUL DWORD PTR MATRIX_12[EBX]	;bp0c->_12
		FXCH ST(2)
		FADDP ST(1),ST
		FXCH ST(1)
		FLD MATRIX_12[EAX]	;bp08->_12
		FMUL DWORD PTR MATRIX_22[EBX]	;bp0c->_22
		FLD MATRIX_13[EAX]	;bp08->_13
		FMUL DWORD PTR MATRIX_32[EBX]	;bp0c->_32
		FXCH ST(3)
		FSTP MATRIX_11[EDX]	;bp10->_11
		//_12
		FLD MATRIX_11[EAX]	;bp08->_11
		FMUL DWORD PTR MATRIX_13[EBX]	;bp0c->_13
		FXCH ST(3)
		FADDP ST(1),ST
		FLD MATRIX_12[EAX]	;bp08->_12
		FMUL DWORD PTR MATRIX_23[EBX]	;bp0c->_23
		FXCH ST(2)
		FLD MATRIX_13[EAX]	;bp08->_13
		FMUL DWORD PTR MATRIX_33[EBX]	;bp0c->_33
		FXCH ST(2)
		FADDP ST(1),ST
		FXCH ST(3)
		FADDP ST(1),ST
		FXCH ST(2)
		FSTP MATRIX_12[EDX]	;bp10->_12
		//_13
		FADDP ST(1),ST
		FSTP MATRIX_13[EDX]	;bp10->_13
	}

	bp10->_21 = bp08->_21 * bp0c->_11 + bp08->_22 * bp0c->_21 + bp08->_23 * bp0c->_31;
	bp10->_22 = bp08->_21 * bp0c->_12 + bp08->_22 * bp0c->_22 + bp08->_23 * bp0c->_32;
	bp10->_23 = bp08->_21 * bp0c->_13 + bp08->_22 * bp0c->_23 + bp08->_23 * bp0c->_33;

	bp10->_31 = bp08->_31 * bp0c->_11 + bp08->_32 * bp0c->_21 + bp08->_33 * bp0c->_31;
	bp10->_32 = bp08->_31 * bp0c->_12 + bp08->_32 * bp0c->_22 + bp08->_33 * bp0c->_32;
	bp10->_33 = bp08->_31 * bp0c->_13 + bp08->_32 * bp0c->_23 + bp08->_33 * bp0c->_33;
}

/*
                    transposed bp0c
                   +---+---+---+---+
                   |_11|_21|_31|///|
                   +---+---+---+---+
                   |_12|_22|_32|///|
        X          +---+---+---+---+
                   |_13|_23|_33|///|
                   +---+---+---+---+
                   |///|///|///|///|
                   +---+---+---+---+
      bp08
+---+---+---+---+  +---+---+---+---+
|_11|_12|_13|///|  |   |   |   |///|
+---+---+---+---+  +---+---+---+---+
|_21|_22|_23|///|  |   |   |   |///|
+---+---+---+---+  +---+---+---+---+  bp10
|_31|_32|_33|///|  |   |   |   |///|
+---+---+---+---+  +---+---+---+---+
|///|///|///|///|  |///|///|///|///|
+---+---+---+---+  +---+---+---+---+
*/
//(no optimized version)[used by light.cpp only]
/*0067A5AF*/void dx_mat_MatrixMultiplication3x3_transpose(LPD3DMATRIX bp08, LPD3DMATRIX bp0c, LPD3DMATRIX bp10) {
	bp10->_11 = bp08->_11 * bp0c->_11 + bp08->_12 * bp0c->_12 + bp08->_13 * bp0c->_13;
	bp10->_12 = bp08->_11 * bp0c->_21 + bp08->_12 * bp0c->_22 + bp08->_13 * bp0c->_23;
	bp10->_13 = bp08->_11 * bp0c->_31 + bp08->_12 * bp0c->_32 + bp08->_13 * bp0c->_33;

	bp10->_21 = bp08->_21 * bp0c->_11 + bp08->_22 * bp0c->_12 + bp08->_23 * bp0c->_13;
	bp10->_22 = bp08->_21 * bp0c->_21 + bp08->_22 * bp0c->_22 + bp08->_23 * bp0c->_23;
	bp10->_23 = bp08->_21 * bp0c->_31 + bp08->_22 * bp0c->_32 + bp08->_23 * bp0c->_33;

	bp10->_31 = bp08->_31 * bp0c->_11 + bp08->_32 * bp0c->_12 + bp08->_33 * bp0c->_13;
	bp10->_32 = bp08->_31 * bp0c->_21 + bp08->_32 * bp0c->_22 + bp08->_33 * bp0c->_23;
	bp10->_33 = bp08->_31 * bp0c->_31 + bp08->_32 * bp0c->_32 + bp08->_33 * bp0c->_33;
}

/*
                         bp0c
                   +---+---+---+---+
                   |_11|_12|_13| 0 |
                   +---+---+---+---+
                   |_21|_22|_23| 0 |
        X          +---+---+---+---+
                   |_31|_32|_33| 0 |
                   +---+---+---+---+
                   |_41|_42|_43| 0 |
                   +---+---+---+---+
      bp08
+---+---+---+---+  +---+---+---+---+
|_11|_12|_13| 0 |  |   |   |   |///|
+---+---+---+---+  +---+---+---+---+
|_21|_22|_23| 0 |  |   |   |   |///|
+---+---+---+---+  +---+---+---+---+  bp10
|_31|_32|_33| 0 |  |   |   |   |///|
+---+---+---+---+  +---+---+---+---+
|_41|_42|_43| 1 |  |   |   |   |///|
+---+---+---+---+  +---+---+---+---+
*/
//[see "fast_MatrixMultiplicationRotTrans"]
/*__0067A74B*/void dx_mat_MatrixMultiplicationRotTrans(LPD3DMATRIX bp08, LPD3DMATRIX bp0c, LPD3DMATRIX bp10) {
	//-- rot part --
	bp10->_11 = bp08->_11 * bp0c->_11 + bp08->_12 * bp0c->_21 + bp08->_13 * bp0c->_31;
	bp10->_12 = bp08->_11 * bp0c->_12 + bp08->_12 * bp0c->_22 + bp08->_13 * bp0c->_32;
	bp10->_13 = bp08->_11 * bp0c->_13 + bp08->_12 * bp0c->_23 + bp08->_13 * bp0c->_33;

	bp10->_21 = bp08->_21 * bp0c->_11 + bp08->_22 * bp0c->_21 + bp08->_23 * bp0c->_31;
	bp10->_22 = bp08->_21 * bp0c->_12 + bp08->_22 * bp0c->_22 + bp08->_23 * bp0c->_32;
	bp10->_23 = bp08->_21 * bp0c->_13 + bp08->_22 * bp0c->_23 + bp08->_23 * bp0c->_33;

	bp10->_31 = bp08->_31 * bp0c->_11 + bp08->_32 * bp0c->_21 + bp08->_33 * bp0c->_31;
	bp10->_32 = bp08->_31 * bp0c->_12 + bp08->_32 * bp0c->_22 + bp08->_33 * bp0c->_32;
	bp10->_33 = bp08->_31 * bp0c->_13 + bp08->_32 * bp0c->_23 + bp08->_33 * bp0c->_33;
	//-- --
	bp10->_41 = bp08->_41 * bp0c->_11 + bp08->_42 * bp0c->_21 + bp08->_43 * bp0c->_31 + bp0c->_41;
	bp10->_42 = bp08->_41 * bp0c->_12 + bp08->_42 * bp0c->_22 + bp08->_43 * bp0c->_32 + bp0c->_42;
	bp10->_43 = bp08->_41 * bp0c->_13 + bp08->_42 * bp0c->_23 + bp08->_43 * bp0c->_33 + bp0c->_43;
}

/*
                         bp0c
                   +---+---+---+---+
                   |_11|_12|_13|_14|
                   +---+---+---+---+
                   |_21|_22|_23|_24|
        X          +---+---+---+---+
                   |_31|_32|_33|_34|
                   +---+---+---+---+
                   | 0 | 0 | 0 | 1 |
                   +---+---+---+---+
      bp08
+---+---+---+---+  +---+---+---+---+
|_11|_12|_13|_14|  |   |   |   |   |
+---+---+---+---+  +---+---+---+---+
|_21|_22|_23|_24|  |   |   |   |   |
+---+---+---+---+  +---+---+---+---+  bp10
|_31|_32|_33|_34|  |   |   |   |   |
+---+---+---+---+  +---+---+---+---+
|_41|_42|_43|///|  |///|///|///|///|
+---+---+---+---+  +---+---+---+---+
*/
//
//(bugged?)
void __0067A982(LPD3DMATRIX bp08, LPD3DMATRIX bp0c, LPD3DMATRIX bp10) {
	//-- rot part --
	bp10->_11 = bp08->_11 * bp0c->_11 + bp08->_12 * bp0c->_21 + bp08->_13 * bp0c->_31;
	bp10->_12 = bp08->_11 * bp0c->_12 + bp08->_12 * bp0c->_22 + bp08->_13 * bp0c->_32;
	bp10->_13 = bp08->_11 * bp0c->_13 + bp08->_12 * bp0c->_23 + bp08->_13 * bp0c->_33;

	bp10->_21 = bp08->_21 * bp0c->_11 + bp08->_22 * bp0c->_21 + bp08->_23 * bp0c->_31;
	bp10->_22 = bp08->_21 * bp0c->_12 + bp08->_22 * bp0c->_22 + bp08->_23 * bp0c->_32;
	bp10->_23 = bp08->_21 * bp0c->_13 + bp08->_22 * bp0c->_23 + bp08->_23 * bp0c->_33;

	bp10->_31 = bp08->_31 * bp0c->_11 + bp08->_32 * bp0c->_21 + bp08->_33 * bp0c->_31;
	bp10->_32 = bp08->_31 * bp0c->_12 + bp08->_32 * bp0c->_22 + bp08->_33 * bp0c->_32;
	bp10->_33 = bp08->_31 * bp0c->_13 + bp08->_32 * bp0c->_23 + bp08->_33 * bp0c->_33;
	//-- --
	bp10->_14 = bp08->_11 * bp0c->_14 + bp08->_12 * bp0c->_24 + bp08->_13 * bp0c->_34 + bp08->_14;
	bp10->_24 = bp08->_21 * bp0c->_14 + bp08->_22 * bp0c->_24 + bp08->_23 * bp0c->_34 + bp08->_24;
	//???bugged???
	bp10->_34 = bp08->_41 * bp0c->_14 + bp08->_42 * bp0c->_24 + bp08->_43 * bp0c->_34 + bp08->_34;
	//???correct???
	//bp10->_34 = bp08->_31 * bp0c->_14 + bp08->_32 * bp0c->_24 + bp08->_33 * bp0c->_34 + bp08->_34;
}

/*
                         bp0c
                   +---+---+---+---+
                   |_11|_12|_13|_14|
                   +---+---+---+---+
                   |_21|_22|_23|_24|
        X          +---+---+---+---+
                   |_31|_32|_33|_34|
                   +---+---+---+---+
                   |_41|_42|_43|_44|
                   +---+---+---+---+
      bp08
+---+---+---+---+  +---+---+---+---+
|_11|_12|_13|_14|  |   |   |   |   |
+---+---+---+---+  +---+---+---+---+
|_21|_22|_23|_24|  |   |   |   |   |
+---+---+---+---+  +---+---+---+---+  bp10
|_31|_32|_33|_34|  |   |   |   |   |
+---+---+---+---+  +---+---+---+---+
|_41|_42|_43|_44|  |   |   |   |   |
+---+---+---+---+  +---+---+---+---+
*/
//[see "fast_MatrixMultiplication4x4"]
/*__0067ABB9*/void dx_mat_MatrixMultiplication4x4(LPD3DMATRIX bp08, LPD3DMATRIX bp0c, LPD3DMATRIX bp10) {
	bp10->_11 = bp08->_11 * bp0c->_11 + bp08->_12 * bp0c->_21 + bp08->_13 * bp0c->_31 + bp08->_14 * bp0c->_41;
	bp10->_12 = bp08->_11 * bp0c->_12 + bp08->_12 * bp0c->_22 + bp08->_13 * bp0c->_32 + bp08->_14 * bp0c->_42;
	bp10->_13 = bp08->_11 * bp0c->_13 + bp08->_12 * bp0c->_23 + bp08->_13 * bp0c->_33 + bp08->_14 * bp0c->_43;
	bp10->_14 = bp08->_11 * bp0c->_14 + bp08->_12 * bp0c->_24 + bp08->_13 * bp0c->_34 + bp08->_14 * bp0c->_44;

	bp10->_21 = bp08->_21 * bp0c->_11 + bp08->_22 * bp0c->_21 + bp08->_23 * bp0c->_31 + bp08->_24 * bp0c->_41;
	bp10->_22 = bp08->_21 * bp0c->_12 + bp08->_22 * bp0c->_22 + bp08->_23 * bp0c->_32 + bp08->_24 * bp0c->_42;
	bp10->_23 = bp08->_21 * bp0c->_13 + bp08->_22 * bp0c->_23 + bp08->_23 * bp0c->_33 + bp08->_24 * bp0c->_43;
	bp10->_24 = bp08->_21 * bp0c->_14 + bp08->_22 * bp0c->_24 + bp08->_23 * bp0c->_34 + bp08->_24 * bp0c->_44;

	bp10->_31 = bp08->_31 * bp0c->_11 + bp08->_32 * bp0c->_21 + bp08->_33 * bp0c->_31 + bp08->_34 * bp0c->_41;
	bp10->_32 = bp08->_31 * bp0c->_12 + bp08->_32 * bp0c->_22 + bp08->_33 * bp0c->_32 + bp08->_34 * bp0c->_42;
	bp10->_33 = bp08->_31 * bp0c->_13 + bp08->_32 * bp0c->_23 + bp08->_33 * bp0c->_33 + bp08->_34 * bp0c->_43;
	bp10->_34 = bp08->_31 * bp0c->_14 + bp08->_32 * bp0c->_24 + bp08->_33 * bp0c->_34 + bp08->_34 * bp0c->_44;

	bp10->_41 = bp08->_41 * bp0c->_11 + bp08->_42 * bp0c->_21 + bp08->_43 * bp0c->_31 + bp08->_44 * bp0c->_41;
	bp10->_42 = bp08->_41 * bp0c->_12 + bp08->_42 * bp0c->_22 + bp08->_43 * bp0c->_32 + bp08->_44 * bp0c->_42;
	bp10->_43 = bp08->_41 * bp0c->_13 + bp08->_42 * bp0c->_23 + bp08->_43 * bp0c->_33 + bp08->_44 * bp0c->_43;
	bp10->_44 = bp08->_41 * bp0c->_14 + bp08->_42 * bp0c->_24 + bp08->_43 * bp0c->_34 + bp08->_44 * bp0c->_44;
}

//dx_mat:matrix multiplication 4x4
/*0067AF75*/void dx_mat_MatrixMultiplication4x4_noCopy(LPD3DMATRIX bp08, LPD3DMATRIX bp0c) {
	D3DMATRIX local_16;

	local_16 = *bp0c;
	fast_MatrixMultiplication4x4(&local_16, bp08, bp0c);
}

/*
                    transposed bp0c
                   +---+---+---+---+
                   |_11|_21|_31|_41|
                   +---+---+---+---+
                   |_12|_22|_32|_42|
        X          +---+---+---+---+
                   |_13|_23|_33|_43|
                   +---+---+---+---+
                   |_14|_24|_34|_44|
                   +---+---+---+---+
      bp08
+---+---+---+---+  +---+---+---+---+
|_11|_12|_13|_14|  |   |   |   |   |
+---+---+---+---+  +---+---+---+---+
|_21|_22|_23|_24|  |   |   |   |   |
+---+---+---+---+  +---+---+---+---+  bp10
|_31|_32|_33|_34|  |   |   |   |   |
+---+---+---+---+  +---+---+---+---+
|_41|_42|_43|_44|  |   |   |   |   |
+---+---+---+---+  +---+---+---+---+
*/
//[see "fast_MatrixMultiplication4x4_transpose"]
/*__0067AFA4*/void dx_mat_MatrixMultiplication4x4_transpose(LPD3DMATRIX bp08, LPD3DMATRIX bp0c, LPD3DMATRIX bp10) {
	bp10->_11 = bp08->_11 * bp0c->_11 + bp08->_12 * bp0c->_12 + bp08->_13 * bp0c->_13 + bp08->_14 * bp0c->_14;
	bp10->_12 = bp08->_11 * bp0c->_21 + bp08->_12 * bp0c->_22 + bp08->_13 * bp0c->_23 + bp08->_14 * bp0c->_24;
	bp10->_13 = bp08->_11 * bp0c->_31 + bp08->_12 * bp0c->_32 + bp08->_13 * bp0c->_33 + bp08->_14 * bp0c->_34;
	bp10->_14 = bp08->_11 * bp0c->_41 + bp08->_12 * bp0c->_42 + bp08->_13 * bp0c->_43 + bp08->_14 * bp0c->_44;

	bp10->_21 = bp08->_21 * bp0c->_11 + bp08->_22 * bp0c->_12 + bp08->_23 * bp0c->_13 + bp08->_24 * bp0c->_14;
	bp10->_22 = bp08->_21 * bp0c->_21 + bp08->_22 * bp0c->_22 + bp08->_23 * bp0c->_23 + bp08->_24 * bp0c->_24;
	bp10->_23 = bp08->_21 * bp0c->_31 + bp08->_22 * bp0c->_32 + bp08->_23 * bp0c->_33 + bp08->_24 * bp0c->_34;
	bp10->_24 = bp08->_21 * bp0c->_41 + bp08->_22 * bp0c->_42 + bp08->_23 * bp0c->_43 + bp08->_24 * bp0c->_44;

	bp10->_31 = bp08->_31 * bp0c->_11 + bp08->_32 * bp0c->_12 + bp08->_33 * bp0c->_13 + bp08->_34 * bp0c->_14;
	bp10->_32 = bp08->_31 * bp0c->_21 + bp08->_32 * bp0c->_22 + bp08->_33 * bp0c->_23 + bp08->_34 * bp0c->_24;
	bp10->_33 = bp08->_31 * bp0c->_31 + bp08->_32 * bp0c->_32 + bp08->_33 * bp0c->_33 + bp08->_34 * bp0c->_34;
	bp10->_34 = bp08->_31 * bp0c->_41 + bp08->_32 * bp0c->_42 + bp08->_33 * bp0c->_43 + bp08->_34 * bp0c->_44;

	bp10->_41 = bp08->_41 * bp0c->_11 + bp08->_42 * bp0c->_12 + bp08->_43 * bp0c->_13 + bp08->_44 * bp0c->_14;
	bp10->_42 = bp08->_41 * bp0c->_21 + bp08->_42 * bp0c->_22 + bp08->_43 * bp0c->_23 + bp08->_44 * bp0c->_24;
	bp10->_43 = bp08->_41 * bp0c->_31 + bp08->_42 * bp0c->_32 + bp08->_43 * bp0c->_33 + bp08->_44 * bp0c->_34;
	bp10->_44 = bp08->_41 * bp0c->_41 + bp08->_42 * bp0c->_42 + bp08->_43 * bp0c->_43 + bp08->_44 * bp0c->_44;
}

/*
                       bp08
               +---+---+---+---+
               |_11|_12|_13|///|
               +---+---+---+---+
               |_21|_22|_23|///|
     X         +---+---+---+---+
               |_31|_32|_33|///|
               +---+---+---+---+
               |///|///|///|///|
               +---+---+---+---+
     bp0c
+---+---+---+  +---+---+---+
| x | y | z |  |   |   |   | bp10
+---+---+---+  +---+---+---+
*/
//[see "fast_multVectorByRot"]
/*__0067B360*/void dx_mat_multVectorByRot(LPD3DMATRIX bp08, LPD3DVECTOR bp0c, LPD3DVECTOR bp10) {
	bp10->x = bp08->_11 * bp0c->x + bp08->_21 * bp0c->y + bp08->_31 * bp0c->z;
	bp10->y = bp08->_12 * bp0c->x + bp08->_22 * bp0c->y + bp08->_32 * bp0c->z;
	bp10->z = bp08->_13 * bp0c->x + bp08->_23 * bp0c->y + bp08->_33 * bp0c->z;
}

/*
                          bp08
                    +---+---+---+---+
                    |_11|_12|_13|_14|
                    +---+---+---+---+
                    |_21|_22|_23|_24|
        X           +---+---+---+---+
                    |_31|_32|_33|_34|
                    +---+---+---+---+
                    |_41|_42|_43|_44|
                    +---+---+---+---+
       bp0c
+---+---+---++---+  +---+---+---+---+
| x | y | z || 1 |  |   |   |   |   | bp10
+---+---+---++---+  +---+---+---+---+
*/
//[see "fast_multVectorByTransform"]
/*__0067B3EA*/void dx_mat_multVectorByTransform(LPD3DMATRIX bp08, LPD3DVECTOR bp0c, struct tVECTOR_F4 *bp10) {
	bp10->x = bp08->_11 * bp0c->x + bp08->_21 * bp0c->y + bp08->_31 * bp0c->z + bp08->_41;
	bp10->y = bp08->_12 * bp0c->x + bp08->_22 * bp0c->y + bp08->_32 * bp0c->z + bp08->_42;
	bp10->z = bp08->_13 * bp0c->x + bp08->_23 * bp0c->y + bp08->_33 * bp0c->z + bp08->_43;
	bp10->w = bp08->_14 * bp0c->x + bp08->_24 * bp0c->y + bp08->_34 * bp0c->z + bp08->_44;
}

/*
                          bp08
                    +---+---+---+---+
                    |_11|_12|_13|///|
                    +---+---+---+---+
                    |_21|_22|_23|///|
        X           +---+---+---+---+
                    |_31|_32|_33|///|
                    +---+---+---+---+
                    |_41|_42|_43|///|
                    +---+---+---+---+
       bp0c
+---+---+---++---+  +---+---+---+
| x | y | z || 1 |  |   |   |   |  bp10
+---+---+---++---+  +---+---+---+ 
*/
//[see "fast_multVectorByRotTrans"]
/*__0067B4B9*/void dx_mat_multVectorByRotTrans(LPD3DMATRIX bp08, LPD3DVECTOR bp0c, LPD3DVECTOR bp10) {
	bp10->x = bp08->_11 * bp0c->x + bp08->_21 * bp0c->y + bp08->_31 * bp0c->z + bp08->_41;
	bp10->y = bp08->_12 * bp0c->x + bp08->_22 * bp0c->y + bp08->_32 * bp0c->z + bp08->_42;
	bp10->z = bp08->_13 * bp0c->x + bp08->_23 * bp0c->y + bp08->_33 * bp0c->z + bp08->_43;
}

/*
                   bp0c
                   +---+
                   | x |
                   +---+
         X         | y |
                   +---+
                   | z |
                   +---+
                   | w |
                   +---+
       bp08
+---+---+---+---+  +---+
|_11|_12|_13|_14|  |   |
+---+---+---+---+  +---+
|_21|_22|_23|_24|  |   |
+---+---+---+---+  +---+ bp10
|_31|_32|_33|_34|  |   |
+---+---+---+---+  +---+
|_41|_42|_43|_44|  |   |
+---+---+---+---+  +---+
*/
//(no optimized version)
//[local]matrix(transform) x homogeneous vector
void C_0067B555(LPD3DMATRIX bp08, struct tVECTOR_F4 *bp0c, struct tVECTOR_F4 *bp10) {
	bp10->x = bp08->_11 * bp0c->x + bp08->_12 * bp0c->y + bp08->_13 * bp0c->z + bp08->_14 * bp0c->w;
	bp10->y = bp08->_21 * bp0c->x + bp08->_22 * bp0c->y + bp08->_23 * bp0c->z + bp08->_24 * bp0c->w;
	bp10->z = bp08->_31 * bp0c->x + bp08->_32 * bp0c->y + bp08->_33 * bp0c->z + bp08->_34 * bp0c->w;
	bp10->w = bp08->_41 * bp0c->x + bp08->_42 * bp0c->y + bp08->_43 * bp0c->z + bp08->_44 * bp0c->w;
}

/*
                          bp08
                    +---+---+---+---+
                    |///|///|_13|///|
                    +---+---+---+---+
                    |///|///|_23|///|
        X           +---+---+---+---+
                    |///|///|_33|///|
                    +---+---+---+---+
                    |///|///|_43|///|
                    +---+---+---+---+
       bp0c
+---+---+---++---+  +---+---+---+
| x | y | z || 1 |  |///|///|   |  bp10
+---+---+---++---+  +---+---+---+ 
*/
//[see "fast_multVectorByRotTrans_Z_only"]
/*__0067B644*/void dx_mat_multVectorByRotTrans_Z_only(LPD3DMATRIX bp08, LPD3DVECTOR bp0c, LPD3DVECTOR bp10) {
	bp10->z = bp08->_13 * bp0c->x + bp08->_23 * bp0c->y + bp08->_33 * bp0c->z + bp08->_43;
}

/*
                   bp0c
                   +---+
                   | x |
                   +---+
       X           | y |
                   +---+
                   | z |
                   +---+
      bp08
+---+---+---+---+  +---+
|_11|_12|_13|///|  |   |
+---+---+---+---+  +---+
|_21|_22|_23|///|  |   | bp10
+---+---+---+---+  +---+
|_31|_32|_33|///|  |   |
+---+---+---+---+  +---+
|///|///|///|///|
+---+---+---+---+
*/
//[see "fast_multRotByVector"]
/*__0067B67C*/void dx_mat_multRotByVector(LPD3DMATRIX bp08, LPD3DVECTOR bp0c, LPD3DVECTOR bp10) {
	bp10->x = bp08->_11 * bp0c->x + bp08->_12 * bp0c->y + bp08->_13 * bp0c->z;
	bp10->y = bp08->_21 * bp0c->x + bp08->_22 * bp0c->y + bp08->_23 * bp0c->z;
	bp10->z = bp08->_31 * bp0c->x + bp08->_32 * bp0c->y + bp08->_33 * bp0c->z;
}

/*
                   bp0c
                   +---+
                   | x |
                   +---+
                   | y |
        X          +---+
                   | z |
                   +---+
                   +---+
                   | 1 |
                   +---+
       bp08
+---+---+---+---+  +---+
|_11|_12|_13|_14|  |   |
+---+---+---+---+  +---+
|_21|_22|_23|_24|  |   |
+---+---+---+---+  +---+ bp10
|_31|_32|_33|_34|  |   |
+---+---+---+---+  +---+
|_41|_42|_43|_44|  |   |
+---+---+---+---+  +---+
*/
//(no optimized version)
//dx_mat:matrix(transform) x vector(w=1)
/*0067B706*/void dx_mat_multTransformByVector(LPD3DMATRIX bp08, LPD3DVECTOR bp0c, struct tVECTOR_F4 *bp10) {
	bp10->x = bp08->_11 * bp0c->x + bp08->_12 * bp0c->y + bp08->_13 * bp0c->z + bp08->_14;
	bp10->y = bp08->_21 * bp0c->x + bp08->_22 * bp0c->y + bp08->_23 * bp0c->z + bp08->_24;
	bp10->z = bp08->_31 * bp0c->x + bp08->_32 * bp0c->y + bp08->_33 * bp0c->z + bp08->_34;
	bp10->w = bp08->_41 * bp0c->x + bp08->_42 * bp0c->y + bp08->_43 * bp0c->z + bp08->_44;
}

/*
                   bp0c
                   +---+
                   | x |
                   +---+
                   | y |
                   +---+
                   | z |
                   +---+
                   +---+
                   | 1 |
                   +---+
      bp08
+---+---+---+---+  +---+
|_11|_12|_13|_14|  |   |
+---+---+---+---+  +---+
|_21|_22|_23|_24|  |   | bp10
+---+---+---+---+  +---+
|_31|_32|_33|_34|  |   |
+---+---+---+---+  +---+
|///|///|///|///|
+---+---+---+---+
*/
//[see "fast_multRotTransByVector"]
/*__0067B7D5*/void dx_mat_multRotTransByVector(LPD3DMATRIX bp08, LPD3DVECTOR bp0c, LPD3DVECTOR bp10) {
	bp10->x = bp08->_11 * bp0c->x + bp08->_12 * bp0c->y + bp08->_13 * bp0c->z + bp08->_14;
	bp10->y = bp08->_21 * bp0c->x + bp08->_22 * bp0c->y + bp08->_23 * bp0c->z + bp08->_24;
	bp10->z = bp08->_31 * bp0c->x + bp08->_32 * bp0c->y + bp08->_33 * bp0c->z + bp08->_34;
}

/*
                       bp08
                   +---+---+---+---+
                   |_11|_12|_13|_14|
                   +---+---+---+---+
                   |_21|_22|_23|_24|
        X          +---+---+---+---+
                   |_31|_32|_33|_34|
                   +---+---+---+---+
                   |_41|_42|_43|_44|
                   +---+---+---+---+
       bp0c
+---+---+---+---+  +---+---+---+---+
| x | y | z | w |  |   |   |   |   | bp10
+---+---+---+---+  +---+---+---+---+
*/
//(no optimized version)
//dx_mat:homogeneous vector x matrix(transform)
void __0067B871(LPD3DMATRIX bp08, struct tVECTOR_F4 *bp0c, struct tVECTOR_F4 *bp10) {
	bp10->x = bp08->_11 * bp0c->x + bp08->_21 * bp0c->y + bp08->_31 * bp0c->z + bp08->_41 * bp0c->w;
	bp10->y = bp08->_12 * bp0c->x + bp08->_22 * bp0c->y + bp08->_32 * bp0c->z + bp08->_42 * bp0c->w;
	bp10->z = bp08->_13 * bp0c->x + bp08->_23 * bp0c->y + bp08->_33 * bp0c->z + bp08->_43 * bp0c->w;
	bp10->w = bp08->_14 * bp0c->x + bp08->_24 * bp0c->y + bp08->_34 * bp0c->z + bp08->_44 * bp0c->w;
}

//(same as __0067B644:different types?)
void __0067B960(LPD3DMATRIX bp08, float *bp0c, float *bp10) {
	bp10[2] = bp08->_13 * bp0c[0] + bp08->_23 * bp0c[1] + bp08->_33 * bp0c[2] + bp08->_43;
}

//[local]homogenize vector[no copy]
void C_0067B998(struct tVECTOR_F4 *bp08) {
	float fRHW;

	if(bp08->w > 0.0f) {
		fRHW = 1.0f / bp08->w;
		bp08->x *= fRHW;
		bp08->y *= fRHW;
		bp08->z *= fRHW;
		bp08->w = 1.0f;
	}
}

//dx_mat:homogenize vector
void C_0067B9F7(struct tVECTOR_F4 *bp08, struct tVECTOR_F4 *bp0c) {
	float fRHW;

	if(bp08->w > 0.0f) {
		fRHW = 1.0f / bp08->w;
		bp0c->x = bp08->x * fRHW;
		bp0c->y = bp08->y * fRHW;
		bp0c->z = bp08->z * fRHW;
		bp0c->w = 1.0f;
	}
}

//dx_mat:homogenize vector[for dx_3d2d]
void C_0067BA56(struct tVECTOR_F4 *bp08, struct t_dx_3d2d_14 *bp0c) {
	float fRHW;

	if(bp08->w > 0.0f) {
		fRHW = 1.0f / bp08->w;
		bp0c->x = bp08->x * fRHW;
		bp0c->y = bp08->y * fRHW;
		bp0c->z = bp08->z * fRHW;
		bp0c->rhw = fRHW;
		//!!!bug:bp0c->f_10 is not set?
	}
}

//dx_mat:homogenize vector(3)
void C_0067BAB4(struct tVECTOR_F4 *bp08, struct t_SW_Vertex *bp0c) {
	float fRHW;

	if(bp08->w > 0.0f) {
		fRHW = 1.0f / bp08->w;
		bp0c->x = bp08->x * fRHW;
		bp0c->y = bp08->y * fRHW;
		bp0c->z = bp08->z * fRHW;
		bp0c->hw = bp08->w;//strange?
		bp0c->w = fRHW;//strange?
	} else {
		bp0c->hw = bp08->w;
	}
}

/*
+---+---+---+---+
| 1 | 0 | 0 | 0 |
+---+---+---+---+
| 0 | 1 | 0 | 0 |
+---+---+---+---+
| 0 | 0 | 1 | 0 |
+---+---+---+---+
| 0 | 0 | 0 | 1 |
+---+---+---+---+
*/
//[see "fast_MatrixSetIdentity"]
/*__0067BB2C*/void dx_mat_MatrixSetIdentity(LPD3DMATRIX bp08) {
	bp08->_11 = 1.0f; bp08->_12 = 0.0f; bp08->_13 = 0.0f; bp08->_14 = 0.0f;
	bp08->_21 = 0.0f; bp08->_22 = 1.0f; bp08->_23 = 0.0f; bp08->_24 = 0.0f;
	bp08->_31 = 0.0f; bp08->_32 = 0.0f; bp08->_33 = 1.0f; bp08->_34 = 0.0f;
	bp08->_41 = 0.0f; bp08->_42 = 0.0f; bp08->_43 = 0.0f; bp08->_44 = 1.0f;
}

/*
+---+---+---+---+
| 1 | 0 | 0 |///|
+---+---+---+---+
| 0 | 1 | 0 |///|
+---+---+---+---+
| 0 | 0 | 1 |///|
+---+---+---+---+
|///|///|///|///|
+---+---+---+---+
*/
//dx_mat:set to identity(rot only)
void __0067BBD0(LPD3DMATRIX bp08) {
	bp08->_11 = 1.0f; bp08->_12 = 0.0f; bp08->_13 = 0.0f;
	bp08->_21 = 0.0f; bp08->_22 = 1.0f; bp08->_23 = 0.0f;
	bp08->_31 = 0.0f; bp08->_32 = 0.0f; bp08->_33 = 1.0f;
}

/*
+---+---+---+---+
|///|///|///|///|
+---+---+---+---+
|///|///|///|///|
+---+---+---+---+
|///|///|///|///|
+---+---+---+---+
| 0 | 0 | 0 | 1 |
+---+---+---+---+
*/
//dx_mat:last line to {0,0,0,1}
void C_0067BC2E(LPD3DMATRIX bp08) {
	bp08->_41 = 0.0f;
	bp08->_42 = 0.0f;
	bp08->_43 = 0.0f;
	bp08->_44 = 1.0f;
}

/*
+---+---+---+---+
|///|///|///| 0 |
+---+---+---+---+
|///|///|///| 0 |
+---+---+---+---+
|///|///|///| 0 |
+---+---+---+---+
|///|///|///| 1 |
+---+---+---+---+
*/
//dx_mat:last column to {0,0,0,1}
void C_0067BC5B(LPD3DMATRIX bp08) {
	bp08->_14 = 0;
	bp08->_24 = 0;
	bp08->_34 = 0;
	bp08->_44 = 1.0f;
}

/*
+---+---+---+---+
|///|///|///| 0 |
+---+---+---+---+
|///|///|///| 0 |
+---+---+---+---+
|///|///|///| 0 |
+---+---+---+---+
| 0 | 0 | 0 | 1 |
+---+---+---+---+
*/
//[see "fast_MatrixResetTrans"]
/*__0067BC88*/void dx_mat_MatrixResetTrans(LPD3DMATRIX bp08) {
	bp08->_14 = 0;
	bp08->_24 = 0;
	bp08->_34 = 0;
	bp08->_44 = 1.0f;

	bp08->_41 = 0.0f;
	bp08->_42 = 0.0f;
	bp08->_43 = 0.0f;
}

//dx_mat:set _11,_22,_33
void C_0067BCD3(float bp08, LPD3DMATRIX bp0c) {
	fast_MatrixSetIdentity(bp0c);
	bp0c->_11 = bp08;
	bp0c->_22 = bp08;
	bp0c->_33 = bp08;
}

//dx_mat:set _11,_22,_33(2)
void C_0067BCFE(LPD3DVECTOR bp08, LPD3DMATRIX bp0c) {
	fast_MatrixSetIdentity(bp0c);
	bp0c->_11 = bp08->x;
	bp0c->_22 = bp08->y;
	bp0c->_33 = bp08->z;
}

//---- ----//

//dx mat:set _41,_42,_43
void C_0067BD31(LPD3DVECTOR bp08, LPD3DMATRIX bp0c) {
	bp0c->_41 = bp08->x;
	bp0c->_42 = bp08->y;
	bp0c->_43 = bp08->z;
}

//dx mat:set _41,_42,_43
void __0067BD59(float *bp08, LPD3DMATRIX bp0c) {
	bp0c->_41 = bp08[0];
	bp0c->_42 = bp08[1];
	bp0c->_43 = bp08[2];
}

//dx_mat:make translation matrix?
void C_0067BD81(LPD3DVECTOR bp08, LPD3DMATRIX bp0c) {
	fast_MatrixSetIdentity(bp0c);
	C_0067BD31(bp08, bp0c);//dx mat:set _41,_42,_43
}

//---- ----//

//dx_mat:set _14,_24,_34
void C_0067BDA2(LPD3DVECTOR bp08, LPD3DMATRIX bp0c) {
	bp0c->_14 = bp08->x;
	bp0c->_24 = bp08->y;
	bp0c->_34 = bp08->z;
}

//dx_mat:set _14,_24,_34
void __0067BDCA(float *bp08, LPD3DMATRIX bp0c) {
	bp0c->_14 = bp08[0];
	bp0c->_24 = bp08[1];
	bp0c->_34 = bp08[2];
}

//dx_mat:make translation matrix(2)?
void C_0067BDF2(LPD3DVECTOR bp08, LPD3DMATRIX bp0c) {
	fast_MatrixSetIdentity(bp0c);
	C_0067BDA2(bp08, bp0c);//dx_mat:set _14,_24,_34
}

//---- ----//

//dx_mat:x_rotate(1)
void C_0067BE13(float bp08, LPD3DMATRIX bp0c) {
	struct {
		float fSin;//local_3
		float fAngleRad;//local_2
		float fCos;//local_1
	}lolo;

	fast_MatrixSetIdentity(bp0c);
	lolo.fAngleRad = dx_mat_degreeToRadian(bp08);
	lolo.fCos = _CIcos(lolo.fAngleRad);
	lolo.fSin = _CIsin(lolo.fAngleRad);
	bp0c->_22 = lolo.fCos;
	bp0c->_23 = lolo.fSin;
	bp0c->_32 = -lolo.fSin;
	bp0c->_33 = lolo.fCos;
}

//dx_mat:y_rotate(1)
void C_0067BE71(float bp08, LPD3DMATRIX bp0c) {
	struct {
		float fSin;//local_3
		float fAngleRad;//local_2
		float fCos;//local_1
	}lolo;

	fast_MatrixSetIdentity(bp0c);
	lolo.fAngleRad = dx_mat_degreeToRadian(bp08);
	lolo.fCos = _CIcos(lolo.fAngleRad);
	lolo.fSin = _CIsin(lolo.fAngleRad);
	bp0c->_11 = lolo.fCos;
	bp0c->_13 = -lolo.fSin;
	bp0c->_31 = lolo.fSin;
	bp0c->_33 = lolo.fCos;
}

//dx_mat:z_rotate(1)
void C_0067BECE(float bp08, LPD3DMATRIX bp0c) {
	struct {
		float fSin;//local_3
		float fAngleRad;//local_2
		float fCos;//local_1
	}lolo;

	fast_MatrixSetIdentity(bp0c);
	lolo.fAngleRad = dx_mat_degreeToRadian(bp08);
	lolo.fCos = _CIcos(lolo.fAngleRad);
	lolo.fSin = _CIsin(lolo.fAngleRad);
	bp0c->_11 = lolo.fCos;
	bp0c->_12 = lolo.fSin;
	bp0c->_21 = -lolo.fSin;
	bp0c->_22 = lolo.fCos;
}

//---- ----//

//dx_mat:x_rotate(2)
void C_0067BF2B(float bp08, LPD3DMATRIX bp0c) {
	struct {
		float fSin;//local_3
		float fAngleRad;//local_2
		float fCos;//local_1
	}lolo;

	fast_MatrixSetIdentity(bp0c);
	lolo.fAngleRad = dx_mat_degreeToRadian(bp08);
	lolo.fCos = _CIcos(lolo.fAngleRad);
	lolo.fSin = _CIsin(lolo.fAngleRad);
	bp0c->_22 = lolo.fCos;
	bp0c->_23 = -lolo.fSin;
	bp0c->_32 = lolo.fSin;
	bp0c->_33 = lolo.fCos;
}

//dx_mat:y_rotate(2)
void C_0067BF89(float bp08, LPD3DMATRIX bp0c) {
	struct {
		float fSin;//local_3
		float fAngleRad;//local_2
		float fCos;//local_1
	}lolo;

	fast_MatrixSetIdentity(bp0c);
	lolo.fAngleRad = dx_mat_degreeToRadian(bp08);
	lolo.fCos = _CIcos(lolo.fAngleRad);
	lolo.fSin = _CIsin(lolo.fAngleRad);
	bp0c->_11 = lolo.fCos;
	bp0c->_13 = lolo.fSin;
	bp0c->_31 = -lolo.fSin;
	bp0c->_33 = lolo.fCos;
}

//dx_mat:z_rotate(2)
void C_0067BFE6(float bp08, LPD3DMATRIX bp0c) {
	struct {
		float fSin;//local_3
		float fAngleRad;//local_2
		float fCos;//local_1
	}lolo;

	fast_MatrixSetIdentity(bp0c);
	lolo.fAngleRad = dx_mat_degreeToRadian(bp08);
	lolo.fCos = _CIcos(lolo.fAngleRad);
	lolo.fSin = _CIsin(lolo.fAngleRad);
	bp0c->_11 = lolo.fCos;
	bp0c->_12 = -lolo.fSin;
	bp0c->_21 = lolo.fSin;
	bp0c->_22 = lolo.fCos;
}

//---- ----//

void __0067C043(LPD3DVECTOR bp08, LPD3DMATRIX bp0c, LPD3DMATRIX bp10) {
	D3DMATRIX local_16;

	C_0067BD81(bp08, &local_16);//dx_mat:make translation matrix?
	fast_MatrixMultiplication4x4(bp0c, &local_16, bp10);
}

void __0067C071(LPD3DVECTOR bp08, LPD3DMATRIX bp0c) {
	bp0c->_41 += bp08->x;
	bp0c->_42 += bp08->y;
	bp0c->_43 += bp08->z;
}

void __0067C0AB(LPD3DVECTOR bp08, LPD3DMATRIX bp0c, LPD3DMATRIX bp10) {
	D3DMATRIX local_16;

	C_0067BDF2(bp08, &local_16);//dx_mat:make translation matrix(2)?
	fast_MatrixMultiplication4x4(&local_16, bp0c, bp10);
}

void __0067C0D9(LPD3DVECTOR bp08, LPD3DMATRIX bp0c) {
	bp0c->_14 += bp08->x;
	bp0c->_24 += bp08->y;
	bp0c->_34 += bp08->z;
}

//---- ----//

//[local]
void C_0067C113(int bp08, float bp0c, LPD3DMATRIX bp10, LPD3DMATRIX bp14) {
	D3DMATRIX local_16;

	switch(bp08) {
		case 0: C_0067BE13(bp0c, &local_16); break;//dx_mat:x_rotate(1)
		case 1: C_0067BE71(bp0c, &local_16); break;//dx_mat:y_rotate(1)
		case 2: C_0067BECE(bp0c, &local_16); break;//dx_mat:z_rotate(1)
	}//end switch
	fast_MatrixMultiplication4x4(bp10, &local_16, bp14);
}

//dx_mat:rotate
void C_0067C17F(int bp08, float bp0c, LPD3DMATRIX bp10) {
	D3DMATRIX local_16;

	local_16 = *bp10;
	C_0067C113(bp08, bp0c, &local_16, bp10);
}

//[local]
void C_0067C1B2(int bp08, float bp0c, LPD3DMATRIX bp10, LPD3DMATRIX bp14) {
	D3DMATRIX local_16;

	switch(bp08) {
		case 0: C_0067BF2B(bp0c, &local_16); break;//dx_mat:x_rotate(2)
		case 1: C_0067BF89(bp0c, &local_16); break;//dx_mat:y_rotate(2)
		case 2: C_0067BFE6(bp0c, &local_16); break;//dx_mat:z_rotate(2)
	}//end switch
	fast_MatrixMultiplication4x4(&local_16, bp10, bp14);
}

//dx_mat:rotate(2)
void __0067C21E(int bp08, float bp0c, LPD3DMATRIX bp10) {
	D3DMATRIX local_16;

	local_16 = *bp10;
	C_0067C1B2(bp08, bp0c, &local_16, bp10);
}

//---- ----//

//dx_mat:transpose matrix 3x3
void C_0067C251(LPD3DMATRIX bp08, LPD3DMATRIX bp0c) {
	bp0c->_11 = bp08->_11; bp0c->_12 = bp08->_21; bp0c->_13 = bp08->_31;
	bp0c->_21 = bp08->_12; bp0c->_22 = bp08->_22; bp0c->_23 = bp08->_32;
	bp0c->_31 = bp08->_13; bp0c->_32 = bp08->_23; bp0c->_33 = bp08->_33;
}

//dx_mat:transpose matrix 4x4
void C_0067C2C0(LPD3DMATRIX bp08, LPD3DMATRIX bp0c) {
	bp0c->_11 = bp08->_11; bp0c->_12 = bp08->_21; bp0c->_13 = bp08->_31; bp0c->_14 = bp08->_41;
	bp0c->_21 = bp08->_12; bp0c->_22 = bp08->_22; bp0c->_23 = bp08->_32; bp0c->_24 = bp08->_42;
	bp0c->_31 = bp08->_13; bp0c->_32 = bp08->_23; bp0c->_33 = bp08->_33; bp0c->_34 = bp08->_43;
	bp0c->_41 = bp08->_14; bp0c->_42 = bp08->_24; bp0c->_43 = bp08->_34; bp0c->_44 = bp08->_44;
}

//dx_mat:transpose matrix 4x4[no copy]
void C_0067C383(LPD3DMATRIX bp08) {
	D3DMATRIX local_16;

	local_16 = *bp08;
	C_0067C2C0(&local_16, bp08);//dx_mat:transpose matrix 4x4
}

//dx_mat:compute perspective projection matrix?
void C_0067C3AE(float fScreenAspect/*bp08*/, float fFOV/*bp0c*/, float fNear/*bp10*/, float fFar/*bp14*/, float fX/*bp18*/, float fY/*bp1c*/, float fWidth/*bp20*/, float fHeight/*bp24*/, LPD3DMATRIX bp28) {
	struct {
		float local_38;
		float fNearTan;//local_37
		LPD3DMATRIX pD3DMatrix_2;//local_36
		float fRadFOV;//local_35
		D3DMATRIX local_34;
		D3DMATRIX local_18;
		struct t_aa0 *local_2;
		LPD3DMATRIX pD3DMatrix_1;//local_1
	}lolo;

	lolo.local_2 = C_00676578();
	lolo.pD3DMatrix_1 = &lolo.local_34;
	lolo.pD3DMatrix_2 = &lolo.local_18;
	fast_MatrixSetIdentity(lolo.pD3DMatrix_1);
	fast_MatrixSetIdentity(lolo.pD3DMatrix_2);
	if(bp28 && lolo.pD3DMatrix_1 && lolo.pD3DMatrix_2 && fNear > 0.0f && fNear < fFar) {
		//-- viewport[scale+translate] transform? --
/*
		+---+---+---+---+
		|(a)| 0 | 0 | 0 |
		+---+---+---+---+
		| 0 |-1 | 0 | 0 |
		+---+---+---+---+
		| 0 | 0 | 1 | 0 |
		+---+---+---+---+
		|(b)|(c)| 0 | 1 |
		+---+---+---+---+

		vertex transformed to:
		---------------------
		x' = (a) * x + (b)
		y' = - y + (c)
		z' = z
		w' = 1

*/
		//(a)
		if(lolo.local_2->f_860 != 0)
			lolo.pD3DMatrix_1->_11 = 0.75f;//3.0f/40f = 240.0f/320.0f = 480.0f/640.0f
		else
			lolo.pD3DMatrix_1->_11 = fScreenAspect;
		lolo.pD3DMatrix_1->_22 = -1.0f;
		lolo.pD3DMatrix_1->_33 = 1.0f;
		if(fWidth > 0.0f && fHeight > 0.0f) {
			if(lolo.local_2->f_860 != 0)
				lolo.local_38 = (fScreenAspect / 0.75f) * 2.0f;
			else
				lolo.local_38 = 2.0f;
			lolo.pD3DMatrix_1->_41 = (fX * 2.0f) / fWidth;//(b)
			lolo.pD3DMatrix_1->_42 = -(fY * lolo.local_38) / fHeight;//(c)
		}
		//-- perspective transform? --
/*
		+---+---+---+---+
		| 1 | 0 | 0 | 0 |
		+---+---+---+---+
		| 0 | 1 | 0 | 0 |
		+---+---+---+---+
		| 0 | 0 |(d)|(e)|
		+---+---+---+---+
		| 0 | 0 |(f)| 0 |
		+---+---+---+---+

		vertex transformed to:
		---------------------
		x' = x
		y' = y
		z' = (d) * z + (f)
		w' = (e) * z

		noramlized to:
		---------------------
		x'' = x / ((e) * z)
		y'' = y / ((e) * z)
		z'' = ((d) * z + (f)) / z * ((e))
		w'' = 1
*/
		lolo.fRadFOV = dx_mat_degreeToRadian(fFOV);
		lolo.fNearTan = fNear * _CItan(lolo.fRadFOV / 2.0f);//half width of the near plane
		lolo.pD3DMatrix_2->_33 = lolo.fNearTan * fFar / ((fFar - fNear) * fNear);//(d)
		lolo.pD3DMatrix_2->_34 = lolo.fNearTan / fNear;//(e)
		lolo.pD3DMatrix_2->_43 = -lolo.fNearTan * fFar / (fFar - fNear);//(f)
		lolo.pD3DMatrix_2->_44 = 0;
		//-- combine --
/*
		+---+---+---+---+
		|(a)| 0 | 0 | 0 |
		+---+---+---+---+
		| 0 |-1 | 0 | 0 |
		+---+---+---+---+
		|b*e|c*e|(d)|(e)|
		+---+---+---+---+
		| 0 | 0 |(f)| 0 |
		+---+---+---+---+
*/
		fast_MatrixMultiplication4x4(lolo.pD3DMatrix_2, lolo.pD3DMatrix_1, bp28);
	}
}

//(buggy?)projection matrix?
void __0067C573(float fFOV/*bp08*/, float fNear/*bp0c*/, float fFar/*bp10*/, LPD3DMATRIX bp14) {
	struct  {
		float fNearTan;//local_36
		LPD3DMATRIX pD3DMatrix_2;//local_35
		float fRadFOV;//local_34
		D3DMATRIX local_33;
		D3DMATRIX local_17;
		LPD3DMATRIX pD3DMatrix_1;//local_1
	}lolo;

	lolo.pD3DMatrix_1 = &lolo.local_33;
	lolo.pD3DMatrix_2 = &lolo.local_17;
	fast_MatrixSetIdentity(lolo.pD3DMatrix_1);
	fast_MatrixSetIdentity(lolo.pD3DMatrix_2);
	//-- --
	if(bp14 && lolo.pD3DMatrix_1 && lolo.pD3DMatrix_2 && fNear > 0.0f && fNear < fFar) {
		fast_MatrixSetIdentity(bp14);
		lolo.fRadFOV = dx_mat_degreeToRadian(fFOV);
		lolo.fNearTan = fNear * _CItan(lolo.fRadFOV / 2.0f);//half width of the near plane
		//-- --
		lolo.pD3DMatrix_1->_11 = fFar / lolo.fNearTan;
		lolo.pD3DMatrix_1->_22 = fFar / lolo.fNearTan;
		//-- --
		lolo.pD3DMatrix_2->_33 = fNear / (fNear - fFar);//should be fFar / (fFar - fNear)?
		lolo.pD3DMatrix_2->_34 = 1.0f;
		lolo.pD3DMatrix_2->_43 = (-fNear * fFar) / (fNear - fFar);//should be (-fNear * fFar) / (fFar - fNear)?
		lolo.pD3DMatrix_2->_44 = 0;
		//-- --
		fast_MatrixMultiplication4x4(lolo.pD3DMatrix_2, lolo.pD3DMatrix_1, bp14);
	}
}

//dx_mat:destroy "struct tMatrixInfo *"
void C_0067C6A6(struct tMatrixInfo *bp08) {
	struct t_aa0 *local_1;

	if(bp08) {
		if(bp08->dwHasStack) {//else 0067C6EE
			mem_free(bp08->f_0c, __FF7FILE__, 0x6a9);
			mem_free(bp08->f_10, __FF7FILE__, 0x6aa);
		}
		dx_mat_D3DMATRIX_free(bp08->f_14);
		dx_mat_D3DMATRIX_free(bp08->f_18);
		dx_mat_D3DMATRIX_free(bp08->f_1c);
		local_1 = C_00676578();
		if(local_1) {
			C_0067A27C(bp08->f_20, local_1);//dx_mat:"IDirect3DDevice::DeleteMatrix"
			C_0067A27C(bp08->f_24, local_1);//dx_mat:"IDirect3DDevice::DeleteMatrix"
			C_0067A27C(bp08->f_28, local_1);//dx_mat:"IDirect3DDevice::DeleteMatrix"
		}
		mem_free(bp08, __FF7FILE__, 0x6ba);
	}
}

//dx_mat:create "struct tMatrixInfo *"
struct tMatrixInfo *C_0067C77C(int dwCount/*bp08*/) {
	struct {
		int i;//local_2
		struct tMatrixInfo *local_1;
	}lolo;

	lolo.local_1 = (struct tMatrixInfo *)mem_calloc(1, sizeof(struct tMatrixInfo), __FF7FILE__, 0x6c2);
	if(lolo.local_1 && dwCount > 0) {
		//-- --
		lolo.local_1->dwHasStack = 1;
		lolo.local_1->dwMtxCount = dwCount;
		lolo.local_1->f_0c = (unsigned char *)mem_calloc(dwCount, sizeof(unsigned char), __FF7FILE__, 0x6cb);
		lolo.local_1->f_10 = (LPD3DMATRIX)mem_calloc(dwCount, sizeof(D3DMATRIX), __FF7FILE__, 0x6cc);
		if(lolo.local_1->f_10) {
			for(lolo.i = 0; lolo.i < dwCount; lolo.i ++)
				fast_MatrixSetIdentity(&(lolo.local_1->f_10[lolo.i]));
		}
		lolo.local_1->f_20 = C_0067A2C8(C_00676578());//dx_mat:"IDirect3DDevice::CreateMatrix"
	}

	return lolo.local_1;
}

//dx_mat:create "struct tMatrixInfo *"(0)
struct tMatrixInfo *C_0067C854() {
	return C_0067C77C(0);//dx_mat:create "struct tMatrixInfo *"
}

//GRAPHIC_0_48:SetMatrix
void C_0067C863(int bp08, LPD3DMATRIX bp0c, struct tMatrixInfo *bp10, struct t_aa0 *bp14) {
	if(bp10) {
		switch(bp08) {
			case 0://world?
				if(bp10->f_14)
					*bp10->f_14 = *bp0c;
				else
					bp10->f_14 = bp0c;
				//-- [for execute buffer?] --
				if(bp10->f_20 == 0)
					bp10->f_20 = C_0067A2C8(bp14);//dx_mat:"IDirect3DDevice::CreateMatrix"
				if(bp10->f_14)
					C_0067A31B(bp0c, bp10->f_20, bp14);//dx_mat:"IDirect3DDevice::SetMatrix"
			break;
			case 1://view?
				if(bp10->f_18)
					*bp10->f_18 = *bp0c;
				else
					bp10->f_18 = bp0c;
				//-- [for execute buffer?] --
				if(bp10->f_24 == 0)
					bp10->f_24 = C_0067A2C8(bp14);//dx_mat:"IDirect3DDevice::CreateMatrix"
				if(bp10->f_18)
					C_0067A31B(bp0c, bp10->f_24, bp14);//dx_mat:"IDirect3DDevice::SetMatrix"
			break;
			case 2://projection?
				if(bp10->f_1c)
					*bp10->f_1c = *bp0c;
				else
					bp10->f_1c = bp0c;
				//-- [for execute buffer?] --
				if(bp10->f_28 == 0)
					bp10->f_28 = C_0067A2C8(bp14);//dx_mat:"IDirect3DDevice::CreateMatrix"
				if(bp10->f_1c)
					C_0067A31B(bp0c, bp10->f_28, bp14);//dx_mat:"IDirect3DDevice::SetMatrix"
			break;
		}//end switch
	}
}

//dx_mat:get "global" matrix
LPD3DMATRIX C_0067C9BE(int dwMatrixType/*bp08*/, struct tMatrixInfo *bp0c) {
	LPD3DMATRIX local_1;
	
	local_1 = 0;
	if(bp0c) {
		switch(dwMatrixType) {
			case 0: local_1 = bp0c->f_14; break;//world?
			case 1: local_1 = bp0c->f_18; break;//view?
			case 2: local_1 = bp0c->f_1c; break;//projection?
		}//end switch
	}

	return local_1;
}

//[called by unused]
void C_0067CA11(int dwSomeValue/*bp08*/, int dwIndex/*bp0c*/, struct tMatrixInfo *bp10) {
	if(bp10 && bp10->dwHasStack && dwIndex < bp10->dwMtxCount)
		bp10->f_0c[dwIndex] = dwSomeValue;
}

//[called by unused]
void C_0067CA3E(int dwSomeValue/*bp08*/, int dwIndex/*bp0c*/, LPD3DMATRIX bp10, struct tMatrixInfo *bp14) {
	if(bp14 && bp14->dwHasStack && dwIndex >= 0 && dwIndex < bp14->dwMtxCount) {
		C_0067CA11(dwSomeValue, dwIndex, bp14);
		bp14->f_10[dwIndex] = *bp10;
	}
}

void __0067CA92(int dwMatrixType/*bp08*/, int dwIndex/*bp0c*/, struct tMatrixInfo *bp10, struct t_aa0 *bp14) {
	if(bp10 && bp10->dwHasStack && dwIndex < bp10->dwMtxCount)
		C_00660BE3(dwMatrixType, &(bp10->f_10[dwIndex]), bp10, bp14);//G_DRV_48:SetMatrix
}

void __0067CAD3(int dwMatrixType/*bp08*/, LPD3DMATRIX bp0c, struct tMatrixInfo *bp10, struct t_aa0 *bp14) {
	D3DMATRIX local_16;

	if(bp10) {
		switch(dwMatrixType) {
			case 0://world?
				if(bp10->f_14) {
					local_16 = *bp10->f_14;
					fast_MatrixMultiplication4x4(&local_16, bp0c, bp10->f_14);
					C_0067A31B(bp10->f_14, bp10->f_20, bp14);//dx_mat:"IDirect3DDevice::SetMatrix"
				}
			break;
			case 1://view?
				if(bp10->f_18) {
					local_16 = *bp10->f_18;
					fast_MatrixMultiplication4x4(&local_16, bp0c, bp10->f_18);
					C_0067A31B(bp10->f_18, bp10->f_24, bp14);//dx_mat:"IDirect3DDevice::SetMatrix"
				}
			break;
			case 2://projection?
				if(bp10->f_1c) {
					local_16 = *bp10->f_1c;
					fast_MatrixMultiplication4x4(&local_16, bp0c, bp10->f_1c);
					C_0067A31B(bp10->f_1c, bp10->f_28, bp14);//dx_mat:"IDirect3DDevice::SetMatrix"
				}
			break;
		}//end switch
	}
}

//dx_mat:set "struct t_aa0::f_2fc"
void C_0067CBF1(LPD3DMATRIX bp08, struct t_aa0 *bp0c) {
	if(bp0c && bp0c->f_2fc)
		*bp0c->f_2fc = *bp08;
}

//dx_mat:multiply by "struct t_aa0::f_2fc"
//(note:called by unused stuff only)
void C_0067CC1F(LPD3DMATRIX bp08, struct t_aa0 *bp0c) {
	D3DMATRIX local_16;

	if(bp0c && bp0c->f_2fc) {
		local_16 = *bp0c->f_2fc;
		fast_MatrixMultiplication4x4(&local_16, bp08, bp0c->f_2fc);
	}
}

int C_0067D1FB(LPD3DMATRIX);//[local]make [view/proj/viewport] transform?

//dx_mat:set view matrix?
void C_0067CC6C(LPD3DMATRIX bp08, struct t_aa0 *bp0c) {
	struct tMatrixInfo *pMatrixInfo;

	if(bp0c && bp0c->f_2ec) {
		//-- --
		pMatrixInfo = bp0c->f_2ec->f_40;
		if(pMatrixInfo) {
			//
			//
			C_00660BE3(1/*view?*/, bp08, pMatrixInfo, bp0c);//G_DRV_48:SetMatrix
			//
			//
			//
			//
			//
		}
		//-- --
		C_0067D1FB(&(bp0c->f_890));//[local]make [view/proj/viewport] transform?
		C_0067C2C0(&(bp0c->f_890), &(bp0c->f_8d0));//dx_mat:transpose matrix 4x4
	}
}

//dx_mat:projection matrix related?
void C_0067CCDE(float fFOV/*bp08*/, float fNear/*bp0c*/, float fFar/*bp10*/, float fX/*bp14*/, float fY/*bp18*/, float fWidth/*bp1c*/, float fHeight/*bp20*/, struct t_aa0 *bp24) {
	struct {
		struct tMatrixInfo *pMatrixInfo;//local_18
		D3DMATRIX pD3DMatrixProj;//local_17
		float fScreenAspect;//local_1
	}lolo;

	if(bp24 && bp24->f_2ec) {
		//-- --
		lolo.pMatrixInfo = bp24->f_2ec->f_40;
		if(lolo.pMatrixInfo) {//else 0067CDA4
			lolo.fScreenAspect = C_006605CC(bp24);//g_drv:get some screen ratio?
			C_0067C3AE(lolo.fScreenAspect, fFOV, fNear, fFar, fX, fY, fWidth, fHeight, &lolo.pD3DMatrixProj);//dx_mat:compute perspective projection matrix?
			C_00660BE3(2/*projection?*/, &lolo.pD3DMatrixProj, lolo.pMatrixInfo, bp24);//G_DRV_48:SetMatrix
			bp24->fFOV = fFOV;
			bp24->fNear = fNear;
			bp24->fFar = fFar;
			bp24->f_9a8 = fX;
			bp24->f_9ac = fY;
		}
		//-- --
		C_0067D1FB(&(bp24->f_890));//[local]make [view/proj/viewport] transform?
		C_0067C2C0(&(bp24->f_890), &(bp24->f_8d0));//dx_mat:transpose matrix 4x4
	}
}

/*
+-----+-----+-----+-----+
| w/2 |  0  |  0  |  0  |
+-----+-----+-----+-----+
|  0  |-h/2 |  0  |  0  |
+-----+-----+-----+-----+
|  0  |  0  |  1  |  0  |
+-----+-----+-----+-----+
|Tx+..|Ty-..|  0  |  1  |
+-----+-----+-----+-----+
*/
//[local]make viewport transform matrix?
void C_0067CDD5(LPD3DMATRIX bp08, struct t_aa0 *bp0c) {
	fast_MatrixSetIdentity(bp08);
	bp08->_11 = (float)(bp0c->dwView_width / 2);
	if(bp0c->f_860 != 0)
		bp08->_22 = (float)(-(bp0c->f_860 / 2));
	else
		bp08->_22 = (float)(-(bp0c->dwView_height / 2));
	bp08->_41 = bp0c->dwView_x0 + bp08->_11;
	bp08->_42 = (float)bp0c->dwView_y0 - -(bp0c->dwView_height / 2);
}

////////////////////////////////////////

//dx_mat:matrix multiplication by "struct t_aa0::f_8d0" 4x4[transpose](2)
int C_0067CE83(LPD3DMATRIX bp08, LPD3DMATRIX bp0c) {
	C_0067D2BF(bp08, bp0c);//dx_mat:matrix multiplication by "struct t_aa0::f_8d0" 4x4[transpose]

	return 1;
}

int C_0067CE9D(LPD3DMATRIX bp08, LPD3DVECTOR bp0c, struct tVECTOR_F4 *bp10, struct tVECTOR_F4 *bp14) {
	struct {
		D3DMATRIX local_17;
		int dwResult;//local_1
	}lolo;

	lolo.dwResult = 0;
	if(C_0067CE83(bp08, &lolo.local_17)) {//dx_mat:matrix multiplication by "struct t_aa0::f_8d0" 4x4[transpose](2)
		fast_multVectorByTransform(&lolo.local_17, bp0c, bp10);
		C_0067B9F7(bp10, bp14);//dx_mat:homogenize vector
		if(bp10->w > 0.0)
			lolo.dwResult = 1;
	}

	return lolo.dwResult;
}

////////////////////////////////////////

//[local]combine all transforms(2)?
int C_0067CF03(LPD3DMATRIX bp08, LPD3DMATRIX bp0c) {
	struct {
		D3DMATRIX local_53;
		struct tMatrixInfo *pMatrixInfo;//local_37
		D3DMATRIX local_36;
		LPD3DMATRIX pD3DMatrixView;//local_20
		int dwResult;//local_19
		LPD3DMATRIX pD3DMatrixProj;//local_18
		D3DMATRIX sD3DMatrixViewport;//local_17
		struct t_aa0 *local_1;
	}lolo;

	lolo.dwResult = 0;
	lolo.local_1 = C_00676578();
	if(lolo.local_1 && lolo.local_1->f_2ec) {
		//-- --
		lolo.pMatrixInfo = lolo.local_1->f_2ec->f_40;
		lolo.pD3DMatrixView = C_0067C9BE(1/*view?*/, lolo.pMatrixInfo);//dx_mat:get "global" matrix
		lolo.pD3DMatrixProj = C_0067C9BE(2/*projection?*/, lolo.pMatrixInfo);//dx_mat:get "global" matrix
		if(lolo.pD3DMatrixView && lolo.pD3DMatrixProj) {
			fast_MatrixMultiplicationRotTrans(bp08, lolo.pD3DMatrixView, &lolo.local_53);
			C_0067BC5B(&lolo.local_53);//dx_mat:last column to {0,0,0,1}
			fast_MatrixMultiplication4x4(&lolo.local_53, lolo.pD3DMatrixProj, &lolo.local_36);
			C_0067CDD5(&lolo.sD3DMatrixViewport, lolo.local_1);//[local]make viewport transform matrix?
			fast_MatrixMultiplication4x4(&lolo.local_36, &lolo.sD3DMatrixViewport, bp0c);
			lolo.dwResult = 1;
		}
	}

	return lolo.dwResult;
}

//[used by ad_data.cpp only]
int C_0067CFF0(LPD3DMATRIX bp08, LPD3DVECTOR bp0c, struct tVECTOR_F4 *bp10, struct tVECTOR_F4 *bp14) {
	struct {
		D3DMATRIX local_17;
		int dwResult;//local_1
	}lolo;

	lolo.dwResult = 0;
	if(C_0067CF03(bp08, &lolo.local_17)) {//combine all transforms(2)?
		fast_multVectorByTransform(&lolo.local_17, bp0c, bp10);
		C_0067B9F7(bp10, bp14);//dx_mat:homogenize vector
		if(bp10->w > 0.0)
			lolo.dwResult = 1;
	}

	return lolo.dwResult;
}

////////////////////////////////////////

//[used by dx_3d2d.cpp only]
int C_0067D056(LPD3DMATRIX bp08, struct tVECTOR_F4 *bp0c, struct tVECTOR_F4 *bp10) {
	struct {
		D3DMATRIX local_17;
		int dwResult;//local_1
	}lolo;

	lolo.dwResult = 0;
	if(C_0067CE83(bp08, &lolo.local_17)) {//dx_mat:matrix multiplication by "struct t_aa0::f_8d0" 4x4[transpose](2)
		bp0c->x = lolo.local_17._41;
		bp0c->y = lolo.local_17._42;
		bp0c->z = lolo.local_17._43;
		bp0c->w = lolo.local_17._44;
		C_0067B9F7(bp0c, bp10);//dx_mat:homogenize vector
		if(bp0c->w > 0.0)
			lolo.dwResult = 1;
	}

	return lolo.dwResult;
}

int __0067D0CB(LPD3DVECTOR bp08, struct tVECTOR_F4 *bp0c, struct tVECTOR_F4 *bp10) {
	struct {
		int local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_2 = 0;
	lolo.local_1 = C_00676578();
	if(lolo.local_1)
		lolo.local_2 = C_0067CE9D(lolo.local_1->f_2fc, bp08, bp0c, bp10);

	return lolo.local_2;
}

int __0067D10E(LPD3DVECTOR bp08, struct tVECTOR_F4 *bp0c, struct tVECTOR_F4 *bp10) {
	struct {
		int local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_2 = 0;
	lolo.local_1 = C_00676578();
	if(lolo.local_1)
		lolo.local_2 = C_0067CFF0(lolo.local_1->f_2fc, bp08, bp0c, bp10);

	return lolo.local_2;
}

int __0067D151(LPD3DMATRIX bp08, LPD3DMATRIX bp0c) {
	struct {
		D3DMATRIX local_21;
		struct tMatrixInfo *pMatrixInfo;//local_5
		LPD3DMATRIX pD3DMatrixView;//local_4
		int dwResult;//local_3
		LPD3DMATRIX pD3DMatrixProj;//local_2
		struct t_aa0 *local_1;
	}lolo;

	lolo.dwResult = 0;
	lolo.local_1 = C_00676578();
	if(lolo.local_1 && lolo.local_1->f_2ec) {
		//-- --
		lolo.pMatrixInfo = lolo.local_1->f_2ec->f_40;
		lolo.pD3DMatrixView = C_0067C9BE(1/*view?*/, lolo.pMatrixInfo);//dx_mat:get "global" matrix
		lolo.pD3DMatrixProj = C_0067C9BE(2/*projection?*/, lolo.pMatrixInfo);//dx_mat:get "global" matrix
		if(lolo.pD3DMatrixView && lolo.pD3DMatrixProj) {
			fast_MatrixMultiplicationRotTrans(bp08, lolo.pD3DMatrixView, &lolo.local_21);
			C_0067BC5B(&lolo.local_21);//dx_mat:last column to {0,0,0,1}
			fast_MatrixMultiplication4x4(&lolo.local_21, lolo.pD3DMatrixProj, bp0c);
			//
			//
			lolo.dwResult = 1;
		}
	}

	return lolo.dwResult;
}

//[local]make [view/proj/viewport] transform?
int C_0067D1FB(LPD3DMATRIX bp08) {
	struct {
		struct tMatrixInfo *pMatrixInfo;//local_37
		D3DMATRIX sD3DMatrixViewProj;//local_36
		LPD3DMATRIX pD3DMatrixView;//local_20
		int dwResult;//local_19
		LPD3DMATRIX pD3DMatrixProj;//local_18
		D3DMATRIX sD3DMatrixViewport;//local_17
		struct t_aa0 *local_1;
	}lolo;

	lolo.dwResult = 0;
	lolo.local_1 = C_00676578();
	if(lolo.local_1 && lolo.local_1->f_2ec) {
		//-- --
		lolo.pMatrixInfo = lolo.local_1->f_2ec->f_40;
		lolo.pD3DMatrixView = C_0067C9BE(1/*view?*/, lolo.pMatrixInfo);//dx_mat:get "global" matrix
		lolo.pD3DMatrixProj = C_0067C9BE(2/*projection?*/, lolo.pMatrixInfo);//dx_mat:get "global" matrix
		if(lolo.pD3DMatrixView && lolo.pD3DMatrixProj) {
			//
			//
			fast_MatrixMultiplication4x4(lolo.pD3DMatrixView, lolo.pD3DMatrixProj, &lolo.sD3DMatrixViewProj);
			C_0067CDD5(&lolo.sD3DMatrixViewport, lolo.local_1);//[local]make viewport transform matrix?
			fast_MatrixMultiplication4x4(&lolo.sD3DMatrixViewProj, &lolo.sD3DMatrixViewport, bp08);
			lolo.dwResult = 1;
		}
	}

	return lolo.dwResult;
}

//dx_mat:matrix multiplication by "struct t_aa0::f_8d0" 4x4[transpose]
void C_0067D2BF(LPD3DMATRIX bp08, LPD3DMATRIX bp0c) {
	fast_MatrixMultiplication4x4_transpose(bp08, &(C_00676578()->f_8d0), bp0c);
}

////////////////////////////////////////
//matrix inversion
////////////////////////////////////////

//[local]minor's determinant at (bp08,bp0c)
float C_0067D2DF(int bp08/*line number*/, int bp0c/*column number*/, LPD3DMATRIX bp10) {
	struct {
		float bp_1c;
		float *_lin_3;//bp_18
		float *_lin_2;//bp_14
		float *_lin_1;//bp_10
		int _col_3;//bp_0c
		int _col_1;//bp_08
		int _col_2;//bp_04
	}lolo;

	//compute the determinant of the 3x3 matrice constructed
	//by removing the line bp8 and the column bp0c from
	//the 4x4 matrix bp10
	lolo.bp_1c = 0;
	//-- pick columns
	switch(bp0c) {
		case 1:                  lolo._col_1 = 1; lolo._col_2 = 2; lolo._col_3 = 3; break;
		case 2: lolo._col_1 = 0;                  lolo._col_2 = 2; lolo._col_3 = 3; break;
		case 3: lolo._col_1 = 0; lolo._col_2 = 1;                  lolo._col_3 = 3; break;
		case 4: lolo._col_1 = 0; lolo._col_2 = 1; lolo._col_3 = 2;                  break;
	}
	//-- pick lines
	switch(bp08) {
		case 1:
			//--
			lolo._lin_1 = &bp10->_21;
			lolo._lin_2 = &bp10->_31;
			lolo._lin_3 = &bp10->_41;
		break;
		case 2:
			lolo._lin_1 = &bp10->_11;
			//--
			lolo._lin_2 = &bp10->_31;
			lolo._lin_3 = &bp10->_41;
		break;
		case 3:
			lolo._lin_1 = &bp10->_11;
			lolo._lin_2 = &bp10->_21;
			//--
			lolo._lin_3 = &bp10->_41;
		break;
		case 4:
			lolo._lin_1 = &bp10->_11;
			lolo._lin_2 = &bp10->_21;
			lolo._lin_3 = &bp10->_31;
			//--
		break;
	}//end switch
/*
	       _col_1 _col_2 _col_3
	      +------+------+------+
	_lin_1| 1/1  | 1/2  | 1/3  |
	      +------+------+------+
	_lin_2| 2/1  | 2/2  | 2/3  |
	      +------+------+------+
	_lin_3| 3/1  | 3/2  | 3/3  |
	      +------+------+------+
*/
	lolo.bp_1c =
		(lolo._lin_2[lolo._col_2] * lolo._lin_3[lolo._col_3] - lolo._lin_2[lolo._col_3] * lolo._lin_3[lolo._col_2]) * lolo._lin_1[lolo._col_1] +
		(lolo._lin_1[lolo._col_3] * lolo._lin_3[lolo._col_2] - lolo._lin_1[lolo._col_2] * lolo._lin_3[lolo._col_3]) * lolo._lin_2[lolo._col_1] +
		(lolo._lin_1[lolo._col_2] * lolo._lin_2[lolo._col_3] - lolo._lin_1[lolo._col_3] * lolo._lin_2[lolo._col_2]) * lolo._lin_3[lolo._col_1]
	;

	return lolo.bp_1c;
}

//[local]cofactor at(bp08,bp0c)
float C_0067D4A7(int bp08/*line number*/, int bp0c/*column number*/, LPD3DMATRIX bp10) {
	float local_1;
	
	local_1 = C_0067D2DF(bp08, bp0c, bp10);//minor's determinant at (bp08,bp0c)
/*
	    1   2   3   4
	  +---+---+---+---+
	1 | + | - | + | - |
	  +---+---+---+---+
	2 | - | + | - | + |
	  +---+---+---+---+
	3 | + | - | + | - |
	  +---+---+---+---+
	4 | - | + | - | + |
	  +---+---+---+---+
*/
	if(1 & (bp08 + bp0c))
		local_1 = -local_1;

	return local_1;
}

//[local]inverse line
void C_0067D4DE(int bp08/*line number*/, LPD3DMATRIX bp0c, LPD3DMATRIX bp10) {
	switch(bp08) {
		case 1:
			bp10->_11 = C_0067D4A7(bp08, 1, bp0c);//cofactor at(bp08,bp0c)
			bp10->_12 = C_0067D4A7(bp08, 2, bp0c);//cofactor at(bp08,bp0c)
			bp10->_13 = C_0067D4A7(bp08, 3, bp0c);//cofactor at(bp08,bp0c)
			bp10->_14 = C_0067D4A7(bp08, 4, bp0c);//cofactor at(bp08,bp0c)
		break;
		case 2:
			bp10->_21 = C_0067D4A7(bp08, 1, bp0c);//cofactor at(bp08,bp0c)
			bp10->_22 = C_0067D4A7(bp08, 2, bp0c);//cofactor at(bp08,bp0c)
			bp10->_23 = C_0067D4A7(bp08, 3, bp0c);//cofactor at(bp08,bp0c)
			bp10->_24 = C_0067D4A7(bp08, 4, bp0c);//cofactor at(bp08,bp0c)
		break;
		case 3:
			bp10->_31 = C_0067D4A7(bp08, 1, bp0c);//cofactor at(bp08,bp0c)
			bp10->_32 = C_0067D4A7(bp08, 2, bp0c);//cofactor at(bp08,bp0c)
			bp10->_33 = C_0067D4A7(bp08, 3, bp0c);//cofactor at(bp08,bp0c)
			bp10->_34 = C_0067D4A7(bp08, 4, bp0c);//cofactor at(bp08,bp0c)
		break;
		case 4:
			bp10->_41 = C_0067D4A7(bp08, 1, bp0c);//cofactor at(bp08,bp0c)
			bp10->_42 = C_0067D4A7(bp08, 2, bp0c);//cofactor at(bp08,bp0c)
			bp10->_43 = C_0067D4A7(bp08, 3, bp0c);//cofactor at(bp08,bp0c)
			bp10->_44 = C_0067D4A7(bp08, 4, bp0c);//cofactor at(bp08,bp0c)
		break;
	}//end switch
}

//[local]scale matrix[for inverse](0)
void C_0067D6A4(float bp08, LPD3DMATRIX bp0c) {
	bp0c->_11 *= bp08; bp0c->_12 *= bp08; bp0c->_13 *= bp08; bp0c->_14 *= bp08;
	bp0c->_21 *= bp08; bp0c->_22 *= bp08; bp0c->_23 *= bp08; bp0c->_24 *= bp08;
	bp0c->_31 *= bp08; bp0c->_32 *= bp08; bp0c->_33 *= bp08; bp0c->_34 *= bp08;
	bp0c->_41 *= bp08; bp0c->_42 *= bp08; bp0c->_43 *= bp08; bp0c->_44 *= bp08;
}

//[local]scale matrix[for inverse](1)
void C_0067D797(float bp08, LPD3DMATRIX bp0c) {
	float local_1;

	if(bp08 != 0.0f) {
		local_1 = 1.0f / bp08;
		C_0067D6A4(local_1, bp0c);//scale matrix[for inverse](0)
	}
}

//[local]determinant[for inverse]
float C_0067D7CB(LPD3DMATRIX bp08, LPD3DMATRIX bp0c) {
	//bp0c's contains bp08's matrix of cofactor's first line
	float local_1 = bp08->_11 * bp0c->_11 + bp08->_12 * bp0c->_12 + bp08->_13 * bp0c->_13 + bp08->_14 * bp0c->_14;

	return local_1;
}

//dx_mat:compute matrix inverse
int C_0067D80A(LPD3DMATRIX bp08, LPD3DMATRIX bp0c) {
	struct {
		float local_18;
		D3DMATRIX local_17;
		int dwResult;//local_1
	}lolo;

	lolo.dwResult = 0;
	//-- matrix of cofactor's first line
	C_0067D4DE(1, bp08, &lolo.local_17);//inverse line
	//-- matrix determinant
	lolo.local_18 = C_0067D7CB(bp08, &lolo.local_17);//determinant[for inverse]
	if(lolo.local_18 != 0.0f) {
		//-- matrix of cofactors's lines 2, 3 and 4
		C_0067D4DE(2, bp08, &lolo.local_17);//inverse line
		C_0067D4DE(3, bp08, &lolo.local_17);//inverse line
		C_0067D4DE(4, bp08, &lolo.local_17);//inverse line
		//-- adjugate
		C_0067C2C0(&lolo.local_17, bp0c);//dx_mat:transpose matrix 4x4
		//-- divide by determinant
		C_0067D797(lolo.local_18, bp0c);//scale matrix[for inverse](1)
		//--
		lolo.dwResult = 1;
	}

	return lolo.dwResult;
}

////////////////////////////////////////
//
////////////////////////////////////////

//(test this module?)
void __0067D8B0(struct t_aa0 *bp08) {
	struct {
		float fX;//local_22
		float fY;//local_21
		LPD3DMATRIX pD3DMatrix1;//local_20
		float fWidth;//local_19
		struct tVECTOR_F4 vectF4_1;//local_18
		LPD3DMATRIX pD3DMatrix2;//local_14
		D3DVECTOR fVect2;//local_13
		struct tVECTOR_F4 vectF4_result;//local_10
		float fHeight;//local_6
		LPD3DMATRIX pD3DMatrix3;//local_5
		D3DVECTOR fVect1;//local_4
		LPD3DMATRIX pD3DMatrix4;//local_1
	}lolo;

	lolo.fX = 0;
	lolo.fY = 0;
	lolo.fWidth = (float)bp08->dwView_width;
	lolo.fHeight = (float)bp08->dwView_width;//should be height?
	//(0, 0, 0)
	lolo.fVect1.x = 0; lolo.fVect1.y = 0; lolo.fVect1.z = 0;
	//(10.0f, 100.0f, 1000.0f)
	lolo.fVect2.x = 10.0f; lolo.fVect2.y = 100.0f; lolo.fVect2.z = 1000.0f;
	//--
	lolo.pD3DMatrix1 = dx_mat_D3DMATRIX_alloc();
	lolo.pD3DMatrix2 = dx_mat_D3DMATRIX_alloc();
	lolo.pD3DMatrix3 = dx_mat_D3DMATRIX_alloc();
	lolo.pD3DMatrix4 = dx_mat_D3DMATRIX_alloc();
	if(lolo.pD3DMatrix1 && lolo.pD3DMatrix2 && lolo.pD3DMatrix3 && lolo.pD3DMatrix4) {//else 0067DAF5
		C_0067BD81(&lolo.fVect1, lolo.pD3DMatrix1);//dx_mat:make translation matrix?
		C_0067BD81(&lolo.fVect2, lolo.pD3DMatrix2);//dx_mat:make translation matrix?
		//-- lolo.pD3DMatrix3 = lolo.pD3DMatrix1 * lolo.pD3DMatrix2?
		fast_MatrixMultiplication4x4(lolo.pD3DMatrix1, lolo.pD3DMatrix2, lolo.pD3DMatrix3);
		//-- lolo.pD3DMatrix4 = lolo.pD3DMatrix3 * lolo.pD3DMatrix2?
		fast_MatrixMultiplication4x4(lolo.pD3DMatrix3, lolo.pD3DMatrix2, lolo.pD3DMatrix4);
		//--
		fast_MatrixSetIdentity(lolo.pD3DMatrix3);
		C_0067C3AE(C_006605CC(bp08), 30.0f, 10.0f, 1000.0f, lolo.fX, lolo.fY, lolo.fWidth, lolo.fHeight, lolo.pD3DMatrix3);//dx_mat:compute perspective projection matrix?
		C_0067C3AE(C_006605CC(bp08), 90.0f, 100.0f, 1000.0f, lolo.fX, lolo.fY, lolo.fWidth, lolo.fHeight, lolo.pD3DMatrix3);//dx_mat:compute perspective projection matrix?
		//(10.0f, 10.0f, 999.0f)
		lolo.vectF4_1.x = 10.0f; lolo.vectF4_1.y = 10.0f; lolo.vectF4_1.z = 999.0f;
		//?
		lolo.vectF4_1.z = 1000.0f;
		//?
		//-- --
		//(20.0f, 20.0f, 200.0f, 1.0f)
		lolo.vectF4_1.x = 20.0f; lolo.vectF4_1.y = 20.0f; lolo.vectF4_1.z = 200.0f; lolo.vectF4_1.w = 1.0f;
		C_0067B555(lolo.pD3DMatrix3, &lolo.vectF4_1, &lolo.vectF4_result);//matrix(transform) x homogeneous vector
		C_0067B998(&lolo.vectF4_result);//homogenize vector[no copy]
		//-- --
		//(10.0f, 10.0f, 10.0f)
		lolo.vectF4_1.x = 10.0f; lolo.vectF4_1.y = 10.0f; lolo.vectF4_1.z = 10.0f;
		//?
		//-- --
		//(20.0f, 20.0f, 799.0f, 1.0f);
		lolo.vectF4_1.x = 20.0f; lolo.vectF4_1.y = 20.0f; lolo.vectF4_1.z = 799.0f; lolo.vectF4_1.w = 1.0f;
		C_0067B555(lolo.pD3DMatrix3, &lolo.vectF4_1, &lolo.vectF4_result);//matrix(transform) x homogeneous vector
		C_0067B998(&lolo.vectF4_result);//homogenize vector[no copy]
		//-- --
		//(10.0f, 10.0f, 5.0f, 1.0f)
		lolo.vectF4_1.x = 10.0f; lolo.vectF4_1.y = 10.0f; lolo.vectF4_1.z = 5.0f; lolo.vectF4_1.w = 1.0f;
		C_0067B555(lolo.pD3DMatrix3, &lolo.vectF4_1, &lolo.vectF4_result);//matrix(transform) x homogeneous vector
		C_0067B998(&lolo.vectF4_result);//homogenize vector[no copy]
	}
	dx_mat_D3DMATRIX_free(lolo.pD3DMatrix4);
	dx_mat_D3DMATRIX_free(lolo.pD3DMatrix3);
	dx_mat_D3DMATRIX_free(lolo.pD3DMatrix2);
	dx_mat_D3DMATRIX_free(lolo.pD3DMatrix1);
}
