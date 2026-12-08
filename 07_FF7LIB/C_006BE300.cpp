/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" - lines

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
//hack for lines - use the [u,v] information
//for other purposes
struct t_local_for_sw_18 {//size 0x18
	/*00*/int f_00;//pixel loop count
	/*04*/int f_04;//some increment[0]
	/*08*/int f_08;//some increment[1]
	/*0c*/int f_0c;//error counter?
	/*10*/int f_10;//some increment[0]
	/*14*/int f_14;//some increment[1]
};

#define LOCAL_00 (TRIANGLE_LEFT_U_DECIMAL)
#define LOCAL_04 (TRIANGLE_LEFT_U_DECIMAL+4)
#define LOCAL_08 (TRIANGLE_LEFT_U_DECIMAL+8)
#define LOCAL_0C (TRIANGLE_LEFT_U_DECIMAL+0xc)
#define LOCAL_10 (TRIANGLE_LEFT_U_DECIMAL+0x10)
#define LOCAL_14 (TRIANGLE_LEFT_U_DECIMAL+0x14)
////////////////////////////////////////
extern void C_006BBD94(struct tFP_32 *);//negate fixed_32_32?
extern void C_006AA361(int, int, int, int, struct t_SW_ClipLineInfo *, struct t_aa0 *);//sw:clip line?
extern void C_006AC391(int, struct t_dx_rend_vertex_20 *, struct t_SW_VertexRenderData *, struct t_SW_Data *);//sw_vert:clipping related?
////////////////////////////////////////
void C_006BE38F(struct t_SW_2DTriangle *);//draw_line_function[4][0/2/4]
void C_006BE4A8(struct t_SW_2DTriangle *);//draw_line_function[4][1/3]
void C_006BE40B(struct t_SW_2DTriangle *);//draw_line_function[0][0/2/4]<empty>
void C_006BE5C4(struct t_SW_2DTriangle *);//draw_line_function[0][1/3]<empty>
void C_006BE410(struct t_SW_2DTriangle *);//draw_line_function[1][0/2/4]
void C_006BE5C9(struct t_SW_2DTriangle *);//draw_line_function[1][1/3]

//-- blend mode 4 --
void (*D_009198E0[])(struct t_SW_2DTriangle *) = {C_006BE38F,C_006BE4A8,C_006BE38F,C_006BE4A8,C_006BE38F};
//009198F4  00 00 00 00
//-- blend mode 0 --
void (*D_009198F8[])(struct t_SW_2DTriangle *) = {C_006BE40B,C_006BE5C4,C_006BE40B,C_006BE5C4,C_006BE40B};
//0091990C  00 00 00 00
//-- blend mode 1 --
void (*D_00919910[])(struct t_SW_2DTriangle *) = {C_006BE410,C_006BE5C9,C_006BE410,C_006BE5C9,C_006BE410};
//00919924  00 00 00 00
////////////////////////////////////////
//draw_line_function[2/3]<empty>
void C_006BE300(struct t_SW_2DTriangle *_p08) {
}

//renderstate line[sw]
void C_006BE305(struct t_dx_rendi_e4 *bp08, struct t_SW_TriangleTypeData *bp0c) {
	switch(bp08->dwBlendMode) {
		case BLEND_MODE_0: bp0c->draw_line_function = D_009198F8[bp08->dwGouraud]; break;
		case BLEND_MODE_1: bp0c->draw_line_function = D_00919910[bp08->dwGouraud]; break;
		case BLEND_MODE_2: bp0c->draw_line_function = C_006BE300; break;//<empty>
		case BLEND_MODE_3: bp0c->draw_line_function = C_006BE300; break;//<empty>
		case BLEND_MODE_4: bp0c->draw_line_function = D_009198E0[bp08->dwGouraud]; break;
	}//end switch
}

