/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" --  triangle rasterization functions

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
#define INCREMENT_TRIANGLE_Z_inner \
	__asm MOV EDX,TRIANGLE_Z_INTEGER[ESP] \
	__asm ADD EDX,TRIANGLE_DZ_DX_INTEGER[ESP] \
	__asm MOV TRIANGLE_Z_INTEGER[ESP],EDX

#define INCREMENT_TRIANGLE_Z \
	__asm MOV EAX,TRIANGLE_Z_LINE_START[ESP] \
	__asm MOV EDX,TRIANGLE_LEFT_EDGE_Z_INTEGER[ESP] \
	__asm ADD EAX,TRIANGLE_Z_PITCH[ESP] \
	__asm ADD EDX,TRIANGLE_LEFT_EDGE_Z_INTEGER_INTERPOLATION_INCREMENT[ESP] \
	__asm MOV TRIANGLE_Z_LINE_START[ESP],EAX \
	__asm MOV TRIANGLE_LEFT_EDGE_Z_INTEGER[ESP],EDX \
	__asm MOV TRIANGLE_Z_INTEGER[ESP],EDX

#define INCREMENT_TRIANGLE_Z_bis \
	__asm MOV EAX,TRIANGLE_Z_LINE_START[ESP] \
	__asm MOV EDX,TRIANGLE_LEFT_EDGE_Z_INTEGER[ESP] \
	__asm ADD EAX,TRIANGLE_Z_PITCH[ESP] \
	__asm ADD EDX,TRIANGLE_LEFT_EDGE_Z_INTEGER_INTERPOLATION_INCREMENT[ESP] \
	__asm MOV TRIANGLE_Z_INTEGER[ESP],EDX \
	__asm MOV TRIANGLE_Z_LINE_START[ESP],EAX \
	__asm MOV TRIANGLE_LEFT_EDGE_Z_INTEGER[ESP],EDX

#define INCREMENT_TRIANGLE_U_inner \
	__asm MOV ECX,TRIANGLE_U_DECIMAL[ESP] \
	__asm MOV EDX,TRIANGLE_U_INTEGER[ESP] \
	__asm ADD ECX,TRIANGLE_DU_DX_DECIMAL[ESP] \
	__asm ADC EDX,TRIANGLE_DU_DX_INTEGER[ESP] \
	__asm MOV TRIANGLE_U_DECIMAL[ESP],ECX \
	__asm MOV TRIANGLE_U_INTEGER[ESP],EDX

#define INCREMENT_TRIANGLE_V_inner \
	__asm MOV ECX,TRIANGLE_V_DECIMAL[ESP] \
	__asm MOV EDX,TRIANGLE_V_INTEGER[ESP] \
	__asm ADD ECX,TRIANGLE_DV_DX_DECIMAL[ESP] \
	__asm ADC EDX,TRIANGLE_DV_DX_INTEGER[ESP] \
	__asm MOV TRIANGLE_V_DECIMAL[ESP],ECX \
	__asm MOV TRIANGLE_V_INTEGER[ESP],EDX

#define INCREMENT_TRIANGLE_LEFT_U \
	__asm MOV EBX,TRIANGLE_LEFT_U_DECIMAL[ESP] \
	__asm MOV EDX,TRIANGLE_LEFT_U_INTEGER[ESP] \
	__asm ADD EBX,TRIANGLE_LEFT_U_DECIMAL_INTERPOLATION_INCREMENT[ESP] \
	__asm ADC EDX,TRIANGLE_LEFT_U_INTEGER_INTERPOLATION_INCREMENT[ESP] \
	__asm MOV TRIANGLE_LEFT_U_DECIMAL[ESP],EBX \
	__asm MOV TRIANGLE_LEFT_U_INTEGER[ESP],EDX \
	__asm MOV TRIANGLE_U_DECIMAL[ESP],EBX \
	__asm MOV TRIANGLE_U_INTEGER[ESP],EDX

#define INCREMENT_TRIANGLE_LEFT_V \
	__asm MOV EBX,TRIANGLE_LEFT_V_DECIMAL[ESP] \
	__asm MOV EDX,TRIANGLE_LEFT_V_INTEGER[ESP] \
	__asm ADD EBX,TRIANGLE_LEFT_V_DECIMAL_INTERPOLATION_INCREMENT[ESP] \
	__asm ADC EDX,TRIANGLE_LEFT_V_INTEGER_INTERPOLATION_INCREMENT[ESP] \
	__asm MOV TRIANGLE_LEFT_V_DECIMAL[ESP],EBX \
	__asm MOV TRIANGLE_LEFT_V_INTEGER[ESP],EDX \
	__asm MOV TRIANGLE_V_DECIMAL[ESP],EBX \
	__asm MOV TRIANGLE_V_INTEGER[ESP],EDX

#define INCREMENT_TRIANGLE_R_inner \
	__asm MOV ECX,TRIANGLE_R_DECIMAL[ESP] \
	__asm MOV EDX,TRIANGLE_R_INTEGER[ESP] \
	__asm ADD ECX,TRIANGLE_DR_DX_DECIMAL[ESP] \
	__asm ADC EDX,TRIANGLE_DR_DX_INTEGER[ESP] \
	__asm MOV TRIANGLE_R_DECIMAL[ESP],ECX \
	__asm MOV TRIANGLE_R_INTEGER[ESP],EDX

#define INCREMENT_TRIANGLE_G_inner \
	__asm MOV ECX,TRIANGLE_G_DECIMAL[ESP] \
	__asm MOV EDX,TRIANGLE_G_INTEGER[ESP] \
	__asm ADD ECX,TRIANGLE_DG_DX_DECIMAL[ESP] \
	__asm ADC EDX,TRIANGLE_DG_DX_INTEGER[ESP] \
	__asm MOV TRIANGLE_G_DECIMAL[ESP],ECX \
	__asm MOV TRIANGLE_G_INTEGER[ESP],EDX

#define INCREMENT_TRIANGLE_B_inner \
	__asm MOV ECX,TRIANGLE_B_DECIMAL[ESP] \
	__asm MOV EDX,TRIANGLE_B_INTEGER[ESP] \
	__asm ADD ECX,TRIANGLE_DB_DX_DECIMAL[ESP] \
	__asm ADC EDX,TRIANGLE_DB_DX_INTEGER[ESP] \
	__asm MOV TRIANGLE_B_DECIMAL[ESP],ECX \
	__asm MOV TRIANGLE_B_INTEGER[ESP],EDX

#define INCREMENT_TRIANGLE_LEFT_R \
	__asm MOV EBX,TRIANGLE_LEFT_R_DECIMAL[ESP] \
	__asm MOV EDX,TRIANGLE_LEFT_R_INTEGER[ESP] \
	__asm ADD EBX,TRIANGLE_LEFT_R_DECIMAL_INTERPOLATION_INCREMENT[ESP] \
	__asm ADC EDX,TRIANGLE_LEFT_R_INTEGER_INTERPOLATION_INCREMENT[ESP] \
	__asm MOV TRIANGLE_LEFT_R_DECIMAL[ESP],EBX \
	__asm MOV TRIANGLE_LEFT_R_INTEGER[ESP],EDX

#define INCREMENT_TRIANGLE_LEFT_G \
	__asm MOV EBX,TRIANGLE_LEFT_G_DECIMAL[ESP] \
	__asm MOV EDX,TRIANGLE_LEFT_G_INTEGER[ESP] \
	__asm ADD EBX,TRIANGLE_LEFT_G_DECIMAL_INTERPOLATION_INCREMENT[ESP] \
	__asm ADC EDX,TRIANGLE_LEFT_G_INTEGER_INTERPOLATION_INCREMENT[ESP] \
	__asm MOV TRIANGLE_LEFT_G_DECIMAL[ESP],EBX \
	__asm MOV TRIANGLE_LEFT_G_INTEGER[ESP],EDX

#define INCREMENT_TRIANGLE_LEFT_B \
	__asm MOV EBX,TRIANGLE_LEFT_B_DECIMAL[ESP] \
	__asm MOV EDX,TRIANGLE_LEFT_B_INTEGER[ESP] \
	__asm ADD EBX,TRIANGLE_LEFT_B_DECIMAL_INTERPOLATION_INCREMENT[ESP] \
	__asm ADC EDX,TRIANGLE_LEFT_B_INTEGER_INTERPOLATION_INCREMENT[ESP] \
	__asm MOV TRIANGLE_LEFT_B_DECIMAL[ESP],EBX \
	__asm MOV TRIANGLE_LEFT_B_INTEGER[ESP],EDX

#define INCREMENT_TRIANGLE_LEFT_R_AND_TRIANGLE_R \
	INCREMENT_TRIANGLE_LEFT_R \
	__asm MOV TRIANGLE_R_DECIMAL[ESP],EBX \
	__asm MOV TRIANGLE_R_INTEGER[ESP],EDX

#define INCREMENT_TRIANGLE_LEFT_G_AND_TRIANGLE_G \
	INCREMENT_TRIANGLE_LEFT_G \
	__asm MOV TRIANGLE_G_DECIMAL[ESP],EBX \
	__asm MOV TRIANGLE_G_INTEGER[ESP],EDX

#define INCREMENT_TRIANGLE_LEFT_B_AND_TRIANGLE_B \
	INCREMENT_TRIANGLE_LEFT_B \
	__asm MOV TRIANGLE_B_DECIMAL[ESP],EBX \
	__asm MOV TRIANGLE_B_INTEGER[ESP],EDX

#define INCREMENT_TRIANGLE_LEFT_X \
	__asm MOV EBX,TRIANGLE_LEFT_X_DECIMAL[ESP] \
	__asm MOV EAX,TRIANGLE_LEFT_X_INTEGER[ESP] \
	__asm ADD EBX,TRIANGLE_LEFT_X_DECIMAL_INTERPOLATION_INCREMENT[ESP] \
	__asm ADC EAX,TRIANGLE_LEFT_X_INTEGER_INTERPOLATION_INCREMENT[ESP] \
	__asm MOV TRIANGLE_LEFT_X_DECIMAL[ESP],EBX \
	__asm MOV TRIANGLE_LEFT_X_INTEGER[ESP],EAX

#define INCREMENT_TRIANGLE_RIGHT_X \
	__asm MOV EDX,TRIANGLE_RIGHT_X_DECIMAL[ESP] \
	__asm MOV ECX,TRIANGLE_RIGHT_X_INTEGER[ESP] \
	__asm ADD EDX,TRIANGLE_RIGHT_X_DECIMAL_INTERPOLATION_INCREMENT[ESP] \
	__asm ADC ECX,TRIANGLE_RIGHT_X_INTEGER_INTERPOLATION_INCREMENT[ESP] \
	__asm MOV TRIANGLE_RIGHT_X_DECIMAL[ESP],EDX \
	__asm MOV TRIANGLE_RIGHT_X_INTEGER[ESP],ECX

#define LOAD_ECX_TEX_ELEMENT_INDEX \
	__asm MOV EAX,TRIANGLE_TEXTURE_ADDRESS[ESP] \
	__asm MOV ECX,TRIANGLE_U_INTEGER[ESP] \
	__asm MOV EDX,TRIANGLE_V_INTEGER[ESP] \
	__asm AND ECX,TRIANGLE_TEXTURE_WIDTH_MASK[ESP] \
	__asm AND EDX,TRIANGLE_TEXTURE_HEIGHT_MASK[ESP] \
	__asm LEA EAX,[EAX+ECX] \
	__asm MOV CL,BYTE PTR TRIANGLE_TEXTURE_BIT_WIDTH[ESP] \
	__asm SHL EDX,CL \
	__asm XOR ECX,ECX \
	__asm MOV CL,BYTE PTR [EAX+EDX]

