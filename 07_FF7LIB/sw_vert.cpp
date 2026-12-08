/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\sw\\sw_vert.cpp"

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
#define SW_VERTEX_SIZE  0x60
#define D3D_VERTEX_SIZE 0x20

#define VERTEX_RENDER_DATA_OR_CLIP              0x00
#define VERTEX_RENDER_DATA_AND_CLIP             0x04
#define VERTEX_RENDER_DATA_VIEW_PIXEL_X         0x14
#define VERTEX_RENDER_DATA_VIEW_PIXEL_Y         0x18
#define VERTEX_RENDER_DATA_VIEW_PIXEL_RIGHT     0x24
#define VERTEX_RENDER_DATA_VIEW_PIXEL_BOTTOM    0x28
#define VERTEX_RENDER_DATA_SCREEN_MATRIX        0x30
#define VERTEX_RENDER_DATA_Z_RESOLUTION         0x38
#define VERTEX_RENDER_DATA_FLOAT_TEXTURE_WIDTH  0x3c
#define VERTEX_RENDER_DATA_FLOAT_TEXTURE_HEIGHT 0x40

#define SW_DATA_VERTEX_RENDER_DATA 0x0018c
#define SW_DATA_INT_TO_FLOAT       0x027b8

#define SW_VERTEX_X_OFFSET        0x00
#define SW_VERTEX_Y_OFFSET        0x04
#define SW_VERTEX_Z_OFFSET        0x08
#define SW_VERTEX_VISIBLE         0x20
#define SW_VERTEX_CLIP_OFFSET     0x24
#define SW_VERTEX_PIXEL_X_DECIMAL 0x28
#define SW_VERTEX_PIXEL_X_INTEGER 0x2c
#define SW_VERTEX_PIXEL_Y_DECIMAL 0x30
#define SW_VERTEX_PIXEL_Y_INTEGER 0x34
#define SW_VERTEX_VERTEX_POINTER  0x38
#define SW_VERTEX_CONVERTED       0x3c
#define SW_VERTEX_U_OFFSET        0x40
#define SW_VERTEX_V_OFFSET        0x44
#define SW_VERTEX_R_OFFSET        0x48
#define SW_VERTEX_G_OFFSET        0x4c
#define SW_VERTEX_B_OFFSET        0x50
#define SW_VERTEX_COLOR_OFFSET    0x54

#define TRIANGLE_TYPE_DATA_VISIBLE_VERTEX_CONVERSION_FUNCTION 0x1c
////////////////////////////////////////
//sw_vert:release "struct t_SW_VertexRenderData"
void C_006ABC60(struct t_SW_VertexRenderData *bp08) {
	if(bp08) {
		mem_free(bp08->f_10, __FF7FILE__, 0x1f);
		mem_free(bp08, __FF7FILE__, 0x20);
	}
}

//sw_vert:alloc "struct t_SW_VertexRenderData"
struct t_SW_VertexRenderData *C_006ABC94(int maximum_vertices/*bp08*/) {
	unsigned local_2;
	struct t_SW_VertexRenderData *local_1;
	
	local_1 = (struct t_SW_VertexRenderData *)mem_calloc(1, sizeof(struct t_SW_VertexRenderData), __FF7FILE__, 0x28);
	if(local_1) {
		local_1->maximum_vertices = maximum_vertices;
		local_1->f_10 = mem_calloc(maximum_vertices + 1, sizeof(struct t_SW_Vertex), __FF7FILE__, 0x2c);
		if(local_1->f_10 == 0) {
			C_006ABC60(local_1);//sw_vert:release "struct t_SW_VertexRenderData"
			local_1 = 0;
		} else {
			local_2 = (unsigned)local_1->f_10;
			local_1->sw_vertex_array = (struct t_SW_Vertex *)ALIGN(local_2, 0x20);
		}
	}

	return local_1;
}

//sw_vert:update clipping info?
void C_006ABD19(struct t_SW_VertexRenderData *bp08,struct t_aa0 *bp0c) {
	bp08->view_pixel_x = bp0c->dwView_x0;
	bp08->view_pixel_y = bp0c->dwView_y0;
	bp08->view_pixel_width = bp0c->dwView_width;
	bp08->view_pixel_height = bp0c->dwView_height;
	bp08->view_pixel_right = bp0c->dwView_x1 + 1;
	bp08->view_pixel_bottom = bp0c->dwView_y1 + 1;
}

//sw_vert:set world_matrix
void C_006ABD7E(LPD3DMATRIX lpD3DMatrixWorld/*bp08*/, struct t_SW_VertexRenderData *bp0c) {
	bp0c->world_matrix = lpD3DMatrixWorld;
}

//sw_vert:set screen_matrix
void C_006ABD8C(LPD3DMATRIX lpD3DMatrixScreen/*bp08*/, struct t_SW_VertexRenderData *bp0c) {
	bp0c->screen_matrix = lpD3DMatrixScreen;
}

