/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" -- some gradient(for unused function)

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
//compute some gradient[only called by unused function]?
void C_006BC2E0(int bp08, int *bp0c, struct t_SW_2DTriangle *bp10) {
#pragma pack(1)
	struct {
		struct tFP_32 local_4;
		struct tFP_32 local_2;
	}lolo;
#pragma pack()

	__asm {
		XOR EAX,EAX

		MOV ESI,bp10
		MOV EDI,bp0c
		MOV EBX,bp08
		//-- --
		MOV lolo.local_2.integer,EAX
		MOV lolo.local_2.decimal,EAX
		//-- --
		MOV lolo.local_4.decimal,EAX
		MOV lolo.local_4.integer,EAX
		//-- --
		JMP C_006BC336
C_006BC302:
		//-- lolo.local_2 += bp10->du_dx
		MOV ECX,lolo.local_2.integer
		MOV EAX,lolo.local_2.decimal
		ADD ECX,TRIANGLE_DU_DX_DECIMAL[ESI]
		ADC EAX,TRIANGLE_DU_DX_INTEGER[ESI]
		MOV lolo.local_2.integer,ECX
		MOV lolo.local_2.decimal,EAX
		//-- lolo.local_4 += bp10->dv_dx
		MOV ECX,lolo.local_4.decimal
		MOV EDX,lolo.local_4.integer
		ADD ECX,TRIANGLE_DV_DX_DECIMAL[ESI]
		ADC EDX,TRIANGLE_DV_DX_INTEGER[ESI]
		MOV lolo.local_4.decimal,ECX
		MOV lolo.local_4.integer,EDX
		//-- EAX += lolo.local_4.integer << bp10->textute_bit_width
		MOV CL,BYTE PTR TRIANGLE_TEXTURE_BIT_WIDTH[ESI]
		SHL EDX,CL
		ADD EAX,EDX
C_006BC336:
		MOV DWORD PTR [EDI],EAX
		ADD EDI,4
		DEC EBX
		JG C_006BC302
	}
}