//draw_line_function[4][0/2/4]
void C_006BE38F(struct t_SW_2DTriangle *bp08) {
	__asm {
		MOV ESI,bp08
		//EDI:color buffer start
		MOV EAX,TRIANGLE_Y_START[ESI]
		MOV EDX,TRIANGLE_PITCH_OFFSET[ESI]
		IMUL EDX
		MOV EDI,TRIANGLE_SCREEN_START[ESI]
		ADD EDI,EAX
		//
		MOV EAX,TRIANGLE_Y_START[ESI]
		MOV EDX,TRIANGLE_Z_PITCH[ESI]
		IMUL EDX
		MOV EBX,TRIANGLE_Z_START[ESI]
		ADD EBX,EAX
		MOV TRIANGLE_Z_LINE_START[ESI],EBX

		MOV EBX,TRIANGLE_Z_LINE_START[ESI]
		MOV EAX,TRIANGLE_LEFT_X_INTEGER[ESI]
		LEA EDI,[EAX*2+EDI]
		LEA EBX,[EAX*4+EBX]
		MOV EDX,0
		MOV ECX,TRIANGLE_Z_INTEGER[ESI]
C_006BE3C9:
		CMP ECX,DWORD PTR [EBX]	;z test?
		JA SHORT C_006BE3D5
		;-- start --
		MOV EAX,TRIANGLE_COLOR[ESI]
		;
		;
		;
		;
		;
		;
		;
		;
		;
		;
		;
		;-- --
		;
		;
		;
		;
		;
		;
		;
		;
		;
		;
		;
		;-- --
		;
		;
		MOV WORD PTR [EDI],AX	;put_pixel
		MOV DWORD PTR [EBX],ECX	;put_z
		;-- end --
C_006BE3D5:
		ADD EDI,LOCAL_04[ESI]
		ADD EBX,LOCAL_10[ESI]
		ADD EDX,LOCAL_0C[ESI]
		JNB SHORT C_006BE3F5
		ADD EDI,LOCAL_08[ESI]
		ADD EBX,LOCAL_14[ESI]
C_006BE3F5:
		;
		;-- R --
		;
		;
		;
		;
		;
		;
		;-- G --
		;
		;
		;
		;
		;
		;
		;-- B --
		;
		;
		;
		;
		;
		;
		;-- --
		;
		;-- --
		MOV ECX,TRIANGLE_Z_INTEGER[ESI]
		ADD ECX,TRIANGLE_DZ_DX_INTEGER[ESI]
		MOV TRIANGLE_Z_INTEGER[ESI],ECX
		;-- --
		DEC DWORD PTR LOCAL_00[ESI]
		JG C_006BE3C9	;SHORT
	}
}

//draw_line_function[0][0/2/4]<empty>
void C_006BE40B(struct t_SW_2DTriangle *_p08) {
}

//draw_line_function[1][0/2/4]
void C_006BE410(struct t_SW_2DTriangle *bp08) {
	__asm {
		MOV ESI,bp08
		//EDI:color buffer start
		MOV EAX,TRIANGLE_Y_START[ESI]
		MOV EDX,TRIANGLE_PITCH_OFFSET[ESI]
		IMUL EDX
		MOV EDI,TRIANGLE_SCREEN_START[ESI]
		ADD EDI,EAX
		//
		MOV EAX,TRIANGLE_Y_START[ESI]
		MOV EDX,TRIANGLE_Z_PITCH[ESI]
		IMUL EDX
		MOV EBX,TRIANGLE_Z_START[ESI]
		ADD EBX,EAX
		MOV TRIANGLE_Z_LINE_START[ESI],EBX

		MOV EBX,TRIANGLE_Z_LINE_START[ESI]
		MOV EAX,TRIANGLE_LEFT_X_INTEGER[ESI]
		LEA EDI,[EAX*2+EDI]
		LEA EBX,[EAX*4+EBX]
		MOV EDX,0
		MOV ECX,TRIANGLE_Z_INTEGER[ESI]
C_006BE44A:
		CMP ECX,DWORD PTR [EBX]	;z test?
		JA SHORT C_006BE472
		;-- start --
		MOV EAX,TRIANGLE_COLOR[ESI]
		;
		PUSH EDX
		;
		;
		;
		;
		;
		;
		;
		;
		;
		;-- --
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESI]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]
		MOV EDX,DWORD PTR [EDX*4+ECX]
		;
		;
		;
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EDX,EAX
		MOV ECX,TRIANGLE_SATURATION_TABLE[ESI]
		MOV EAX,DWORD PTR [EDX*4+ECX]
		;-- --
		;
		;
		MOV WORD PTR [EDI],AX	;put_pixel
		POP EDX
		;-- end --
C_006BE472:
		ADD EDI,LOCAL_04[ESI]
		ADD EBX,LOCAL_10[ESI]
		ADD EDX,LOCAL_0C[ESI]
		JNB SHORT C_006BE492
		ADD EDI,LOCAL_08[ESI]
		ADD EBX,LOCAL_14[ESI]
C_006BE492:
		;
		;-- R --
		;
		;
		;
		;
		;
		;
		;-- G --
		;
		;
		;
		;
		;
		;
		;-- B --
		;
		;
		;
		;
		;
		;
		;-- --
		;
		;-- --
		MOV ECX,TRIANGLE_Z_INTEGER[ESI]
		ADD ECX,TRIANGLE_DZ_DX_INTEGER[ESI]
		MOV TRIANGLE_Z_INTEGER[ESI],ECX
		;-- --
		DEC DWORD PTR LOCAL_00[ESI]
		JG C_006BE44A	;SHORT
	}
}