#define LOAD_ECX_TEX_ELEMENT_COLOR \
	__asm MOV EAX,TRIANGLE_TEXTURE_ADDRESS[ESP] \
	__asm MOV ECX,TRIANGLE_U_INTEGER[ESP] \
	__asm MOV EDX,TRIANGLE_V_INTEGER[ESP] \
	__asm AND ECX,TRIANGLE_TEXTURE_WIDTH_MASK[ESP] \
	__asm AND EDX,TRIANGLE_TEXTURE_HEIGHT_MASK[ESP] \
	__asm LEA EAX,[ECX*2+EAX] \
	__asm MOV CL,BYTE PTR TRIANGLE_TEXTURE_BIT_WIDTH[ESP] \
	__asm SHL EDX,CL \
	__asm XOR ECX,ECX \
	__asm MOV CX,WORD PTR [EDX*2+EAX]

#define StartLineLoop(lab_nextLine,lab_continue) \
	__asm MOV EAX,TRIANGLE_LEFT_X_INTEGER[ESP] \
	__asm MOV ECX,TRIANGLE_RIGHT_X_INTEGER[ESP] \
	__asm MOV TRIANGLE_SCREEN_START_LINE_ADDRESS_OFFSET[ESP],EDI \
__asm lab_nextLine: \
	__asm SUB ECX,EAX \
	__asm JLE (lab_continue) \
	__asm ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],ECX \
	__asm LEA EDI,[EAX*2+EDI]

#define EndLineLoop(lab_nextLine) \
	INCREMENT_TRIANGLE_LEFT_X \
	INCREMENT_TRIANGLE_RIGHT_X \
	__asm MOV EDI,TRIANGLE_SCREEN_START_LINE_ADDRESS_OFFSET[ESP] \
	__asm MOV EBX,TRIANGLE_HEIGHT[ESP] \
	__asm ADD EDI,TRIANGLE_PITCH_OFFSET[ESP] \
	__asm DEC EBX \
	__asm MOV TRIANGLE_SCREEN_START_LINE_ADDRESS_OFFSET[ESP],EDI \
	__asm MOV TRIANGLE_HEIGHT[ESP],EBX \
	__asm JG (lab_nextLine)

#define FuncHead \
	__asm PUSH EBP \
	__asm MOV EAX,bp08 \
	__asm MOV TRIANGLE_SAVE_ESP[EAX],ESP \
	__asm MOV ESP,EAX

#define FuncTail \
	__asm MOV ESP,TRIANGLE_SAVE_ESP[ESP] \
	__asm POP EBP
////////////////////////////////////////
//-- for non-asm version(by joe) --
#define INCR_64(aa,bb) { *(__int64 *)&(aa) += *(__int64 *)&(bb); }
////////////////////////////////////////
//<empty>
/*006B9200*/void Dummy_Draw(struct t_SW_2DTriangle *_p08) {
}

//NON_TEXTURED:depth test off D_00917B08[5/7]
void C_006B9205(struct t_SW_2DTriangle *bp08) {
#if 0	//non-asm version(by joe)
	/*bp08->screen_start_line_address*/unsigned char *screen_start_line_address = (unsigned char *)bp08->screen_start + bp08->y_start * 0x1000;
	/*bp08->z_line_start*/unsigned char *z_line_start = (unsigned char *)bp08->z_start + bp08->y_start * 0x1000;
	do {
		int diff_x = bp08->right_x.integer - bp08->left_x.integer;
		if(diff_x > 0) {
			//-- --
			bp08->pixel_total += diff_x;
			//-- --
			unsigned short *pCBuf = (unsigned short *)screen_start_line_address + bp08->left_x.integer;
			unsigned color = bp08->color;
			//-- pixel loop --
			do {
				//no depth test
					//
					//-- --
					*pCBuf = color & 0xffff;
				//
				//-- --
				pCBuf ++;
				//-- --
			} while(-- diff_x > 0);
		}
		//-- --
		INCR_64(bp08->left_x, bp08->left_x_interpolation_increment);
		INCR_64(bp08->right_x, bp08->right_x_interpolation_increment);
		//-- --
		screen_start_line_address += bp08->pitch;
	} while(-- bp08->height > 0);
#else
	__asm {
		FuncHead
		//EDI:color buffer start[no z-buffer]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		//
		ADD EDI,EAX
		//
		//

		StartLineLoop(C_006B9230,C_006B9247)
		//MOV EBP,ECX

		//
		//

		//
		MOV EAX,TRIANGLE_COLOR[ESP]
		//
		//-- pixel loop --
C_006B923E:
		//-- --
		//
		//
		//
		//-- --
		//
		MOV WORD PTR [EDI],AX	;put_pixel
		//
		ADD EDI,2	;color_buffer ++
		//
		//
		//
		//
		//
		//
		DEC ECX
		JG C_006B923E
C_006B9247:
		//
		//
		//
		//
		//
		EndLineLoop(C_006B9230)
		//
		FuncTail
	}
#endif
}

//NON_TEXTURED:depth test on D_00917B08[0/2]
void C_006B929B(struct t_SW_2DTriangle *bp08) {
#if 0	//non-asm version(by joe)
	/*bp08->screen_start_line_address*/unsigned char *screen_start_line_address = (unsigned char *)bp08->screen_start + bp08->y_start * 0x1000;
	/*bp08->z_line_start*/unsigned char *z_line_start = (unsigned char *)bp08->z_start + bp08->y_start * 0x1000;
	do {
		int diff_x = bp08->right_x.integer - bp08->left_x.integer;
		if(diff_x > 0) {
			//-- --
			bp08->pixel_total += diff_x;
			//-- --
			unsigned short *pCBuf = (unsigned short *)screen_start_line_address + bp08->left_x.integer;
			unsigned *pZBuf = (unsigned *)z_line_start + bp08->left_x.integer;
			/*bp08->z.integer*/int z_integer = bp08->left_edge_z.integer;
			unsigned color = bp08->color;
			//-- pixel loop --
			do {
				if((unsigned)z_integer <= *pZBuf) {
					*pZBuf = (unsigned)z_integer;
					//-- --
					*pCBuf = color & 0xffff;
				}
				//-- --
				pCBuf ++;
				pZBuf ++;

				z_integer += bp08->dz.integer;
				//-- --
			} while(-- diff_x > 0);
		}
		//-- --
		z_line_start += bp08->z_pitch;
		bp08->left_edge_z.integer += bp08->left_edge_z_interpolation_increment.integer;

		INCR_64(bp08->left_x, bp08->left_x_interpolation_increment);
		INCR_64(bp08->right_x, bp08->right_x_interpolation_increment);
		//-- --
		screen_start_line_address += bp08->pitch;
	} while(-- bp08->height > 0);
#else
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006B92D0,C_006B9303)
		MOV EBP,ECX

		MOV ESI,TRIANGLE_Z_LINE_START[ESP]
		LEA ESI,[EAX*4+ESI]

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		MOV EAX,TRIANGLE_COLOR[ESP]
		MOV EBX,TRIANGLE_DZ_DX_INTEGER[ESP]
		//-- pixel loop --
C_006B92EF:
		//-- Z test --
		CMP EDX,DWORD PTR [ESI]
		JA C_006B92F8
		MOV DWORD PTR [ESI],EDX	;put_z
		//-- --
		//
		MOV WORD PTR [EDI],AX	;put_pixel
C_006B92F8:
		ADD EDI,2	;color_buffer ++
		ADD ESI,4	;z_buffer ++
		//
		//
		//
		ADD EDX,EBX	;increment_triangle_z_inner
		//
		DEC EBP
		JG C_006B92EF
C_006B9303:
		INCREMENT_TRIANGLE_Z_bis
		//
		//
		//
		//
		EndLineLoop(C_006B92D0)
		//
		FuncTail
	}
#endif
}

//NON_TEXTURED:depth test on D_00917B30[0/2] D_00917B58[2]
void C_006B9377(struct t_SW_2DTriangle *bp08) {
#if 0	//non-asm version(by joe)
	/*bp08->screen_start_line_address*/unsigned char *screen_start_line_address = (unsigned char *)bp08->screen_start + bp08->y_start * 0x1000;
	/*bp08->z_line_start*/unsigned char *z_line_start = (unsigned char *)bp08->z_start + bp08->y_start * 0x1000;
	do {
		int diff_x = bp08->right_x.integer - bp08->left_x.integer;
		if(diff_x > 0) {
			//-- --
			bp08->pixel_total += diff_x;
			//-- --
			unsigned short *pCBuf = (unsigned short *)screen_start_line_address + bp08->left_x.integer;
			unsigned *pZBuf = (unsigned *)z_line_start + bp08->left_x.integer;
			/*bp08->z.integer*/int z_integer = bp08->left_edge_z.integer;
			//-- pixel loop --
			do {
				if((unsigned)z_integer <= *pZBuf) {
					//blend:do not store Z value?
					//-- 50%/50% blend --
					unsigned half_col_2 = ((unsigned *)bp08->half_color_table)[bp08->color];
					unsigned half_col_1 = ((unsigned *)bp08->half_color_table)[*pCBuf];
					unsigned color = half_col_1 + half_col_2;
					*pCBuf = color & 0xffff;
				}
				//-- --
				pCBuf ++;
				pZBuf ++;

				z_integer += bp08->dz.integer;
				//-- --
			} while(-- diff_x > 0);
		}
		//-- --
		z_line_start += bp08->z_pitch;
		bp08->left_edge_z.integer += bp08->left_edge_z_interpolation_increment.integer;

		INCR_64(bp08->left_x, bp08->left_x_interpolation_increment);
		INCR_64(bp08->right_x, bp08->right_x_interpolation_increment);
		//-- --
		screen_start_line_address += bp08->pitch;
	} while(-- bp08->height > 0);
#else
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006B93AC,C_006B93FB)
		MOV EBP,ECX

		MOV EBX,TRIANGLE_Z_LINE_START[ESP]
		LEA EBX,[EAX*4+EBX]

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		MOV ECX,TRIANGLE_Z_DECIMAL[ESP]	;unused?
		//-- pixel loop --
C_006B93C7:
		//-- Z test --
		CMP EDX,DWORD PTR [EBX]
		JA C_006B93E6
		//blend:do not store Z value?
		//-- 50%/50% blend --
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]	;src = *color_buffer
		MOV EAX,TRIANGLE_COLOR[ESP]
		MOV EDX,DWORD PTR [EDX*4+ECX]
#ifdef TRY_32BPP
		AND	EAX,0FFFFh
#endif
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EAX,EDX
		//
		//
		MOV WORD PTR [EDI],AX	;put_pixel
C_006B93E6:
		ADD EDI,2	;color_buffer ++
		ADD EBX,4	;z_buffer ++
		//
		//
		//
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006B93C7
C_006B93FB:
		INCREMENT_TRIANGLE_Z
		//
		//
		//
		//
		EndLineLoop(C_006B93AC)
		//
		FuncTail
	}
#endif
}

