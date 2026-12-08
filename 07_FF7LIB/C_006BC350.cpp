/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" -- aligned quad rendering?

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
#define MakeTexAddress(texAddr) \
	__asm MOV EAX,TRIANGLE_TEXTURE_ADDRESS[ESP] \
	__asm MOV ECX,TRIANGLE_U_INTEGER[ESP] \
	__asm MOV EDX,TRIANGLE_V_INTEGER[ESP] \
	__asm LEA EAX,[EAX+ECX] \
	__asm MOV CL,BYTE PTR TRIANGLE_TEXTURE_BIT_WIDTH[ESP] \
	__asm SHL EDX,CL \
	__asm ADD EAX,EDX \
	__asm MOV (texAddr),EAX

#define StartLineLoop_1 \
	__asm MOV EAX,TRIANGLE_Y_START[ESP] \
	__asm MOV EDI,TRIANGLE_SCREEN_START[ESP] \
	__asm SHL EAX,0Ch \
\
	__asm ADD EDI,EAX \
\
	__asm MOV EAX,TRIANGLE_LEFT_X_INTEGER[ESP] \
\
	__asm LEA EDI,[EAX*2+EDI] \
\
	__asm MOV TRIANGLE_SCREEN_START_LINE_ADDRESS_OFFSET[ESP],EDI

#define StartLineLoop_2 \
	__asm MOV EAX,TRIANGLE_Y_START[ESP] \
	__asm MOV EDI,TRIANGLE_SCREEN_START[ESP] \
	__asm SHL EAX,0Ch \
	__asm MOV ESI,TRIANGLE_Z_START[ESP] \
	__asm ADD EDI,EAX \
	__asm ADD ESI,EAX \
	__asm MOV EAX,TRIANGLE_LEFT_X_INTEGER[ESP] \
	__asm LEA ESI,[EAX*4+ESI] \
	__asm LEA EDI,[EAX*2+EDI] \
	__asm MOV TRIANGLE_Z_LINE_START[ESP],ESI \
	__asm MOV TRIANGLE_SCREEN_START_LINE_ADDRESS_OFFSET[ESP],EDI

#define EndLineLoop(label, h) \
	__asm MOV EDI,TRIANGLE_SCREEN_START_LINE_ADDRESS_OFFSET[ESP] \
	__asm MOV EBX,TRIANGLE_HEIGHT[ESP] \
	__asm ADD EDI,TRIANGLE_PITCH_OFFSET[ESP] \
\
	__asm DEC EBX \
	__asm MOV TRIANGLE_SCREEN_START_LINE_ADDRESS_OFFSET[ESP],EDI \
	__asm MOV TRIANGLE_HEIGHT[ESP],EBX \
\
	__asm SUB (h),1 \
	__asm JG (label)

#define EndLineLoop_x2(label, h) \
	__asm MOV EDI,TRIANGLE_SCREEN_START_LINE_ADDRESS_OFFSET[ESP] \
	__asm MOV EBX,TRIANGLE_HEIGHT[ESP] \
	__asm ADD EDI,TRIANGLE_PITCH_OFFSET[ESP] \
	__asm ADD EDI,TRIANGLE_PITCH_OFFSET[ESP] \
	__asm DEC EBX \
	__asm MOV TRIANGLE_SCREEN_START_LINE_ADDRESS_OFFSET[ESP],EDI \
	__asm MOV TRIANGLE_HEIGHT[ESP],EBX \
 \
	__asm SUB (h),1 \
	__asm JG (label) \
////////////////////////////////////////
extern int C_006BF220(int, int, int, int, struct t_SW_ClipInfo *, struct t_aa0 *);//2D clipping for aligned quads[sw]?
////////////////////////////////////////
//(local)float to int
int C_006BC350(float bp08) {
	int local_1;

	fFloat2Int(local_1, bp08);

	return local_1;
}












//D_00919880[1] -- [texture x1]
void C_006BC367(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	int pbTex;

	__asm {
		MOV EAX,bp14
		MOV TRIANGLE_SAVE_ESP[EAX],ESP
		MOV ESP,EAX
		//-- --
		StartLineLoop_1
		MakeTexAddress(pbTex)
		MOV ESI,TRIANGLE_PALETTE_ADDRESS[ESP]
C_006BC3BB:
		MOV EBX,pbTex
		MOV EDX,width
		//
		//
		ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EDX
C_006BC3C4:
		XOR ECX,ECX
		MOV CL,BYTE PTR [EBX]	;get texture element
		CMP ECX,0
		JE SHORT C_006BC3D3	;0 is transparent[color key on]
		//-- --
		//
		//
		//
		//-- --
		//
		//
		//
		//
		//
		MOV EAX,DWORD PTR [ECX*4+ESI]	;read palette?
		//
		//
		//
		MOV WORD PTR [EDI],AX	;put_pixel
		//
C_006BC3D3:	//-- BOZO --
		ADD EDI,2
		//
		INC EBX
		DEC EDX
		JG SHORT C_006BC3C4
		//
		MOV EBX,pbTex
		//

		ADD EBX,dwTexPitch
		//
		MOV pbTex,EBX

		EndLineLoop(C_006BC3BB, height)

		MOV ESP,TRIANGLE_SAVE_ESP[ESP]
	}
}

//D_00919880[0] -- [texture x1]
void C_006BC40C(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	int pbTex;

	__asm {
		MOV EAX,bp14
		MOV TRIANGLE_SAVE_ESP[EAX],ESP
		MOV ESP,EAX
		//-- --
		StartLineLoop_1
		MakeTexAddress(pbTex)
		MOV ESI,TRIANGLE_PALETTE_ADDRESS[ESP]
C_006BC460:
		MOV EBX,pbTex
		MOV EDX,width
		//
		//
		ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EDX
C_006BC469:
		XOR ECX,ECX
		MOV CL,BYTE PTR [EBX]	;get texture element
		//
		//
		//-- --
		//
		//
		//
		//-- --
		//
		//
		//
		//
		//
		MOV EAX,DWORD PTR [ECX*4+ESI]	;read palette?
		//
		//
		//
		MOV WORD PTR [EDI],AX	;put_pixel
		//
		//-- BOZO --
		ADD EDI,2
		//
		INC EBX
		DEC EDX
		JG SHORT C_006BC469
		//
		MOV EBX,pbTex
		//

		ADD EBX,dwTexPitch
		//
		MOV pbTex,EBX

		EndLineLoop(C_006BC460, height)

		MOV ESP,TRIANGLE_SAVE_ESP[ESP]
	}
}

//D_00919880[3] -- [texture x1]
void C_006BC4AC(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	struct {
		int pbTex;//local_2
		int local_1;
	}lolo;

	__asm {
		MOV EAX,bp14
		MOV TRIANGLE_SAVE_ESP[EAX],ESP
		MOV ESP,EAX
		//-- --
		StartLineLoop_2
		MakeTexAddress(lolo.pbTex)
		MOV EDX,TRIANGLE_CONSTANT_Z[ESP]
C_006BC50F:
		MOV EAX,width
		MOV EBX,lolo.pbTex
		MOV lolo.local_1,EAX
		MOV ESI,TRIANGLE_Z_LINE_START[ESP]
		ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BC51F:
		//-- --
		//
		//
		//
		//-- --
		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		XOR ECX,ECX
		MOV CL,BYTE PTR [EBX]	;get texture element
		CMP ECX,0
		JE SHORT C_006BC53B	;0 is transparent[color key on]
		//-- Z test --
		CMP EDX,DWORD PTR [ESI]
		JA SHORT C_006BC53B
		MOV DWORD PTR [ESI],EDX
		//-- --
		//
		//
		//
		//
		//
		MOV EAX,DWORD PTR [ECX*4+EAX]	;read palette?
		//
		//
		//
		MOV WORD PTR [EDI],AX	;put_pixel
		//
C_006BC53B:	//-- BOZO --
		ADD EDI,2
		ADD ESI,4
		INC EBX
		SUB lolo.local_1,1
		JG SHORT C_006BC51F
		MOV EAX,TRIANGLE_Z_LINE_START[ESP]
		MOV EBX,lolo.pbTex
		ADD EAX,TRIANGLE_Z_PITCH[ESP]

		ADD EBX,dwTexPitch
		MOV TRIANGLE_Z_LINE_START[ESP],EAX
		MOV lolo.pbTex,EBX

		EndLineLoop(C_006BC50F, height)

		MOV ESP,TRIANGLE_SAVE_ESP[ESP]
	}
}