//draw_line_function[4][1/3]
void C_006BE4A8(struct t_SW_2DTriangle *bp08) {
	__asm {
		MOV ESI,bp08
		//EDI:color buffer start
		MOV EAX,TRIANGLE_Y_START[ESI]
		MOV EDX,TRIANGLE_PITCH_OFFSET[ESI]
		IMUL EDX
		MOV EDI,TRIANGLE_SCREEN_START[ESI]
		ADD EDI,EAX
		//
		MOV EAX,TRIANGLE_Y_START[ESI]
		MOV EDX,TRIANGLE_Z_PITCH[ESI]
		IMUL EDX
		MOV EBX,TRIANGLE_Z_START[ESI]
		ADD EBX,EAX
		MOV TRIANGLE_Z_LINE_START[ESI],EBX

		MOV EBX,TRIANGLE_Z_LINE_START[ESI]
		MOV EAX,TRIANGLE_LEFT_X_INTEGER[ESI]
		LEA EDI,[EAX*2+EDI]
		LEA EBX,[EAX*4+EBX]
		MOV EDX,0
		MOV ECX,TRIANGLE_Z_INTEGER[ESI]
C_006BE4E2:
		CMP ECX,DWORD PTR [EBX]	;z test?
		JA SHORT C_006BE51C
		;-- start --
		MOV DWORD PTR [EBX],ECX	;put_z
		PUSH EBX
		PUSH EDX
		MOV EAX,TRIANGLE_R_INTEGER[ESI]
		MOV EBX,TRIANGLE_RED_TABLE[ESI]
		MOV ECX,TRIANGLE_G_INTEGER[ESI]
		MOV EDX,TRIANGLE_GREEN_TABLE[ESI]
		MOV EAX,DWORD PTR [EAX*4+EBX]
		OR EAX,DWORD PTR [ECX*4+EDX]
		MOV ECX,TRIANGLE_B_INTEGER[ESI]
		MOV EDX,TRIANGLE_BLUE_TABLE[ESI]
		OR EAX,DWORD PTR [ECX*4+EDX]
		;-- --
		;
		;
		;
		;
		;
		;
		;
		;
		;
		;
		;
		;-- --
		POP EDX
		POP EBX
		MOV WORD PTR [EDI],AX	;put_pixel
		;
		;-- end --
C_006BE51C:
		ADD EDI,LOCAL_04[ESI]
		ADD EBX,LOCAL_10[ESI]
		ADD EDX,LOCAL_0C[ESI]
		JNB SHORT C_006BE53C
		ADD EDI,LOCAL_08[ESI]
		ADD EBX,LOCAL_14[ESI]
C_006BE53C:
		PUSH EDX
		;-- R --
		MOV ECX,TRIANGLE_R_DECIMAL[ESI]
		MOV EDX,TRIANGLE_R_INTEGER[ESI]
		ADD ECX,TRIANGLE_DR_DX_DECIMAL[ESI]
		ADC EDX,TRIANGLE_DR_DX_INTEGER[ESI]
		MOV TRIANGLE_R_DECIMAL[ESI],ECX
		MOV TRIANGLE_R_INTEGER[ESI],EDX
		;-- G --
		MOV ECX,TRIANGLE_G_DECIMAL[ESI]
		MOV EDX,TRIANGLE_G_INTEGER[ESI]
		ADD ECX,TRIANGLE_DG_DX_DECIMAL[ESI]
		ADC EDX,TRIANGLE_DG_DX_INTEGER[ESI]
		MOV TRIANGLE_G_DECIMAL[ESI],ECX
		MOV TRIANGLE_G_INTEGER[ESI],EDX
		;-- B --
		MOV ECX,TRIANGLE_B_DECIMAL[ESI]
		MOV EDX,TRIANGLE_B_INTEGER[ESI]
		ADD ECX,TRIANGLE_DB_DX_DECIMAL[ESI]
		ADC EDX,TRIANGLE_DB_DX_INTEGER[ESI]
		MOV TRIANGLE_B_DECIMAL[ESI],ECX
		MOV TRIANGLE_B_INTEGER[ESI],EDX
		;-- --
		POP EDX
		;-- --
		MOV ECX,TRIANGLE_Z_INTEGER[ESI]
		ADD ECX,TRIANGLE_DZ_DX_INTEGER[ESI]
		MOV TRIANGLE_Z_INTEGER[ESI],ECX
		;-- --
		DEC DWORD PTR LOCAL_00[ESI]
		JG C_006BE4E2
	}
}

//draw_line_function[0][1/3]<empty>
void C_006BE5C4(struct t_SW_2DTriangle *_p08) {
}