//NON_TEXTURED:depth test on D_00917B80[0/2]
void C_006B946F(struct t_SW_2DTriangle *bp08) {
#if 0	//non-asm version(by joe)
	/*bp08->screen_start_line_address*/unsigned char *screen_start_line_address = (unsigned char *)bp08->screen_start + bp08->y_start * 0x1000;
	/*bp08->z_line_start*/unsigned char *z_line_start = (unsigned char *)bp08->z_start + bp08->y_start * 0x1000;
	do {
		int diff_x = bp08->right_x.integer - bp08->left_x.integer;
		if(diff_x > 0) {
			//-- --
			bp08->pixel_total += diff_x;
			//-- --
			unsigned short *pCBuf = (unsigned short *)screen_start_line_address + bp08->left_x.integer;
			unsigned *pZBuf = (unsigned *)z_line_start + bp08->left_x.integer;
			/*bp08->z.integer*/int z_integer = bp08->left_edge_z.integer;
			//-- pixel loop --
			do {
				if((unsigned)z_integer <= *pZBuf) {
					//blend:do not store Z value?
					//-- 50%/50% blend + saturation --
					unsigned half_col_2 = ((unsigned *)bp08->half_color_table)[bp08->color];
					unsigned half_col_1 = ((unsigned *)bp08->half_color_table)[*pCBuf];
					unsigned color = ((unsigned *)bp08->saturation_table)[half_col_1 + half_col_2];
					*pCBuf = color & 0xffff;
				}
				//-- --
				pCBuf ++;
				pZBuf ++;

				z_integer += bp08->dz.integer;
				//-- --
			} while(-- diff_x > 0);
		}
		//-- --
		z_line_start += bp08->z_pitch;
		bp08->left_edge_z.integer += bp08->left_edge_z_interpolation_increment.integer;

		INCR_64(bp08->left_x, bp08->left_x_interpolation_increment);
		INCR_64(bp08->right_x, bp08->right_x_interpolation_increment);
		//-- --
		screen_start_line_address += bp08->pitch;
	} while(-- bp08->height > 0);
#else
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006B94A4,C_006B94FD)
		MOV EBP,ECX

		MOV EBX,TRIANGLE_Z_LINE_START[ESP]
		LEA EBX,[EAX*4+EBX]

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		MOV ECX,TRIANGLE_Z_DECIMAL[ESP]	;unused?
		//-- pixel loop --
C_006B94BF:
		//-- Z test --
		CMP EDX,DWORD PTR [EBX]
		JA C_006B94E8
		//blend:do not store Z value?
		//-- 50%/50% blend + saturation --
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]	;src = *color_buffer
		MOV EAX,TRIANGLE_COLOR[ESP]
		MOV EDX,DWORD PTR [EDX*4+ECX]
#ifdef TRY_32BPP
		AND	EAX,0FFFFh
#endif
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EDX,EAX
		MOV ECX,TRIANGLE_SATURATION_TABLE[ESP]
		MOV EAX,DWORD PTR [EDX*4+ECX]
		MOV WORD PTR [EDI],AX	;put_pixel
C_006B94E8:
		ADD EDI,2	;color_buffer ++
		ADD EBX,4	;z_buffer ++
		//
		//
		//
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006B94BF
C_006B94FD:
		INCREMENT_TRIANGLE_Z
		//
		//
		//
		//
		EndLineLoop(C_006B94A4)
		//
		FuncTail
	}
#endif
}

//NON_TEXTURED:depth test on D_00917B08[3]
void C_006B9571(struct t_SW_2DTriangle *bp08) {
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006B95A6,C_006B9606)
		MOV EBP,ECX

		MOV ESI,TRIANGLE_Z_LINE_START[ESP]
		LEA ESI,[EAX*4+ESI]

		MOV EAX,TRIANGLE_LEFT_R_INTEGER[ESP]
		MOV EBX,TRIANGLE_RED_TABLE[ESP]
		MOV ECX,TRIANGLE_LEFT_G_INTEGER[ESP]
		MOV EDX,TRIANGLE_GREEN_TABLE[ESP]
		MOV EAX,DWORD PTR [EAX*4+EBX]
		OR EAX,DWORD PTR [ECX*4+EDX]
		MOV ECX,TRIANGLE_LEFT_B_INTEGER[ESP]
		MOV EDX,TRIANGLE_BLUE_TABLE[ESP]
		OR EAX,DWORD PTR [ECX*4+EDX]

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//MOV ECX,TRIANGLE_Z_DECIMAL[ESP]
		//
		//-- pixel loop --
C_006B95F0:
		//-- Z test --
		CMP EDX,DWORD PTR [ESI]
		JA C_006B95F9
		MOV DWORD PTR [ESI],EDX	;put_z
		//-- --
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
		//
		//
		//
		//
		//
		//
		//
		MOV WORD PTR [EDI],AX	;put_pixel
C_006B95F9:
		ADD EDI,2	;color_buffer ++
		ADD ESI,4	;z_buffer ++
		//
		//
		//
		ADD EDX,TRIANGLE_DZ_DX_INTEGER[ESP]	;increment_triangle_z_inner
		//
		DEC EBP
		JG C_006B95F0
C_006B9606:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_R
		INCREMENT_TRIANGLE_LEFT_G
		INCREMENT_TRIANGLE_LEFT_B
		//
		EndLineLoop(C_006B95A6)
		//
		FuncTail
	}
}

//NON_TEXTURED:depth test on D_00917B08[1]
void C_006B96F8(struct t_SW_2DTriangle *bp08) {
#if 0	//non-asm version(by joe)
	/*bp08->screen_start_line_address*/unsigned char *screen_start_line_address = (unsigned char *)bp08->screen_start + bp08->y_start * 0x1000;
	/*bp08->z_line_start*/unsigned char *z_line_start = (unsigned char *)bp08->z_start + bp08->y_start * 0x1000;
	do {
		int diff_x = bp08->right_x.integer - bp08->left_x.integer;
		if(diff_x > 0) {
			//-- --
			bp08->pixel_total += diff_x;
			//-- --
			unsigned short *pCBuf = (unsigned short *)screen_start_line_address + bp08->left_x.integer;
			unsigned *pZBuf = (unsigned *)z_line_start + bp08->left_x.integer;
			/*bp08->z.integer*/int z_integer = bp08->left_edge_z.integer;

			/*bp08->r*/struct tFP_32 r = bp08->left_r;
			/*bp08->g*/struct tFP_32 g = bp08->left_g;
			/*bp08->b*/struct tFP_32 b = bp08->left_b;
			//-- pixel loop --
			do {
				if((unsigned)z_integer <= *pZBuf) {
					*pZBuf = (unsigned)z_integer;
					//-- --
					unsigned color  =
						bp08->red_table[r.integer] |
						bp08->green_table[g.integer] |
						bp08->blue_table[b.integer]
					;
					//
					//
					//
					*pCBuf = color & 0xffff;
				}
				//-- --
				pCBuf ++;
				pZBuf ++;

				INCR_64(r, bp08->dr_dx);
				INCR_64(g, bp08->dg_dx);
				INCR_64(b, bp08->db_dx);

				z_integer += bp08->dz.integer;
				//-- --
			} while(-- diff_x > 0);
		}
		//-- --
		z_line_start += bp08->z_pitch;
		bp08->left_edge_z.integer += bp08->left_edge_z_interpolation_increment.integer;

		INCR_64(bp08->left_r, bp08->left_r_interpolation_increment);
		INCR_64(bp08->left_g, bp08->left_g_interpolation_increment);
		INCR_64(bp08->left_b, bp08->left_b_interpolation_increment);

		INCR_64(bp08->left_x, bp08->left_x_interpolation_increment);
		INCR_64(bp08->right_x, bp08->right_x_interpolation_increment);
		//-- --
		screen_start_line_address += bp08->pitch;
	} while(-- bp08->height > 0);
#else
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006B972D,C_006B9812)
		MOV EBP,ECX

		MOV ESI,TRIANGLE_Z_LINE_START[ESP]
		LEA ESI,[EAX*4+ESI]

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//
		//
		//-- pixel loop --
C_006B9748:
		//-- Z test --
		CMP EDX,DWORD PTR [ESI]
		JA C_006B977B
		MOV DWORD PTR [ESI],EDX	;put_z
		//-- --
		MOV EAX,TRIANGLE_R_INTEGER[ESP]
		MOV EBX,TRIANGLE_G_INTEGER[ESP]
		MOV ECX,TRIANGLE_B_INTEGER[ESP]
		MOV EAX,DWORD PTR TRIANGLE_STACK_RED_TABLE[EAX*4+ESP]
		OR EAX,DWORD PTR TRIANGLE_STACK_GREEN_TABLE[EBX*4+ESP]
		OR EAX,DWORD PTR TRIANGLE_STACK_BLUE_TABLE[ECX*4+ESP]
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
		//
		MOV WORD PTR [EDI],AX	;put_pixel
C_006B977B:
		ADD EDI,2	;color_buffer ++
		ADD ESI,4	;z_buffer ++
		INCREMENT_TRIANGLE_R_inner
		INCREMENT_TRIANGLE_G_inner
		INCREMENT_TRIANGLE_B_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006B9748
C_006B9812:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_R_AND_TRIANGLE_R
		INCREMENT_TRIANGLE_LEFT_G_AND_TRIANGLE_G
		INCREMENT_TRIANGLE_LEFT_B_AND_TRIANGLE_B
		//
		EndLineLoop(C_006B972D)
		//
		FuncTail
	}
#endif
}

//NON_TEXTURED:depth test on D_00917B30[1] D_00917B58[1]
void C_006B992E(struct t_SW_2DTriangle *bp08) {
#if 0	//non-asm version(by joe)
	/*bp08->screen_start_line_address*/unsigned char *screen_start_line_address = (unsigned char *)bp08->screen_start + bp08->y_start * 0x1000;
	/*bp08->z_line_start*/unsigned char *z_line_start = (unsigned char *)bp08->z_start + bp08->y_start * 0x1000;
	do {
		int diff_x = bp08->right_x.integer - bp08->left_x.integer;
		if(diff_x > 0) {
			//-- --
			bp08->pixel_total += diff_x;
			//-- --
			unsigned short *pCBuf = (unsigned short *)screen_start_line_address + bp08->left_x.integer;
			unsigned *pZBuf = (unsigned *)z_line_start + bp08->left_x.integer;
			/*bp08->z.integer*/int z_integer = bp08->left_edge_z.integer;

			/*bp08->r*/struct tFP_32 r = bp08->left_r;
			/*bp08->g*/struct tFP_32 g = bp08->left_g;
			/*bp08->b*/struct tFP_32 b = bp08->left_b;
			//-- pixel loop --
			do {
				if((unsigned)z_integer <= *pZBuf) {
					//blend:do not store Z value?
					//-- 50%/50% blend --
					unsigned rgb_color  =
						bp08->red_table[r.integer] |
						bp08->green_table[g.integer] |
						bp08->blue_table[b.integer]
					;
					unsigned half_col_2 = ((unsigned *)bp08->half_color_table)[rgb_color];
					unsigned half_col_1 = ((unsigned *)bp08->half_color_table)[*pCBuf];
					unsigned color = half_col_1 + half_col_2;
					*pCBuf = color & 0xffff;
				}
				//-- --
				pCBuf ++;
				pZBuf ++;

				INCR_64(r, bp08->dr_dx);
				INCR_64(g, bp08->dg_dx);
				INCR_64(b, bp08->db_dx);

				z_integer += bp08->dz.integer;
				//-- --
			} while(-- diff_x > 0);
		}
		//-- --
		z_line_start += bp08->z_pitch;
		bp08->left_edge_z.integer += bp08->left_edge_z_interpolation_increment.integer;

		INCR_64(bp08->left_r, bp08->left_r_interpolation_increment);
		INCR_64(bp08->left_g, bp08->left_g_interpolation_increment);
		INCR_64(bp08->left_b, bp08->left_b_interpolation_increment);

		INCR_64(bp08->left_x, bp08->left_x_interpolation_increment);
		INCR_64(bp08->right_x, bp08->right_x_interpolation_increment);
		//-- --
		screen_start_line_address += bp08->pitch;
	} while(-- bp08->height > 0);
#else
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006B9963,C_006B9A5A)
		MOV EBP,ECX

		MOV ESI,TRIANGLE_Z_LINE_START[ESP]
		LEA ESI,[EAX*4+ESI]

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//
		//
		//-- pixel loop --