//D_00919880[2] -- [texture x1]
void C_006BC586(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	struct {
		int pbTex;//local_2
		int local_1;
	}lolo;

	__asm {
		MOV EAX,bp14
		MOV TRIANGLE_SAVE_ESP[EAX],ESP
		MOV ESP,EAX
		//-- --
		StartLineLoop_2
		MakeTexAddress(lolo.pbTex)
		MOV EDX,TRIANGLE_CONSTANT_Z[ESP]
C_006BC5E9:
		MOV EAX,width
		MOV EBX,lolo.pbTex
		MOV lolo.local_1,EAX
		MOV ESI,TRIANGLE_Z_LINE_START[ESP]
		ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BC5F9:
		//-- Z test --
		CMP EDX,DWORD PTR [ESI]
		JA SHORT C_006BC610
		MOV DWORD PTR [ESI],EDX
		//-- --
		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		XOR ECX,ECX
		MOV CL,BYTE PTR [EBX]	;get texture element
		//
		//
		//-- --
		//
		//
		//
		//-- --
		//
		//
		//
		//
		//
		MOV EAX,DWORD PTR [ECX*4+EAX]	;read palette?
		//
		//
		//
		MOV WORD PTR [EDI],AX	;put_pixel
		//
C_006BC610:	//-- BOZO --
		ADD EDI,2
		ADD ESI,4
		INC EBX
		SUB lolo.local_1,1
		JG SHORT C_006BC5F9
		MOV EAX,TRIANGLE_Z_LINE_START[ESP]
		MOV EBX,lolo.pbTex
		ADD EAX,TRIANGLE_Z_PITCH[ESP]

		ADD EBX,dwTexPitch
		MOV TRIANGLE_Z_LINE_START[ESP],EAX
		MOV lolo.pbTex,EBX

		EndLineLoop(C_006BC5E9, height)

		MOV ESP,TRIANGLE_SAVE_ESP[ESP]
	}
}

//D_00919890[1] -- [texture x1]
void C_006BC65B(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	struct {
		int pbTex;//local_2
		int local_1;
	}lolo;

	__asm {
		MOV EAX,bp14
		MOV TRIANGLE_SAVE_ESP[EAX],ESP
		MOV ESP,EAX
		//-- --
		StartLineLoop_1
		MakeTexAddress(lolo.pbTex)
		MOV ESI,TRIANGLE_PALETTE_ADDRESS[ESP]
C_006BC6B1:
		MOV EAX,width
		MOV EBX,lolo.pbTex
		MOV lolo.local_1,EAX

		ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BC6BD:
		XOR ECX,ECX
		MOV CL,BYTE PTR [EBX]	;get texture element
		CMP ECX,0
		JE SHORT C_006BC6E0	;0 is transparent[color key on]
		//-- --
		//
		//
		//
		//-- --
		MOV EAX,DWORD PTR [ECX*4+ESI]	;read palette?
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]
		MOV EDX,DWORD PTR [EDX*4+ECX]
#ifdef TRY_32BPP
		and	eax,0FFFFh
#endif
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EAX,EDX
		//
		//
		MOV WORD PTR [EDI],AX	;put_pixel
		//
C_006BC6E0:	//-- BOZO --
		ADD EDI,2
		//
		INC EBX
		SUB lolo.local_1,1
		JG SHORT C_006BC6BD
		//
		MOV EBX,lolo.pbTex
		//

		ADD EBX,dwTexPitch
		//
		MOV lolo.pbTex,EBX

		EndLineLoop(C_006BC6B1, height)

		MOV ESP,TRIANGLE_SAVE_ESP[ESP]
	}
}

//D_00919890[0] -- [texture x1]
void C_006BC71C(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	struct {
		int pbTex;//local_2
		int local_1;
	}lolo;

	__asm {
		MOV EAX,bp14
		MOV TRIANGLE_SAVE_ESP[EAX],ESP
		MOV ESP,EAX
		//-- --
		StartLineLoop_1
		MakeTexAddress(lolo.pbTex)
		MOV ESI,TRIANGLE_PALETTE_ADDRESS[ESP]
C_006BC772:
		MOV EAX,width
		MOV EBX,lolo.pbTex
		MOV lolo.local_1,EAX
		//
		ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BC77E:
		XOR ECX,ECX
		MOV CL,BYTE PTR [EBX]	;get texture element
		//
		//
		//-- --
		//
		//
		//
		//-- --
		MOV EAX,DWORD PTR [ECX*4+ESI]	;read palette?
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]
		MOV EDX,DWORD PTR [EDX*4+ECX]
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EAX,EDX
		//
		//
		MOV WORD PTR [EDI],AX	;put_pixel
		//
		//-- BOZO --
		ADD EDI,2
		//
		INC EBX
		SUB lolo.local_1,1
		JG SHORT C_006BC77E
		//
		MOV EBX,lolo.pbTex
		//

		ADD EBX,dwTexPitch
		//
		MOV lolo.pbTex,EBX

		EndLineLoop(C_006BC772, height)

		MOV ESP,TRIANGLE_SAVE_ESP[ESP]
	}
}

//D_00919890[3] -- [texture x1]
void C_006BC7D8(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	struct {
		int pbTex;//local_2
		int local_1;
	}lolo;

	__asm {
		MOV EAX,bp14
		MOV TRIANGLE_SAVE_ESP[EAX],ESP
		MOV ESP,EAX
		//-- --
		StartLineLoop_2
		MakeTexAddress(lolo.pbTex)
		MOV EDX,TRIANGLE_CONSTANT_Z[ESP]
C_006BC83B:
		MOV EAX,width
		MOV EBX,lolo.pbTex
		MOV lolo.local_1,EAX
		MOV ESI,TRIANGLE_Z_LINE_START[ESP]
		ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BC84B:
		//
		//
		//
		//
		//
		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		XOR ECX,ECX
		MOV CL,BYTE PTR [EBX]	;get texture element
		CMP ECX,0
		JE SHORT C_006BC880	;0 is transparent[color key on]
		//-- Z test --
		CMP EDX,DWORD PTR [ESI]
		JA SHORT C_006BC880
		//blend:do not store Z value?
		//-- --
		MOV EAX,DWORD PTR [ECX*4+EAX]	;read palette?
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]
		MOV EDX,DWORD PTR [EDX*4+ECX]
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EAX,EDX
		//
		//
		MOV WORD PTR [EDI],AX	;put_pixel
		MOV EDX,TRIANGLE_CONSTANT_Z[ESP]
C_006BC880:	//-- BOZO --
		ADD EDI,2
		ADD ESI,4
		INC EBX
		SUB lolo.local_1,1
		JG SHORT C_006BC84B
		MOV EAX,TRIANGLE_Z_LINE_START[ESP]
		MOV EBX,lolo.pbTex
		ADD EAX,TRIANGLE_Z_PITCH[ESP]

		ADD EBX,dwTexPitch
		MOV TRIANGLE_Z_LINE_START[ESP],EAX
		MOV lolo.pbTex,EBX

		EndLineLoop(C_006BC83B, height)

		MOV ESP,TRIANGLE_SAVE_ESP[ESP]
	}
}

//D_00919890[2] -- [texture x1]
void C_006BC8CF(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	struct {
		int pbTex;//local_2
		int local_1;
	}lolo;

	__asm {
		MOV EAX,bp14
		MOV TRIANGLE_SAVE_ESP[EAX],ESP
		MOV ESP,EAX
		//-- --
		StartLineLoop_2
		MakeTexAddress(lolo.pbTex)
		MOV EDX,TRIANGLE_CONSTANT_Z[ESP]
C_006BC932:
		MOV EAX,width
		MOV EBX,lolo.pbTex
		MOV lolo.local_1,EAX
		MOV ESI,TRIANGLE_Z_LINE_START[ESP]
		ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BC942:
		//-- Z test --
		CMP EDX,DWORD PTR [ESI]
		JA SHORT C_006BC972
		//blend:do not store Z value?
		//-- --
		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		XOR ECX,ECX
		MOV CL,BYTE PTR [EBX]	;get texture element
		//
		//
		//-- --



		//-- --
		MOV EAX,DWORD PTR [ECX*4+EAX]	;read palette?
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]
		MOV EDX,DWORD PTR [EDX*4+ECX]
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EAX,EDX
		//
		//
		MOV WORD PTR [EDI],AX	;put_pixel
		MOV EDX,TRIANGLE_CONSTANT_Z[ESP]
C_006BC972:	//-- BOZO --
		ADD EDI,2
		ADD ESI,4
		INC EBX
		SUB lolo.local_1,1
		JG SHORT C_006BC942
		MOV EAX,TRIANGLE_Z_LINE_START[ESP]
		MOV EBX,lolo.pbTex
		ADD EAX,TRIANGLE_Z_PITCH[ESP]

		ADD EBX,dwTexPitch
		MOV TRIANGLE_Z_LINE_START[ESP],EAX
		MOV lolo.pbTex,EBX

		EndLineLoop(C_006BC932, height)

		MOV ESP,TRIANGLE_SAVE_ESP[ESP]
	}
}