//close to C_006BE4A8
//draw_line_function[1][1/3]
void C_006BE5C9(struct t_SW_2DTriangle *bp08) {
	__asm {
		MOV ESI,bp08
		//EDI:color buffer start
		MOV EAX,TRIANGLE_Y_START[ESI]
		MOV EDX,TRIANGLE_PITCH_OFFSET[ESI]
		IMUL EDX
		MOV EDI,TRIANGLE_SCREEN_START[ESI]
		ADD EDI,EAX
		//
		MOV EAX,TRIANGLE_Y_START[ESI]
		MOV EDX,TRIANGLE_Z_PITCH[ESI]
		IMUL EDX
		MOV EBX,TRIANGLE_Z_START[ESI]
		ADD EBX,EAX
		MOV TRIANGLE_Z_LINE_START[ESI],EBX

		MOV EBX,TRIANGLE_Z_LINE_START[ESI]
		MOV EAX,TRIANGLE_LEFT_X_INTEGER[ESI]
		LEA EDI,[EAX*2+EDI]
		LEA EBX,[EAX*4+EBX]
		MOV EDX,0
		MOV ECX,TRIANGLE_Z_INTEGER[ESI]
C_006BE603:
		CMP ECX,DWORD PTR [EBX]	;z test?
		JA SHORT C_006BE657
		;-- start --
		;
		PUSH EBX
		PUSH EDX
		MOV EAX,TRIANGLE_R_INTEGER[ESI]
		MOV EBX,TRIANGLE_RED_TABLE[ESI]
		MOV ECX,TRIANGLE_G_INTEGER[ESI]
		MOV EDX,TRIANGLE_GREEN_TABLE[ESI]
		MOV EAX,DWORD PTR [EAX*4+EBX]
		OR EAX,DWORD PTR [ECX*4+EDX]
		MOV ECX,TRIANGLE_B_INTEGER[ESI]
		MOV EDX,TRIANGLE_BLUE_TABLE[ESI]
		OR EAX,DWORD PTR [ECX*4+EDX]
		;-- --
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESI]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]
		MOV EDX,DWORD PTR [EDX*4+ECX]
#ifdef TRY_32BPP
		and	eax,0FFFFh
#endif
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EDX,EAX
		MOV ECX,TRIANGLE_SATURATION_TABLE[ESI]
		MOV EAX,DWORD PTR [EDX*4+ECX]
		;-- --
		POP EDX
		POP EBX
		MOV WORD PTR [EDI],AX	;put_pixel
		;
		;-- end --
C_006BE657:
		ADD EDI,LOCAL_04[ESI]
		ADD EBX,LOCAL_10[ESI]
		ADD EDX,LOCAL_0C[ESI]
		JNB SHORT C_006BE677
		ADD EDI,LOCAL_08[ESI]
		ADD EBX,LOCAL_14[ESI]
C_006BE677:
		PUSH EDX
		;-- R --
		MOV ECX,TRIANGLE_R_DECIMAL[ESI]
		MOV EDX,TRIANGLE_R_INTEGER[ESI]
		ADD ECX,TRIANGLE_DR_DX_DECIMAL[ESI]
		ADC EDX,TRIANGLE_DR_DX_INTEGER[ESI]
		MOV TRIANGLE_R_DECIMAL[ESI],ECX
		MOV TRIANGLE_R_INTEGER[ESI],EDX
		;-- G --
		MOV ECX,TRIANGLE_G_DECIMAL[ESI]
		MOV EDX,TRIANGLE_G_INTEGER[ESI]
		ADD ECX,TRIANGLE_DG_DX_DECIMAL[ESI]
		ADC EDX,TRIANGLE_DG_DX_INTEGER[ESI]
		MOV TRIANGLE_G_DECIMAL[ESI],ECX
		MOV TRIANGLE_G_INTEGER[ESI],EDX
		;-- B --
		MOV ECX,TRIANGLE_B_DECIMAL[ESI]
		MOV EDX,TRIANGLE_B_INTEGER[ESI]
		ADD ECX,TRIANGLE_DB_DX_DECIMAL[ESI]
		ADC EDX,TRIANGLE_DB_DX_INTEGER[ESI]
		MOV TRIANGLE_B_DECIMAL[ESI],ECX
		MOV TRIANGLE_B_INTEGER[ESI],EDX
		;-- --
		POP EDX
		;-- --
		MOV ECX,TRIANGLE_Z_INTEGER[ESI]
		ADD ECX,TRIANGLE_DZ_DX_INTEGER[ESI]
		MOV TRIANGLE_Z_INTEGER[ESI],ECX
		;-- --
		DEC DWORD PTR LOCAL_00[ESI]
		JG C_006BE603
	}
}