C_006B997E:
		//-- Z test --
		CMP EDX,DWORD PTR [ESI]
		JA C_006B99C3
		//blend:do not store Z value?
		//-- 50%/50% blend --
		MOV EAX,TRIANGLE_R_INTEGER[ESP]
		MOV EBX,TRIANGLE_G_INTEGER[ESP]
		MOV ECX,TRIANGLE_B_INTEGER[ESP]
		MOV EAX,DWORD PTR TRIANGLE_STACK_RED_TABLE[EAX*4+ESP]
		OR EAX,DWORD PTR TRIANGLE_STACK_GREEN_TABLE[EBX*4+ESP]
		OR EAX,DWORD PTR TRIANGLE_STACK_BLUE_TABLE[ECX*4+ESP]
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]	;src = *color_buffer
		MOV EDX,DWORD PTR [EDX*4+ECX]
#ifdef TRY_32BPP
		AND	EAX,0FFFFh
#endif
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EAX,EDX
		//
		//
		MOV WORD PTR [EDI],AX	;put_pixel
C_006B99C3:
		ADD EDI,2	;color_buffer ++
		ADD ESI,4	;z_buffer ++
		INCREMENT_TRIANGLE_R_inner
		INCREMENT_TRIANGLE_G_inner
		INCREMENT_TRIANGLE_B_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006B997E
C_006B9A5A:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_R_AND_TRIANGLE_R
		INCREMENT_TRIANGLE_LEFT_G_AND_TRIANGLE_G
		INCREMENT_TRIANGLE_LEFT_B_AND_TRIANGLE_B
		//
		EndLineLoop(C_006B9963)
		//
		FuncTail
	}
#endif
}

//NON_TEXTURED:depth test on D_00917B80[1]
void C_006B9B76(struct t_SW_2DTriangle *bp08) {
#if 0	//non-asm version(by joe)
	/*bp08->screen_start_line_address*/unsigned char *screen_start_line_address = (unsigned char *)bp08->screen_start + bp08->y_start * 0x1000;
	/*bp08->z_line_start*/unsigned char *z_line_start = (unsigned char *)bp08->z_start + bp08->y_start * 0x1000;
	do {
		int diff_x = bp08->right_x.integer - bp08->left_x.integer;
		if(diff_x > 0) {
			//-- --
			bp08->pixel_total += diff_x;
			//-- --
			unsigned short *pCBuf = (unsigned short *)screen_start_line_address + bp08->left_x.integer;
			unsigned *pZBuf = (unsigned *)z_line_start + bp08->left_x.integer;
			/*bp08->z.integer*/int z_integer = bp08->left_edge_z.integer;

			/*bp08->r*/struct tFP_32 r = bp08->left_r;
			/*bp08->g*/struct tFP_32 g = bp08->left_g;
			/*bp08->b*/struct tFP_32 b = bp08->left_b;
			//-- pixel loop --
			do {
				if((unsigned)z_integer <= *pZBuf) {
					//blend:do not store Z value?
					//-- 50%/50% blend + saturation --
					unsigned rgb_color  =
						bp08->red_table[r.integer] |
						bp08->green_table[g.integer] |
						bp08->blue_table[b.integer]
					;
					unsigned half_col_2 = ((unsigned *)bp08->half_color_table)[rgb_color];
					unsigned half_col_1 = ((unsigned *)bp08->half_color_table)[*pCBuf];
					unsigned color = ((unsigned *)bp08->saturation_table)[half_col_1 + half_col_2];
					*pCBuf = color & 0xffff;
				}
				//-- --
				pCBuf ++;
				pZBuf ++;

				INCR_64(r, bp08->dr_dx);
				INCR_64(g, bp08->dg_dx);
				INCR_64(b, bp08->db_dx);

				z_integer += bp08->dz.integer;
				//-- --
			} while(-- diff_x > 0);
		}
		//-- --
		z_line_start += bp08->z_pitch;
		bp08->left_edge_z.integer += bp08->left_edge_z_interpolation_increment.integer;

		INCR_64(bp08->left_r, bp08->left_r_interpolation_increment);
		INCR_64(bp08->left_g, bp08->left_g_interpolation_increment);
		INCR_64(bp08->left_b, bp08->left_b_interpolation_increment);

		INCR_64(bp08->left_x, bp08->left_x_interpolation_increment);
		INCR_64(bp08->right_x, bp08->right_x_interpolation_increment);
		//-- --
		screen_start_line_address += bp08->pitch;
	} while(-- bp08->height > 0);
#else
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006B9BAB,C_006B9CAC)
		MOV EBP,ECX

		MOV ESI,TRIANGLE_Z_LINE_START[ESP]
		LEA ESI,[EAX*4+ESI]

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//
		//
		//-- pixel loop --
C_006B9BC6:
		//-- Z test --
		CMP EDX,DWORD PTR [ESI]
		JA C_006B9C15
		//blend:do not store Z value?
		//-- 50%/50% blend + saturation --
		MOV EAX,TRIANGLE_R_INTEGER[ESP]
		MOV EBX,TRIANGLE_G_INTEGER[ESP]
		MOV ECX,TRIANGLE_B_INTEGER[ESP]
		MOV EAX,DWORD PTR TRIANGLE_STACK_RED_TABLE[EAX*4+ESP]
		OR EAX,DWORD PTR TRIANGLE_STACK_GREEN_TABLE[EBX*4+ESP]
		OR EAX,DWORD PTR TRIANGLE_STACK_BLUE_TABLE[ECX*4+ESP]
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]	;src = *color_buffer
		MOV EDX,DWORD PTR [EDX*4+ECX]
#ifdef TRY_32BPP
		AND	EAX,0FFFFh
#endif
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EDX,EAX
		MOV ECX,TRIANGLE_SATURATION_TABLE[ESP]
		MOV EAX,DWORD PTR [EDX*4+ECX]
		MOV WORD PTR [EDI],AX	;put_pixel
C_006B9C15:
		ADD EDI,2	;color_buffer ++
		ADD ESI,4	;z_buffer ++
		INCREMENT_TRIANGLE_R_inner
		INCREMENT_TRIANGLE_G_inner
		INCREMENT_TRIANGLE_B_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006B9BC6
C_006B9CAC:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_R_AND_TRIANGLE_R
		INCREMENT_TRIANGLE_LEFT_G_AND_TRIANGLE_G
		INCREMENT_TRIANGLE_LEFT_B_AND_TRIANGLE_B
		//
		EndLineLoop(C_006B9BAB)
		//
		FuncTail
	}
#endif
}

//TEXTURED:depth test off/color_key on/palette on D_00917A68[4] __00917A88[4]
void C_006B9DC8(struct t_SW_2DTriangle *bp08) {
	__asm {
		FuncHead
		//EDI:color buffer start[no z-buffer]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		//
		ADD EDI,EAX
		//
		//

		StartLineLoop(C_006B9DF3,C_006B9E8C)
		MOV EBP,ECX

		//
		//

		//
		//
		//
		//-- pixel loop --
C_006B9E03:
		LOAD_ECX_TEX_ELEMENT_INDEX
		CMP ECX,0
		JE C_006B9E46

		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		MOV EAX,DWORD PTR [ECX*4+EAX]
		MOV WORD PTR [EDI],AX	;put_pixel
C_006B9E46:
		ADD EDI,2	;color_buffer ++
		//
		//
		INCREMENT_TRIANGLE_U_inner
		INCREMENT_TRIANGLE_V_inner
		//INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006B9E03
C_006B9E8C:
		//INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_U
		INCREMENT_TRIANGLE_LEFT_V
		//
		//
		EndLineLoop(C_006B9DF3)
		//
		FuncTail
	}
}

//TEXTURED:depth test on/color_key on/palette on D_00917A68[0] __00917A88[0]
void C_006B9F4B(struct t_SW_2DTriangle *bp08) {
#if 0	//non-asm version(by joe)
	/*bp08->screen_start_line_address*/unsigned char *screen_start_line_address = (unsigned char *)bp08->screen_start + bp08->y_start * 0x1000;
	/*bp08->z_line_start*/unsigned char *z_line_start = (unsigned char *)bp08->z_start + bp08->y_start * 0x1000;
	do {
		int diff_x = bp08->right_x.integer - bp08->left_x.integer;
		if(diff_x > 0) {
			//-- --
			bp08->pixel_total += diff_x;
			//-- --
			unsigned short *pCBuf = (unsigned short *)screen_start_line_address + bp08->left_x.integer;
			unsigned *pZBuf = (unsigned *)z_line_start + bp08->left_x.integer;
			/*bp08->z.integer*/int z_integer = bp08->left_edge_z.integer;

			/*bp08->u*/struct tFP_32 u = bp08->left_u;
			/*bp08->v*/struct tFP_32 v = bp08->left_v;
			//-- pixel loop --
			do {
				unsigned char index = *(
					(unsigned char *)bp08->texture_address +
					((v.integer & bp08->texture_height_mask) << bp08->texture_bit_width) +
					(u.integer & bp08->texture_width_mask)
				);
				if(index) {//color key
					if((unsigned)z_integer <= *pZBuf) {
						*pZBuf = (unsigned)z_integer;
						//-- --
						*pCBuf = *((unsigned *)bp08->palette_address + index) & 0xffff;
					}
				}
				//-- --
				pCBuf ++;
				pZBuf ++;

				INCR_64(u, bp08->du_dx);
				INCR_64(v, bp08->dv_dx);

				z_integer += bp08->dz.integer;
				//-- --
			} while(-- diff_x > 0);
		}
		//-- --
		z_line_start += bp08->z_pitch;
		bp08->left_edge_z.integer += bp08->left_edge_z_interpolation_increment.integer;

		INCR_64(bp08->left_u, bp08->left_u_interpolation_increment);
		INCR_64(bp08->left_v, bp08->left_v_interpolation_increment);

		INCR_64(bp08->left_x, bp08->left_x_interpolation_increment);
		INCR_64(bp08->right_x, bp08->right_x_interpolation_increment);
		//-- --
		screen_start_line_address += bp08->pitch;
	} while(-- bp08->height > 0);
#else
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006B9F80,C_006BA039)
		MOV EBP,ECX

		MOV EBX,TRIANGLE_Z_LINE_START[ESP]
		LEA EBX,[EAX*4+EBX]
		//-- pixel loop --
