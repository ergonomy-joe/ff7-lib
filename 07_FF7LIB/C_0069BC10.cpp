/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//assembly functions module?(few used, mostly memory related)

#include "../ff7.h"

//kind of memset?
void *C_0069BC10(int bp08, int bp0c, void *bp10) {
	void *local_1;

#if (_MSC_VER < 1500) || !defined(NDEBUG)
	__asm {
		MOV EAX,bp08
		MOV ECX,bp0c
		MOV EDI,bp10

		REP STOSB

		MOV local_1,EDI
	}
#else
	//TODO
#endif

	return local_1;
}

//another memset[unused]?
void *__0069BC2F(int bp08, int bp0c, void *bp10) {
	void *local_1;

	__asm {
		MOV EAX,bp08
		MOV ECX,bp0c
		MOV EDI,bp10

		CMP ECX,0x20
		JLE C_0069BC72
		;-- ECX > 0x20
		MOV EBX,EAX
		SHL EAX,0x10
		MOV AX,BX
		MOV EDX,ECX
		MOV EBX,EDI
		AND EBX,2
		JE C_0069BC5E
		;--
		SUB EDX,2
		MOV [EDI],AX
		ADD EDI,2
C_0069BC5E:
		MOV ECX,EDX
		SHR ECX,2
		REP STOSD
		AND EDX,2
		JE C_0069BC77
		;-- remaining bytes
		MOV [EDI],AX
		ADD EDI,2
		JMP C_0069BC77
C_0069BC72:
		SHR ECX,1
		REP STOSW
C_0069BC77:
		MOV local_1,EDI
	}

	return local_1;
}

//yet another memset[unused]?
void *__0069BC84(int bp08, int bp0c, void *bp10) {
	void *local_1;

	__asm {
		MOV EAX,bp08
		MOV ECX,bp0c
		MOV EDI,bp10

		JCXZ C_0069BCBA
		MOV AH,AL
		TEST EDI,1
		JE C_0069BCA5
		MOV [EDI],AL
		INC EDI
		DEC ECX
C_0069BCA5:
		SHR ECX,1
		JNB C_0069BCB4
		JCXZ C_0069BCAF
		REP STOSW
C_0069BCAF:
		MOV [EDI],AL
		INC EDI
		JMP C_0069BCBA
C_0069BCB4:
		JCXZ C_0069BCBA
		REP STOSW
C_0069BCBA:
		MOV local_1,EDI
	}

	return local_1;
}

//a 24bit memset[unused]?
void *__0069BCC7(unsigned char bp08, unsigned char bp0c, unsigned char bp10, int bp14, void *bp18) {
	void *local_1;

	__asm {
		MOV AH,bp08
		MOV AL,bp0c
		MOV BL,bp10
		MOV ECX,bp14
		MOV EDI,bp18

C_0069BCDD:
		MOV [EDI+0],AH
		MOV [EDI+1],AL
		MOV [EDI+2],BL
		ADD EDI,3
		DEC ECX
		JNE C_0069BCDD
		MOV local_1,EDI
	}

	return local_1;
}

//kind of memsetdw?
void *C_0069BCF8(int bp08, int bp0c, void *bp10) {
	void *local_1;

#if (_MSC_VER < 1500) || !defined(NDEBUG)
	__asm {
		MOV EAX,bp08
		MOV ECX,bp0c
		MOV EDI,bp10

		SHR ECX,2
		REP STOSD

		MOV local_1,EDI
	}
#else
	//TODO
#endif

	return local_1;
}

//some "fast" memcpy?
//(used mainly by submarine)
void C_0069BD1A(int bp08, void *bp0c, void *bp10) {
#if (_MSC_VER < 1500) || !defined(NDEBUG)
	__asm {
		MOV ECX,bp08
		MOV EDI,bp0c
		MOV ESI,bp10

		CMP ECX,0x20
		JLE C_0069BD50
		;-- ECX > 0x20
		MOV EDX,ECX
		MOV EBX,EDI
		AND EBX,3
		JE C_0069BD42
		;--
		NEG EBX
		ADD EBX,4
		SUB EDX,EBX
		MOV ECX,EBX
		REP MOVSB
C_0069BD42:	;--
		MOV ECX,EDX
		SHR ECX,2
		REP MOVSD
		AND EDX,3
		JE C_0069BD52
		;-- remaining bytes
		MOV ECX,EDX
C_0069BD50:
		REP MOVSB
C_0069BD52:
	}
#else
	//TODO
#endif
}