//[local]
void C_006BE6FF(struct t_SW_Vertex *pVert_1/*bp08*/, struct t_SW_Vertex *pVert_2/*bp0c*/, struct t_SW_TriangleTypeData *bp10, struct t_SW_Data *bp14) {
#pragma pack(1)
	struct {
		struct tFP_32 local_13;
		struct t_SW_2DTriangle *local_11;
		float local_10;
		float fAbsDeltaY;//local_9
		float fAbsDeltaX;//local_8
		struct t_local_for_sw_18 *local_7;
		int local_6;
		int dwDeltaX;//local_5
		int dwDeltaY;//local_4
		int dwAbsDeltaY;//local_3
		int dwAbsDeltaX;//local_2
		int local_1;
	}lolo;
#pragma pack()

	lolo.local_11 = bp14->f_00188;
	lolo.local_7 = (struct t_local_for_sw_18 *)&(lolo.local_11->left_u);
	lolo.local_11->y_start = pVert_1->pixel_y.integer;
	lolo.local_11->left_x.integer = pVert_1->pixel_x.integer;
	lolo.local_6 = C_00686351(pVert_1->color, C_00676578());//dx_graph:BGRA to "system" palette?
	//-- X --
	lolo.dwDeltaX = pVert_2->pixel_x.integer - pVert_1->pixel_x.integer;
	if(lolo.dwDeltaX < 0) {
		lolo.dwAbsDeltaX = -lolo.dwDeltaX;
		lolo.fAbsDeltaX = -bp14->int_to_float[lolo.dwAbsDeltaX];
	} else {
		lolo.dwAbsDeltaX = lolo.dwDeltaX;
		lolo.fAbsDeltaX = bp14->int_to_float[lolo.dwAbsDeltaX];
	}
	//-- Y --
	lolo.dwDeltaY = pVert_2->pixel_y.integer - pVert_1->pixel_y.integer;
	if(lolo.dwDeltaY < 0) {
		lolo.dwAbsDeltaY = -lolo.dwDeltaY;
		lolo.fAbsDeltaY = bp14->int_to_float[lolo.dwAbsDeltaY];
	} else {
		lolo.dwAbsDeltaY = lolo.dwDeltaY;
		lolo.fAbsDeltaY = bp14->int_to_float[lolo.dwAbsDeltaY];
	}
	//-- --
	bp14->f_00188->color = lolo.local_6;
	//-- --
	if(lolo.dwDeltaX == 0) {//else 006BE8AD
		if(lolo.dwDeltaY == 0) {//else 006BE83C
			lolo.local_7->f_04 = 0;
			lolo.local_7->f_08 = 0;
			lolo.local_7->f_0c = 0;
			lolo.local_7->f_00 = 1;
			lolo.local_7->f_10 = 0;
			lolo.local_7->f_14 = 0;
			lolo.local_1 = 1;
			//goto 006BE8A8
		} else {
			if(lolo.dwDeltaY < 0) {//else 006BE860
				lolo.local_7->f_04 = -lolo.local_11->pitch;
				lolo.local_7->f_10 = -lolo.local_11->z_pitch;
				//goto 006BE878
			} else {
				lolo.local_7->f_04 = lolo.local_11->pitch;
				lolo.local_7->f_10 = lolo.local_11->z_pitch;
			}
			lolo.local_7->f_08 = 0;
			lolo.local_7->f_0c = 0;
			lolo.local_7->f_00 = lolo.dwAbsDeltaY + 1;
			lolo.local_7->f_14 = 0;
			lolo.local_1 = 0;
		}
		//goto 006BEB6C
	} else if(lolo.dwDeltaY == 0) {//else 006BE918
		if(lolo.dwDeltaX < 0) {
			lolo.local_7->f_04 = -2;
			lolo.local_7->f_10 = -4;
		} else {
			lolo.local_7->f_04 = 2;
			lolo.local_7->f_10 = 4;
		}
		lolo.local_7->f_08 = 0;
		lolo.local_7->f_0c = 0;
		lolo.local_7->f_00 = lolo.dwAbsDeltaX + 1;
		lolo.local_7->f_14 = 0;
		lolo.local_1 = 1;
		//goto 006BEB6C
	} else if(lolo.dwAbsDeltaX == lolo.dwAbsDeltaY) {//else 006BE9E1
		if(lolo.dwDeltaX < 0) {
			lolo.local_7->f_04 = -2;
			lolo.local_7->f_10 = -4;
		} else {
			lolo.local_7->f_04 = 2;
			lolo.local_7->f_10 = 4;
		}
		if(lolo.dwDeltaY < 0) {
			lolo.local_7->f_04 += -lolo.local_11->pitch;
			lolo.local_7->f_10 += -lolo.local_11->pitch;
		} else {
			lolo.local_7->f_04 += lolo.local_11->pitch;
			lolo.local_7->f_10 += lolo.local_11->pitch;
		}
		lolo.local_7->f_08 = 0;
		lolo.local_7->f_0c = 0;
		lolo.local_7->f_00 = lolo.dwAbsDeltaX + 1;
		lolo.local_7->f_14 = 0;
		lolo.local_1 = 1;
		//goto 006BEB6C
	} else if(lolo.dwAbsDeltaX > lolo.dwAbsDeltaY) {//else 006BEAAF
		lolo.local_10 = lolo.fAbsDeltaY / lolo.fAbsDeltaX;
		if(lolo.dwDeltaX < 0) {
			lolo.local_7->f_04 = -2;
			lolo.local_7->f_10 = -4;
		} else {
			lolo.local_7->f_04 = 2;
			lolo.local_7->f_10 = 4;
		}
		if(lolo.dwDeltaY < 0) {
			lolo.local_7->f_08 = -lolo.local_11->pitch;
			lolo.local_7->f_14 = -lolo.local_11->z_pitch;
		} else {
			lolo.local_7->f_08 = lolo.local_11->pitch;
			lolo.local_7->f_14 = lolo.local_11->z_pitch;
		}
		C_006BBC24(lolo.local_10, &lolo.local_13);//float to fixed_32_32[optimized]?
		if(lolo.local_13.integer >= 0) {
			lolo.local_7->f_0c = lolo.local_13.decimal;
		} else {
			C_006BBD94(&lolo.local_13);//negate fixed_32_32?
			lolo.local_7->f_0c = lolo.local_13.decimal;
		}
		lolo.local_7->f_00 = lolo.dwAbsDeltaX + 1;
		lolo.local_1  = 1;
		//goto 006BEB6C
	} else {
		lolo.local_10 = lolo.fAbsDeltaX / lolo.fAbsDeltaY;
		if(lolo.dwDeltaY < 0) {
			lolo.local_7->f_04 = -lolo.local_11->pitch;
			lolo.local_7->f_10 = -lolo.local_11->z_pitch;
		} else {
			lolo.local_7->f_04 = lolo.local_11->pitch;
			lolo.local_7->f_10 = lolo.local_11->z_pitch;
		}
		if(lolo.dwDeltaX < 0) {
			lolo.local_7->f_08 = -2;
			lolo.local_7->f_14 = -4;
		} else {
			lolo.local_7->f_08 = 2;
			lolo.local_7->f_14 = 4;
		}
		C_006BBC24(lolo.local_10, &lolo.local_13);//float to fixed_32_32[optimized]?
		if(lolo.local_13.integer >= 0) {
			lolo.local_7->f_0c = lolo.local_13.decimal;
		} else {
			C_006BBD94(&lolo.local_13);//negate fixed_32_32?
			lolo.local_7->f_0c = lolo.local_13.decimal;
		}
		lolo.local_7->f_00 = lolo.dwAbsDeltaY + 1;
		lolo.local_1 = 0;
	}
//006BEB6C
	if(lolo.local_1) {//else 006BED68
		struct {
			float float_dg_dx;//local_17
			float float_dr_dx;//local_16
			float float_db_dx;//local_15
			float float_dz;//local_14
		}lolo2;

		//-- --
		if(lolo.fAbsDeltaX != 0.0f) {//else 006BEBBE
			if(lolo.fAbsDeltaX > 0.0f)
				lolo2.float_dz = (pVert_2->z - pVert_1->z) / lolo.fAbsDeltaX;
			else
				lolo2.float_dz = (pVert_1->z - pVert_2->z) / lolo.fAbsDeltaX;
		} else {
			lolo2.float_dz = 0;
		}
		C_006BBC24(lolo2.float_dz, &(lolo.local_11->dz));//float to fixed_32_32[optimized]?
		//-- --
		switch(bp10->type) {
			case 0: break;
			case 1:
				if(lolo.fAbsDeltaX != 0.0f) {//else 006BEC8A
					if(lolo.fAbsDeltaX > 0.0f) {//else 006BEC52
						lolo2.float_dr_dx = (pVert_2->r - pVert_1->r) / lolo.fAbsDeltaX;
						lolo2.float_dg_dx = (pVert_2->g - pVert_1->g) / lolo.fAbsDeltaX;
						lolo2.float_db_dx = (pVert_2->b - pVert_1->b) / lolo.fAbsDeltaX;
					} else {
						lolo2.float_dr_dx = (pVert_1->r - pVert_2->r) / lolo.fAbsDeltaX;
						lolo2.float_dg_dx = (pVert_1->g - pVert_2->g) / lolo.fAbsDeltaX;
						lolo2.float_db_dx = (pVert_1->b - pVert_2->b) / lolo.fAbsDeltaX;
					}
				} else {
					lolo2.float_dr_dx = 0;
					lolo2.float_dg_dx = 0;
					lolo2.float_db_dx = 0;
				}
				C_006BBC24(lolo2.float_dr_dx, &(lolo.local_11->dr_dx));//float to fixed_32_32[optimized]?
				C_006BBC24(lolo2.float_dg_dx, &(lolo.local_11->dg_dx));//float to fixed_32_32[optimized]?
				C_006BBC24(lolo2.float_db_dx, &(lolo.local_11->db_dx));//float to fixed_32_32[optimized]?
				C_006BBC24(pVert_1->r, &(lolo.local_11->r));//float to fixed_32_32[optimized]?
				C_006BBC24(pVert_1->g, &(lolo.local_11->g));//float to fixed_32_32[optimized]?
				C_006BBC24(pVert_1->b, &(lolo.local_11->b));//float to fixed_32_32[optimized]?
			break;
		}//end switch
		C_006BBC24(pVert_1->z, &(lolo.local_11->z));//float to fixed_32_32[optimized]?
		lolo.local_11->z.integer += lolo.local_11->constant_z;
		bp10->draw_line_function(lolo.local_11);
	} else {
		struct {
			float float_dr_dx;//local_21
			float float_db_dx;//local_20
			float float_dg_dx;//local_19
			float float_dz;//local_18
		}lolo2;

		//-- --
		if(lolo.fAbsDeltaY != 0.0f)
			//if(lolo.fAbsDeltaY > 0.0f)
				lolo2.float_dz = (pVert_2->z - pVert_1->z) / lolo.fAbsDeltaY;
			//else
				//
		else
			lolo2.float_dz = 0;
		//
		C_006BBC24(lolo2.float_dz, &(lolo.local_11->dz));//float to fixed_32_32[optimized]?
		//-- --
		switch(bp10->type) {
			case 0: break;
			case 1:
				if(lolo.fAbsDeltaY != 0.0f) {
					//if(lolo.fAbsDeltaY > 0.0f) {
						lolo2.float_dr_dx = (pVert_2->r - pVert_1->r) / lolo.fAbsDeltaY;
						lolo2.float_dg_dx = (pVert_2->g - pVert_1->g) / lolo.fAbsDeltaY;
						lolo2.float_db_dx = (pVert_2->b - pVert_1->b) / lolo.fAbsDeltaY;
					//} else {
						//
						//
						//
					//}
				} else {
					lolo2.float_dr_dx = 0;
					lolo2.float_dg_dx = 0;
					lolo2.float_db_dx = 0;
				}
				C_006BBC24(lolo2.float_dr_dx, &(lolo.local_11->dr_dx));//float to fixed_32_32[optimized]?
				C_006BBC24(lolo2.float_dg_dx, &(lolo.local_11->dg_dx));//float to fixed_32_32[optimized]?
				C_006BBC24(lolo2.float_db_dx, &(lolo.local_11->db_dx));//float to fixed_32_32[optimized]?
				C_006BBC24(pVert_1->r, &(lolo.local_11->r));//float to fixed_32_32[optimized]?
				C_006BBC24(pVert_1->g, &(lolo.local_11->g));//float to fixed_32_32[optimized]?
				C_006BBC24(pVert_1->b, &(lolo.local_11->b));//float to fixed_32_32[optimized]?
			break;
		}//end switch
		C_006BBC24(pVert_1->z, &(lolo.local_11->z));//float to fixed_32_32[optimized]?
		lolo.local_11->z.integer += lolo.local_11->constant_z;
		bp10->draw_line_function(lolo.local_11);
	}
}