C_006B9F97:
		LOAD_ECX_TEX_ELEMENT_INDEX
		CMP ECX,0
		JE C_006B9FE4

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//-- Z test --
		CMP EDX,DWORD PTR [EBX]
		JA C_006B9FE4
		MOV DWORD PTR [EBX],EDX	;put_z
		//-- --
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
		//
		//
		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		MOV EAX,DWORD PTR [ECX*4+EAX]
		MOV WORD PTR [EDI],AX	;put_pixel
C_006B9FE4:
		ADD EDI,2	;color_buffer ++
		ADD EBX,4	;z_buffer ++
		//
		INCREMENT_TRIANGLE_U_inner
		INCREMENT_TRIANGLE_V_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006B9F97
C_006BA039:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_U
		INCREMENT_TRIANGLE_LEFT_V
		//
		//
		EndLineLoop(C_006B9F80)
		//
		FuncTail
	}
#endif
}

//TEXTURED:depth test on/color_key off/palette on D_00917A68[1]
void C_006BA114(struct t_SW_2DTriangle *bp08) {
#if 0	//non-asm version(by joe)
	/*bp08->screen_start_line_address*/unsigned char *screen_start_line_address = (unsigned char *)bp08->screen_start + bp08->y_start * 0x1000;
	/*bp08->z_line_start*/unsigned char *z_line_start = (unsigned char *)bp08->z_start + bp08->y_start * 0x1000;
	do {
		int diff_x = bp08->right_x.integer - bp08->left_x.integer;
		if(diff_x > 0) {
			//-- --
			bp08->pixel_total += diff_x;
			//-- --
			unsigned short *pCBuf = (unsigned short *)screen_start_line_address + bp08->left_x.integer;
			unsigned *pZBuf = (unsigned *)z_line_start + bp08->left_x.integer;
			/*bp08->z.integer*/int z_integer = bp08->left_edge_z.integer;

			/*bp08->u*/struct tFP_32 u = bp08->left_u;
			/*bp08->v*/struct tFP_32 v = bp08->left_v;
			//-- pixel loop --
			do {
				if((unsigned)z_integer <= *pZBuf) {
					*pZBuf = (unsigned)z_integer;
					//-- --
					unsigned char index = *(
						(unsigned char *)bp08->texture_address +
						((v.integer & bp08->texture_height_mask) << bp08->texture_bit_width) +
						(u.integer & bp08->texture_width_mask)
					);

					*pCBuf = *((unsigned *)bp08->palette_address + index) & 0xffff;
				}
				//-- --
				pCBuf ++;
				pZBuf ++;

				INCR_64(u, bp08->du_dx);
				INCR_64(v, bp08->dv_dx);

				z_integer += bp08->dz.integer;
				//-- --
			} while(-- diff_x > 0);
		}
		//-- --
		z_line_start += bp08->z_pitch;
		bp08->left_edge_z.integer += bp08->left_edge_z_interpolation_increment.integer;

		INCR_64(bp08->left_u, bp08->left_u_interpolation_increment);
		INCR_64(bp08->left_v, bp08->left_v_interpolation_increment);

		INCR_64(bp08->left_x, bp08->left_x_interpolation_increment);
		INCR_64(bp08->right_x, bp08->right_x_interpolation_increment);
		//-- --
		screen_start_line_address += bp08->pitch;
	} while(-- bp08->height > 0);
#else
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006BA149,C_006BA1FD)
		MOV EBP,ECX

		MOV ESI,TRIANGLE_Z_LINE_START[ESP]
		LEA ESI,[EAX*4+ESI]

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//
		//
		//-- pixel loop --
C_006BA164:
		//-- Z test --
		CMP EDX,DWORD PTR [ESI]
		JA C_006BA1A8
		MOV DWORD PTR [ESI],EDX	;put_z
		//-- --
		//
		LOAD_ECX_TEX_ELEMENT_INDEX
		//
		//

		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		MOV EAX,DWORD PTR [ECX*4+EAX]
		MOV WORD PTR [EDI],AX	;put_pixel
C_006BA1A8:
		ADD EDI,2	;color_buffer ++
		ADD ESI,4	;z_buffer ++
		//
		INCREMENT_TRIANGLE_U_inner
		INCREMENT_TRIANGLE_V_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006BA164
C_006BA1FD:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_U
		INCREMENT_TRIANGLE_LEFT_V
		//
		//
		EndLineLoop(C_006BA149)
		//
		FuncTail
	}
#endif
}

//TEXTURED:depth test off/color_key off/palette on D_00917A68[5] __00917A88[5]
void C_006BA2D8(struct t_SW_2DTriangle *bp08) {
	__asm {
		FuncHead
		//EDI:color buffer start[no z-buffer]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		//
		ADD EDI,EAX
		//
		//

		StartLineLoop(C_006BA303,C_006BA393)
		MOV EBP,ECX

		//
		//

		//
		//
		//
		//-- pixel loop --
C_006BA313:
		LOAD_ECX_TEX_ELEMENT_INDEX
		//
		//

		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		MOV EAX,DWORD PTR [ECX*4+EAX]
		MOV WORD PTR [EDI],AX	;put_pixel

		ADD EDI,2	;color_buffer ++
		//
		//
		INCREMENT_TRIANGLE_U_inner
		INCREMENT_TRIANGLE_V_inner
		//INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006BA313
C_006BA393:
		//INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_U
		INCREMENT_TRIANGLE_LEFT_V
		//
		//
		EndLineLoop(C_006BA303)
		//
		FuncTail
	}
}

//TEXTURED:depth test on/color_key off/palette on __00917A88[1]
//[unused/bugged?]
//(uses unimplemented "dx_table_address_start")
void C_006BA452(struct t_SW_2DTriangle *bp08) {
#if 0	//non-asm version(by joe)
	/*bp08->screen_start_line_address*/unsigned char *screen_start_line_address = (unsigned char *)bp08->screen_start + bp08->y_start * 0x1000;
	/*bp08->z_line_start*/unsigned char *z_line_start = (unsigned char *)bp08->z_start + bp08->y_start * 0x1000;
	do {
		int diff_x = bp08->right_x.integer - bp08->left_x.integer;
		if(diff_x > 0) {
			//-- --
			bp08->pixel_total += diff_x;
			//-- --
			unsigned short *pCBuf = (unsigned short *)screen_start_line_address + bp08->left_x.integer;
			unsigned *pZBuf = (unsigned *)z_line_start + bp08->left_x.integer;

			/*bp08->line_texture_address*/unsigned char *line_texture_address =
				(unsigned char *)bp08->texture_address +
				((bp08->left_v.integer & bp08->texture_width_mask) << bp08->texture_bit_width) +
				(bp08->left_u.integer & bp08->texture_width_mask)
			;
			/*bp08->dx_table_address*/unsigned *dx_table_address = (unsigned *)bp08->dx_table_address_start;

			/*bp08->z.integer*/int z_integer = bp08->left_edge_z.integer;
			//-- pixel loop --
			do {
				unsigned char *eax = line_texture_address + *(dx_table_address ++);

				if((unsigned)z_integer <= *pZBuf) {
					*pZBuf = (unsigned)z_integer;
					//-- --
					*pCBuf = *((unsigned *)bp08->palette_address + *eax) & 0xffff;
				}
				//-- --
				pCBuf ++;
				pZBuf ++;

				z_integer += bp08->dz.integer;
				//-- --
			} while(-- diff_x > 0);
		}
		//-- --
		z_line_start += bp08->z_pitch;
		bp08->left_edge_z.integer += bp08->left_edge_z_interpolation_increment.integer;

		INCR_64(bp08->left_u, bp08->left_u_interpolation_increment);
		INCR_64(bp08->left_v, bp08->left_v_interpolation_increment);

		INCR_64(bp08->left_x, bp08->left_x_interpolation_increment);
		INCR_64(bp08->right_x, bp08->right_x_interpolation_increment);
		//-- --
		screen_start_line_address += bp08->pitch;
	} while(-- bp08->height > 0);
#else
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006BA487,C_006BA52F)
		MOV EBP,ECX

		MOV EBX,TRIANGLE_Z_LINE_START[ESP]
		LEA EBX,[EAX*4+EBX]

		MOV ECX,TRIANGLE_LEFT_U_INTEGER[ESP]
		MOV EDX,TRIANGLE_LEFT_V_INTEGER[ESP]
		MOV EAX,TRIANGLE_TEXTURE_ADDRESS[ESP]
		AND ECX,TRIANGLE_TEXTURE_WIDTH_MASK[ESP]
		AND EDX,TRIANGLE_TEXTURE_HEIGHT_MASK[ESP]
		LEA EAX,[EAX+ECX]
		MOV CL,BYTE PTR TRIANGLE_TEXTURE_BIT_WIDTH[ESP]
		SHL EDX,CL
		MOV ECX,TRIANGLE_DX_TABLE_ADDRESS_START[ESP]
		LEA EAX,[EAX+EDX]
		MOV TRIANGLE_DX_TABLE_ADDRESS[ESP],ECX
		MOV TRIANGLE_LINE_TEXTURE_ADDRESS[ESP],EAX

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//-- pixel loop --
C_006BA4E9:
		MOV EAX,TRIANGLE_LINE_TEXTURE_ADDRESS[ESP]
		MOV ECX,TRIANGLE_DX_TABLE_ADDRESS[ESP]
		ADD EAX,DWORD PTR [ECX]
		ADD ECX,4
		MOV TRIANGLE_DX_TABLE_ADDRESS[ESP],ECX

		//-- Z test --
		CMP EDX,DWORD PTR [EBX]
		JA C_006BA51A
		MOV DWORD PTR [EBX],EDX	;put_z
		//-- --
		XOR ECX,ECX
		MOV CL,BYTE PTR [EAX]
		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		MOV EAX,DWORD PTR [ECX*4+EAX]
		MOV WORD PTR [EDI],AX	;put_pixel
C_006BA51A:
		ADD EDI,2	;color_buffer ++
		ADD EBX,4	;z_buffer ++
		//
		//INCREMENT_TRIANGLE_U_inner
		//INCREMENT_TRIANGLE_V_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006BA4E9
C_006BA52F:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_U
		INCREMENT_TRIANGLE_LEFT_V
		//
		//
		EndLineLoop(C_006BA487)
		//
		FuncTail
	}
#endif
}