//sw_vert:set world_matrix and screen_matrix
void C_006ABD9A(LPD3DMATRIX lpD3DMatrixWorld/*bp08*/, LPD3DMATRIX lpD3DMatrixScreen/*bp0c*/, struct t_SW_VertexRenderData * bp10) {
	bp10->world_matrix = lpD3DMatrixWorld;
	bp10->screen_matrix = lpD3DMatrixScreen;
}

//sw_vert:set z_offset/z_asUnsigned and z_resolution
void C_006ABDB1(float bp08, float bp0c, struct t_SW_VertexRenderData *bp10) {
	bp10->z_offset = bp08;
	bp10->z_resolution = bp0c;
	bp10->z_asUnsigned = (unsigned)bp08;
}

//sw_vert:set texture_width and texture_height
void C_006ABDD6(float bp08, float bp0c, struct t_SW_VertexRenderData *bp10) {
	bp10->float_texture_width = bp08;
	bp10->float_texture_height = bp0c;
}

//unused visible_vertex_conversion_function?
void __006ABDED(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	struct {
		tBGRA *local_3;
		struct t_dx_rend_vertex_20 *local_2;
		struct t_SW_VertexRenderData *local_1;
	}lolo;

	if(bp08->converted == 0) {
		lolo.local_1 = bp0c->vertex_render_data;
		//
		lolo.local_2 = bp08->vertex_pointer;
		bp08->x = bp0c->int_to_float[bp08->pixel_x.integer];
		bp08->y = bp0c->int_to_float[bp08->pixel_y.integer];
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

//[0/2]
void __006ABED5(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	struct {
		tBGRA *local_3;
		struct t_dx_rend_vertex_20 *local_2;
		struct t_SW_VertexRenderData *local_1;
	}lolo;

	if(bp08->converted == 0) {
		lolo.local_1 = bp0c->vertex_render_data;
		//
		lolo.local_2 = bp08->vertex_pointer;
		bp08->x = bp0c->int_to_float[bp08->pixel_x.integer];
		bp08->y = bp0c->int_to_float[bp08->pixel_y.integer];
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

//[5/7]
void __006ABF4E(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	struct {
		tBGRA *local_3;
		struct t_dx_rend_vertex_20 *local_2;
		struct t_SW_VertexRenderData *local_1;
	}lolo;

	if(bp08->converted == 0) {
		lolo.local_1 = bp0c->vertex_render_data;
		//
		lolo.local_2 = bp08->vertex_pointer;
		bp08->x = bp0c->int_to_float[bp08->pixel_x.integer];
		bp08->y = bp0c->int_to_float[bp08->pixel_y.integer];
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

//[4]
void __006ABFB5(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	struct {
		//
		struct t_dx_rend_vertex_20 *local_2;
		struct t_SW_VertexRenderData *local_1;
	}lolo;

	if(bp08->converted == 0) {
		lolo.local_1 = bp0c->vertex_render_data;
		//
		lolo.local_2 = bp08->vertex_pointer;
		bp08->x = bp0c->int_to_float[bp08->pixel_x.integer];
		bp08->y = bp0c->int_to_float[bp08->pixel_y.integer];
		bp08->z *= lolo.local_1->z_resolution;
		bp08->u = lolo.local_2->tu * lolo.local_1->float_texture_width;
		bp08->v = lolo.local_2->tv * lolo.local_1->float_texture_height;
		//
		//r
		//g
		//b
		//
	}
}

//[9]
void __006AC03E(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	struct {
		//
		struct t_dx_rend_vertex_20 *local_2;
		struct t_SW_VertexRenderData *local_1;
	}lolo;

	if(bp08->converted == 0) {
		lolo.local_1 = bp0c->vertex_render_data;
		//
		lolo.local_2 = bp08->vertex_pointer;
		bp08->x = bp0c->int_to_float[bp08->pixel_x.integer];
		bp08->y = bp0c->int_to_float[bp08->pixel_y.integer];
		//z
		bp08->u = lolo.local_2->tu * lolo.local_1->float_texture_width;
		bp08->v = lolo.local_2->tv * lolo.local_1->float_texture_height;
		//
		//r
		//g
		//b
		//
	}
}

//[1/3]
void __006AC0B5(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	struct {
		tBGRA *local_3;
		struct t_dx_rend_vertex_20 *local_2;
		struct t_SW_VertexRenderData *local_1;
	}lolo;

	if(bp08->converted == 0) {
		lolo.local_1 = bp0c->vertex_render_data;
		//
		lolo.local_2 = bp08->vertex_pointer;
		bp08->x = bp0c->int_to_float[bp08->pixel_x.integer];
		bp08->y = bp0c->int_to_float[bp08->pixel_y.integer];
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

//[6/8]
void __006AC179(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	struct {
		tBGRA *local_3;
		struct t_dx_rend_vertex_20 *local_2;
		struct t_SW_VertexRenderData *local_1;
	}lolo;

	if(bp08->converted == 0) {
		lolo.local_1 = bp0c->vertex_render_data;
		//
		lolo.local_2 = bp08->vertex_pointer;
		bp08->x = bp0c->int_to_float[bp08->pixel_x.integer];
		bp08->y = bp0c->int_to_float[bp08->pixel_y.integer];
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

//define this to avoid an extra "FWAIT"
#define FSTSW_AX __asm __emit 0xdf __asm __emit 0xe0

//bug:this look like a big nasty bug: putting "sub esp" after a function call !!!
#if (_MSC_VER < 1500)
	#define SUB_ESP SUB ESP
#else
	#define SUB_ESP ADD ESP
#endif

//sw_vert:clipping related[+matrix](optimized)?
void C_006AC22B(int dwCount/*bp08*/, struct t_dx_rend_vertex_20 *bp0c, struct t_SW_VertexRenderData *bp10,struct t_SW_Data *bp14) {
	struct {
		float local_9;
		float local_8;
		struct t_SW_TriangleTypeData *local_7;
		struct t_SW_Vertex *local_6;
		struct t_dx_rend_vertex_20 *local_5;
		struct tVECTOR_F4 local_4;
	}lolo;

	lolo.local_5 = bp0c;
	lolo.local_6 = bp10->sw_vertex_array;
	bp10->or_clip = 0;
	bp10->and_clip = ~0;
	lolo.local_7 = &(bp14->triangle_type_data);
	if(dwCount <= bp10->maximum_vertices) {//else 006AC37D
#if 0	//non-asm version(by joe)
		for(int i = dwCount; i > 0; i --) {
			fast_multVectorByTransform(bp10->screen_matrix, (LPD3DVECTOR)lolo.local_5, &lolo.local_4);
			lolo.local_6->vertex_pointer = lolo.local_5;
			lolo.local_6->visible = 0;
			lolo.local_6->converted = 0;
			lolo.local_6->clip = 0;
			if(lolo.local_4.w > 0) {
				//-- w > 0 --
				C_0067BAB4(&lolo.local_4, lolo.local_6);//dx_mat:homogenize vector(3)
				//
				//
				//
				if((*(unsigned *)&(lolo.local_6->z) & 0x80000000) == 0) {
					//-- z >= 0 --
					if(lolo.local_6->z < 1.0f) {
						//-- z < 1 --
						C_006BBC24(lolo.local_6->x, &(lolo.local_6->pixel_x));//float to fixed_32_32[optimized]?
						C_006BBC24(lolo.local_6->y, &(lolo.local_6->pixel_y));//float to fixed_32_32[optimized]?
						if(lolo.local_6->pixel_x.integer < bp10->view_pixel_x)
							lolo.local_6->clip |= BIT(CLIP_LEFT);
						if(lolo.local_6->pixel_x.integer > bp10->view_pixel_right)
							lolo.local_6->clip |= BIT(CLIP_RIGHT);
						if(lolo.local_6->pixel_y.integer < bp10->view_pixel_y)
							lolo.local_6->clip |= BIT(CLIP_TOP);
						if(lolo.local_6->pixel_y.integer > bp10->view_pixel_bottom)
							lolo.local_6->clip |= BIT(CLIP_BOTTOM);

						if(lolo.local_6->clip == 0) {
							lolo.local_7->visible_vertex_conversion_function(lolo.local_6, bp14);
							lolo.local_6->visible = 1;
						}
					} else {
						//-- z >= 1 --
						lolo.local_6->clip = BIT(CLIP_FAR);
					}
				} else {
					//-- z < 0 --
					lolo.local_6->clip = BIT(CLIP_NEAR);
				}
			} else {
				//-- w <= 0 --
				lolo.local_6->clip = BIT(CLIP_8);
			}
			bp10->or_clip |= lolo.local_6->clip;
			bp10->and_clip &= lolo.local_6->clip;
			lolo.local_5 ++;
			lolo.local_6 ++;
		}//end for
#else
		lolo.local_8 = 1.0f;
		lolo.local_9 = 0;
		__asm {
			MOV ESI,lolo.local_5
			MOV EDI,lolo.local_6
			MOV EBX,bp10
			MOV EAX,[ESI]t_dx_rend_vertex_20.x	//not used?
C_006AC28A:	//-- for --
			LEA ECX,lolo.local_4
			PUSH ECX
			PUSH ESI
			PUSH DWORD PTR VERTEX_RENDER_DATA_SCREEN_MATRIX[EBX]
			CALL fast_multVectorByTransform
			SUB_ESP,0xc

			LEA ECX,lolo.local_4

			MOV SW_VERTEX_VERTEX_POINTER[EDI],ESI

			XOR EAX,EAX
			MOV SW_VERTEX_CONVERTED[EDI],EAX
			MOV SW_VERTEX_VISIBLE[EDI],EAX
			MOV SW_VERTEX_CLIP_OFFSET[EDI],EAX

			FLD DWORD PTR [ECX]tVECTOR_F4.w
			FCOMP DWORD PTR lolo.local_9
			FSTSW_AX
			TEST AH,0x41
			JNE C_006AC357
			//-- w > 0 --
			PUSH EDI
			PUSH ECX
			CALL C_0067BAB4	//dx_mat:homogenize vector(3)
			SUB_ESP,8

			MOV EAX,SW_VERTEX_Z_OFFSET[EDI]
			AND EAX,0x80000000
			JNE C_006AC350
			//-- z >= 0 --
			FLD SW_VERTEX_Z_OFFSET[EDI]
			FCOMP lolo.local_8
			FSTSW_AX
			TEST AH,1
			JE SHORT C_006AC349
			//-- z < 1 --
			LEA EDX,SW_VERTEX_PIXEL_X_DECIMAL[EDI]
			PUSH EDX
			PUSH SW_VERTEX_X_OFFSET[EDI]
			CALL C_006BBC24	//float to fixed_32_32[optimized]?
			SUB_ESP,8

			LEA EDX,SW_VERTEX_PIXEL_Y_DECIMAL[EDI]
			PUSH EDX
			PUSH SW_VERTEX_Y_OFFSET[EDI]
			CALL C_006BBC24	//float to fixed_32_32[optimized]?
			SUB_ESP,8
			//LEFT
			MOV EDX,SW_VERTEX_PIXEL_X_INTEGER[EDI]
			XOR ECX,ECX
			CMP EDX,VERTEX_RENDER_DATA_VIEW_PIXEL_X[EBX]
			SETL AL
			MOV CL,AL
			//RIGHT
			CMP EDX,VERTEX_RENDER_DATA_VIEW_PIXEL_RIGHT[EBX]
			SETG AL
			SHL AL,CLIP_RIGHT
			MOV EDX,SW_VERTEX_PIXEL_Y_INTEGER[EDI]
			OR CL,AL
			//TOP
			CMP EDX,VERTEX_RENDER_DATA_VIEW_PIXEL_Y[EBX]
			SETL AL
			SHL AL,CLIP_TOP
			OR CL,AL
			//BOTTOM
			CMP EDX,VERTEX_RENDER_DATA_VIEW_PIXEL_BOTTOM[EBX]
			SETG AL
			SHL AL,CLIP_BOTTOM
			OR CL,AL

			OR ECX,ECX
			JNE C_006AC35C

			MOV EAX,lolo.local_7
			PUSH DWORD PTR bp14
			PUSH EDI
			CALL DWORD PTR TRIANGLE_TYPE_DATA_VISIBLE_VERTEX_CONVERSION_FUNCTION[EAX]
			SUB_ESP,8

			MOV BYTE PTR SW_VERTEX_VISIBLE[EDI],1

			XOR ECX,ECX
			JMP C_006AC35C
C_006AC349:	//-- z >= 1 --
			MOV ECX,(1 << CLIP_FAR)
			JMP C_006AC35C
C_006AC350:	//-- z < 0 --
			MOV ECX,(1 << CLIP_NEAR)
			JMP C_006AC35C
C_006AC357:	//-- w <= 0 --
			MOV ECX,(1 << CLIP_8)
C_006AC35C:
			MOV EDX,dwCount

			MOV SW_VERTEX_CLIP_OFFSET[EDI],ECX
			OR VERTEX_RENDER_DATA_OR_CLIP[EBX],ECX
			AND VERTEX_RENDER_DATA_AND_CLIP[EBX],ECX
			//-- end for --
			DEC EDX
			JLE SHORT C_006AC37B
			MOV EAX,[ESI + D3D_VERTEX_SIZE]t_dx_rend_vertex_20.x	//not used?
			MOV dwCount,EDX
			ADD ESI,D3D_VERTEX_SIZE
			ADD EDI,SW_VERTEX_SIZE
			JMP C_006AC28A
C_006AC37B:	//-- --
		}
#endif
	} else {
		dx_dbg_puts("ERROR: SW VERTEX OVERFLOW \n");
	}
}

//sw_vert:clipping related?
void C_006AC391(int dwCount/*bp08*/, struct t_dx_rend_vertex_20 *bp0c, struct t_SW_VertexRenderData *bp10, struct t_SW_Data *bp14) {
	struct {
		float local_5;
		struct t_SW_TriangleTypeData *local_4;
		struct t_SW_Vertex *local_3;
		struct t_dx_rend_vertex_20 *local_2;
		//
		int i;//local_1
	}lolo;

	lolo.local_2 = bp0c;
	lolo.local_3 = bp10->sw_vertex_array;
	bp10->or_clip = 0;
	bp10->and_clip = ~0;
	lolo.local_4 = &(bp14->triangle_type_data);
	if(dwCount <= bp10->maximum_vertices) {//else 006AC5A9
		for(lolo.i = dwCount; lolo.i > 0; lolo.i --) {
			//
			lolo.local_3->vertex_pointer = lolo.local_2;
			lolo.local_3->visible = 0;
			lolo.local_3->converted = 0;
			lolo.local_3->clip = 0;
			if(lolo.local_2->rhw > 0) {//else 006AC564
				//-- w > 0 --
				lolo.local_3->x = lolo.local_2->x;
				lolo.local_3->y = lolo.local_2->y;
				lolo.local_3->z = lolo.local_2->z;
				lolo.local_3->w = lolo.local_2->rhw;
				if((*(unsigned *)&(lolo.local_5 = lolo.local_3->z) & 0x80000000) == 0) {//else 006AC558
					//-- z >= 0 --
					if(lolo.local_3->z < 1.0f) {//else 006AC54C
						//-- z < 1 --
						C_006BBC24(lolo.local_3->x, &(lolo.local_3->pixel_x));//float to fixed_32_32[optimized]?
						C_006BBC24(lolo.local_3->y, &(lolo.local_3->pixel_y));//float to fixed_32_32[optimized]?
						if(lolo.local_3->pixel_x.integer < bp10->view_pixel_x)
							lolo.local_3->clip |= BIT(CLIP_LEFT);
						if(lolo.local_3->pixel_x.integer > bp10->view_pixel_right)
							lolo.local_3->clip |= BIT(CLIP_RIGHT);
						if(lolo.local_3->pixel_y.integer < bp10->view_pixel_y)
							lolo.local_3->clip |= BIT(CLIP_TOP);
						if(lolo.local_3->pixel_y.integer > bp10->view_pixel_bottom)
							lolo.local_3->clip |= BIT(CLIP_BOTTOM);

						if(lolo.local_3->clip == 0) {//else 006AC54A
							lolo.local_4->visible_vertex_conversion_function(lolo.local_3, bp14);
							lolo.local_3->visible = 1;
						}
					} else {
						//-- z >= 1 --
						lolo.local_3->clip = BIT(CLIP_FAR);
					}
				} else {
					//-- z < 0 --
					lolo.local_3->clip = BIT(CLIP_NEAR);
				}
			} else {
				//-- w <= 0 --
				lolo.local_3->clip = BIT(CLIP_8);
			}
			bp10->or_clip |= lolo.local_3->clip;
			bp10->and_clip &= lolo.local_3->clip;
			lolo.local_2 ++;
			lolo.local_3 ++;
		}//end for
	} else {
		dx_dbg_puts("ERROR: SW VERTEX OVERFLOW \n");
	}
}

//unused visible_vertex_conversion_function?(optimized __006ABDED)
void __006AC5BA(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	__asm {
		MOV ESI,bp0c
		MOV EDI,bp08

		CMP BYTE PTR SW_VERTEX_CONVERTED[EDI],0
		JNE C_006AC62A

		MOV EDX,SW_DATA_VERTEX_RENDER_DATA[ESI]
		LEA ESI,SW_DATA_INT_TO_FLOAT[ESI]
		MOV EAX,SW_VERTEX_PIXEL_X_INTEGER[EDI]
		MOV EBX,SW_VERTEX_PIXEL_Y_INTEGER[EDI]
		MOV ECX,SW_VERTEX_VERTEX_POINTER[EDI]
		//X,Y
		MOV EAX,DWORD PTR [EAX*4+ESI]
		MOV EBX,DWORD PTR [EBX*4+ESI]
		MOV SW_VERTEX_X_OFFSET[EDI],EAX
		MOV SW_VERTEX_Y_OFFSET[EDI],EBX
		//Z
		FLD SW_VERTEX_Z_OFFSET[EDI]
		FMUL DWORD PTR VERTEX_RENDER_DATA_Z_RESOLUTION[EDX]
		FSTP SW_VERTEX_Z_OFFSET[EDI]
		//U
		FLD DWORD PTR 0x18[ECX]	;t_dx_rend_vertex_20.tu
		FMUL DWORD PTR VERTEX_RENDER_DATA_FLOAT_TEXTURE_WIDTH[EDX]
		FSTP SW_VERTEX_U_OFFSET[EDI]
		//V
		FLD DWORD PTR 0x1c[ECX]	;t_dx_rend_vertex_20.tv
		FMUL DWORD PTR VERTEX_RENDER_DATA_FLOAT_TEXTURE_HEIGHT[EDX]
		FSTP SW_VERTEX_V_OFFSET[EDI]
		//--
		XOR EAX,EAX
		//R
		MOV AL,0x10[ECX+BYTE_RGBA_COLOR_RED_OFFSET]	;t_dx_rend_vertex_20.color
		MOV EBX,[EAX*4+ESI]
		MOV SW_VERTEX_R_OFFSET[EDI],EBX
		//G
		MOV AL,0x10[ECX+BYTE_RGBA_COLOR_GREEN_OFFSET]	;t_dx_rend_vertex_20.color
		MOV EBX,DWORD PTR [EAX*4+ESI]
		MOV SW_VERTEX_G_OFFSET[EDI],EBX
		//B
		MOV AL,0x10[ECX+BYTE_RGBA_COLOR_BLUE_OFFSET]	;t_dx_rend_vertex_20.color
		MOV EBX,DWORD PTR [EAX*4+ESI]
		MOV SW_VERTEX_B_OFFSET[EDI],EBX
		//
		MOV EAX,0x10[ECX]	;t_dx_rend_vertex_20.color
		MOV SW_VERTEX_COLOR_OFFSET[EDI],EAX
C_006AC62A:
	}
}

//visible_vertex_conversion_function[0/2](optimized __006ABED5)
void C_006AC62F(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	__asm {
		MOV ESI,bp0c
		MOV EDI,bp08

		CMP BYTE PTR SW_VERTEX_CONVERTED[EDI],0
		JNE C_006AC670

		MOV EDX,SW_DATA_VERTEX_RENDER_DATA[ESI]
		LEA ESI,SW_DATA_INT_TO_FLOAT[ESI]
		MOV EAX,SW_VERTEX_PIXEL_X_INTEGER[EDI]
		MOV EBX,SW_VERTEX_PIXEL_Y_INTEGER[EDI]
		MOV ECX,SW_VERTEX_VERTEX_POINTER[EDI]
		//X,Y
		MOV EAX,DWORD PTR [EAX*4+ESI]
		MOV EBX,DWORD PTR [EBX*4+ESI]
		MOV SW_VERTEX_X_OFFSET[EDI],EAX
		MOV SW_VERTEX_Y_OFFSET[EDI],EBX
		//Z
		FLD SW_VERTEX_Z_OFFSET[EDI]
		FMUL DWORD PTR VERTEX_RENDER_DATA_Z_RESOLUTION[EDX]
		FSTP SW_VERTEX_Z_OFFSET[EDI]
		//
		//
		//
		//
		//
		//
		//
		//
		//--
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
		MOV EAX,0x10[ECX]	;t_dx_rend_vertex_20.color
		MOV SW_VERTEX_COLOR_OFFSET[EDI],EAX
C_006AC670:
	}
}

//visible_vertex_conversion_function[5/7](optimized __006ABF4E)
void C_006AC675(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	__asm {
		MOV ESI,bp0c
		MOV EDI,bp08

		CMP BYTE PTR SW_VERTEX_CONVERTED[EDI],0
		JNE C_006AC6AD

		MOV EDX,SW_DATA_VERTEX_RENDER_DATA[ESI]
		LEA ESI,SW_DATA_INT_TO_FLOAT[ESI]
		MOV EAX,SW_VERTEX_PIXEL_X_INTEGER[EDI]
		MOV EBX,SW_VERTEX_PIXEL_Y_INTEGER[EDI]
		MOV ECX,SW_VERTEX_VERTEX_POINTER[EDI]
		//X,Y
		MOV EAX,DWORD PTR [EAX*4+ESI]
		MOV EBX,DWORD PTR [EBX*4+ESI]
		MOV SW_VERTEX_X_OFFSET[EDI],EAX
		MOV SW_VERTEX_Y_OFFSET[EDI],EBX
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
		//--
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
		MOV EAX,0x10[ECX]	;t_dx_rend_vertex_20.color
		MOV SW_VERTEX_COLOR_OFFSET[EDI],EAX
C_006AC6AD:
	}
}

//visible_vertex_conversion_function[4](optimized __006ABFB5)
void C_006AC6B2(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	__asm {
		MOV ESI,bp0c
		MOV EDI,bp08

		CMP BYTE PTR SW_VERTEX_CONVERTED[EDI],0
		JNE C_006AC6FF

		MOV EDX,SW_DATA_VERTEX_RENDER_DATA[ESI]
		LEA ESI,SW_DATA_INT_TO_FLOAT[ESI]
		MOV EAX,SW_VERTEX_PIXEL_X_INTEGER[EDI]
		MOV EBX,SW_VERTEX_PIXEL_Y_INTEGER[EDI]
		MOV ECX,SW_VERTEX_VERTEX_POINTER[EDI]
		//X,Y
		MOV EAX,DWORD PTR [EAX*4+ESI]
		MOV EBX,DWORD PTR [EBX*4+ESI]
		MOV SW_VERTEX_X_OFFSET[EDI],EAX
		MOV SW_VERTEX_Y_OFFSET[EDI],EBX
		//Z
		FLD SW_VERTEX_Z_OFFSET[EDI]
		FMUL DWORD PTR VERTEX_RENDER_DATA_Z_RESOLUTION[EDX]
		FSTP SW_VERTEX_Z_OFFSET[EDI]
		//U
		FLD DWORD PTR 0x18[ECX]	;t_dx_rend_vertex_20.tu
		FMUL DWORD PTR VERTEX_RENDER_DATA_FLOAT_TEXTURE_WIDTH[EDX]
		FSTP SW_VERTEX_U_OFFSET[EDI]
		//V
		FLD DWORD PTR 0x1c[ECX]	;t_dx_rend_vertex_20.tv
		FMUL DWORD PTR VERTEX_RENDER_DATA_FLOAT_TEXTURE_HEIGHT[EDX]
		FSTP SW_VERTEX_V_OFFSET[EDI]
		//--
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
C_006AC6FF:
	}
}

//visible_vertex_conversion_function[9](optimized __006AC03E)
void C_006AC704(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	__asm {
		MOV ESI,bp0c
		MOV EDI,bp08

		CMP BYTE PTR SW_VERTEX_CONVERTED[EDI],0
		JNE C_006AC748

		MOV EDX,SW_DATA_VERTEX_RENDER_DATA[ESI]
		LEA ESI,SW_DATA_INT_TO_FLOAT[ESI]
		MOV EAX,SW_VERTEX_PIXEL_X_INTEGER[EDI]
		MOV EBX,SW_VERTEX_PIXEL_Y_INTEGER[EDI]
		MOV ECX,SW_VERTEX_VERTEX_POINTER[EDI]
		//X,Y
		MOV EAX,DWORD PTR [EAX*4+ESI]
		MOV EBX,DWORD PTR [EBX*4+ESI]
		MOV SW_VERTEX_X_OFFSET[EDI],EAX
		MOV SW_VERTEX_Y_OFFSET[EDI],EBX
		//
		//
		//
		//
		//U
		FLD DWORD PTR 0x18[ECX]	;t_dx_rend_vertex_20.tu
		FMUL DWORD PTR VERTEX_RENDER_DATA_FLOAT_TEXTURE_WIDTH[EDX]
		FSTP SW_VERTEX_U_OFFSET[EDI]
		//V
		FLD DWORD PTR 0x1c[ECX]	;t_dx_rend_vertex_20.tv
		FMUL DWORD PTR VERTEX_RENDER_DATA_FLOAT_TEXTURE_HEIGHT[EDX]
		FSTP SW_VERTEX_V_OFFSET[EDI]
		//--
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
C_006AC748:
	}
}

//(optimized __006ABFB5)
void __006AC74D(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	__asm {
		MOV ESI,bp0c
		MOV EDI,bp08

		CMP BYTE PTR SW_VERTEX_CONVERTED[EDI],0
		JNE C_006AC79C

		MOV EDX,SW_DATA_VERTEX_RENDER_DATA[ESI]
		LEA ESI,SW_DATA_INT_TO_FLOAT[ESI]
		MOV EAX,SW_VERTEX_PIXEL_X_INTEGER[EDI]
		MOV EBX,SW_VERTEX_PIXEL_Y_INTEGER[EDI]
		MOV ECX,SW_VERTEX_VERTEX_POINTER[EDI]
		//Z
		FLD SW_VERTEX_Z_OFFSET[EDI]
		FMUL DWORD PTR VERTEX_RENDER_DATA_Z_RESOLUTION[EDX]
		//stored later
		//U
		FLD DWORD PTR 0x18[ECX]	;t_dx_rend_vertex_20.tu
		FMUL DWORD PTR VERTEX_RENDER_DATA_FLOAT_TEXTURE_WIDTH[EDX]
		//stored later
		//V
		FLD DWORD PTR 0x1c[ECX]	;t_dx_rend_vertex_20.tv
		FMUL DWORD PTR VERTEX_RENDER_DATA_FLOAT_TEXTURE_HEIGHT[EDX]
		//stored later
		FXCH ST(2)
		//X,Y
		MOV EAX,DWORD PTR [EAX*4+ESI]
		MOV EBX,DWORD PTR [EBX*4+ESI]
		MOV SW_VERTEX_X_OFFSET[EDI],EAX
		MOV SW_VERTEX_Y_OFFSET[EDI],EBX
		//store Z,U,V
		FSTP SW_VERTEX_Z_OFFSET[EDI]
		FSTP SW_VERTEX_U_OFFSET[EDI]
		FSTP SW_VERTEX_V_OFFSET[EDI]
C_006AC79C:
	}
}

//visible_vertex_conversion_function[1/3](optimized __006AC0B5)
void C_006AC7A1(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	__asm {
		MOV ESI,bp0c
		MOV EDI,bp08

		CMP BYTE PTR SW_VERTEX_CONVERTED[EDI],0
		JNE C_006AC7FF

		MOV EDX,SW_DATA_VERTEX_RENDER_DATA[ESI]
		LEA ESI,SW_DATA_INT_TO_FLOAT[ESI]
		MOV EAX,SW_VERTEX_PIXEL_X_INTEGER[EDI]
		MOV EBX,SW_VERTEX_PIXEL_Y_INTEGER[EDI]
		MOV ECX,SW_VERTEX_VERTEX_POINTER[EDI]
		//X,Y
		MOV EAX,DWORD PTR [EAX*4+ESI]
		MOV EBX,DWORD PTR [EBX*4+ESI]
		MOV SW_VERTEX_X_OFFSET[EDI],EAX
		MOV SW_VERTEX_Y_OFFSET[EDI],EBX
		//Z
		FLD SW_VERTEX_Z_OFFSET[EDI]
		FMUL DWORD PTR VERTEX_RENDER_DATA_Z_RESOLUTION[EDX]
		FSTP SW_VERTEX_Z_OFFSET[EDI]
		//
		//
		//
		//
		//
		//
		//
		//
		//--
		XOR EAX,EAX
		//R
		MOV AL,0x10[ECX+BYTE_RGBA_COLOR_RED_OFFSET]	;t_dx_rend_vertex_20.color
		MOV EBX,[EAX*4+ESI]
		MOV SW_VERTEX_R_OFFSET[EDI],EBX
		//G
		MOV AL,0x10[ECX+BYTE_RGBA_COLOR_GREEN_OFFSET]	;t_dx_rend_vertex_20.color
		MOV EBX,DWORD PTR [EAX*4+ESI]
		MOV SW_VERTEX_G_OFFSET[EDI],EBX
		//B
		MOV AL,0x10[ECX+BYTE_RGBA_COLOR_BLUE_OFFSET]	;t_dx_rend_vertex_20.color
		MOV EBX,DWORD PTR [EAX*4+ESI]
		MOV SW_VERTEX_B_OFFSET[EDI],EBX
		//
		MOV EAX,0x10[ECX]	;t_dx_rend_vertex_20.color
		MOV SW_VERTEX_COLOR_OFFSET[EDI],EAX
C_006AC7FF:
	}
}

//visible_vertex_conversion_function[6/8](optimized __006AC179)
void C_006AC804(struct t_SW_Vertex *bp08, struct t_SW_Data *bp0c) {
	__asm {
		MOV ESI,bp0c
		MOV EDI,bp08

		CMP BYTE PTR SW_VERTEX_CONVERTED[EDI],0
		JNE C_006AC859

		MOV EDX,SW_DATA_VERTEX_RENDER_DATA[ESI]
		LEA ESI,SW_DATA_INT_TO_FLOAT[ESI]
		MOV EAX,SW_VERTEX_PIXEL_X_INTEGER[EDI]
		MOV EBX,SW_VERTEX_PIXEL_Y_INTEGER[EDI]
		MOV ECX,SW_VERTEX_VERTEX_POINTER[EDI]
		//X,Y
		MOV EAX,DWORD PTR [EAX*4+ESI]
		MOV EBX,DWORD PTR [EBX*4+ESI]
		MOV SW_VERTEX_X_OFFSET[EDI],EAX
		MOV SW_VERTEX_Y_OFFSET[EDI],EBX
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
		//--
		XOR EAX,EAX
		//R
		MOV AL,0x10[ECX+BYTE_RGBA_COLOR_RED_OFFSET]	;t_dx_rend_vertex_20.color
		MOV EBX,[EAX*4+ESI]
		MOV SW_VERTEX_R_OFFSET[EDI],EBX
		//G
		MOV AL,0x10[ECX+BYTE_RGBA_COLOR_GREEN_OFFSET]	;t_dx_rend_vertex_20.color
		MOV EBX,DWORD PTR [EAX*4+ESI]
		MOV SW_VERTEX_G_OFFSET[EDI],EBX
		//B
		MOV AL,0x10[ECX+BYTE_RGBA_COLOR_BLUE_OFFSET]	;t_dx_rend_vertex_20.color
		MOV EBX,DWORD PTR [EAX*4+ESI]
		MOV SW_VERTEX_B_OFFSET[EDI],EBX
		//
		MOV EAX,0x10[ECX]	;t_dx_rend_vertex_20.color
		MOV SW_VERTEX_COLOR_OFFSET[EDI],EAX
C_006AC859:
	}
}