//[local]
void C_006BEEE9(struct t_SW_ClipLineInfo *bp08, struct t_SW_Vertex *pVert_1/*bp0c*/, struct t_SW_Vertex *pVert_2/*bp10*/, struct t_SW_TriangleTypeData *bp14, struct t_SW_Data *bp18) {
	struct {
		struct t_SW_2DTriangle *local_49;
		struct t_SW_Vertex pVert_1_clipped;//local_48
		struct t_SW_Vertex pVert_2_clipped;//local_24
	}lolo;

	lolo.local_49 = bp18->f_00188;
	//-- --
	lolo.pVert_1_clipped.pixel_x.integer = bp08->clipped_x1;
	lolo.pVert_1_clipped.pixel_y.integer = bp08->clipped_y1;
	lolo.pVert_2_clipped.pixel_x.integer = bp08->clipped_x2;
	lolo.pVert_2_clipped.pixel_y.integer = bp08->clipped_y2;
	if(bp08->f_1c < 0) {//else 006BEFD2
		if(pVert_1->visible) {
			//
		} else {
			bp14->vertex_conversion_function(pVert_1, bp18);
		}
		if(pVert_2->visible) {
			//
		} else {
			bp14->vertex_conversion_function(pVert_2, bp18);
		}
		lolo.pVert_1_clipped.color = pVert_2->color;
		lolo.pVert_2_clipped.color = pVert_1->color;
		lolo.pVert_1_clipped.z = pVert_2->z;
		lolo.pVert_2_clipped.z = pVert_1->z;
		lolo.pVert_1_clipped.r = pVert_2->r;
		lolo.pVert_1_clipped.g = pVert_2->g;
		lolo.pVert_1_clipped.b = pVert_2->b;
		lolo.pVert_2_clipped.r = pVert_1->r;
		lolo.pVert_2_clipped.g = pVert_1->g;
		lolo.pVert_2_clipped.b = pVert_1->b;
		//goto 006BF067
	} else {
		if(pVert_1->visible) {
			//
		} else {
			bp14->vertex_conversion_function(pVert_1, bp18);
		}
		if(pVert_2->visible) {
			//
		} else {
			bp14->vertex_conversion_function(pVert_2, bp18);
		}
		lolo.pVert_1_clipped.color = pVert_1->color;
		lolo.pVert_2_clipped.color = pVert_2->color;
		lolo.pVert_1_clipped.z = pVert_1->z;
		lolo.pVert_2_clipped.z = pVert_2->z;
		lolo.pVert_1_clipped.r = pVert_1->r;
		lolo.pVert_1_clipped.g = pVert_1->g;
		lolo.pVert_1_clipped.b = pVert_1->b;
		lolo.pVert_2_clipped.r = pVert_2->r;
		lolo.pVert_2_clipped.g = pVert_2->g;
		lolo.pVert_2_clipped.b = pVert_2->b;
	}
	C_006BE6FF(&lolo.pVert_1_clipped, &lolo.pVert_2_clipped, bp14, bp18);
}