//TEXTURED:depth test on/color_key on/palette on D_00917AE8[0]
void C_006BA60A(struct t_SW_2DTriangle *bp08) {
#if 0	//non-asm version(by joe)
	/*bp08->screen_start_line_address*/unsigned char *screen_start_line_address = (unsigned char *)bp08->screen_start + bp08->y_start * 0x1000;
	/*bp08->z_line_start*/unsigned char *z_line_start = (unsigned char *)bp08->z_start + bp08->y_start * 0x1000;
	do {
		int diff_x = bp08->right_x.integer - bp08->left_x.integer;
		if(diff_x > 0) {
			//-- --
			bp08->pixel_total += diff_x;
			//-- --
			unsigned short *pCBuf = (unsigned short *)screen_start_line_address + bp08->left_x.integer;
			unsigned *pZBuf = (unsigned *)z_line_start + bp08->left_x.integer;
			/*bp08->z.integer*/int z_integer = bp08->left_edge_z.integer;

			/*bp08->u*/struct tFP_32 u = bp08->left_u;
			/*bp08->v*/struct tFP_32 v = bp08->left_v;
			//-- pixel loop --
			do {
				unsigned char index = *(
					(unsigned char *)bp08->texture_address +
					((v.integer & bp08->texture_height_mask) << bp08->texture_bit_width) +
					(u.integer & bp08->texture_width_mask)
				);
				if(index) {//color key
					if((unsigned)z_integer <= *pZBuf) {
						//blend:do not store Z value?
						//-- 50%/50% blend + saturation --
						unsigned half_col_2 = ((unsigned *)bp08->half_color_table)[*((unsigned *)bp08->palette_address + index)];
						unsigned half_col_1 = ((unsigned *)bp08->half_color_table)[*pCBuf];
						unsigned color = ((unsigned *)bp08->saturation_table)[half_col_1 + half_col_2];
						*pCBuf = color & 0xffff;
					}
				}
				//-- --
				pCBuf ++;
				pZBuf ++;

				INCR_64(u, bp08->du_dx);
				INCR_64(v, bp08->dv_dx);

				z_integer += bp08->dz.integer;
				//-- --
			} while(-- diff_x > 0);
		}
		//-- --
		z_line_start += bp08->z_pitch;
		bp08->left_edge_z.integer += bp08->left_edge_z_interpolation_increment.integer;

		INCR_64(bp08->left_u, bp08->left_u_interpolation_increment);
		INCR_64(bp08->left_v, bp08->left_v_interpolation_increment);

		INCR_64(bp08->left_x, bp08->left_x_interpolation_increment);
		INCR_64(bp08->right_x, bp08->right_x_interpolation_increment);
		//-- --
		screen_start_line_address += bp08->pitch;
	} while(-- bp08->height > 0);
#else
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006BA63F,C_006BA714)
		MOV EBP,ECX

		MOV EBX,TRIANGLE_Z_LINE_START[ESP]
		LEA EBX,[EAX*4+EBX]
		//-- pixel loop --
C_006BA656:
		LOAD_ECX_TEX_ELEMENT_INDEX
		CMP ECX,0
		JE C_006BA6BF

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//-- Z test --
		CMP EDX,DWORD PTR [EBX]
		JA C_006BA6BF
		//blend:do not store Z value?
		//-- 50%/50% blend + saturation --
		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		MOV EAX,DWORD PTR [ECX*4+EAX]
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]	;src = *color_buffer
		MOV EDX,DWORD PTR [EDX*4+ECX]
#ifdef TRY_32BPP
		AND	EAX,0FFFFh
#endif
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EDX,EAX
		MOV ECX,TRIANGLE_SATURATION_TABLE[ESP]
		MOV EAX,DWORD PTR [EDX*4+ECX]
		MOV WORD PTR [EDI],AX	;put_pixel
C_006BA6BF:
		ADD EDI,2	;color_buffer ++
		ADD EBX,4	;z_buffer ++
		//
		INCREMENT_TRIANGLE_U_inner
		INCREMENT_TRIANGLE_V_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006BA656
C_006BA714:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_U
		INCREMENT_TRIANGLE_LEFT_V
		//
		//
		EndLineLoop(C_006BA63F)
		//
		FuncTail
	}
#endif
}

//TEXTURED:depth test on/color_key off/palette on D_00917AE8[1]
void C_006BA7EF(struct t_SW_2DTriangle *bp08) {
#if 0	//non-asm version(by joe)
	/*bp08->screen_start_line_address*/unsigned char *screen_start_line_address = (unsigned char *)bp08->screen_start + bp08->y_start * 0x1000;
	/*bp08->z_line_start*/unsigned char *z_line_start = (unsigned char *)bp08->z_start + bp08->y_start * 0x1000;
	do {
		int diff_x = bp08->right_x.integer - bp08->left_x.integer;
		if(diff_x > 0) {
			//-- --
			bp08->pixel_total += diff_x;
			//-- --
			unsigned short *pCBuf = (unsigned short *)screen_start_line_address + bp08->left_x.integer;
			unsigned *pZBuf = (unsigned *)z_line_start + bp08->left_x.integer;
			/*bp08->z.integer*/int z_integer = bp08->left_edge_z.integer;

			/*bp08->u*/struct tFP_32 u = bp08->left_u;
			/*bp08->v*/struct tFP_32 v = bp08->left_v;
			//-- pixel loop --
			do {
				unsigned char index = *(
					(unsigned char *)bp08->texture_address +
					((v.integer & bp08->texture_height_mask) << bp08->texture_bit_width) +
					(u.integer & bp08->texture_width_mask)
				);
				//color key off
					if((unsigned)z_integer <= *pZBuf) {
						//blend:do not store Z value?
						//-- 50%/50% blend + saturation --
						unsigned half_col_2 = ((unsigned *)bp08->half_color_table)[*((unsigned *)bp08->palette_address + index)];
						unsigned half_col_1 = ((unsigned *)bp08->half_color_table)[*pCBuf];
						unsigned color = ((unsigned *)bp08->saturation_table)[half_col_1 + half_col_2];
						*pCBuf = color & 0xffff;
					}
				//
				//-- --
				pCBuf ++;
				pZBuf ++;

				INCR_64(u, bp08->du_dx);
				INCR_64(v, bp08->dv_dx);

				z_integer += bp08->dz.integer;
				//-- --
			} while(-- diff_x > 0);
		}
		//-- --
		z_line_start += bp08->z_pitch;
		bp08->left_edge_z.integer += bp08->left_edge_z_interpolation_increment.integer;

		INCR_64(bp08->left_u, bp08->left_u_interpolation_increment);
		INCR_64(bp08->left_v, bp08->left_v_interpolation_increment);

		INCR_64(bp08->left_x, bp08->left_x_interpolation_increment);
		INCR_64(bp08->right_x, bp08->right_x_interpolation_increment);
		//-- --
		screen_start_line_address += bp08->pitch;
	} while(-- bp08->height > 0);
#else
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006BA824,C_006BA8F4)
		MOV EBP,ECX

		MOV EBX,TRIANGLE_Z_LINE_START[ESP]
		LEA EBX,[EAX*4+EBX]
		//-- pixel loop --
C_006BA83B:
		LOAD_ECX_TEX_ELEMENT_INDEX
		//
		//

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//-- Z test --
		CMP EDX,DWORD PTR [EBX]
		JA C_006BA89F
		//blend:do not store Z value?
		//-- 50%/50% blend + saturation --
		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		MOV EAX,DWORD PTR [ECX*4+EAX]
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]	;src = *color_buffer
		MOV EDX,DWORD PTR [EDX*4+ECX]
#ifdef TRY_32BPP
		AND	EAX,0FFFFh
#endif
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EDX,EAX
		MOV ECX,TRIANGLE_SATURATION_TABLE[ESP]
		MOV EAX,DWORD PTR [EDX*4+ECX]
		MOV WORD PTR [EDI],AX	;put_pixel
C_006BA89F:
		ADD EDI,2	;color_buffer ++
		ADD EBX,4	;z_buffer ++
		//
		INCREMENT_TRIANGLE_U_inner
		INCREMENT_TRIANGLE_V_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006BA83B
C_006BA8F4:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_U
		INCREMENT_TRIANGLE_LEFT_V
		//
		//
		EndLineLoop(C_006BA824)
		//
		FuncTail
	}
#endif
}

//TEXTURED:depth test on/color_key on/palette off D_00917A68[2]
void C_006BA9CF(struct t_SW_2DTriangle *bp08) {
#if 0	//non-asm version(by joe)
	/*bp08->screen_start_line_address*/unsigned char *screen_start_line_address = (unsigned char *)bp08->screen_start + bp08->y_start * 0x1000;
	/*bp08->z_line_start*/unsigned char *z_line_start = (unsigned char *)bp08->z_start + bp08->y_start * 0x1000;
	do {
		int diff_x = bp08->right_x.integer - bp08->left_x.integer;
		if(diff_x > 0) {
			//-- --
			bp08->pixel_total += diff_x;
			//-- --
			unsigned short *pCBuf = (unsigned short *)screen_start_line_address + bp08->left_x.integer;
			unsigned *pZBuf = (unsigned *)z_line_start + bp08->left_x.integer;
			/*bp08->z.integer*/int z_integer = bp08->left_edge_z.integer;

			/*bp08->u*/struct tFP_32 u = bp08->left_u;
			/*bp08->v*/struct tFP_32 v = bp08->left_v;
			//-- pixel loop --
			do {
				unsigned short color = *(
					(unsigned short *)bp08->texture_address +
					((v.integer & bp08->texture_height_mask) << bp08->texture_bit_width) +
					(u.integer & bp08->texture_width_mask)
				);
				if(color) {//color key
					if((unsigned)z_integer <= *pZBuf) {
						*pZBuf = (unsigned)z_integer;
						//-- --
						*pCBuf = color & 0xffff;
					}
				}
				//-- --
				pCBuf ++;
				pZBuf ++;

				INCR_64(u, bp08->du_dx);
				INCR_64(v, bp08->dv_dx);

				z_integer += bp08->dz.integer;
				//-- --
			} while(-- diff_x > 0);
		}
		//-- --
		z_line_start += bp08->z_pitch;
		bp08->left_edge_z.integer += bp08->left_edge_z_interpolation_increment.integer;

		INCR_64(bp08->left_u, bp08->left_u_interpolation_increment);
		INCR_64(bp08->left_v, bp08->left_v_interpolation_increment);

		INCR_64(bp08->left_x, bp08->left_x_interpolation_increment);
		INCR_64(bp08->right_x, bp08->right_x_interpolation_increment);
		//-- --
		screen_start_line_address += bp08->pitch;
	} while(-- bp08->height > 0);
#else
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006BAA04,C_006BAAB8)
		MOV EBP,ECX

		MOV EBX,TRIANGLE_Z_LINE_START[ESP]
		LEA EBX,[EAX*4+EBX]
		//-- pixel loop --
C_006BAA1B:
		LOAD_ECX_TEX_ELEMENT_COLOR
		CMP ECX,TRIANGLE_RGBA_COLOR[ESP]
		JE C_006BAA63

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//-- Z test --
		CMP EDX,DWORD PTR [EBX]
		JA C_006BAA63
		MOV DWORD PTR [EBX],EDX	;put_z
		//-- --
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
		//
		//
		//
		//
		MOV WORD PTR [EDI],CX	;put_pixel
C_006BAA63:
		ADD EDI,2	;color_buffer ++
		ADD EBX,4	;z_buffer ++
		//
		INCREMENT_TRIANGLE_U_inner
		INCREMENT_TRIANGLE_V_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006BAA1B
C_006BAAB8:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_U
		INCREMENT_TRIANGLE_LEFT_V
		//
		//
		EndLineLoop(C_006BAA04)
		//
		FuncTail
	}
#endif
}

//TEXTURED:depth test on/color_key off/palette off D_00917A68[3]
void C_006BAB93(struct t_SW_2DTriangle *bp08) {
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006BABC8,C_006BAC73)
		MOV EBP,ECX

		MOV EBX,TRIANGLE_Z_LINE_START[ESP]
		LEA EBX,[EAX*4+EBX]

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//-- pixel loop --
C_006BABE3:
		//-- Z test --
		CMP EDX,DWORD PTR [EBX]
		JA C_006BAC1E
		MOV DWORD PTR [EBX],EDX	;put_z
		//-- --
		//
		//
		//
		//
		LOAD_ECX_TEX_ELEMENT_COLOR
		MOV WORD PTR [EDI],CX	;put_pixel
C_006BAC1E:
		ADD EDI,2	;color_buffer ++
		ADD EBX,4	;z_buffer ++
		//
		INCREMENT_TRIANGLE_U_inner
		INCREMENT_TRIANGLE_V_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006BABE3