//another memcpy[unused]?
void __0069BD57(int bp08, void *bp0c, void *bp10) {
	__asm {
		MOV ECX,bp08
		MOV EDI,bp0c
		MOV ESI,bp10

		CMP ECX,0x20
		JLE C_0069BD89
		;-- ECX > 0x20
		MOV EDX,ECX
		MOV EBX,EDI
		AND EBX,2
		JE C_0069BD79
		;-- destination is not word-aligned
		SUB EDX,2
		MOVSW
C_0069BD79:
		MOV ECX,EDX
		SHR ECX,2
		REP MOVSD
		AND EDX,2
		JE C_0069BD8E
		;-- remaining bytes
		MOVSW
		JMP C_0069BD8E
C_0069BD89:
		SHR ECX,1
		REP MOVSW
C_0069BD8E:
	}
}

void __0069BD93(int bp08, void *bp0c, void *bp10) {
	__asm {
		MOV ECX,bp08
		MOV EDI,bp0c
		MOV ESI,bp10

		SHR ECX,2
		REP MOVSD
	}
}

void __0069BDAC(int bp08, void *bp0c, void *bp10) {
	__asm {
		MOV ECX,bp08
		MOV EDI,bp0c
		MOV ESI,bp10


		REP MOVSD
	}
}

//unused bitblt(1)?[BYTE]
void *__0069BDC2(int bp08, int bp0c, int bp10, int bp14, void *bp18) {
	void *local_1;

	__asm {
		MOV EAX,bp08
		MOV EBX,bp0c
		MOV EDX,bp10
		MOV ESI,bp14
		MOV EDI,bp18


C_0069BDD8:
		MOV ECX,EBX
		REP STOSB
		ADD EDI,ESI
		DEC EDX
		JNE C_0069BDD8

		MOV local_1,EDI
	}

	return local_1;
}

//unused bitblt(1)?[WORD]
void *__0069BDEE(int bp08, int bp0c, int bp10, int bp14, void *bp18) {
	void *local_1;

	__asm {
		MOV EAX,bp08
		MOV EBX,bp0c
		MOV EDX,bp10
		MOV ESI,bp14
		MOV EDI,bp18

		SHR EBX,1
C_0069BE06:
		MOV ECX,EBX
		REP STOSW
		ADD EDI,ESI
		DEC EDX
		JNE C_0069BE06

		MOV local_1,EDI
	}

	return local_1;
}

void *__0069BE1D(unsigned char bp08, unsigned char bp0c, unsigned char bp10, int bp14, int bp18, void *bp1c, void *bp20) {
	void *local_1;

	__asm {
		MOV AH,bp08
		MOV AL,bp0c
		MOV BL,bp10
		MOV ECX,bp14
		MOV EDX,bp18
		MOV ESI,bp1c
		MOV EDI,bp20

		PUSH EBP
		MOV EBP,ECX
C_0069BE3C:
		MOV ECX,EBP
C_0069BE3E:
		MOV [EDI+0],AH
		MOV [EDI+1],AL
		MOV [EDI+2],BL
		ADD EDI,3
		DEC ECX
		JNE C_0069BE3E
		ADD EDI,ESI
		DEC EDX
		JNE C_0069BE3C
		POP EBP

		MOV local_1,EDI
	}

	return local_1;
}