//[local]
void C_006BF086(
	struct t_SW_Vertex *pVert_1/*bp08*/,
	struct t_SW_Vertex *pVert_2/*bp0c*/,
	struct t_SW_TriangleTypeData *bp10,
	struct t_SW_Data *bp14
) {
	struct {
		struct t_SW_ClipLineInfo local_13;
		unsigned or_clip;//local_3
		struct t_aa0 *local_2;
		unsigned and_clip;//local_1
	}lolo;

	lolo.local_2 = C_00676578();
	lolo.or_clip = pVert_1->clip | pVert_2->clip;
	lolo.and_clip = pVert_1->clip & pVert_2->clip;
	if(lolo.and_clip)
		return;
	if(lolo.or_clip & (BIT(CLIP_8) | BIT(CLIP_FAR) | BIT(CLIP_NEAR)))
		return;
	C_006AA361(
		pVert_1->pixel_x.integer, pVert_1->pixel_y.integer,
		pVert_2->pixel_x.integer, pVert_2->pixel_y.integer,
		&(lolo.local_13), lolo.local_2
	);//sw:clip line?
	if(lolo.local_13.f_00 == 0)
		C_006BEEE9(&lolo.local_13, pVert_1, pVert_2, bp10, bp14);
}

//draw lines[sw]
void C_006BF11A(int dwVertexCount/*bp08*/, unsigned short *lpwIndices/*bp0c*/, int dwLineCount/*bp10*/, struct t_dx_rend_vertex_20 *bp14, struct t_aa0 *bp18) {
	struct {
		struct t_SW_Vertex *pVert_2;//local_12
		struct t_SW_Vertex *pVert_1;//local_11
		struct t_SW_2DTriangle *local_10;
		int i;//local_9
		struct t_SW_TriangleTypeData *local_8;
		int dwInd_2;//local_7
		int dwInd_1;//local_6
		struct t_SW_Vertex *local_5;
		struct t_SW_VertexRenderData *local_4;
		struct t_dx_rendi_e4 *local_3;
		struct t_54a74 *local_2;
		struct t_SW_Data *local_1;
	}lolo;

	lolo.local_2 = bp18->f_930;
	lolo.local_1 = &(lolo.local_2->f_00038);
	lolo.local_4 = lolo.local_2->f_548fc;
	C_006AC391(dwVertexCount, bp14, lolo.local_4, lolo.local_1);//sw_vert:clipping related?
	if(lolo.local_4->and_clip)
		return;
	lolo.local_8 = &(lolo.local_1->triangle_type_data);
	lolo.local_5 = lolo.local_4->sw_vertex_array;
	lolo.local_3 = bp18->f_944;
	lolo.local_10 = lolo.local_2->f_54a60;
	lolo.local_10->constant_z = lolo.local_4->z_asUnsigned;
	for(lolo.i = dwLineCount; lolo.i > 0; lolo.i --) {
		lolo.dwInd_1 = *(lpwIndices ++);
		lolo.pVert_1 = &(lolo.local_5[lolo.dwInd_1]);
		lolo.dwInd_2 = *(lpwIndices ++);
		lolo.pVert_2 = &(lolo.local_5[lolo.dwInd_2]);
		C_006BF086(lolo.pVert_1, lolo.pVert_2, lolo.local_8, lolo.local_1);
	}//end for
}
