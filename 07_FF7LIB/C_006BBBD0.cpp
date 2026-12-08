/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" -- some fixed_32_32<->float conversions?

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
//float to fixed_32_32[unused]?
void __006BBBD0(float bp08, struct tFP_32 *bp0c) {
	int local_1;

	bp0c->integer = 0;
	bp0c->decimal = 0;
	bp08 *= 65536.0f;

	fFloat2Int(local_1, bp08);
	FKMB(int, bp0c, 0x02) = local_1;//???
	if(local_1 < 0)
		bp0c->integer |= 0xffff0000;
}

//float to fixed_32_32[optimized]?
void C_006BBC24(float bp08, struct tFP_32 *bp0c) {
#if 0	//to detect some overflow
	float t = (float)0x80000000L;
	if(_finite(bp08))
	if(bp08 >= t) {
		int a;
		a = 0;
		//bp08 = 1.0f;
	}
#endif
	__asm {
		JMP C_006BBC30
		align 16
C_006BBC30:
		//
		MOV EDI,bp0c
		MOV ESI,bp08

		MOV EAX,ESI
		MOV ECX,ESI
		AND EAX,0x007FFFFF	;mantissa
		AND ECX,0x7F800000
		OR EAX,0x00800000	;bit 23 is not stored: set to 1
		SHR ECX,23
		SUB ECX,(150 - 32)	;exponent
		JGE C_006BBC63

		NEG ECX
		XOR EDX,EDX
		CMP ECX,32
		JGE C_006BBC5F

		SHR EAX,CL
		JMP C_006BBC83
C_006BBC5F:
		XOR EAX,EAX
		JMP C_006BBC83
C_006BBC63:
		XOR EDX,EDX
		CMP ECX,32
		JGE C_006BBC71

		SHLD EDX,EAX,CL
		SHL EAX,CL
		JMP C_006BBC83
C_006BBC71:
		SUB ECX,32

		CMP ECX,32
		JGE C_006BBC81

		SHL EAX,CL
		MOV EDX,EAX
		XOR EAX,EAX
		JMP C_006BBC83
C_006BBC81:
		XOR EAX,EAX
C_006BBC83:
		//sign
		AND ESI,0x80000000
		JE C_006BBC92
		NEG EDX
		NEG EAX
		SBB EDX,0
C_006BBC92:
		//
		MOV [EDI]tFP_32.decimal,EAX
		MOV [EDI]tFP_32.integer,EDX
	}
}

#define L_SHR(integer, decimal, sh) \
	__asm MOV CL,BYTE PTR (sh) \
	__asm MOV EAX,decimal \
	__asm XOR EDX,EDX \
	__asm SHR EAX,CL \
	__asm MOV decimal,EAX \
	__asm MOV integer,EDX

#define L_SHL_1(integer, decimal, sh) \
	__asm MOV CL,BYTE PTR (sh) \
	__asm MOV EAX,decimal \
	__asm XOR EDX,EDX \
	__asm SHLD EDX,EAX,CL \
	__asm SHL EAX,CL \
	__asm MOV decimal,EAX \
	__asm MOV integer,EDX

#define L_SHL_2(integer, decimal, sh) \
	__asm MOV CL,BYTE PTR (sh) \
	__asm MOV EAX,decimal \
	__asm SHL EAX,CL \
	__asm MOV decimal,0 \
	__asm MOV integer,EAX \

#define L_NEG(integer, decimal) \
	__asm MOV EAX,decimal \
	__asm MOV EDX,integer \
	__asm NEG EDX \
	__asm NEG EAX \
	__asm SBB EDX,0 \
	__asm MOV decimal,EAX \
	__asm MOV integer,EDX

//float to fixed_32_32?
void __006BBC9C(float bp08, struct tFP_32 *bp0c) {
	struct {
		int dwMantissa;//local_5
		unsigned dwSrcAsUnsigned;//local_4
		int dwDstIntegerPart;//local_3
		union {
			float fl;
			unsigned un;
		} src_value;//local_2
		int dwExponent;//local_1
	}lolo;

	lolo.src_value.fl = bp08;
	lolo.dwSrcAsUnsigned = lolo.src_value.un;
	lolo.dwMantissa = lolo.dwSrcAsUnsigned & 0x007fffff;
	lolo.dwMantissa |= 0x00800000;//bit 23 is not stored: set to 1
	lolo.dwExponent = ((lolo.dwSrcAsUnsigned & 0x7f800000) >> 23) - (150 - 32);
	if(lolo.dwExponent < 0) {//else 006BBD10
		lolo.dwExponent = -lolo.dwExponent;
		if(lolo.dwExponent < 32) {//else 006BBD00
			L_SHR(lolo.dwDstIntegerPart, lolo.dwMantissa, lolo.dwExponent);
		} else {
			lolo.dwDstIntegerPart = 0;
			lolo.dwMantissa = 0;
		}
	} else {
		if(lolo.dwExponent < 32) {
			L_SHL_1(lolo.dwDstIntegerPart, lolo.dwMantissa, lolo.dwExponent);
		} else {
			lolo.dwExponent -= 32;
			if(lolo.dwExponent < 32) {
				L_SHL_2(lolo.dwDstIntegerPart, lolo.dwMantissa, lolo.dwExponent);
			} else {
				lolo.dwDstIntegerPart = 0;
				lolo.dwMantissa = 0;
			}
		}
	}
	//-- sign --
	if(lolo.dwSrcAsUnsigned & 0x80000000) {
		L_NEG(lolo.dwDstIntegerPart, lolo.dwMantissa);
	}
	//-- --
	bp0c->integer = lolo.dwDstIntegerPart;
	bp0c->decimal = lolo.dwMantissa;
}

//negate fixed_32_32?
void C_006BBD94(struct tFP_32 *bp08) {
	__asm MOV EBX,bp08
	L_NEG([EBX]tFP_32.integer, [EBX]tFP_32.decimal);
}