//D_009198A0[1] -- [texture x1]
void C_006BC9BD(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	struct {
		int pbTex;//local_2
		int local_1;
	}lolo;

	__asm {
		MOV EAX,bp14
		MOV TRIANGLE_SAVE_ESP[EAX],ESP
		MOV ESP,EAX
		//-- --
		StartLineLoop_1
		MakeTexAddress(lolo.pbTex)
		MOV ESI,TRIANGLE_PALETTE_ADDRESS[ESP]
C_006BCA13:
		MOV EAX,width
		MOV EBX,lolo.pbTex
		MOV lolo.local_1,EAX
		//
		ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BCA1F:
		XOR ECX,ECX
		MOV CL,BYTE PTR [EBX]	;get texture element
		CMP ECX,0
		JE SHORT C_006BCA4C	;0 is transparent[color key on]
		//-- --
		//
		//
		//
		//-- --
		MOV EAX,DWORD PTR [ECX*4+ESI]	;read palette?
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]
		MOV EDX,DWORD PTR [EDX*4+ECX]
#ifdef TRY_32BPP
		and	eax,0FFFFh
#endif
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EDX,EAX
		MOV ECX,TRIANGLE_SATURATION_TABLE[ESP]
		MOV EAX,DWORD PTR [EDX*4+ECX]
		MOV WORD PTR [EDI],AX	;put_pixel
		//
C_006BCA4C:	//-- BOZO --
		ADD EDI,2
		//
		INC EBX
		SUB lolo.local_1,1
		JG SHORT C_006BCA1F
		//
		MOV EBX,lolo.pbTex
		//

		ADD EBX,dwTexPitch
		//
		MOV lolo.pbTex,EBX

		EndLineLoop(C_006BCA13, height)

		MOV ESP,TRIANGLE_SAVE_ESP[ESP]
	}
}

//D_009198A0[0] -- [texture x1]
void C_006BCA88(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	struct {
		int pbTex;//local_2
		int local_1;
	}lolo;

	__asm {
		MOV EAX,bp14
		MOV TRIANGLE_SAVE_ESP[EAX],ESP
		MOV ESP,EAX
		//-- --
		StartLineLoop_1
		MakeTexAddress(lolo.pbTex)
		MOV ESI,TRIANGLE_PALETTE_ADDRESS[ESP]
C_006BCADE:
		MOV EAX,width
		MOV EBX,lolo.pbTex
		MOV lolo.local_1,EAX

		ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BCAEA:
		XOR ECX,ECX
		MOV CL,BYTE PTR [EBX]	;get texture element
		//
		//
		//-- --
		//
		//
		//
		//-- --
		MOV EAX,DWORD PTR [ECX*4+ESI]	;read palette?
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]
		MOV EDX,DWORD PTR [EDX*4+ECX]
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EDX,EAX
		MOV ECX,TRIANGLE_SATURATION_TABLE[ESP]
		MOV EAX,DWORD PTR [EDX*4+ECX]
		MOV WORD PTR [EDI],AX	;put_pixel
		//
		//-- BOZO --
		ADD EDI,2
		//
		INC EBX
		SUB lolo.local_1,1
		JG SHORT C_006BCAEA
		//
		MOV EBX,lolo.pbTex
		//

		ADD EBX,dwTexPitch
		//
		MOV lolo.pbTex,EBX

		EndLineLoop(C_006BCADE, height)

		MOV ESP,TRIANGLE_SAVE_ESP[ESP]
	}
}

//D_009198A0[3] -- [texture x1]
void C_006BCB4E(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	struct {
		int pbTex;//local_2
		int local_1;
	}lolo;

	__asm {
		MOV EAX,bp14
		MOV TRIANGLE_SAVE_ESP[EAX],ESP
		MOV ESP,EAX
		//-- --
		StartLineLoop_2
		MakeTexAddress(lolo.pbTex)
		MOV EDX,TRIANGLE_CONSTANT_Z[ESP]
C_006BCBB1:
		MOV EAX,width
		MOV EBX,lolo.pbTex
		MOV lolo.local_1,EAX
		MOV ESI,TRIANGLE_Z_LINE_START[ESP]
		ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BCBC1:
		//
		//
		//
		//
		//
		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		XOR ECX,ECX
		MOV CL,BYTE PTR [EBX]	;get texture element
		CMP ECX,0
		JE SHORT C_006BCC00	;0 is transparent[color key on]
		//-- Z test --
		CMP EDX,DWORD PTR [ESI]
		JA SHORT C_006BCC00
		//blend:do not store Z value?
		//-- --
		MOV EAX,DWORD PTR [ECX*4+EAX]	;read palette?
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]
		MOV EDX,DWORD PTR [EDX*4+ECX]
#ifdef TRY_32BPP
		and	eax,0FFFFh
#endif
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EDX,EAX
		MOV ECX,TRIANGLE_SATURATION_TABLE[ESP]
		MOV EAX,DWORD PTR [EDX*4+ECX]
		MOV WORD PTR [EDI],AX	;put_pixel
		MOV EDX,TRIANGLE_CONSTANT_Z[ESP]
C_006BCC00:	//-- BOZO --
		ADD EDI,2
		ADD ESI,4
		INC EBX
		SUB lolo.local_1,1
		JG SHORT C_006BCBC1
		MOV EAX,TRIANGLE_Z_LINE_START[ESP]
		MOV EBX,lolo.pbTex
		ADD EAX,TRIANGLE_Z_PITCH[ESP]

		ADD EBX,dwTexPitch
		MOV TRIANGLE_Z_LINE_START[ESP],EAX
		MOV lolo.pbTex,EBX

		EndLineLoop(C_006BCBB1, height)

		MOV ESP,TRIANGLE_SAVE_ESP[ESP]
	}
}

//D_009198A0[2] -- [texture x1]
void C_006BCC4F(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	struct {
		int pbTex;//local_2
		int local_1;
	}lolo;

	__asm {
		MOV EAX,bp14
		MOV TRIANGLE_SAVE_ESP[EAX],ESP
		MOV ESP,EAX
		//-- --
		StartLineLoop_2
		MakeTexAddress(lolo.pbTex)
		MOV EDX,TRIANGLE_CONSTANT_Z[ESP]
C_006BCCB2:
		MOV EAX,width
		MOV EBX,lolo.pbTex
		MOV lolo.local_1,EAX
		MOV ESI,TRIANGLE_Z_LINE_START[ESP]
		ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BCCC2:
		//-- Z test --
		CMP EDX,DWORD PTR [ESI]
		JA SHORT C_006BCCFC
		//blend:do not store Z value?
		//-- --
		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		XOR ECX,ECX
		MOV CL,BYTE PTR [EBX]	;get texture element
		//
		//
		//-- --
		//


		//-- --
		MOV EAX,DWORD PTR [ECX*4+EAX]	;read palette?
		MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
		XOR EDX,EDX
		MOV DX,WORD PTR [EDI]
		MOV EDX,DWORD PTR [EDX*4+ECX]
		MOV EAX,DWORD PTR [EAX*4+ECX]
		ADD EDX,EAX
		MOV ECX,TRIANGLE_SATURATION_TABLE[ESP]
		MOV EAX,DWORD PTR [EDX*4+ECX]
		MOV WORD PTR [EDI],AX	;put_pixel
		MOV EDX,TRIANGLE_CONSTANT_Z[ESP]
C_006BCCFC:	//-- BOZO --
		ADD EDI,2
		ADD ESI,4
		INC EBX
		SUB lolo.local_1,1
		JG SHORT C_006BCCC2
		MOV EAX,TRIANGLE_Z_LINE_START[ESP]
		MOV EBX,lolo.pbTex
		ADD EAX,TRIANGLE_Z_PITCH[ESP]

		ADD EBX,dwTexPitch
		MOV TRIANGLE_Z_LINE_START[ESP],EAX
		MOV lolo.pbTex,EBX

		EndLineLoop(C_006BCCB2, height)

		MOV ESP,TRIANGLE_SAVE_ESP[ESP]
	}
}