C_006BAC73:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_U
		INCREMENT_TRIANGLE_LEFT_V
		//
		//
		EndLineLoop(C_006BABC8)
		//
		FuncTail
	}
}

//TEXTURED:depth test on/color_key on/palette on D_00917AA8[0]
void C_006BAD4E(struct t_SW_2DTriangle *bp08) {
#if 0	//non-asm version(by joe)
	/*bp08->screen_start_line_address*/unsigned char *screen_start_line_address = (unsigned char *)bp08->screen_start + bp08->y_start * 0x1000;
	/*bp08->z_line_start*/unsigned char *z_line_start = (unsigned char *)bp08->z_start + bp08->y_start * 0x1000;
	do {
		int diff_x = bp08->right_x.integer - bp08->left_x.integer;
		if(diff_x > 0) {
			//-- --
			bp08->pixel_total += diff_x;
			//-- --
			unsigned short *pCBuf = (unsigned short *)screen_start_line_address + bp08->left_x.integer;
			unsigned *pZBuf = (unsigned *)z_line_start + bp08->left_x.integer;
			/*bp08->z.integer*/int z_integer = bp08->left_edge_z.integer;

			/*bp08->u*/struct tFP_32 u = bp08->left_u;
			/*bp08->v*/struct tFP_32 v = bp08->left_v;
			//-- pixel loop --
			do {
				unsigned index = *(
					(unsigned char *)bp08->texture_address +
					((v.integer & bp08->texture_height_mask) << bp08->texture_bit_width) +
					(u.integer & bp08->texture_width_mask)
				);
				if(index) {//color key
					if((unsigned)z_integer <= *pZBuf) {
						//blend:do not store Z value?
						//-- 50%/50% blend --
						unsigned half_col_2 = ((unsigned *)bp08->half_color_table)[*((unsigned *)bp08->palette_address + index)];
						unsigned half_col_1 = ((unsigned *)bp08->half_color_table)[*pCBuf];
						unsigned color = half_col_1 + half_col_2;
						*pCBuf = color & 0xffff;
					}
				}
				//-- --
				pCBuf ++;
				pZBuf ++;

				INCR_64(u, bp08->du_dx);
				INCR_64(v, bp08->dv_dx);

				z_integer += bp08->dz.integer;
				//-- --
			} while(-- diff_x > 0);
		}
		//-- --
		z_line_start += bp08->z_pitch;
		bp08->left_edge_z.integer += bp08->left_edge_z_interpolation_increment.integer;

		INCR_64(bp08->left_u, bp08->left_u_interpolation_increment);
		INCR_64(bp08->left_v, bp08->left_v_interpolation_increment);

		INCR_64(bp08->left_x, bp08->left_x_interpolation_increment);
		INCR_64(bp08->right_x, bp08->right_x_interpolation_increment);
		//-- --
		screen_start_line_address += bp08->pitch;
	} while(-- bp08->height > 0);
#else
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006BAD83,C_006BAE4E)
		MOV EBP,ECX

		MOV EBX,TRIANGLE_Z_LINE_START[ESP]
		LEA EBX,[EAX*4+EBX]
		//-- pixel loop --
C_006BAD9A:
		LOAD_ECX_TEX_ELEMENT_INDEX
		CMP ECX,0
		JE C_006BADF9

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//-- Z test --
		CMP EDX,DWORD PTR [EBX]
		JA C_006BADF9
		//blend:do not store Z value?
		//-- 50%/50% blend --
		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		MOV EAX,DWORD PTR [ECX*4+EAX]
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]	;src = *color_buffer
		MOV EDX,DWORD PTR [EDX*4+ECX]
#ifdef TRY_32BPP
		AND	EAX,0FFFFh
#endif
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EDX,EAX
		//
		//
		MOV WORD PTR [EDI],DX	;put_pixel
C_006BADF9:
		ADD EDI,2	;color_buffer ++
		ADD EBX,4	;z_buffer ++
		//
		INCREMENT_TRIANGLE_U_inner
		INCREMENT_TRIANGLE_V_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006BAD9A
C_006BAE4E:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_U
		INCREMENT_TRIANGLE_LEFT_V
		//
		//
		EndLineLoop(C_006BAD83)
		//
		FuncTail
	}
#endif
}

//TEXTURED:depth test on/color_key off/palette on D_00917AA8[1]
void C_006BAF29(struct t_SW_2DTriangle *bp08) {
#if 0	//non-asm version(by joe)
	/*bp08->screen_start_line_address*/unsigned char *screen_start_line_address = (unsigned char *)bp08->screen_start + bp08->y_start * 0x1000;
	/*bp08->z_line_start*/unsigned char *z_line_start = (unsigned char *)bp08->z_start + bp08->y_start * 0x1000;
	do {
		int diff_x = bp08->right_x.integer - bp08->left_x.integer;
		if(diff_x > 0) {
			//-- --
			bp08->pixel_total += diff_x;
			//-- --
			unsigned short *pCBuf = (unsigned short *)screen_start_line_address + bp08->left_x.integer;
			unsigned *pZBuf = (unsigned *)z_line_start + bp08->left_x.integer;
			/*bp08->z.integer*/int z_integer = bp08->left_edge_z.integer;

			/*bp08->u*/struct tFP_32 u = bp08->left_u;
			/*bp08->v*/struct tFP_32 v = bp08->left_v;
			//-- pixel loop --
			do {
				unsigned index = *(
					(unsigned char *)bp08->texture_address +
					((v.integer & bp08->texture_height_mask) << bp08->texture_bit_width) +
					(u.integer & bp08->texture_width_mask)
				);
				//color key off
					if((unsigned)z_integer <= *pZBuf) {
						//blend:do not store Z value?
						//-- 50%/50% blend --
						unsigned half_col_2 = ((unsigned *)bp08->half_color_table)[*((unsigned *)bp08->palette_address + index)];
						unsigned half_col_1 = ((unsigned *)bp08->half_color_table)[*pCBuf];
						unsigned color = half_col_1 + half_col_2;
						*pCBuf = color & 0xffff;
					}
				//
				//-- --
				pCBuf ++;
				pZBuf ++;

				INCR_64(u, bp08->du_dx);
				INCR_64(v, bp08->dv_dx);

				z_integer += bp08->dz.integer;
				//-- --
			} while(-- diff_x > 0);
		}
		//-- --
		z_line_start += bp08->z_pitch;
		bp08->left_edge_z.integer += bp08->left_edge_z_interpolation_increment.integer;

		INCR_64(bp08->left_u, bp08->left_u_interpolation_increment);
		INCR_64(bp08->left_v, bp08->left_v_interpolation_increment);

		INCR_64(bp08->left_x, bp08->left_x_interpolation_increment);
		INCR_64(bp08->right_x, bp08->right_x_interpolation_increment);
		//-- --
		screen_start_line_address += bp08->pitch;
	} while(-- bp08->height > 0);
#else
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006BAF5E,C_006BB024)
		MOV EBP,ECX

		MOV EBX,TRIANGLE_Z_LINE_START[ESP]
		LEA EBX,[EAX*4+EBX]
		//-- pixel loop --
C_006BAF75:
		LOAD_ECX_TEX_ELEMENT_INDEX
		//
		//

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//-- Z test --
		CMP EDX,DWORD PTR [EBX]
		JA C_006BAFCF
		//blend:do not store Z value?
		//-- 50%/50% blend --
		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		MOV EAX,DWORD PTR [ECX*4+EAX]
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]	;src = *color_buffer
		MOV EDX,DWORD PTR [EDX*4+ECX]
#ifdef TRY_32BPP
		AND	EAX,0FFFFh
#endif
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EDX,EAX
		//
		//
		MOV WORD PTR [EDI],DX	;put_pixel
C_006BAFCF:
		ADD EDI,2	;color_buffer ++
		ADD EBX,4	;z_buffer ++
		//
		INCREMENT_TRIANGLE_U_inner
		INCREMENT_TRIANGLE_V_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006BAF75
C_006BB024:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_U
		INCREMENT_TRIANGLE_LEFT_V
		//
		//
		EndLineLoop(C_006BAF5E)
		//
		FuncTail
	}
#endif
}

//TEXTURED:depth test on/color_key on/palette off D_00917AA8[2]
void C_006BB0FF(struct t_SW_2DTriangle *bp08) {
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006BB134,C_006BB1FC)
		MOV EBP,ECX

		MOV EBX,TRIANGLE_Z_LINE_START[ESP]
		LEA EBX,[EAX*4+EBX]
		//-- pixel loop --
C_006BB14B:
		LOAD_ECX_TEX_ELEMENT_COLOR
		CMP ECX,TRIANGLE_RGBA_COLOR[ESP]
		JE C_006BB1A7

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//-- Z test --
		CMP EDX,DWORD PTR [EBX]
		JA C_006BB1A7
		//blend:do not store Z value?
		//-- 50%/50% blend --
		MOV EAX,ECX
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]	;src = *color_buffer
		MOV EDX,DWORD PTR [EDX*4+ECX]
#ifdef TRY_32BPP
		AND	EAX,0FFFFh
#endif
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EDX,EAX
		//
		//
		MOV WORD PTR [EDI],DX	;put_pixel
C_006BB1A7:
		ADD EDI,2	;color_buffer ++
		ADD EBX,4	;z_buffer ++
		//
		INCREMENT_TRIANGLE_U_inner
		INCREMENT_TRIANGLE_V_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006BB14B
C_006BB1FC:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_U
		INCREMENT_TRIANGLE_LEFT_V
		//
		//
		EndLineLoop(C_006BB134)
		//
		FuncTail
	}
}

//TEXTURED:depth test on/color_key off/palette off D_00917AA8[3]
void C_006BB2D7(struct t_SW_2DTriangle *bp08) {
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006BB30C,C_006BB3CB)
		MOV EBP,ECX

		MOV EBX,TRIANGLE_Z_LINE_START[ESP]
		LEA EBX,[EAX*4+EBX]
		//-- pixel loop --
C_006BB323:
		LOAD_ECX_TEX_ELEMENT_COLOR
		//
		//

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//-- Z test --
		CMP EDX,DWORD PTR [EBX]
		JA C_006BB376
		//blend:do not store Z value?
		//-- 50%/50% blend --
		MOV EAX,ECX
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]	;src = *color_buffer
		MOV EDX,DWORD PTR [EDX*4+ECX]
#ifdef TRY_32BPP
		AND	EAX,0FFFFh
#endif
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EDX,EAX
		//
		//
		MOV WORD PTR [EDI],DX	;put_pixel
C_006BB376:
		ADD EDI,2	;color_buffer ++
		ADD EBX,4	;z_buffer ++
		//
		INCREMENT_TRIANGLE_U_inner
		INCREMENT_TRIANGLE_V_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006BB323
C_006BB3CB:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_U
		INCREMENT_TRIANGLE_LEFT_V
		//
		//
		EndLineLoop(C_006BB30C)
		//
		FuncTail
	}
}

//TEXTURED:depth test on/color_key on/palette off D_00917AE8[2]
void C_006BB4A6(struct t_SW_2DTriangle *bp08) {
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006BB4DB,C_006BB5AD)
		MOV EBP,ECX

		MOV EBX,TRIANGLE_Z_LINE_START[ESP]
		LEA EBX,[EAX*4+EBX]
		//-- pixel loop --