//{used by GRAPHIC_1_14 and "z.cpp"}
//kind of memsetdw(2)?
void *C_0069BE5F(int bp08, int width_in_bytes/*bp0c*/, int height/*bp10*/, int pitch_incr/*bp14*/, void *bp18) {
	void *local_1;

#if (_MSC_VER < 1500) || !defined(NDEBUG)
	__asm {
		MOV EAX,bp08
		MOV EBX,width_in_bytes
		MOV EDX,height
		MOV ESI,pitch_incr
		MOV EDI,bp18

		SHR EBX,2
C_0069BE78:
		MOV ECX,EBX
		REP STOSD
		ADD EDI,ESI
		DEC EDX
		JNE C_0069BE78

		MOV local_1,EDI
	}
#else
	//TODO
#endif

	return local_1;
}

//unused bitblt(2)?[BYTE]
void *__0069BE8E(int bp08, int bp0c, int bp10, int bp14, void *bp18, void *bp1c) {
	void *local_1;

	__asm {
		MOV ECX,bp08
		MOV EDX,bp0c
		MOV EAX,bp10
		MOV EBX,bp14
		MOV ESI,bp18
		MOV EDI,bp1c

		PUSH EBP

		MOV EBP,ECX
C_0069BEAA:
		MOV ECX,EBP
		REP MOVSB
		ADD ESI,EAX
		ADD EDI,EBX
		DEC EDX
		JNE C_0069BEAA
		POP EBP

		MOV local_1,ESI
	}

	return local_1;
}

//unused bitblt(2)?[WORD]
void *__0069BEC3(int bp08, int bp0c, int bp10, int bp14, void *bp18, void *bp1c) {
	void *local_1;

	__asm {
		MOV ECX,bp08
		MOV EDX,bp0c
		MOV EAX,bp10
		MOV EBX,bp14
		MOV ESI,bp18
		MOV EDI,bp1c

		PUSH EBP
		SHR ECX,1
		MOV EBP,ECX
C_0069BEE1:
		MOV ECX,EBP
		REP MOVSW
		ADD ESI,EAX
		ADD EDI,EBX
		DEC EDX
		JNE C_0069BEE1
		POP EBP

		MOV local_1,ESI
	}

	return local_1;
}

//some bitblt(2)?[DWORD]
void *C_0069BEFB(int width_in_bytes/*bp08*/, int height/*bp0c*/, int src_pitch_incr/*bp10*/, int dst_pitch_incr/*bp14*/, void *bp18/*src buffer*/, void *bp1c/*dst buffer*/) {
	void *local_1;

#if (_MSC_VER < 1500) || !defined(NDEBUG)
	__asm {
		MOV ECX,width_in_bytes
		MOV EDX,height
		MOV EAX,src_pitch_incr
		MOV EBX,dst_pitch_incr
		MOV ESI,bp18
		MOV EDI,bp1c

		PUSH EBP
		SHR ECX,2
		MOV EBP,ECX
C_0069BF1A:
		MOV ECX,EBP
		REP MOVSD
		ADD ESI,EAX
		ADD EDI,EBX
		DEC EDX
		JNE C_0069BF1A
		POP EBP

		MOV local_1,ESI
	}
#else
	//TODO
#endif

	return local_1;
}

//returns dwValue * 3
int __0069BF33(int dwValue/*bp08*/) {
	int local_1;

	__asm {
		MOV EAX,dwValue
		LEA EAX,[EAX*2+EAX]
		MOV local_1,EAX
	}

	return local_1;
}

//returns dwValue | (dwValue << 8) | (dwValue << 16) | (dwValue << 24)
int __0069BF4D(int bp08) {
	int local_1;

	__asm {
		MOV EAX,bp08
		MOV AH,AL
		MOV ECX,EAX
		SHL EAX,16
		OR EAX,ECX
		MOV local_1,EAX
	}

	return local_1;
}

//returns dwValue | (dwValue << 16)
int C_0069BF6D(int bp08) {
	int local_1;

#if (_MSC_VER < 1500) || !defined(NDEBUG)
	__asm {
		MOV EAX,bp08
		MOV ECX,EAX
		SHL EAX,16
		OR EAX,ECX
		MOV local_1,EAX
	}
#else
	local_1 = bp08 | (bp08 << 16);
#endif

	return local_1;
}