//D_009198B0[1] -- [texture x2]
void C_006BCD4B(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {

	int pbTex;
	//
	//


	width >>= 1;
	height >>= 1;
	if(width > 0 && height > 0) {
		__asm {
			MOV EAX,bp14
			MOV TRIANGLE_SAVE_ESP[EAX],ESP
			MOV ESP,EAX
			//-- --
			StartLineLoop_1
			MakeTexAddress(pbTex)
			MOV ESI,TRIANGLE_PALETTE_ADDRESS[ESP]
C_006BCDC3:
			MOV EBX,pbTex
			MOV EDX,width


			ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EDX
C_006BCDCC:
			XOR ECX,ECX
			MOV CL,BYTE PTR [EBX]	;get texture element
			CMP ECX,0
			JE SHORT C_006BCDE7	;0 is transparent[color key on]
			//-- --
			//
			//
			//
			//-- --
			MOV EAX,DWORD PTR [ECX*4+ESI]	;read palette?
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
			MOV ECX,EAX
			//
			SHL EAX,10h
			OR EAX,ECX
			//
			MOV DWORD PTR [EDI],EAX
			//
			MOV DWORD PTR [EDI+1000h],EAX
C_006BCDE7:	//-- BOZO --
			ADD EDI,4
			//
			INC EBX
			DEC EDX
			JG SHORT C_006BCDCC
			//
			MOV EBX,pbTex
			//
			//
			ADD EBX,dwTexPitch
			//
			MOV pbTex,EBX

			EndLineLoop_x2(C_006BCDC3, height)

			MOV ESP,TRIANGLE_SAVE_ESP[ESP]
		}
	}
}

//D_009198B0[0] -- [texture x2]
void C_006BCE24(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {

	int pbTex;
	//
	//


	width >>= 1;
	height >>= 1;
	if(width > 0 && height > 0) {
		__asm {
			MOV EAX,bp14
			MOV TRIANGLE_SAVE_ESP[EAX],ESP
			MOV ESP,EAX
			//-- --
			StartLineLoop_1
			MakeTexAddress(pbTex)
			MOV ESI,TRIANGLE_PALETTE_ADDRESS[ESP]
C_006BCE9C:
			MOV EBX,pbTex
			MOV EDX,width


			ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EDX
C_006BCEA5:
			XOR ECX,ECX
			MOV CL,BYTE PTR [EBX]	;get texture element
			//
			//
			//-- --
			//
			//
			//
			//-- --
			MOV EAX,DWORD PTR [ECX*4+ESI]	;read palette?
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
			MOV ECX,EAX
			//
			SHL EAX,10h
			OR EAX,ECX
			//
			MOV DWORD PTR [EDI],EAX
			//
			MOV DWORD PTR [EDI+1000h],EAX
			//-- BOZO --
			ADD EDI,4
			//
			INC EBX
			DEC EDX
			JG SHORT C_006BCEA5
			//
			MOV EBX,pbTex
			//
			//
			ADD EBX,dwTexPitch
			//
			MOV pbTex,EBX

			EndLineLoop_x2(C_006BCE9C, height)

			MOV ESP,TRIANGLE_SAVE_ESP[ESP]
		}
	}
}

//D_009198B0[3] -- [texture x2]
void C_006BCEF8(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	struct {
		int pbTex;//local_2
		//
		int local_1;
	}lolo;

	width >>= 1;
	height >>= 1;
	if(width > 0 && height > 0) {
		__asm {
			MOV EAX,bp14
			MOV TRIANGLE_SAVE_ESP[EAX],ESP
			MOV ESP,EAX
			//-- --
			StartLineLoop_2
			MakeTexAddress(lolo.pbTex)
			MOV EDX,TRIANGLE_CONSTANT_Z[ESP]
C_006BCF7F:
			MOV EAX,width
			MOV EBX,lolo.pbTex
			MOV lolo.local_1,EAX
			MOV ESI,TRIANGLE_Z_LINE_START[ESP]
			ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BCF8F:





			MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
			XOR ECX,ECX
			MOV CL,BYTE PTR [EBX]	;get texture element
			CMP ECX,0
			JE SHORT C_006BCFC6	;0 is transparent[color key on]
			//-- Z test --
			CMP EDX,DWORD PTR [ESI]
			JA SHORT C_006BCFC6
			//blend:do not store Z value?
			//-- --
			MOV EAX,DWORD PTR [ECX*4+EAX]	;read palette?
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
			MOV DWORD PTR [ESI],EDX
			MOV ECX,EAX
			MOV DWORD PTR [ESI+4],EDX
			SHL EAX,10h
			OR EAX,ECX
			MOV DWORD PTR [ESI+1000h],EDX
			MOV DWORD PTR [EDI],EAX
			MOV DWORD PTR [ESI+1004h],EDX
			MOV DWORD PTR [EDI+1000h],EAX
C_006BCFC6:	//-- BOZO --
			ADD EDI,4
			ADD ESI,8
			INC EBX
			SUB lolo.local_1,1
			JG SHORT C_006BCF8F
			MOV EAX,TRIANGLE_Z_LINE_START[ESP]
			MOV EBX,lolo.pbTex
			ADD EAX,TRIANGLE_Z_PITCH[ESP]
			ADD EAX,TRIANGLE_Z_PITCH[ESP]
			ADD EBX,dwTexPitch
			MOV TRIANGLE_Z_LINE_START[ESP],EAX
			MOV lolo.pbTex,EBX

			EndLineLoop_x2(C_006BCF7F, height)

			MOV ESP,TRIANGLE_SAVE_ESP[ESP]
		}
	}
}

//D_009198B0[2] -- [texture x2]
void C_006BD01D(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	struct {
		int pbTex;//local_2
		//
		int local_1;
	}lolo;

	width >>= 1;
	height >>= 1;
	if(width > 0 && height > 0) {
		__asm {
			MOV EAX,bp14
			MOV TRIANGLE_SAVE_ESP[EAX],ESP
			MOV ESP,EAX
			//-- --
			StartLineLoop_2
			MakeTexAddress(lolo.pbTex)
			MOV EDX,TRIANGLE_CONSTANT_Z[ESP]
C_006BD0A4:
			MOV EAX,width
			MOV EBX,lolo.pbTex
			MOV lolo.local_1,EAX
			MOV ESI,TRIANGLE_Z_LINE_START[ESP]
			ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BD0B4:
			//-- Z test --
			CMP EDX,DWORD PTR [ESI]
			JA SHORT C_006BD0E6
			//blend:do not store Z value?
			//-- --
			MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
			XOR ECX,ECX
			MOV CL,BYTE PTR [EBX]	;get texture element
			//
			//
			//-- --
			//
			//
			//
			//-- --
			MOV EAX,DWORD PTR [ECX*4+EAX]	;read palette?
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
			MOV DWORD PTR [ESI],EDX
			MOV ECX,EAX
			MOV DWORD PTR [ESI+4],EDX
			SHL EAX,10h
			OR EAX,ECX
			MOV DWORD PTR [ESI+1000h],EDX
			MOV DWORD PTR [EDI],EAX
			MOV DWORD PTR [ESI+1004h],EDX
			MOV DWORD PTR [EDI+1000h],EAX
C_006BD0E6:	//-- BOZO --
			ADD EDI,4
			ADD ESI,8
			INC EBX
			SUB lolo.local_1,1
			JG SHORT C_006BD0B4
			MOV EAX,TRIANGLE_Z_LINE_START[ESP]
			MOV EBX,lolo.pbTex
			ADD EAX,TRIANGLE_Z_PITCH[ESP]
			ADD EAX,TRIANGLE_Z_PITCH[ESP]
			ADD EBX,dwTexPitch
			MOV TRIANGLE_Z_LINE_START[ESP],EAX
			MOV lolo.pbTex,EBX

			EndLineLoop_x2(C_006BD0A4, height)

			MOV ESP,TRIANGLE_SAVE_ESP[ESP]
		}
	}
}

//__009198C0[1] -- [texture x2]
void C_006BD13D(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	struct {
		int pbTex;//local_2
		//
		int local_1;
	}lolo;

	width >>= 1;
	height >>= 1;
	if(width > 0 && height > 0) {
		__asm {
			MOV EAX,bp14
			MOV TRIANGLE_SAVE_ESP[EAX],ESP
			MOV ESP,EAX
			//-- --
			StartLineLoop_1
			MakeTexAddress(lolo.pbTex)
			MOV ESI,TRIANGLE_PALETTE_ADDRESS[ESP]
C_006BD1B7:
			MOV EAX,width
			MOV EBX,lolo.pbTex
			MOV lolo.local_1,EAX

			ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BD1C3:
			XOR ECX,ECX
			MOV CL,BYTE PTR [EBX]	;get texture element
			CMP ECX,0
			JE SHORT C_006BD1FC	;0 is transparent[color key on]
			//-- --
			//
			//
			//
			//-- --
			MOV EAX,DWORD PTR [ECX*4+ESI]	;read palette?
			MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
			XOR EDX,EDX
			MOV DX,WORD PTR [EDI]
			MOV EDX,DWORD PTR [EDX*4+ECX]
			MOV EAX,DWORD PTR [EAX*4+ECX]
			ADD EDX,EAX
			//
			MOV ECX,TRIANGLE_SATURATION_TABLE[ESP]
			MOV EAX,DWORD PTR [EDX*4+ECX]
			//
			//
			MOV ECX,EAX
			//
			SHL EAX,10h
			OR EAX,ECX
			//
			MOV DWORD PTR [EDI],EAX
			//
			MOV DWORD PTR [EDI+1000h],EAX
C_006BD1FC:	//-- BOZO --
			ADD EDI,4
			//
			INC EBX
			SUB lolo.local_1,1
			JG SHORT C_006BD1C3
			//
			MOV EBX,lolo.pbTex
			//
			//
			ADD EBX,dwTexPitch
			//
			MOV lolo.pbTex,EBX

			EndLineLoop_x2(C_006BD1B7, height)

			MOV ESP,TRIANGLE_SAVE_ESP[ESP]
		}
	}
}

//__009198C0[0] -- [texture x2]
void C_006BD23C(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	struct {
		int pbTex;//local_2
		//
		int local_1;
	}lolo;

	width >>= 1;
	height >>= 1;
	if(width > 0 && height > 0) {
		__asm {
			MOV EAX,bp14
			MOV TRIANGLE_SAVE_ESP[EAX],ESP
			MOV ESP,EAX
			//-- --
			StartLineLoop_1
			MakeTexAddress(lolo.pbTex)
			MOV ESI,TRIANGLE_PALETTE_ADDRESS[ESP]
C_006BD2B6:
			MOV EAX,width
			MOV EBX,lolo.pbTex
			MOV lolo.local_1,EAX

			ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BD2C2:
			XOR ECX,ECX
			MOV CL,BYTE PTR [EBX]	;get texture element
			//
			//
			//-- --
			//
			//
			//
			//-- --
			MOV EAX,DWORD PTR [ECX*4+ESI]	;read palette?
			MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
			XOR EDX,EDX
			MOV DX,WORD PTR [EDI]
			MOV EDX,DWORD PTR [EDX*4+ECX]
			MOV EAX,DWORD PTR [EAX*4+ECX]
			ADD EDX,EAX
			//
			MOV ECX,TRIANGLE_SATURATION_TABLE[ESP]
			MOV EAX,DWORD PTR [EDX*4+ECX]
			//
			//
			MOV ECX,EAX
			//
			SHL EAX,10h
			OR EAX,ECX
			//
			MOV DWORD PTR [EDI],EAX
			//
			MOV DWORD PTR [EDI+1000h],EAX
			//-- BOZO --
			ADD EDI,4
			//
			INC EBX
			SUB lolo.local_1,1
			JG SHORT C_006BD2C2
			//
			MOV EBX,lolo.pbTex
			//
			//
			ADD EBX,dwTexPitch
			//
			MOV lolo.pbTex,EBX

			EndLineLoop_x2(C_006BD2B6, height)

			MOV ESP,TRIANGLE_SAVE_ESP[ESP]
		}
	}
}

//__009198C0[3] -- [texture x2]
void C_006BD336(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	struct {
		int pbTex;//local_2
		//
		int local_1;
	}lolo;

	width >>= 1;
	height >>= 1;
	if(width > 0 && height > 0) {
		__asm {
			MOV EAX,bp14
			MOV TRIANGLE_SAVE_ESP[EAX],ESP
			MOV ESP,EAX
			//-- --
			StartLineLoop_2
			MakeTexAddress(lolo.pbTex)
			MOV EDX,TRIANGLE_CONSTANT_Z[ESP]
C_006BD3BD:
			MOV EAX,width
			MOV EBX,lolo.pbTex
			MOV lolo.local_1,EAX
			MOV ESI,TRIANGLE_Z_LINE_START[ESP]
			ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BD3CD:





			MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
			XOR ECX,ECX
			MOV CL,BYTE PTR [EBX]	;get texture element
			CMP ECX,0
			JE SHORT C_006BD418	;0 is transparent[color key on]
			//-- Z test --
			CMP EDX,DWORD PTR [ESI]
			JA SHORT C_006BD418
			//blend:do not store Z value?
			//-- --
			MOV EAX,DWORD PTR [ECX*4+EAX]	;read palette?
			MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
			XOR EDX,EDX
			MOV DX,WORD PTR [EDI]
			MOV EDX,DWORD PTR [EDX*4+ECX]
			MOV EAX,DWORD PTR [EAX*4+ECX]
			ADD EDX,EAX
			//
			MOV ECX,TRIANGLE_SATURATION_TABLE[ESP]
			MOV EAX,DWORD PTR [EDX*4+ECX]
			MOV EDX,TRIANGLE_CONSTANT_Z[ESP]
			//
			MOV ECX,EAX
			//
			SHL EAX,10h
			OR EAX,ECX
			//
			MOV DWORD PTR [EDI],EAX
			//
			MOV DWORD PTR [EDI+1000h],EAX
C_006BD418:	//-- BOZO --
			ADD EDI,4
			ADD ESI,8
			INC EBX
			SUB lolo.local_1,1
			JG SHORT C_006BD3CD
			MOV EAX,TRIANGLE_Z_LINE_START[ESP]
			MOV EBX,lolo.pbTex
			ADD EAX,TRIANGLE_Z_PITCH[ESP]
			ADD EAX,TRIANGLE_Z_PITCH[ESP]
			ADD EBX,dwTexPitch
			MOV TRIANGLE_Z_LINE_START[ESP],EAX
			MOV lolo.pbTex,EBX

			EndLineLoop_x2(C_006BD3BD, height)

			MOV ESP,TRIANGLE_SAVE_ESP[ESP]
		}
	}
}

//__009198C0[2] -- [texture x2]
void C_006BD46F(int width/*bp08*/, int height/*bp0c*/, int dwTexPitch/*bp10*/, struct t_SW_2DTriangle *bp14) {
	struct {
		int pbTex;//local_3
		int local_2;
		int local_1;
	}lolo;

	width >>= 1;
	height >>= 1;
	if(width > 0 && height > 0) {
		__asm {
			MOV EAX,bp14
			MOV TRIANGLE_SAVE_ESP[EAX],ESP
			MOV ESP,EAX
			//-- --
			StartLineLoop_2
			MakeTexAddress(lolo.pbTex)
			MOV EDX,TRIANGLE_CONSTANT_Z[ESP]
C_006BD4F6:
			MOV EAX,width
			MOV EBX,lolo.pbTex
			MOV lolo.local_1,EAX
			MOV ESI,TRIANGLE_Z_LINE_START[ESP]
			ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BD506:
			//-- Z test --
			CMP EDX,DWORD PTR [ESI]
			JA SHORT C_006BD54F
			//blend:do not store Z value?
			//-- --
			MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
			XOR ECX,ECX
			MOV CL,BYTE PTR [EBX]	;get texture element
			//
			//
			//-- --
			//
			//
			//
			//-- --
			MOV EAX,DWORD PTR [ECX*4+EAX]	;read palette?
			MOV ECX,TRIANGLE_HALF_COLOR_TABLE[ESP]
			XOR EDX,EDX
			MOV DX,WORD PTR [EDI]
			MOV EDX,DWORD PTR [EDX*4+ECX]
			MOV EAX,DWORD PTR [EAX*4+ECX]
			ADD EDX,EAX
			MOV lolo.local_2,EAX
			MOV ECX,TRIANGLE_SATURATION_TABLE[ESP]
			MOV EAX,DWORD PTR [EDX*4+ECX]
			MOV EDX,TRIANGLE_CONSTANT_Z[ESP]

			MOV ECX,EAX
			//
			SHL EAX,10h
			OR EAX,ECX
			//
			MOV DWORD PTR [EDI],EAX
			//
			MOV DWORD PTR [EDI+1000h],EAX
C_006BD54F:	//-- BOZO --
			ADD EDI,4
			ADD ESI,8
			INC EBX
			SUB lolo.local_1,1
			JG SHORT C_006BD506
			MOV EAX,TRIANGLE_Z_LINE_START[ESP]
			MOV EBX,lolo.pbTex
			ADD EAX,TRIANGLE_Z_PITCH[ESP]
			ADD EAX,TRIANGLE_Z_PITCH[ESP]
			ADD EBX,dwTexPitch
			MOV TRIANGLE_Z_LINE_START[ESP],EAX
			MOV lolo.pbTex,EBX

			EndLineLoop_x2(C_006BD4F6, height)

			MOV ESP,TRIANGLE_SAVE_ESP[ESP]
		}
	}
}

//[u,v] interpolation?
void C_006BD5A6(int width/*bp08*/, int height/*bp0c*/, int *pTexU/*bp10*/, int *pTexV/*bp14*/, struct t_SW_2DTriangle *bp18) {
	__asm {
		MOV ESI,bp18
		//-- loop on [u] --
		MOV EDI,pTexU

		MOV EAX,TRIANGLE_U_DECIMAL[ESI]
		MOV EBX,TRIANGLE_U_INTEGER[ESI]

C_006BD5B8:
		MOV DWORD PTR [EDI],EBX
		ADD EDI,4
		ADD EAX,TRIANGLE_DU_DX_DECIMAL[ESI]
		ADC EBX,TRIANGLE_DU_DX_INTEGER[ESI]

		SUB width,1
		JG SHORT C_006BD5B8
		//-- loop on [v] --
		MOV EDI,pTexV
		MOV EAX,TRIANGLE_V_DECIMAL[ESI]
		MOV EBX,TRIANGLE_V_INTEGER[ESI]
		XOR ECX,ECX
C_006BD5D7:
		MOV EDX,EBX
		MOV CL,BYTE PTR TRIANGLE_TEXTURE_BIT_WIDTH[ESI]
		SHL EDX,CL
		MOV DWORD PTR [EDI],EDX
		ADD EDI,4
		ADD EAX,TRIANGLE_DV_DX_DECIMAL[ESI]
		ADC EBX,TRIANGLE_DV_DX_INTEGER[ESI]

		SUB height,1
		JG C_006BD5D7
	}
}

//D_009198D0[1] -- [texture arbitrary]
void C_006BD5FD(int width/*bp08*/, int height/*bp0c*/, int *pTexU/*bp10*/, int *pTexV/*bp14*/, struct t_SW_2DTriangle *bp18) {
	struct {
		int pbTex;//local_2
		int local_1;
	}lolo;

	__asm {
		MOV EAX,bp18
		MOV TRIANGLE_SAVE_ESP[EAX],ESP
		MOV ESP,EAX
		//-- --
		StartLineLoop_1

C_006BD629:
		MOV EBX,pTexU
		MOV ECX,pTexV
		MOV EAX,DWORD PTR [ECX]
		ADD ECX,4
		MOV pTexV,ECX
		ADD EAX,TRIANGLE_TEXTURE_ADDRESS[ESP]
		MOV lolo.pbTex,EAX
		MOV EAX,width
		MOV lolo.local_1,EAX

		ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BD64A:
		MOV EAX,lolo.pbTex
		XOR ECX,ECX
		ADD EAX,DWORD PTR [EBX]
		ADD EBX,4
		MOV CL,BYTE PTR [EAX]	;get texture element?
		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		CMP ECX,0
		JE SHORT C_006BD668
		//-- --
		//
		//
		//
		//-- --
		MOV EAX,DWORD PTR [ECX*4+EAX]	;read palette?
		MOV WORD PTR [EDI],AX	;put_pixel
		//
C_006BD668:	//-- BOZO --
		ADD EDI,2
		//

		SUB lolo.local_1,1
		JG SHORT C_006BD64A
		//

		//


		//


		EndLineLoop(C_006BD629, height)

		MOV ESP,TRIANGLE_SAVE_ESP[ESP]
	}
}

//D_009198D0[0] -- [texture arbitrary]
void C_006BD69A(int width/*bp08*/, int height/*bp0c*/, int *pTexU/*bp10*/, int *pTexV/*bp14*/, struct t_SW_2DTriangle *bp18) {
	struct {
		int pbTex;//local_2
		int local_1;
	}lolo;

	__asm {
		MOV EAX,bp18
		MOV TRIANGLE_SAVE_ESP[EAX],ESP
		MOV ESP,EAX
		//-- --
		StartLineLoop_1
		//
C_006BD6C6:
		MOV EBX,pTexU
		MOV ECX,pTexV
		MOV EAX,DWORD PTR [ECX]
		ADD ECX,4
		MOV pTexV,ECX
		ADD EAX,TRIANGLE_TEXTURE_ADDRESS[ESP]
		MOV lolo.pbTex,EAX
		MOV EAX,width
		MOV lolo.local_1,EAX

		ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BD6E7:
		MOV EAX,lolo.pbTex
		XOR ECX,ECX
		ADD EAX,DWORD PTR [EBX]
		ADD EBX,4
		MOV CL,BYTE PTR [EAX]	;get texture element?
		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		//
		//
		//-- --
		//
		//
		//
		//-- --
		MOV EAX,DWORD PTR [ECX*4+EAX]	;read palette?
		MOV WORD PTR [EDI],AX	;put_pixel
		//
		//-- BOZO --
		ADD EDI,2
		//

		SUB lolo.local_1,1
		JG SHORT C_006BD6E7
		//

		//


		//


		EndLineLoop(C_006BD6C6, height)

		MOV ESP,TRIANGLE_SAVE_ESP[ESP]
	}
}

//D_009198D0[3] -- [texture arbitrary]
void C_006BD732(int width/*bp08*/, int height/*bp0c*/, int *pTexU/*bp10*/, int *pTexV/*bp14*/, struct t_SW_2DTriangle *bp18) {
	struct {
		int pbTex;//local_2
		int local_1;
	}lolo;

	__asm {
		MOV EAX,bp18
		MOV TRIANGLE_SAVE_ESP[EAX],ESP
		MOV ESP,EAX
		//-- --
		StartLineLoop_2
		MOV EDX,TRIANGLE_CONSTANT_Z[ESP]
C_006BD772:
		MOV EBX,pTexU
		MOV ECX,pTexV
		MOV EAX,DWORD PTR [ECX]
		ADD ECX,4
		MOV pTexV,ECX
		ADD EAX,TRIANGLE_TEXTURE_ADDRESS[ESP]
		MOV lolo.pbTex,EAX
		MOV EAX,width
		MOV lolo.local_1,EAX
		MOV ESI,TRIANGLE_Z_LINE_START[ESP]
		ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BD797:
		MOV EAX,lolo.pbTex
		XOR ECX,ECX
		ADD EAX,DWORD PTR [EBX]
		ADD EBX,4
		MOV CL,BYTE PTR [EAX]	;get texture element?
		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		CMP ECX,0
		JE SHORT C_006BD7BB
		//-- Z test --
		CMP EDX,DWORD PTR [ESI]
		JA SHORT C_006BD7BB
		MOV DWORD PTR [ESI],EDX
		//-- --
		MOV EAX,DWORD PTR [ECX*4+EAX]	;read palette?
		MOV WORD PTR [EDI],AX	;put_pixel

C_006BD7BB:	//-- BOZO --
		ADD EDI,2
		ADD ESI,4

		SUB lolo.local_1,1
		JG SHORT C_006BD797
		MOV EAX,TRIANGLE_Z_LINE_START[ESP]

		ADD EAX,TRIANGLE_Z_PITCH[ESP]


		MOV TRIANGLE_Z_LINE_START[ESP],EAX


		EndLineLoop(C_006BD772, height)

		MOV ESP,TRIANGLE_SAVE_ESP[ESP]
	}
}

//D_009198D0[2] -- [texture arbitrary]
void C_006BD7FC(int width/*bp08*/, int height/*bp0c*/, int *pTexU/*bp10*/, int *pTexV/*bp14*/, struct t_SW_2DTriangle *bp18) {
	struct {
		int pbTex;//local_2
		int local_1;
	}lolo;

	__asm {
		MOV EAX,bp18
		MOV TRIANGLE_SAVE_ESP[EAX],ESP
		MOV ESP,EAX
		//-- --
		StartLineLoop_2
		MOV EDX,TRIANGLE_CONSTANT_Z[ESP]
C_006BD83C:
		MOV EBX,pTexU
		MOV ECX,pTexV
		MOV EAX,DWORD PTR [ECX]
		ADD ECX,4
		MOV pTexV,ECX
		ADD EAX,TRIANGLE_TEXTURE_ADDRESS[ESP]
		MOV lolo.pbTex,EAX
		MOV EAX,width
		MOV lolo.local_1,EAX
		MOV ESI,TRIANGLE_Z_LINE_START[ESP]
		ADD TRIANGLE_PIXEL_TOTAL_OFFSET[ESP],EAX
C_006BD861:
		MOV EAX,lolo.pbTex
		XOR ECX,ECX
		ADD EAX,DWORD PTR [EBX]
		ADD EBX,4
		MOV CL,BYTE PTR [EAX]	;get texture element?
		MOV EAX,TRIANGLE_PALETTE_ADDRESS[ESP]
		//
		//
		//-- Z test --
		CMP EDX,DWORD PTR [ESI]
		JA SHORT C_006BD880
		MOV DWORD PTR [ESI],EDX
		//-- --
		MOV EAX,DWORD PTR [ECX*4+EAX]	;read palette?
		MOV WORD PTR [EDI],AX	;put_pixel

C_006BD880:	//-- BOZO --
		ADD EDI,2
		ADD ESI,4

		SUB lolo.local_1,1
		JG SHORT C_006BD861
		MOV EAX,TRIANGLE_Z_LINE_START[ESP]

		ADD EAX,TRIANGLE_Z_PITCH[ESP]


		MOV TRIANGLE_Z_LINE_START[ESP],EAX


		EndLineLoop(C_006BD83C, height)

		MOV ESP,TRIANGLE_SAVE_ESP[ESP]
	}
}

//-- SWRENDERFLAG_05 [aligned quad:texture x1] --
//blend mode 4
void (*D_00919880[])(int, int, int, struct t_SW_2DTriangle *) = {
	C_006BC40C,C_006BC367,
	C_006BC586,C_006BC4AC
};
//blend mode 0
void (*D_00919890[])(int, int, int, struct t_SW_2DTriangle *) = {
	C_006BC71C,C_006BC65B,
	C_006BC8CF,C_006BC7D8
};
//blend mode 1, 2, 3
void (*D_009198A0[])(int, int, int, struct t_SW_2DTriangle *) = {
	C_006BCA88,C_006BC9BD,
	C_006BCC4F,C_006BCB4E
};
//-- SWRENDERFLAG_06 [aligned quad:texture x2] --
//blend mode 4
void (*D_009198B0[])(int, int, int, struct t_SW_2DTriangle *) = {
	C_006BCE24,C_006BCD4B,
	C_006BD01D,C_006BCEF8
};
//[unused]another blend mode?
void (*__009198C0[])(int, int, int, struct t_SW_2DTriangle *) = {
	C_006BD23C,C_006BD13D,
	C_006BD46F,C_006BD336
};
//-- SWRENDERFLAG_07 [aligned quad:texture arbitrary] --
//blend mode 4
void (*D_009198D0[])(int, int, int *, int *, struct t_SW_2DTriangle *) = {
	C_006BD69A,C_006BD5FD,
	C_006BD7FC,C_006BD732
};

//used for sprites, font, tiles, ... ?

//render aligned quads?(called by GRAPHIC_1_B4)
int C_006BD8C1(int dwSWRenderFlags/*bp08*/, int dwQuadCount/*bp0c*/, unsigned short *bp10, struct t_dx_rend_vertex_20 *bp14, struct t_aa0 *bp18) {
#pragma pack(1)
	struct {
		//above 14A8; for compiler
		int dwOrgWidth;//bp_14a4
		int dwOrgHeight;//bp_14a0
		float fSomeZ;//bp_149c
		struct t_dx_rend_vertex_20 *pVertexTopLeft;//bp_1498
		float fTexDvDx;//bp_1494
		float fTexDeltaU;//bp_1490
		float fTexDuDx;//bp_148c
		float fTexU0;//bp_1488
		float fTexU1;//bp_1484
		float fTexV0;//bp_1480
		struct tFP_32 bp_147c;
		int dwTexV;//bp_1474
		int dwTexU;//bp_1470
		float fTexDeltaV;//bp_146c
		float fQuadWidth;//bp_1468
		struct t_dx_rend_vertex_20 *pVertexBottomRight;//bp_1464
		float fQuadHeight;//bp_1460
		float fTexV1;//bp_145c
		int i;//bp_1458
		struct t_SW_2DTriangle *bp_1454;
		struct t_SW_ClipInfo bp_1450;
		struct t_SW_TriangleTypeData *bp_143c;
		struct t_SW_VertexRenderData *bp_1438;
		int bp_1434[640];
		int clip;//bp_0a34
		int dwCallbackIndex;//bp_0a30
		int bp_0a2c;
		int dwQuadHeight;//bp_0a28
		struct t_dx_rendi_e4 *bp_0a24;
		void (*bp_0a20)(int, int, int, struct t_SW_2DTriangle *);
		int start_y;//bp_0a1c
		int dwQuadWidth;//bp_0a18
		int start_x;//bp_0a14
		struct t_dx_rend_vertex_20 *bp_0a10;
		void *bp_0a0c;
		struct t_SW_Data *bp_0a08;
		void (*bp_0a04)(int, int, int *, int *, struct t_SW_2DTriangle *);
		int bp_0a00[640];
	}lolo;
#pragma pack()

	lolo.bp_0a08 = &(bp18->f_930->f_00038);
	lolo.bp_143c = &(lolo.bp_0a08->triangle_type_data);
	lolo.bp_1454 = lolo.bp_0a08->f_00188;
	lolo.bp_1438 = lolo.bp_0a08->vertex_render_data;
	lolo.bp_0a0c = lolo.bp_1438->sw_vertex_array;
	lolo.bp_0a24 = bp18->f_944;
	lolo.bp_0a10 = bp14;
	//-- pick render callback --
	lolo.bp_0a2c = 0;
	lolo.dwCallbackIndex = lolo.bp_0a24->f_00[G_DRV_STATE_08];//color_key
	if(dwSWRenderFlags & SWRENDERFLAG_10) {
		;//
	} else {
		lolo.dwCallbackIndex += 2;
	}
	if(dwSWRenderFlags & SWRENDERFLAG_05) {
		switch(lolo.bp_0a24->dwBlendMode) {
			case BLEND_MODE_0:
				lolo.bp_0a20 = D_00919890[lolo.dwCallbackIndex];
				lolo.bp_0a2c = 1;
			break;
			case BLEND_MODE_1: case BLEND_MODE_2: case BLEND_MODE_3:
				lolo.bp_0a20 = D_009198A0[lolo.dwCallbackIndex];
				lolo.bp_0a2c = 1;
			break;
			case BLEND_MODE_4:
				lolo.bp_0a20 = D_00919880[lolo.dwCallbackIndex];
				lolo.bp_0a2c = 1;
			break;
		}//end switch
	} else if(dwSWRenderFlags & SWRENDERFLAG_06) {
		switch(lolo.bp_0a24->dwBlendMode) {
			case BLEND_MODE_0:
			break;
			case BLEND_MODE_4:
				lolo.bp_0a20 = D_009198B0[lolo.dwCallbackIndex];
				lolo.bp_0a2c = 1;
			break;
		}//end switch
	} else if(dwSWRenderFlags & SWRENDERFLAG_07) {
		switch(lolo.bp_0a24->dwBlendMode) {
			case BLEND_MODE_0:
			break;
			case BLEND_MODE_4:
				lolo.bp_0a04 = D_009198D0[lolo.dwCallbackIndex];
				lolo.bp_0a2c = 1;
			break;
		}//end switch
	}
	//-- --
//006BDAA6
	if(lolo.bp_0a2c) {//else 006BE2DA
		for(lolo.i = 0; lolo.i < dwQuadCount; lolo.i ++) {
			lolo.pVertexTopLeft = &(lolo.bp_0a10[0]);
			lolo.pVertexBottomRight = &(lolo.bp_0a10[3]);
			lolo.bp_0a10 += 4;
			//-- x,y,width,height --
			lolo.start_x = C_006BC350(lolo.pVertexTopLeft->x);//(local)float to int
			lolo.start_y = C_006BC350(lolo.pVertexTopLeft->y);//(local)float to int
			lolo.fQuadWidth = lolo.pVertexBottomRight->x - lolo.pVertexTopLeft->x;
			lolo.fQuadHeight = lolo.pVertexBottomRight->y - lolo.pVertexTopLeft->y;
			lolo.dwQuadWidth = C_006BC350(lolo.fQuadWidth);//(local)float to int
			lolo.dwQuadHeight = C_006BC350(lolo.fQuadHeight);//(local)float to int
			//-- --
			if(lolo.dwQuadWidth > 0 && lolo.dwQuadHeight > 0) {//else 006BE2D5
				lolo.clip = C_006BF220(lolo.start_x, lolo.start_y, lolo.dwQuadWidth, lolo.dwQuadHeight, &lolo.bp_1450, bp18);//2D clipping for aligned quads[sw]?
				switch(lolo.clip) {
					case 0://not clipped
						if(dwSWRenderFlags & SWRENDERFLAG_07) {
							lolo.bp_1454->left_x.integer = lolo.start_x;
							lolo.bp_1454->y_start = lolo.start_y;
							lolo.fSomeZ = lolo.pVertexTopLeft->z * lolo.bp_1438->z_resolution;
							C_006BBC24(lolo.fSomeZ, &lolo.bp_147c);//float to fixed_32_32[optimized]?
							lolo.bp_1454->constant_z = lolo.bp_147c.integer + lolo.bp_1438->z_asUnsigned;
							lolo.fTexU0 = lolo.pVertexTopLeft->tu * lolo.bp_1438->float_texture_width;
							lolo.fTexV0 = lolo.pVertexTopLeft->tv * lolo.bp_1438->float_texture_height;
							lolo.fTexU1 = lolo.pVertexBottomRight->tu * lolo.bp_1438->float_texture_width;
							lolo.fTexV1 = lolo.pVertexBottomRight->tv * lolo.bp_1438->float_texture_height;
							lolo.fTexDeltaU = lolo.fTexU1 - lolo.fTexU0;
							lolo.fTexDeltaV = lolo.fTexV1 - lolo.fTexV0;
							lolo.fTexDuDx = lolo.fTexDeltaU / (float)lolo.dwQuadWidth;
							lolo.fTexDvDx = lolo.fTexDeltaV / (float)lolo.dwQuadHeight;
							//
							//
							C_006BBC24(lolo.fTexU0, &(lolo.bp_1454->u));//float to fixed_32_32[optimized]?
							C_006BBC24(lolo.fTexV0, &(lolo.bp_1454->v));//float to fixed_32_32[optimized]?
							C_006BBC24(lolo.fTexDuDx, &(lolo.bp_1454->du_dx));//float to fixed_32_32[optimized]?
							C_006BBC24(lolo.fTexDvDx, &(lolo.bp_1454->dv_dx));//float to fixed_32_32[optimized]?
							C_006BD5A6(lolo.dwQuadWidth, lolo.dwQuadHeight, lolo.bp_1434, lolo.bp_0a00, lolo.bp_1454);//[u,v] interpolation?
							lolo.bp_0a04(lolo.dwQuadWidth, lolo.dwQuadHeight, lolo.bp_1434, lolo.bp_0a00, lolo.bp_1454);
						} else {
							lolo.bp_1454->left_x.integer = lolo.start_x;
							lolo.bp_1454->y_start = lolo.start_y;
							lolo.dwTexU = C_006BC350(lolo.pVertexTopLeft->tu * lolo.bp_1438->float_texture_width);//(local)float to int
							lolo.dwTexV = C_006BC350(lolo.pVertexTopLeft->tv * lolo.bp_1438->float_texture_height);//(local)float to int

							lolo.bp_1454->u.integer = lolo.dwTexU;
							lolo.bp_1454->v.integer = lolo.dwTexV;

							//
							//

							lolo.fSomeZ = lolo.pVertexTopLeft->z * lolo.bp_1438->z_resolution;
							C_006BBC24(lolo.fSomeZ, &lolo.bp_147c);//float to fixed_32_32[optimized]?
							lolo.bp_1454->constant_z = lolo.bp_147c.integer + lolo.bp_1438->z_asUnsigned;
							lolo.bp_0a20(lolo.dwQuadWidth, lolo.dwQuadHeight, lolo.bp_1438->f_44, lolo.bp_1454);
						}
//006BDEEE	goto 006BE2D5
					break;
					case 1: case 2: case 3://partially clipped
						lolo.dwOrgWidth = lolo.dwQuadWidth;
						lolo.dwOrgHeight = lolo.dwQuadHeight;
						lolo.start_x += lolo.bp_1450.dwLeftIncr;
						lolo.dwQuadWidth -= lolo.bp_1450.dwLeftIncr + lolo.bp_1450.dwRightDecr;
						lolo.start_y += lolo.bp_1450.dwTopIncr;
						lolo.dwQuadHeight -= lolo.bp_1450.dwTopIncr + lolo.bp_1450.dwBottomDecr;
						if(lolo.dwQuadWidth > 0 && lolo.dwQuadHeight > 0) {//else 006BE2D5
							if(dwSWRenderFlags & SWRENDERFLAG_07) {//else 006BE190
								lolo.bp_1454->left_x.integer = lolo.start_x;
								lolo.bp_1454->y_start = lolo.start_y;
								lolo.fSomeZ = lolo.pVertexTopLeft->z * lolo.bp_1438->z_resolution;
								C_006BBC24(lolo.fSomeZ, &lolo.bp_147c);//float to fixed_32_32[optimized]?
								lolo.bp_1454->constant_z = lolo.bp_147c.integer + lolo.bp_1438->z_asUnsigned;
								lolo.fTexU0 = lolo.pVertexTopLeft->tu * lolo.bp_1438->float_texture_width;
								lolo.fTexV0 = lolo.pVertexTopLeft->tv * lolo.bp_1438->float_texture_height;
								lolo.fTexU1 = lolo.pVertexBottomRight->tu * lolo.bp_1438->float_texture_width;
								lolo.fTexV1 = lolo.pVertexBottomRight->tv * lolo.bp_1438->float_texture_height;
								lolo.fTexDeltaU = lolo.fTexU1 - lolo.fTexU0;
								lolo.fTexDeltaV = lolo.fTexV1 - lolo.fTexV0;
								lolo.fTexDuDx = lolo.fTexDeltaU / lolo.dwOrgWidth;
								lolo.fTexDvDx = lolo.fTexDeltaV / lolo.dwOrgHeight;
								lolo.fTexU0 += lolo.bp_1450.dwLeftIncr * lolo.fTexDuDx;
								lolo.fTexV0 += lolo.bp_1450.dwTopIncr * lolo.fTexDvDx;
								C_006BBC24(lolo.fTexU0, &(lolo.bp_1454->u));//float to fixed_32_32[optimized]?
								C_006BBC24(lolo.fTexV0, &(lolo.bp_1454->v));//float to fixed_32_32[optimized]?
								C_006BBC24(lolo.fTexDuDx, &(lolo.bp_1454->du_dx));//float to fixed_32_32[optimized]?
								C_006BBC24(lolo.fTexDvDx, &(lolo.bp_1454->dv_dx));//float to fixed_32_32[optimized]?
								C_006BD5A6(lolo.dwQuadWidth, lolo.dwQuadHeight, lolo.bp_1434, lolo.bp_0a00, lolo.bp_1454);//[u,v] interpolation?
								lolo.bp_0a04(lolo.dwQuadWidth, lolo.dwQuadHeight, lolo.bp_1434, lolo.bp_0a00, lolo.bp_1454);
								//goto 006BE2D5
							} else {
								lolo.bp_1454->left_x.integer = lolo.start_x;
								lolo.bp_1454->y_start = lolo.start_y;
								lolo.dwTexU = C_006BC350(lolo.pVertexTopLeft->tu * lolo.bp_1438->float_texture_width);//(local)float to int
								lolo.dwTexV = C_006BC350(lolo.pVertexTopLeft->tv * lolo.bp_1438->float_texture_height);//(local)float to int
								if(dwSWRenderFlags & SWRENDERFLAG_05) {
									lolo.bp_1454->u.integer = lolo.dwTexU + lolo.bp_1450.dwLeftIncr;
									lolo.bp_1454->v.integer = lolo.dwTexV + lolo.bp_1450.dwTopIncr;
								} else {
									lolo.bp_1454->u.integer = lolo.dwTexU + (lolo.bp_1450.dwLeftIncr >> 1);
									lolo.bp_1454->v.integer = lolo.dwTexV + (lolo.bp_1450.dwTopIncr >> 1);
								}
								lolo.fSomeZ = lolo.pVertexTopLeft->z * lolo.bp_1438->z_resolution;
								C_006BBC24(lolo.fSomeZ, &lolo.bp_147c);//float to fixed_32_32[optimized]?
								lolo.bp_1454->constant_z = lolo.bp_147c.integer + lolo.bp_1438->z_asUnsigned;
								lolo.bp_0a20(lolo.dwQuadWidth, lolo.dwQuadHeight, lolo.bp_1438->f_44, lolo.bp_1454);
							}
						}
					break;
				}//end switch
			}
		}//end for
	}

	return lolo.bp_0a2c;
}