C_006BB4F2:
		LOAD_ECX_TEX_ELEMENT_COLOR
		CMP ECX,TRIANGLE_RGBA_COLOR[ESP]
		JE C_006BB558

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//-- Z test --
		CMP EDX,DWORD PTR [EBX]
		JA C_006BB558
		//blend:do not store Z value?
		//-- 50%/50% blend + saturation --
		MOV EAX,ECX
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]	;src = *color_buffer
		MOV EDX,DWORD PTR [EDX*4+ECX]
#ifdef TRY_32BPP
		AND	EAX,0FFFFh
#endif
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EDX,EAX
		MOV ECX,TRIANGLE_SATURATION_TABLE[ESP]
		MOV EAX,DWORD PTR [EDX*4+ECX]
		MOV WORD PTR [EDI],AX	;put_pixel
C_006BB558:
		ADD EDI,2	;color_buffer ++
		ADD EBX,4	;z_buffer ++
		//
		INCREMENT_TRIANGLE_U_inner
		INCREMENT_TRIANGLE_V_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006BB4F2
C_006BB5AD:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_U
		INCREMENT_TRIANGLE_LEFT_V
		//
		//
		EndLineLoop(C_006BB4DB)
		//
		FuncTail
	}
}

//TEXTURED:depth test on/color_key off/palette off D_00917AE8[3]
void C_006BB688(struct t_SW_2DTriangle *bp08) {
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006BB6BD,C_006BB786)
		MOV EBP,ECX

		MOV EBX,TRIANGLE_Z_LINE_START[ESP]
		LEA EBX,[EAX*4+EBX]
		//-- pixel loop --
C_006BB6D4:
		LOAD_ECX_TEX_ELEMENT_COLOR
		//
		//

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//-- Z test --
		CMP EDX,DWORD PTR [EBX]
		JA C_006BB731
		//blend:do not store Z value?
		//-- 50%/50% blend + saturation --
		MOV EAX,ECX
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]	;src = *color_buffer
		MOV EDX,DWORD PTR [EDX*4+ECX]
#ifdef TRY_32BPP
		AND	EAX,0FFFFh
#endif
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EDX,EAX
		MOV ECX,TRIANGLE_SATURATION_TABLE[ESP]
		MOV EAX,DWORD PTR [EDX*4+ECX]
		MOV WORD PTR [EDI],AX	;put_pixel
C_006BB731:
		ADD EDI,2	;color_buffer ++
		ADD EBX,4	;z_buffer ++
		//
		INCREMENT_TRIANGLE_U_inner
		INCREMENT_TRIANGLE_V_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006BB6D4
C_006BB786:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_U
		INCREMENT_TRIANGLE_LEFT_V
		//
		//
		EndLineLoop(C_006BB6BD)
		//
		FuncTail
	}
}

//NON_TEXTURED:depth test on D_00917B58[0]
//(alpha hack)
void C_006BB861(struct t_SW_2DTriangle *bp08) {
#if 0	//non-asm version(by joe)
	/*bp08->screen_start_line_address*/unsigned char *screen_start_line_address = (unsigned char *)bp08->screen_start + bp08->y_start * 0x1000;
	/*bp08->z_line_start*/unsigned char *z_line_start = (unsigned char *)bp08->z_start + bp08->y_start * 0x1000;
	//hack:uses [u] as alpha channel?
	/*bp08->u.decimal*/unsigned char *u_decimal = bp08->alpha_table + bp08->u.integer * 0x100;
	do {
		int diff_x = bp08->right_x.integer - bp08->left_x.integer;
		if(diff_x > 0) {
			//-- --
			bp08->pixel_total += diff_x;
			//-- --
			unsigned short *pCBuf = (unsigned short *)screen_start_line_address + bp08->left_x.integer;
			unsigned *pZBuf = (unsigned *)z_line_start + bp08->left_x.integer;
			/*bp08->z.integer*/int z_integer = bp08->left_edge_z.integer;
			//-- pixel loop --
			do {
				if((unsigned)z_integer <= *pZBuf) {
					//blend:do not store Z value?
					//-- --
					/*bp08->rgba_color*/tBGRA rgba_color = bp08->pixel_to_rgb_table[*pCBuf];

					rgba_color.c.r = u_decimal[rgba_color.c.r];
					rgba_color.c.g = u_decimal[rgba_color.c.g];
					rgba_color.c.b = u_decimal[rgba_color.c.b];

					unsigned color =
						bp08->red_table[rgba_color.c.r] |
						bp08->green_table[rgba_color.c.g] |
						bp08->blue_table[rgba_color.c.b]
					;
					*pCBuf = color & 0xffff;
				}
				//-- --
				pCBuf ++;
				pZBuf ++;

				z_integer += bp08->dz.integer;
				//-- --
			} while(-- diff_x > 0);
		}
		//-- --
		z_line_start += bp08->z_pitch;
		bp08->left_edge_z.integer += bp08->left_edge_z_interpolation_increment.integer;

		INCR_64(bp08->left_x, bp08->left_x_interpolation_increment);
		INCR_64(bp08->right_x, bp08->right_x_interpolation_increment);
		//-- --
		screen_start_line_address += bp08->pitch;
	} while(-- bp08->height > 0);
#else
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		//-- hack:uses [u] as alpha channel? --
		MOV EAX,TRIANGLE_U_INTEGER[ESP]
		MOV EDX,TRIANGLE_ALPHA_TABLE[ESP]
		SHL EAX,8
		ADD EDX,EAX
		MOV TRIANGLE_U_DECIMAL[ESP],EDX
		//-- --
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006BB8AA,C_006BB97D)
		MOV EBP,ECX

		MOV ESI,TRIANGLE_Z_LINE_START[ESP]
		LEA ESI,[EAX*4+ESI]

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		MOV ECX,TRIANGLE_Z_DECIMAL[ESP]	;unused?
		//
		//-- pixel loop --
C_006BB8C9:
		//-- Z test --
		CMP EDX,DWORD PTR [ESI]
		JA C_006BB964
		//blend:do not store Z value?
		//-- --
		XOR EAX,EAX
		MOV ECX,TRIANGLE_PIXEL_TO_RGB_TABLE[ESP]
		MOV AX,WORD PTR [EDI]	;src = *color_buffer
		MOV EAX,DWORD PTR [EAX*4+ECX]
		MOV TRIANGLE_RGBA_COLOR[ESP],EAX

		MOV EDX,TRIANGLE_U_DECIMAL[ESP]
		XOR EAX,EAX
		XOR ECX,ECX	;not necessary
		MOV AL,BYTE PTR TRIANGLE_RGBA_COLOR[ESP+BYTE_RGBA_COLOR_RED_OFFSET]
		MOV AL,BYTE PTR [EDX+EAX]
		MOV BYTE PTR TRIANGLE_RGBA_COLOR[ESP+BYTE_RGBA_COLOR_RED_OFFSET],AL
		XOR EAX,EAX
		MOV AL,BYTE PTR TRIANGLE_RGBA_COLOR[ESP+BYTE_RGBA_COLOR_GREEN_OFFSET]
		MOV AL,BYTE PTR [EDX+EAX]
		MOV BYTE PTR TRIANGLE_RGBA_COLOR[ESP+BYTE_RGBA_COLOR_GREEN_OFFSET],AL
		XOR EAX,EAX
		MOV AL,BYTE PTR TRIANGLE_RGBA_COLOR[ESP+BYTE_RGBA_COLOR_BLUE_OFFSET]
		MOV AL,BYTE PTR [EDX+EAX]
		MOV BYTE PTR TRIANGLE_RGBA_COLOR[ESP+BYTE_RGBA_COLOR_BLUE_OFFSET],AL

		XOR EAX,EAX
		XOR ECX,ECX
		MOV AL,BYTE PTR TRIANGLE_RGBA_COLOR[ESP+BYTE_RGBA_COLOR_RED_OFFSET]
		MOV EBX,TRIANGLE_RED_TABLE[ESP]
		MOV CL,BYTE PTR TRIANGLE_RGBA_COLOR[ESP+BYTE_RGBA_COLOR_GREEN_OFFSET]
		MOV EDX,TRIANGLE_GREEN_TABLE[ESP]
		MOV EAX,DWORD PTR [EAX*4+EBX]
		OR EAX,DWORD PTR [ECX*4+EDX]
		MOV CL,BYTE PTR TRIANGLE_RGBA_COLOR[ESP+BYTE_RGBA_COLOR_BLUE_OFFSET]
		MOV EDX,TRIANGLE_BLUE_TABLE[ESP]
		OR EAX,DWORD PTR [ECX*4+EDX]
		ADD EAX,TRIANGLE_COLOR[ESP]
		MOV WORD PTR [EDI],AX	;put_pixel
C_006BB964:
		ADD EDI,2	;color_buffer ++
		ADD ESI,4	;z_buffer ++
		//
		//INCREMENT_TRIANGLE_U_inner
		//INCREMENT_TRIANGLE_V_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006BB8C9
C_006BB97D:
		INCREMENT_TRIANGLE_Z
		//
		//
		//
		//
		EndLineLoop(C_006BB8AA)
		//
		FuncTail
	}
#endif
}

//TEXTURED:depth test on/color_key on/palette off D_00917AC8[2]
//(NOTE "saturation_table" and "half_color_table" are temporarily
// replaced with 75% and 25% color tables)
void C_006BB9F1(struct t_SW_2DTriangle *bp08) {
	__asm {
		FuncHead
		//EDI:color buffer start[ESI:z-buffer start]
		MOV EAX,TRIANGLE_Y_START[ESP]
		MOV EDI,TRIANGLE_SCREEN_START[ESP]
		SHL EAX,0Ch
		MOV ESI,TRIANGLE_Z_START[ESP]
		ADD EDI,EAX
		ADD ESI,EAX
		MOV TRIANGLE_Z_LINE_START[ESP],ESI

		StartLineLoop(C_006BBA26,C_006BBAF5)
		MOV EBP,ECX

		MOV EBX,TRIANGLE_Z_LINE_START[ESP]
		LEA EBX,[EAX*4+EBX]
		//-- pixel loop --
C_006BBA3D:
		LOAD_ECX_TEX_ELEMENT_COLOR
		CMP ECX,TRIANGLE_RGBA_COLOR[ESP]
		JE C_006BBAA0

		MOV EDX,TRIANGLE_Z_INTEGER[ESP]
		//-- Z test --
		CMP EDX,DWORD PTR [EBX]
		JA C_006BBAA0
		//blend:do not store Z value?
		//-- 75%(color_buffer)/25% blend --
		MOV EAX,ECX
		MOV ECX,TRIANGLE_SATURATION_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]	;src = *color_buffer
		MOV EDX,DWORD PTR [EDX*4+ECX]
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EDX,EAX
		MOV WORD PTR [EDI],DX	;put_pixel
C_006BBAA0:
		ADD EDI,2	;color_buffer ++
		ADD EBX,4	;z_buffer ++
		//
		INCREMENT_TRIANGLE_U_inner
		INCREMENT_TRIANGLE_V_inner
		INCREMENT_TRIANGLE_Z_inner
		//
		DEC EBP
		JG C_006BBA3D
C_006BBAF5:
		INCREMENT_TRIANGLE_Z
		INCREMENT_TRIANGLE_LEFT_U
		INCREMENT_TRIANGLE_LEFT_V
		//
		//
		EndLineLoop(C_006BBA26)
		//
		FuncTail
	}
}
