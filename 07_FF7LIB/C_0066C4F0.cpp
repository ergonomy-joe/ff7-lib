/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//optimized matrix functions[see dx_mat.cpp]

#include "../ff7.h"

#define MATRIX_11 0x00
#define MATRIX_12 0x04
#define MATRIX_13 0x08
#define MATRIX_14 0x0c
#define MATRIX_21 0x10
#define MATRIX_22 0x14
#define MATRIX_23 0x18
#define MATRIX_24 0x1c
#define MATRIX_31 0x20
#define MATRIX_32 0x24
#define MATRIX_33 0x28
#define MATRIX_34 0x2c
#define MATRIX_41 0x30
#define MATRIX_42 0x34
#define MATRIX_43 0x38
#define MATRIX_44 0x3c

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
//[see "dx_mat_MatrixSetIdentity"]
/*0066C4F0*/void fast_MatrixSetIdentity(LPD3DMATRIX bp08) {
	float local_1 = 1.0f;
	__asm {
		MOV EDX,bp08
		MOV EAX,local_1
		XOR ECX,ECX

		MOV MATRIX_11[EDX],EAX	;1.0f
		MOV MATRIX_12[EDX],ECX	;0.0f
		MOV MATRIX_13[EDX],ECX	;0.0f
		MOV MATRIX_14[EDX],ECX	;0.0f

		MOV MATRIX_21[EDX],ECX	;0.0f
		MOV MATRIX_22[EDX],EAX	;1.0f
		MOV MATRIX_23[EDX],ECX	;0.0f
		MOV MATRIX_24[EDX],ECX	;0.0f

		MOV MATRIX_31[EDX],ECX	;0.0f
		MOV MATRIX_32[EDX],ECX	;0.0f
		MOV MATRIX_33[EDX],EAX	;1.0f
		MOV MATRIX_34[EDX],ECX	;0.0f

		MOV MATRIX_41[EDX],ECX	;0.0f
		MOV MATRIX_42[EDX],ECX	;0.0f
		MOV MATRIX_43[EDX],ECX	;0.0f
		MOV MATRIX_44[EDX],EAX	;1.0f
	}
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
//[see "dx_mat_MatrixResetTrans"]
/*0066C53C*/void fast_MatrixResetTrans(LPD3DMATRIX bp08) {
	float local_1 = 1.0f;
	__asm {
		MOV EDX,bp08
		XOR ECX,ECX
		MOV EAX,local_1

		MOV MATRIX_14[EDX],ECX	;0.0f
		MOV MATRIX_24[EDX],ECX	;0.0f
		MOV MATRIX_34[EDX],ECX	;0.0f
		MOV MATRIX_41[EDX],ECX	;0.0f
		MOV MATRIX_42[EDX],ECX	;0.0f
		MOV MATRIX_43[EDX],ECX	;0.0f
		MOV MATRIX_44[EDX],EAX	;1.0f
	}
}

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
//[see "dx_mat_MatrixMultiplication3x3"]
/*0066C56E*/void fast_MatrixMultiplication3x3(LPD3DMATRIX bp08, LPD3DMATRIX bp0c, LPD3DMATRIX bp10) {
	struct {
		LARGE_INTEGER local_6;
		LARGE_INTEGER local_4;
		LARGE_INTEGER local_2;
	} lolo;

	TS_getCPUTimeStamp(&lolo.local_6);
	//bp10->_11 = bp08->_11 * bp0c->_11 + bp08->_12 * bp0c->_21 + bp08->_13 * bp0c->_31;
	//bp10->_12 = bp08->_11 * bp0c->_12 + bp08->_12 * bp0c->_22 + bp08->_13 * bp0c->_32;
	//bp10->_13 = bp08->_11 * bp0c->_13 + bp08->_12 * bp0c->_23 + bp08->_13 * bp0c->_33;

	//bp10->_21 = bp08->_21 * bp0c->_11 + bp08->_22 * bp0c->_21 + bp08->_23 * bp0c->_31;
	//bp10->_22 = bp08->_21 * bp0c->_12 + bp08->_22 * bp0c->_22 + bp08->_23 * bp0c->_32;
	//bp10->_23 = bp08->_21 * bp0c->_13 + bp08->_22 * bp0c->_23 + bp08->_23 * bp0c->_33;

	//bp10->_31 = bp08->_31 * bp0c->_11 + bp08->_32 * bp0c->_21 + bp08->_33 * bp0c->_31;
	//bp10->_32 = bp08->_31 * bp0c->_12 + bp08->_32 * bp0c->_22 + bp08->_33 * bp0c->_32;
	//bp10->_33 = bp08->_31 * bp0c->_13 + bp08->_32 * bp0c->_23 + bp08->_33 * bp0c->_33;
	__asm {
		MOV EDX,bp10
		MOV EAX,bp08
		MOV EBX,bp0c

		FLD MATRIX_11[EAX]
		FMUL DWORD PTR MATRIX_11[EBX]
		FLD MATRIX_12[EAX]
		FMUL DWORD PTR MATRIX_21[EBX]
		FLD MATRIX_13[EAX]
		FMUL DWORD PTR MATRIX_31[EBX]
		FLD MATRIX_11[EAX]
		FMUL DWORD PTR MATRIX_12[EBX]
		FLD MATRIX_12[EAX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL DWORD PTR MATRIX_22[EBX]
		FLD MATRIX_13[EAX]
		FMUL DWORD PTR MATRIX_32[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_11[EAX]
		FMUL DWORD PTR MATRIX_13[EBX]
		FXCH ST(4)
		FADDP ST(1),ST
		FXCH ST(1)
		FSTP MATRIX_11[EDX]

		FLD MATRIX_12[EAX]
		FMUL DWORD PTR MATRIX_23[EBX]
		FXCH ST(1)
		FADDP ST(2),ST
		FLD MATRIX_13[EAX]
		FMUL DWORD PTR MATRIX_33[EBX]
		FLD MATRIX_21[EAX]
		FXCH ST(3)
		FSTP MATRIX_12[EDX]

		FXCH ST(3)
		FADDP ST(1),ST
		FXCH ST(1)
		FMUL DWORD PTR MATRIX_11[EBX]
		FLD MATRIX_22[EAX]
		FMUL DWORD PTR MATRIX_21[EBX]
		FXCH ST(2)
		FADDP ST(3),ST
		FLD MATRIX_23[EAX]
		FMUL DWORD PTR MATRIX_31[EBX]
		FLD MATRIX_21[EAX]
		FXCH ST(4)
		FSTP MATRIX_13[EDX]

		FXCH ST(1)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_12[EBX]
		FLD MATRIX_22[EAX]
		FMUL DWORD PTR MATRIX_22[EBX]
		FXCH ST(2)
		FADDP ST(3),ST
		FLD MATRIX_23[EAX]
		FMUL DWORD PTR MATRIX_32[EBX]
		FLD MATRIX_21[EAX]
		FXCH ST(4)
		FSTP MATRIX_21[EDX]

		FXCH ST(1)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_13[EBX]
		FLD MATRIX_22[EAX]
		FMUL DWORD PTR MATRIX_23[EBX]
		FXCH ST(2)
		FADDP ST(3),ST
		FLD MATRIX_23[EAX]
		FMUL DWORD PTR MATRIX_33[EBX]
		FLD MATRIX_31[EAX]
		FXCH ST(4)
		FSTP MATRIX_22[EDX]

		FXCH ST(1)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_11[EBX]
		FLD MATRIX_32[EAX]
		FMUL DWORD PTR MATRIX_21[EBX]
		FXCH ST(2)
		FADDP ST(3),ST
		FLD MATRIX_33[EAX]
		FMUL DWORD PTR MATRIX_31[EBX]
		FLD MATRIX_31[EAX]
		FXCH ST(4)
		FSTP MATRIX_23[EDX]

		FXCH ST(1)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_12[EBX]
		FLD MATRIX_32[EAX]
		FMUL DWORD PTR MATRIX_22[EBX]
		FXCH ST(2)
		FADDP ST(3),ST
		FLD MATRIX_33[EAX]
		FMUL DWORD PTR MATRIX_32[EBX]
		FLD MATRIX_31[EAX]
		FXCH ST(4)
		FSTP MATRIX_31[EDX]

		FXCH ST(1)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_13[EBX]
		FLD MATRIX_32[EAX]
		FMUL DWORD PTR MATRIX_23[EBX]
		FXCH ST(2)
		FADDP ST(3),ST
		FLD MATRIX_33[EAX]
		FMUL DWORD PTR MATRIX_33[EBX]
		FXCH ST(1)
		FADDP ST(2),ST
		FXCH ST(2)
		FSTP MATRIX_32[EDX]

		FADDP ST(1),ST
		FSTP MATRIX_33[EDX]
	}
	TS_getCPUTimeStamp(&lolo.local_4);
	TS_diff(&lolo.local_4, &lolo.local_6, &lolo.local_2);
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
//[see "dx_mat_MatrixMultiplication4x4_transpose"]
/*0066C6CD*/void fast_MatrixMultiplication4x4_transpose(LPD3DMATRIX bp08, LPD3DMATRIX bp0c, LPD3DMATRIX bp10) {
//NOTE: always called with bp0c = "struct t_aa0::f_8d0"

	//bp10->_11 = bp08->_11 * bp0c->_11 + bp08->_12 * bp0c->_12 + bp08->_13 * bp0c->_13 + bp08->_14 * bp0c->_14;
	//bp10->_12 = bp08->_11 * bp0c->_21 + bp08->_12 * bp0c->_22 + bp08->_13 * bp0c->_23 + bp08->_14 * bp0c->_24;
	//bp10->_13 = bp08->_11 * bp0c->_31 + bp08->_12 * bp0c->_32 + bp08->_13 * bp0c->_33 + bp08->_14 * bp0c->_34;
	//bp10->_14 = bp08->_11 * bp0c->_41 + bp08->_12 * bp0c->_42 + bp08->_13 * bp0c->_43 + bp08->_14 * bp0c->_44;

	//bp10->_21 = bp08->_21 * bp0c->_11 + bp08->_22 * bp0c->_12 + bp08->_23 * bp0c->_13 + bp08->_24 * bp0c->_14;
	//bp10->_22 = bp08->_21 * bp0c->_21 + bp08->_22 * bp0c->_22 + bp08->_23 * bp0c->_23 + bp08->_24 * bp0c->_24;
	//bp10->_23 = bp08->_21 * bp0c->_31 + bp08->_22 * bp0c->_32 + bp08->_23 * bp0c->_33 + bp08->_24 * bp0c->_34;
	//bp10->_24 = bp08->_21 * bp0c->_41 + bp08->_22 * bp0c->_42 + bp08->_23 * bp0c->_43 + bp08->_24 * bp0c->_44;

	//bp10->_31 = bp08->_31 * bp0c->_11 + bp08->_32 * bp0c->_12 + bp08->_33 * bp0c->_13 + bp08->_34 * bp0c->_14;
	//bp10->_32 = bp08->_31 * bp0c->_21 + bp08->_32 * bp0c->_22 + bp08->_33 * bp0c->_23 + bp08->_34 * bp0c->_24;
	//bp10->_33 = bp08->_31 * bp0c->_31 + bp08->_32 * bp0c->_32 + bp08->_33 * bp0c->_33 + bp08->_34 * bp0c->_34;
	//bp10->_34 = bp08->_31 * bp0c->_41 + bp08->_32 * bp0c->_42 + bp08->_33 * bp0c->_43 + bp08->_34 * bp0c->_44;

	//bp10->_41 = bp08->_41 * bp0c->_11 + bp08->_42 * bp0c->_12 + bp08->_43 * bp0c->_13 + bp08->_44 * bp0c->_14;
	//bp10->_42 = bp08->_41 * bp0c->_21 + bp08->_42 * bp0c->_22 + bp08->_43 * bp0c->_23 + bp08->_44 * bp0c->_24;
	//bp10->_43 = bp08->_41 * bp0c->_31 + bp08->_42 * bp0c->_32 + bp08->_43 * bp0c->_33 + bp08->_44 * bp0c->_34;
	//bp10->_44 = bp08->_41 * bp0c->_41 + bp08->_42 * bp0c->_42 + bp08->_43 * bp0c->_43 + bp08->_44 * bp0c->_44;
	__asm {
		MOV EDX,bp10
		MOV EAX,bp08
		MOV EBX,bp0c

		FLD MATRIX_11[EAX]
		FMUL DWORD PTR MATRIX_11[EBX]
		FLD MATRIX_12[EAX]
		FMUL DWORD PTR MATRIX_12[EBX]
		FLD MATRIX_13[EAX]
		FMUL DWORD PTR MATRIX_13[EBX]
		FLD MATRIX_14[EAX]
		FMUL DWORD PTR MATRIX_14[EBX]
		FLD MATRIX_11[EAX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL DWORD PTR MATRIX_21[EBX]
		FLD MATRIX_12[EAX]
		FMUL DWORD PTR MATRIX_22[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_13[EAX]
		FMUL DWORD PTR MATRIX_23[EBX]
		FLD MATRIX_14[EAX]
		FXCH ST(3)
		FADDP ST(5),ST
		FXCH ST(1)
		FADDP ST(3),ST
		FXCH ST(1)
		FMUL DWORD PTR MATRIX_24[EBX]
		FLD MATRIX_11[EAX]
		FXCH ST(4)
		FSTP MATRIX_11[EDX]

		FXCH ST(2)
		FADDP ST(1),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_31[EBX]
		FLD MATRIX_12[EAX]
		FMUL DWORD PTR MATRIX_32[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_13[EAX]
		FMUL DWORD PTR MATRIX_33[EBX]
		FLD MATRIX_14[EAX]
		FXCH ST(3)
		FSTP MATRIX_12[EDX]

		FXCH ST(1)
		FADDP ST(3),ST
		FXCH ST(1)
		FMUL DWORD PTR MATRIX_34[EBX]
		FLD MATRIX_11[EAX]
		FMUL DWORD PTR MATRIX_41[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_12[EAX]
		FMUL DWORD PTR MATRIX_42[EBX]
		FLD MATRIX_13[EAX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_43[EBX]
		FLD MATRIX_14[EAX]
		FMUL DWORD PTR MATRIX_44[EBX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(1)
		FSTP MATRIX_13[EDX]

		FLD MATRIX_21[EAX]
		FMUL DWORD PTR MATRIX_11[EBX]
		FXCH ST(2)
		FADDP ST(1),ST
		FLD MATRIX_22[EAX]
		FMUL DWORD PTR MATRIX_12[EBX]
		FLD MATRIX_23[EAX]
		FXCH ST(2)
		FADDP ST(4),ST
		FXCH ST(1)
		FMUL DWORD PTR MATRIX_13[EBX]
		FLD MATRIX_24[EAX]
		FMUL DWORD PTR MATRIX_14[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(3)
		FSTP MATRIX_14[EDX]

		FLD MATRIX_21[EAX]
		FMUL DWORD PTR MATRIX_21[EBX]
		FXCH ST(1)
		FADDP ST(3),ST
		FLD MATRIX_22[EAX]
		FMUL DWORD PTR MATRIX_22[EBX]
		FLD MATRIX_23[EAX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL DWORD PTR MATRIX_23[EBX]
		FLD MATRIX_24[EAX]
		FMUL DWORD PTR MATRIX_24[EBX]
		FXCH ST(2)
		FADDP ST(4),ST
		FXCH ST(2)
		FSTP MATRIX_21[EDX]

		FLD MATRIX_21[EAX]
		FMUL DWORD PTR MATRIX_31[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_22[EAX]
		FMUL DWORD PTR MATRIX_32[EBX]
		FLD MATRIX_23[EAX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_33[EBX]
		FLD MATRIX_24[EAX]
		FMUL DWORD PTR MATRIX_34[EBX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(1)
		FSTP MATRIX_22[EDX]

		FLD MATRIX_21[EAX]
		FMUL DWORD PTR MATRIX_41[EBX]
		FXCH ST(2)
		FADDP ST(1),ST
		FLD MATRIX_22[EAX]
		FMUL DWORD PTR MATRIX_42[EBX]
		FLD MATRIX_23[EAX]
		FXCH ST(2)
		FADDP ST(4),ST
		FXCH ST(1)
		FMUL DWORD PTR MATRIX_43[EBX]
		FLD MATRIX_24[EAX]
		FMUL DWORD PTR MATRIX_44[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(3)
		FSTP MATRIX_23[EDX]

		FLD MATRIX_31[EAX]
		FMUL DWORD PTR MATRIX_11[EBX]
		FXCH ST(1)
		FADDP ST(3),ST
		FLD MATRIX_32[EAX]
		FMUL DWORD PTR MATRIX_12[EBX]
		FLD MATRIX_33[EAX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL DWORD PTR MATRIX_13[EBX]
		FLD MATRIX_34[EAX]
		FMUL DWORD PTR MATRIX_14[EBX]
		FXCH ST(2)
		FADDP ST(4),ST
		FXCH ST(2)
		FSTP MATRIX_24[EDX]

		FLD MATRIX_31[EAX]
		FMUL DWORD PTR MATRIX_21[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_32[EAX]
		FMUL DWORD PTR MATRIX_22[EBX]
		FLD MATRIX_33[EAX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_23[EBX]
		FLD MATRIX_34[EAX]
		FMUL DWORD PTR MATRIX_24[EBX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(1)
		FSTP MATRIX_31[EDX]

		FLD MATRIX_31[EAX]
		FMUL DWORD PTR MATRIX_31[EBX]
		FXCH ST(2)
		FADDP ST(1),ST
		FLD MATRIX_32[EAX]
		FMUL DWORD PTR MATRIX_32[EBX]
		FLD MATRIX_33[EAX]
		FXCH ST(2)
		FADDP ST(4),ST
		FXCH ST(1)
		FMUL DWORD PTR MATRIX_33[EBX]
		FLD MATRIX_34[EAX]
		FMUL DWORD PTR MATRIX_34[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(3)
		FSTP MATRIX_32[EDX]

		FLD MATRIX_31[EAX]
		FMUL DWORD PTR MATRIX_41[EBX]
		FXCH ST(1)
		FADDP ST(3),ST
		FLD MATRIX_32[EAX]
		FMUL DWORD PTR MATRIX_42[EBX]
		FLD MATRIX_33[EAX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL DWORD PTR MATRIX_43[EBX]
		FLD MATRIX_34[EAX]
		FMUL DWORD PTR MATRIX_44[EBX]
		FXCH ST(2)
		FADDP ST(4),ST
		FXCH ST(2)
		FSTP MATRIX_33[EDX]

		FLD MATRIX_41[EAX]
		FMUL DWORD PTR MATRIX_11[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_42[EAX]
		FMUL DWORD PTR MATRIX_12[EBX]
		FLD MATRIX_43[EAX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_13[EBX]
		FLD MATRIX_44[EAX]
		FMUL DWORD PTR MATRIX_14[EBX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(1)
		FSTP MATRIX_34[EDX]

		FLD MATRIX_41[EAX]
		FMUL DWORD PTR MATRIX_21[EBX]
		FXCH ST(2)
		FADDP ST(1),ST
		FLD MATRIX_42[EAX]
		FMUL DWORD PTR MATRIX_22[EBX]
		FLD MATRIX_43[EAX]
		FXCH ST(2)
		FADDP ST(4),ST
		FXCH ST(1)
		FMUL DWORD PTR MATRIX_23[EBX]
		FLD MATRIX_44[EAX]
		FMUL DWORD PTR MATRIX_24[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(3)
		FSTP MATRIX_41[EDX]

		FLD MATRIX_41[EAX]
		FMUL DWORD PTR MATRIX_31[EBX]
		FXCH ST(1)
		FADDP ST(3),ST
		FLD MATRIX_42[EAX]
		FMUL DWORD PTR MATRIX_32[EBX]
		FLD MATRIX_43[EAX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL DWORD PTR MATRIX_33[EBX]
		FLD MATRIX_44[EAX]
		FMUL DWORD PTR MATRIX_34[EBX]
		FXCH ST(2)
		FADDP ST(4),ST
		FXCH ST(2)
		FSTP MATRIX_42[EDX]

		FLD MATRIX_41[EAX]
		FMUL DWORD PTR MATRIX_41[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_42[EAX]
		FMUL DWORD PTR MATRIX_42[EBX]
		FLD MATRIX_43[EAX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_43[EBX]
		FLD MATRIX_44[EAX]
		FMUL DWORD PTR MATRIX_44[EBX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(1)
		FSTP MATRIX_43[EDX]

		FADDP ST(1),ST
		FADDP ST(1),ST
		FSTP MATRIX_44[EDX]
	}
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
//[see "dx_mat_MatrixMultiplication4x4"]
/*0066C984*/void fast_MatrixMultiplication4x4(LPD3DMATRIX bp08, LPD3DMATRIX bp0c, LPD3DMATRIX bp10) {
	//bp10->_11 = bp08->_11 * bp0c->_11 + bp08->_12 * bp0c->_21 + bp08->_13 * bp0c->_31 + bp08->_14 * bp0c->_41;
	//bp10->_12 = bp08->_11 * bp0c->_12 + bp08->_12 * bp0c->_22 + bp08->_13 * bp0c->_32 + bp08->_14 * bp0c->_42;
	//bp10->_13 = bp08->_11 * bp0c->_13 + bp08->_12 * bp0c->_23 + bp08->_13 * bp0c->_33 + bp08->_14 * bp0c->_43;
	//bp10->_14 = bp08->_11 * bp0c->_14 + bp08->_12 * bp0c->_24 + bp08->_13 * bp0c->_34 + bp08->_14 * bp0c->_44;

	//bp10->_21 = bp08->_21 * bp0c->_11 + bp08->_22 * bp0c->_21 + bp08->_23 * bp0c->_31 + bp08->_24 * bp0c->_41;
	//bp10->_22 = bp08->_21 * bp0c->_12 + bp08->_22 * bp0c->_22 + bp08->_23 * bp0c->_32 + bp08->_24 * bp0c->_42;
	//bp10->_23 = bp08->_21 * bp0c->_13 + bp08->_22 * bp0c->_23 + bp08->_23 * bp0c->_33 + bp08->_24 * bp0c->_43;
	//bp10->_24 = bp08->_21 * bp0c->_14 + bp08->_22 * bp0c->_24 + bp08->_23 * bp0c->_34 + bp08->_24 * bp0c->_44;

	//bp10->_31 = bp08->_31 * bp0c->_11 + bp08->_32 * bp0c->_21 + bp08->_33 * bp0c->_31 + bp08->_34 * bp0c->_41;
	//bp10->_32 = bp08->_31 * bp0c->_12 + bp08->_32 * bp0c->_22 + bp08->_33 * bp0c->_32 + bp08->_34 * bp0c->_42;
	//bp10->_33 = bp08->_31 * bp0c->_13 + bp08->_32 * bp0c->_23 + bp08->_33 * bp0c->_33 + bp08->_34 * bp0c->_43;
	//bp10->_34 = bp08->_31 * bp0c->_14 + bp08->_32 * bp0c->_24 + bp08->_33 * bp0c->_34 + bp08->_34 * bp0c->_44;

	//bp10->_41 = bp08->_41 * bp0c->_11 + bp08->_42 * bp0c->_21 + bp08->_43 * bp0c->_31 + bp08->_44 * bp0c->_41;
	//bp10->_42 = bp08->_41 * bp0c->_12 + bp08->_42 * bp0c->_22 + bp08->_43 * bp0c->_32 + bp08->_44 * bp0c->_42;
	//bp10->_43 = bp08->_41 * bp0c->_13 + bp08->_42 * bp0c->_23 + bp08->_43 * bp0c->_33 + bp08->_44 * bp0c->_43;
	//bp10->_44 = bp08->_41 * bp0c->_14 + bp08->_42 * bp0c->_24 + bp08->_43 * bp0c->_34 + bp08->_44 * bp0c->_44;
	__asm {
		MOV EDX,bp10
		MOV EAX,bp08
		MOV EBX,bp0c

		FLD MATRIX_11[EAX]
		FMUL DWORD PTR MATRIX_11[EBX]
		FLD MATRIX_12[EAX]
		FMUL DWORD PTR MATRIX_21[EBX]
		FLD MATRIX_13[EAX]
		FMUL DWORD PTR MATRIX_31[EBX]
		FLD MATRIX_14[EAX]
		FMUL DWORD PTR MATRIX_41[EBX]
		FLD MATRIX_11[EAX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL DWORD PTR MATRIX_12[EBX]
		FLD MATRIX_12[EAX]
		FMUL DWORD PTR MATRIX_22[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_13[EAX]
		FMUL DWORD PTR MATRIX_32[EBX]
		FLD MATRIX_14[EAX]
		FXCH ST(3)
		FADDP ST(5),ST
		FXCH ST(1)
		FADDP ST(3),ST
		FXCH ST(1)
		FMUL DWORD PTR MATRIX_42[EBX]
		FLD MATRIX_11[EAX]
		FXCH ST(4)
		FSTP MATRIX_11[EDX]

		FXCH ST(2)
		FADDP ST(1),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_13[EBX]
		FLD MATRIX_12[EAX]
		FMUL DWORD PTR MATRIX_23[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_13[EAX]
		FMUL DWORD PTR MATRIX_33[EBX]
		FLD MATRIX_14[EAX]
		FXCH ST(3)
		FSTP MATRIX_12[EDX]

		FXCH ST(1)
		FADDP ST(3),ST
		FXCH ST(1)
		FMUL DWORD PTR MATRIX_43[EBX]
		FLD MATRIX_11[EAX]
		FMUL DWORD PTR MATRIX_14[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_12[EAX]
		FMUL DWORD PTR MATRIX_24[EBX]
		FLD MATRIX_13[EAX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_34[EBX]
		FLD MATRIX_14[EAX]
		FMUL DWORD PTR MATRIX_44[EBX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(1)
		FSTP MATRIX_13[EDX]

		FLD MATRIX_21[EAX]
		FMUL DWORD PTR MATRIX_11[EBX]
		FXCH ST(2)
		FADDP ST(1),ST
		FLD MATRIX_22[EAX]
		FMUL DWORD PTR MATRIX_21[EBX]
		FLD MATRIX_23[EAX]
		FXCH ST(2)
		FADDP ST(4),ST
		FXCH ST(1)
		FMUL DWORD PTR MATRIX_31[EBX]
		FLD MATRIX_24[EAX]
		FMUL DWORD PTR MATRIX_41[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(3)
		FSTP MATRIX_14[EDX]

		FLD MATRIX_21[EAX]
		FMUL DWORD PTR MATRIX_12[EBX]
		FXCH ST(1)
		FADDP ST(3),ST
		FLD MATRIX_22[EAX]
		FMUL DWORD PTR MATRIX_22[EBX]
		FLD MATRIX_23[EAX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL DWORD PTR MATRIX_32[EBX]
		FLD MATRIX_24[EAX]
		FMUL DWORD PTR MATRIX_42[EBX]
		FXCH ST(2)
		FADDP ST(4),ST
		FXCH ST(2)
		FSTP MATRIX_21[EDX]

		FLD MATRIX_21[EAX]
		FMUL DWORD PTR MATRIX_13[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_22[EAX]
		FMUL DWORD PTR MATRIX_23[EBX]
		FLD MATRIX_23[EAX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_33[EBX]
		FLD MATRIX_24[EAX]
		FMUL DWORD PTR MATRIX_43[EBX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(1)
		FSTP MATRIX_22[EDX]

		FLD MATRIX_21[EAX]
		FMUL DWORD PTR MATRIX_14[EBX]
		FXCH ST(2)
		FADDP ST(1),ST
		FLD MATRIX_22[EAX]
		FMUL DWORD PTR MATRIX_24[EBX]
		FLD MATRIX_23[EAX]
		FXCH ST(2)
		FADDP ST(4),ST
		FXCH ST(1)
		FMUL DWORD PTR MATRIX_34[EBX]
		FLD MATRIX_24[EAX]
		FMUL DWORD PTR MATRIX_44[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(3)
		FSTP MATRIX_23[EDX]

		FLD MATRIX_31[EAX]
		FMUL DWORD PTR MATRIX_11[EBX]
		FXCH ST(1)
		FADDP ST(3),ST
		FLD MATRIX_32[EAX]
		FMUL DWORD PTR MATRIX_21[EBX]
		FLD MATRIX_33[EAX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL DWORD PTR MATRIX_31[EBX]
		FLD MATRIX_34[EAX]
		FMUL DWORD PTR MATRIX_41[EBX]
		FXCH ST(2)
		FADDP ST(4),ST
		FXCH ST(2)
		FSTP MATRIX_24[EDX]

		FLD MATRIX_31[EAX]
		FMUL DWORD PTR MATRIX_12[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_32[EAX]
		FMUL DWORD PTR MATRIX_22[EBX]
		FLD MATRIX_33[EAX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_32[EBX]
		FLD MATRIX_34[EAX]
		FMUL DWORD PTR MATRIX_42[EBX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(1)
		FSTP MATRIX_31[EDX]

		FLD MATRIX_31[EAX]
		FMUL DWORD PTR MATRIX_13[EBX]
		FXCH ST(2)
		FADDP ST(1),ST
		FLD MATRIX_32[EAX]
		FMUL DWORD PTR MATRIX_23[EBX]
		FLD MATRIX_33[EAX]
		FXCH ST(2)
		FADDP ST(4),ST
		FXCH ST(1)
		FMUL DWORD PTR MATRIX_33[EBX]
		FLD MATRIX_34[EAX]
		FMUL DWORD PTR MATRIX_43[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(3)
		FSTP MATRIX_32[EDX]

		FLD MATRIX_31[EAX]
		FMUL DWORD PTR MATRIX_14[EBX]
		FXCH ST(1)
		FADDP ST(3),ST
		FLD MATRIX_32[EAX]
		FMUL DWORD PTR MATRIX_24[EBX]
		FLD MATRIX_33[EAX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL DWORD PTR MATRIX_34[EBX]
		FLD MATRIX_34[EAX]
		FMUL DWORD PTR MATRIX_44[EBX]
		FXCH ST(2)
		FADDP ST(4),ST
		FXCH ST(2)
		FSTP MATRIX_33[EDX]

		FLD MATRIX_41[EAX]
		FMUL DWORD PTR MATRIX_11[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_42[EAX]
		FMUL DWORD PTR MATRIX_21[EBX]
		FLD MATRIX_43[EAX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_31[EBX]
		FLD MATRIX_44[EAX]
		FMUL DWORD PTR MATRIX_41[EBX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(1)
		FSTP MATRIX_34[EDX]

		FLD MATRIX_41[EAX]
		FMUL DWORD PTR MATRIX_12[EBX]
		FXCH ST(2)
		FADDP ST(1),ST
		FLD MATRIX_42[EAX]
		FMUL DWORD PTR MATRIX_22[EBX]
		FLD MATRIX_43[EAX]
		FXCH ST(2)
		FADDP ST(4),ST
		FXCH ST(1)
		FMUL DWORD PTR MATRIX_32[EBX]
		FLD MATRIX_44[EAX]
		FMUL DWORD PTR MATRIX_42[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(3)
		FSTP MATRIX_41[EDX]

		FLD MATRIX_41[EAX]
		FMUL DWORD PTR MATRIX_13[EBX]
		FXCH ST(1)
		FADDP ST(3),ST
		FLD MATRIX_42[EAX]
		FMUL DWORD PTR MATRIX_23[EBX]
		FLD MATRIX_43[EAX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL DWORD PTR MATRIX_33[EBX]
		FLD MATRIX_44[EAX]
		FMUL DWORD PTR MATRIX_43[EBX]
		FXCH ST(2)
		FADDP ST(4),ST
		FXCH ST(2)
		FSTP MATRIX_42[EDX]

		FLD MATRIX_41[EAX]
		FMUL DWORD PTR MATRIX_14[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_42[EAX]
		FMUL DWORD PTR MATRIX_24[EBX]
		FLD MATRIX_43[EAX]
		FXCH ST(3)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_34[EBX]
		FLD MATRIX_44[EAX]
		FMUL DWORD PTR MATRIX_44[EBX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(1)
		FSTP MATRIX_43[EDX]

		FADDP ST(1),ST
		FADDP ST(1),ST
		FSTP MATRIX_44[EDX]
	}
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
//[see "dx_mat_MatrixMultiplicationRotTrans"]
/*0066CC3B*/void fast_MatrixMultiplicationRotTrans(LPD3DMATRIX bp08, LPD3DMATRIX bp0c, LPD3DMATRIX bp10) {
	//-- rot part --
	//bp10->_11 = bp08->_11 * bp0c->_11 + bp08->_12 * bp0c->_21 + bp08->_13 * bp0c->_31;
	//bp10->_12 = bp08->_11 * bp0c->_12 + bp08->_12 * bp0c->_22 + bp08->_13 * bp0c->_32;
	//bp10->_13 = bp08->_11 * bp0c->_13 + bp08->_12 * bp0c->_23 + bp08->_13 * bp0c->_33;

	//bp10->_21 = bp08->_21 * bp0c->_11 + bp08->_22 * bp0c->_21 + bp08->_23 * bp0c->_31;
	//bp10->_22 = bp08->_21 * bp0c->_12 + bp08->_22 * bp0c->_22 + bp08->_23 * bp0c->_32;
	//bp10->_23 = bp08->_21 * bp0c->_13 + bp08->_22 * bp0c->_23 + bp08->_23 * bp0c->_33;

	//bp10->_31 = bp08->_31 * bp0c->_11 + bp08->_32 * bp0c->_21 + bp08->_33 * bp0c->_31;
	//bp10->_32 = bp08->_31 * bp0c->_12 + bp08->_32 * bp0c->_22 + bp08->_33 * bp0c->_32;
	//bp10->_33 = bp08->_31 * bp0c->_13 + bp08->_32 * bp0c->_23 + bp08->_33 * bp0c->_33;
	//-- --
	//bp10->_41 = bp08->_41 * bp0c->_11 + bp08->_42 * bp0c->_21 + bp08->_43 * bp0c->_31 + bp0c->_41;
	//bp10->_42 = bp08->_41 * bp0c->_12 + bp08->_42 * bp0c->_22 + bp08->_43 * bp0c->_32 + bp0c->_42;
	//bp10->_43 = bp08->_41 * bp0c->_13 + bp08->_42 * bp0c->_23 + bp08->_43 * bp0c->_33 + bp0c->_43;

	__asm {
		MOV EDX,bp10
		MOV EAX,bp08
		MOV EBX,bp0c

		FLD MATRIX_11[EAX]
		FMUL DWORD PTR MATRIX_11[EBX]
		FLD MATRIX_12[EAX]
		FMUL DWORD PTR MATRIX_21[EBX]
		FLD MATRIX_13[EAX]
		FMUL DWORD PTR MATRIX_31[EBX]
		FLD MATRIX_11[EAX]
		FMUL DWORD PTR MATRIX_12[EBX]
		FLD MATRIX_12[EAX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL DWORD PTR MATRIX_22[EBX]
		FLD MATRIX_13[EAX]
		FMUL DWORD PTR MATRIX_32[EBX]
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_11[EAX]
		FMUL DWORD PTR MATRIX_13[EBX]
		FXCH ST(4)
		FADDP ST(1),ST
		FXCH ST(1)
		FSTP MATRIX_11[EDX]

		FLD MATRIX_12[EAX]
		FMUL DWORD PTR MATRIX_23[EBX]
		FXCH ST(1)
		FADDP ST(2),ST
		FLD MATRIX_13[EAX]
		FMUL DWORD PTR MATRIX_33[EBX]
		FLD MATRIX_21[EAX]
		FXCH ST(3)
		FSTP MATRIX_12[EDX]

		FXCH ST(3)
		FADDP ST(1),ST
		FXCH ST(1)
		FMUL DWORD PTR MATRIX_11[EBX]
		FLD MATRIX_22[EAX]
		FMUL DWORD PTR MATRIX_21[EBX]
		FXCH ST(2)
		FADDP ST(3),ST
		FLD MATRIX_23[EAX]
		FMUL DWORD PTR MATRIX_31[EBX]
		FLD MATRIX_21[EAX]
		FXCH ST(4)
		FSTP MATRIX_13[EDX]

		FXCH ST(1)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_12[EBX]
		FLD MATRIX_22[EAX]
		FMUL DWORD PTR MATRIX_22[EBX]
		FXCH ST(2)
		FADDP ST(3),ST
		FLD MATRIX_23[EAX]
		FMUL DWORD PTR MATRIX_32[EBX]
		FLD MATRIX_21[EAX]
		FXCH ST(4)
		FSTP MATRIX_21[EDX]

		FXCH ST(1)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_13[EBX]
		FLD MATRIX_22[EAX]
		FMUL DWORD PTR MATRIX_23[EBX]
		FXCH ST(2)
		FADDP ST(3),ST
		FLD MATRIX_23[EAX]
		FMUL DWORD PTR MATRIX_33[EBX]
		FLD MATRIX_31[EAX]
		FXCH ST(4)
		FSTP MATRIX_22[EDX]

		FXCH ST(1)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_11[EBX]
		FLD MATRIX_32[EAX]
		FMUL DWORD PTR MATRIX_21[EBX]
		FXCH ST(2)
		FADDP ST(3),ST
		FLD MATRIX_33[EAX]
		FMUL DWORD PTR MATRIX_31[EBX]
		FLD MATRIX_31[EAX]
		FXCH ST(4)
		FSTP MATRIX_23[EDX]

		FXCH ST(1)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_12[EBX]
		FLD MATRIX_32[EAX]
		FMUL DWORD PTR MATRIX_22[EBX]
		FXCH ST(2)
		FADDP ST(3),ST
		FLD MATRIX_33[EAX]
		FMUL DWORD PTR MATRIX_32[EBX]
		FLD MATRIX_31[EAX]
		FXCH ST(4)
		FSTP MATRIX_31[EDX]

		FXCH ST(1)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_13[EBX]
		FLD MATRIX_32[EAX]
		FMUL DWORD PTR MATRIX_23[EBX]
		FXCH ST(2)
		FADDP ST(3),ST
		FLD MATRIX_33[EAX]
		FMUL DWORD PTR MATRIX_33[EBX]
		FLD MATRIX_41[EAX]
		FXCH ST(4)
		FSTP MATRIX_32[EDX]

		FXCH ST(1)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_11[EBX]
		FLD MATRIX_42[EAX]
		FMUL DWORD PTR MATRIX_21[EBX]
		FXCH ST(2)
		FADDP ST(3),ST
		FLD MATRIX_43[EAX]
		FMUL DWORD PTR MATRIX_31[EBX]
		FLD MATRIX_41[EAX]
		FXCH ST(4)
		FSTP MATRIX_33[EDX]

		FXCH ST(1)
		FADDP ST(2),ST
		FXCH ST(2)
		FMUL DWORD PTR MATRIX_12[EBX]
		FLD MATRIX_42[EAX]
		FMUL DWORD PTR MATRIX_22[EBX]
		FXCH ST(2)
		FADDP ST(3),ST
		FLD MATRIX_43[EAX]
		FMUL DWORD PTR MATRIX_32[EBX]
		FLD MATRIX_41[EAX]
		FXCH ST(4)
		FADD DWORD PTR MATRIX_41[EBX]
		FXCH ST(2)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL DWORD PTR MATRIX_13[EBX]
		FLD MATRIX_42[EAX]
		FXCH ST(2)
		FSTP MATRIX_41[EDX]

		FXCH ST(2)
		FADDP ST(3),ST
		FMUL DWORD PTR MATRIX_23[EBX]
		FLD MATRIX_43[EAX]
		FMUL DWORD PTR MATRIX_33[EBX]
		FXCH ST(3)
		FADD DWORD PTR MATRIX_42[EBX]
		FXCH ST(2)
		FADDP ST(1),ST
		FADDP ST(2),ST
		FSTP MATRIX_42[EDX]

		FADD DWORD PTR MATRIX_43[EBX]
		FSTP MATRIX_43[EDX]
	}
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
//[see "dx_mat_multVectorByRot"]
/*0066CDD6*/void fast_multVectorByRot(LPD3DMATRIX bp08, LPD3DVECTOR bp0c, LPD3DVECTOR bp10) {
	//bp10->x = bp08->_11 * bp0c->x + bp08->_21 * bp0c->y + bp08->_31 * bp0c->z;
	//bp10->y = bp08->_12 * bp0c->x + bp08->_22 * bp0c->y + bp08->_32 * bp0c->z;
	//bp10->z = bp08->_13 * bp0c->x + bp08->_23 * bp0c->y + bp08->_33 * bp0c->z;
	__asm {
		MOV EDX,bp10
		MOV EAX,bp08
		MOV EBX,bp0c

		FLD MATRIX_11[EAX]
		FMUL [EBX]D3DVECTOR.x
		FLD MATRIX_21[EAX]
		FMUL [EBX]D3DVECTOR.y
		FLD MATRIX_31[EAX]
		FMUL [EBX]D3DVECTOR.z
		FLD MATRIX_12[EAX]
		FMUL [EBX]D3DVECTOR.x
		FLD MATRIX_22[EAX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL [EBX]D3DVECTOR.y
		FLD MATRIX_32[EAX]
		FMUL [EBX]D3DVECTOR.z
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_13[EAX]
		FMUL [EBX]D3DVECTOR.x
		FXCH ST(4)
		FADDP ST(1),ST
		FXCH ST(1)
		FSTP [EDX]D3DVECTOR.x

		FLD MATRIX_23[EAX]
		FMUL [EBX]D3DVECTOR.y
		FXCH ST(1)
		FADDP ST(2),ST
		FLD MATRIX_33[EAX]
		FMUL [EBX]D3DVECTOR.z
		FXCH ST(3)
		FADDP ST(1),ST
		FXCH ST(1)
		FSTP [EDX]D3DVECTOR.y

		FADDP ST(1),ST
		FSTP [EDX]D3DVECTOR.z
	}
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
//[see "dx_mat_multVectorByTransform"]
/*0066CE40*/void fast_multVectorByTransform(LPD3DMATRIX bp08, LPD3DVECTOR bp0c, struct tVECTOR_F4 *bp10) {
	//bp10->x = bp08->_11 * bp0c->x + bp08->_21 * bp0c->y + bp08->_31 * bp0c->z + bp08->_41;
	//bp10->y = bp08->_12 * bp0c->x + bp08->_22 * bp0c->y + bp08->_32 * bp0c->z + bp08->_42;
	//bp10->z = bp08->_13 * bp0c->x + bp08->_23 * bp0c->y + bp08->_33 * bp0c->z + bp08->_43;
	//bp10->w = bp08->_14 * bp0c->x + bp08->_24 * bp0c->y + bp08->_34 * bp0c->z + bp08->_44;
	__asm {
		MOV EDX,bp10
		MOV EAX,bp08
		MOV EBX,bp0c

		FLD MATRIX_11[EAX]
		FMUL [EBX]D3DVECTOR.x
		FLD MATRIX_21[EAX]
		FMUL [EBX]D3DVECTOR.y
		FLD MATRIX_31[EAX]
		FMUL [EBX]D3DVECTOR.z
		FLD MATRIX_12[EAX]
		FMUL [EBX]D3DVECTOR.x
		FLD MATRIX_22[EAX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL [EBX]D3DVECTOR.y
		FLD MATRIX_32[EAX]
		FMUL [EBX]D3DVECTOR.z
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_13[EAX]
		FMUL [EBX]D3DVECTOR.x
		FXCH ST(4)
		FADDP ST(1),ST
		FXCH ST(1)
		FADD DWORD PTR MATRIX_41[EAX]
		FLD MATRIX_23[EAX]
		FMUL [EBX]D3DVECTOR.y
		FXCH ST(2)
		FADDP ST(3),ST
		FSTP [EDX]tVECTOR_F4.x

		FLD MATRIX_33[EAX]
		FMUL [EBX]D3DVECTOR.z
		FXCH ST(2)
		FADD DWORD PTR MATRIX_42[EAX]
		FXCH ST(3)
		FADDP ST(1),ST
		FLD MATRIX_14[EAX]
		FMUL [EBX]D3DVECTOR.x
		FXCH ST(3)
		FSTP [EDX]tVECTOR_F4.y

		FADDP ST(1),ST
		FLD MATRIX_24[EAX]
		FMUL [EBX]D3DVECTOR.y
		FLD MATRIX_34[EAX]
		FXCH ST(2)
		FADD DWORD PTR MATRIX_43[EAX]
		FXCH ST(2)
		FMUL [EBX]D3DVECTOR.z
		FXCH ST(3)
		FADDP ST(1),ST
		FXCH ST(1)
		FSTP [EDX]tVECTOR_F4.z

		FADDP ST(1),ST
		FADD DWORD PTR MATRIX_44[EAX]
		FSTP [EDX]tVECTOR_F4.w
	}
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
//[see "dx_mat_multVectorByRotTrans"]
/*0066CED8*/void fast_multVectorByRotTrans(LPD3DMATRIX bp08, LPD3DVECTOR bp0c, LPD3DVECTOR bp10) {
	//bp10->x = bp08->_11 * bp0c->x + bp08->_21 * bp0c->y + bp08->_31 * bp0c->z + bp08->_41;
	//bp10->y = bp08->_12 * bp0c->x + bp08->_22 * bp0c->y + bp08->_32 * bp0c->z + bp08->_42;
	//bp10->z = bp08->_13 * bp0c->x + bp08->_23 * bp0c->y + bp08->_33 * bp0c->z + bp08->_43;
	__asm {
		MOV EDX,bp10
		MOV EAX,bp08
		MOV EBX,bp0c

		FLD MATRIX_11[EAX]
		FMUL [EBX]D3DVECTOR.x
		FLD MATRIX_21[EAX]
		FMUL [EBX]D3DVECTOR.y
		FLD MATRIX_31[EAX]
		FMUL [EBX]D3DVECTOR.z
		FLD MATRIX_12[EAX]
		FMUL [EBX]D3DVECTOR.x
		FLD MATRIX_22[EAX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL [EBX]D3DVECTOR.y
		FLD MATRIX_32[EAX]
		FMUL [EBX]D3DVECTOR.z
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_13[EAX]
		FMUL [EBX]D3DVECTOR.x
		FXCH ST(4)
		FADDP ST(1),ST
		FXCH ST(1)
		FADD DWORD PTR MATRIX_41[EAX]
		FLD MATRIX_23[EAX]
		FMUL [EBX]D3DVECTOR.y
		FXCH ST(2)
		FADDP ST(3),ST
		FSTP [EDX]D3DVECTOR.x

		FLD MATRIX_33[EAX]
		FMUL [EBX]D3DVECTOR.z
		FXCH ST(2)
		FADD DWORD PTR MATRIX_42[EAX]
		FXCH ST(3)
		FADDP ST(1),ST
		FADDP ST(1),ST
		FXCH ST(1)
		FSTP [EDX]D3DVECTOR.y

		FADD DWORD PTR MATRIX_43[EAX]
		FSTP [EDX]D3DVECTOR.z
	}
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
//[see "dx_mat_multVectorByRotTrans_Z_only"]
/*0066CF4D*/void fast_multVectorByRotTrans_Z_only(LPD3DMATRIX bp08, LPD3DVECTOR bp0c, LPD3DVECTOR bp10) {
	//bp10->z = bp08->_13 * bp0c->x + bp08->_23 * bp0c->y + bp08->_33 * bp0c->z + bp08->_43;
	__asm {
		MOV EDX,bp10
		MOV EAX,bp08
		MOV EBX,bp0c

		FLD MATRIX_13[EAX]
		FMUL [EBX]D3DVECTOR.x
		FLD MATRIX_23[EAX]
		FMUL [EBX]D3DVECTOR.y
		FLD MATRIX_33[EAX]
		FMUL [EBX]D3DVECTOR.z
		FXCH ST(2)
		FADDP ST(1),ST
		FADDP ST(1),ST
		FADD DWORD PTR MATRIX_43[EAX]
		FSTP [EDX]D3DVECTOR.z
	}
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
//[see "dx_mat_multRotByVector"]
/*0066CF7E*/void fast_multRotByVector(LPD3DMATRIX bp08, LPD3DVECTOR bp0c, LPD3DVECTOR bp10) {
	//bp10->x = bp08->_11 * bp0c->x + bp08->_12 * bp0c->y + bp08->_13 * bp0c->z;
	//bp10->y = bp08->_21 * bp0c->x + bp08->_22 * bp0c->y + bp08->_23 * bp0c->z;
	//bp10->z = bp08->_31 * bp0c->x + bp08->_32 * bp0c->y + bp08->_33 * bp0c->z;
	__asm {
		MOV EDX,bp10
		MOV EAX,bp08
		MOV EBX,bp0c

		FLD MATRIX_11[EAX]
		FMUL [EBX]D3DVECTOR.x
		FLD MATRIX_12[EAX]
		FMUL [EBX]D3DVECTOR.y
		FLD MATRIX_13[EAX]
		FMUL [EBX]D3DVECTOR.z
		FLD MATRIX_21[EAX]
		FMUL [EBX]D3DVECTOR.x
		FLD MATRIX_22[EAX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL [EBX]D3DVECTOR.y
		FLD MATRIX_23[EAX]
		FMUL [EBX]D3DVECTOR.z
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_31[EAX]
		FMUL [EBX]D3DVECTOR.x
		FXCH ST(4)
		FADDP ST(1),ST
		FXCH ST(1)
		FSTP [EDX]D3DVECTOR.x

		FLD MATRIX_32[EAX]
		FMUL [EBX]D3DVECTOR.y
		FXCH ST(1)
		FADDP ST(2),ST
		FLD MATRIX_33[EAX]
		FMUL [EBX]D3DVECTOR.z
		FXCH ST(3)
		FADDP ST(1),ST
		FXCH ST(1)
		FSTP [EDX]D3DVECTOR.y

		FADDP ST(1),ST
		FSTP [EDX]D3DVECTOR.z
	}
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
//[see "dx_mat_multRotTransByVector"][used by "C_0068D6F0.cpp" only]
/*0066CFE8*/void fast_multRotTransByVector(LPD3DMATRIX bp08, LPD3DVECTOR bp0c, LPD3DVECTOR bp10) {
	//bp10->x = bp08->_11 * bp0c->x + bp08->_12 * bp0c->y + bp08->_13 * bp0c->z + bp08->_14;
	//bp10->y = bp08->_21 * bp0c->x + bp08->_22 * bp0c->y + bp08->_23 * bp0c->z + bp08->_24;
	//bp10->z = bp08->_31 * bp0c->x + bp08->_32 * bp0c->y + bp08->_33 * bp0c->z + bp08->_34;
	__asm {
		MOV EDX,bp10
		MOV EAX,bp08
		MOV EBX,bp0c

		FLD MATRIX_11[EAX]
		FMUL [EBX]D3DVECTOR.x
		FLD MATRIX_12[EAX]
		FMUL [EBX]D3DVECTOR.y
		FLD MATRIX_13[EAX]
		FMUL [EBX]D3DVECTOR.z
		FLD MATRIX_21[EAX]
		FMUL [EBX]D3DVECTOR.x
		FLD MATRIX_22[EAX]
		FXCH ST(4)
		FADDP ST(3),ST
		FXCH ST(3)
		FMUL [EBX]D3DVECTOR.y
		FLD MATRIX_23[EAX]
		FMUL [EBX]D3DVECTOR.z
		FXCH ST(3)
		FADDP ST(2),ST
		FLD MATRIX_31[EAX]
		FMUL [EBX]D3DVECTOR.x
		FXCH ST(4)
		FADDP ST(1),ST
		FXCH ST(1)
		FADD DWORD PTR MATRIX_14[EAX]
		FLD MATRIX_32[EAX]
		FMUL [EBX]D3DVECTOR.y
		FXCH ST(2)
		FADDP ST(3),ST
		FSTP [EDX]D3DVECTOR.x

		FLD MATRIX_33[EAX]
		FMUL [EBX]D3DVECTOR.z
		FXCH ST(2)
		FADD DWORD PTR MATRIX_24[EAX]
		FXCH ST(3)
		FADDP ST(1),ST
		FADDP ST(1),ST
		FXCH ST(1)
		FSTP [EDX]D3DVECTOR.y

		FADD DWORD PTR MATRIX_34[EAX]
		FSTP [EDX]D3DVECTOR.z
	}
}
