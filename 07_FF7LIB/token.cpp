/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\token\\token.cpp"

#include "../ff7.h"

//token:count char in string
int C_006B35D0(char bp08, const char *bp0c) {
	struct {
		int i;//local_3
		int local_2;
		int local_1;
	}lolo;

	lolo.local_1 = 0;
	lolo.local_2 = strlen(bp0c);
	for(lolo.i = 0; lolo.i < lolo.local_2; lolo.i ++) {
		if(bp08 == bp0c[lolo.i])
			lolo.local_1 ++;
	}

	return lolo.local_1;
}

//token:first char in string?
int C_006B362E(char bp08, const char *bp0c) {
	struct {
		int i;//local_3
		int local_2;
		int local_1;
	}lolo;

	lolo.local_1 = -1;
	lolo.local_2 = strlen(bp0c);
	for(lolo.i = 0; lolo.i < lolo.local_2; lolo.i ++) {
		if(bp08 == bp0c[lolo.i]) {
			lolo.local_1 = lolo.i;
			break;
		}
	}

	return lolo.local_1;
}

//token:read HEX
int C_006B368B(int dwSkip_0x/*bp08*/, const char *bp0c) {
	struct {
		int i;//local_7
		int local_6;
		int dwLen;//local_5
		int dwValue;//local_4
		int local_3;
		char local_2;
		int local_1;
	}lolo;

	lolo.dwValue = 0;
	lolo.dwLen = strlen(bp0c);
	lolo.local_6 = 0;
	if(dwSkip_0x)
		lolo.local_6 = 2;
	if(lolo.dwLen > 0) {
		lolo.local_3 = 1;
		for(lolo.i = lolo.dwLen - 1; lolo.i >= lolo.local_6; lolo.i --) {
			lolo.local_2 = bp0c[lolo.i];
			if(isdigit(lolo.local_2))
				lolo.local_1 = lolo.local_2 - '0';
			else
				lolo.local_1 = toupper(lolo.local_2) - 'A' + 10;
			lolo.dwValue += lolo.local_1 * lolo.local_3;
			lolo.local_3 <<= 4;
		}//end for
	}

	return lolo.dwValue;
}

//token:calls "atof"?
float C_006B3745(const char *bp08) {
	return (float)atof(bp08);
}

//token:calls "atoi"?
int C_006B375C(const char *bp08) {
	return atoi(bp08);
}

//token:release?
void C_006B376D(struct t_token_14 *bp08) {
	if(bp08) {
		mem_free(bp08->ppToken, __FF7FILE__, 0x6c);
		mem_free(bp08->pText, __FF7FILE__, 0x6d);
		mem_free(bp08, __FF7FILE__, 0x6e);
	}
}

//token:alloc?
struct t_token_14 *C_006B37B7(void (*bp08)(int, char*), struct t_file_10 *pLocator/*bp0c*/, const char *bp10) {
	struct {
		int dwHasError;//local_8
		struct t_token_14 *local_7;
		int i;//local_6
		int dwTokenCount;//local_5
		char *pText_bis;//local_4
		int dwLength;//local_3
		int dwExtraCount;//local_2
		char *pText;//local_1
	}lolo;

	lolo.dwHasError = 1;
	lolo.local_7 = (struct t_token_14 *)mem_calloc(1, sizeof(struct t_token_14), __FF7FILE__, 0x7e);
	if(lolo.local_7) {
		lolo.dwExtraCount = 1;
		lolo.pText = (char *)C_0068295F(pLocator, lolo.dwExtraCount, &lolo.dwLength, bp10);//file:...
		if(lolo.pText && lolo.dwLength > 0) {//else 006B39AE
			lolo.local_7->dwLength = lolo.dwLength;
			lolo.local_7->pText = lolo.pText;
			lolo.local_7->f_10 = bp08;
			lolo.pText_bis = lolo.pText;
			lolo.pText_bis[lolo.dwLength] = 0;
			//-- tokenizer callback --
			if(bp08)
				bp08(lolo.dwLength, lolo.pText_bis);
			//-- tokenize with space --
			for(lolo.i = 0; lolo.i < lolo.dwLength; lolo.i ++) {
				if(isspace(lolo.pText_bis[lolo.i]))
					lolo.pText_bis[lolo.i] = 0;
			}
			//-- count tokens --
			lolo.i = 0;
			lolo.dwTokenCount = 0;
			while(lolo.i <= lolo.dwLength) {
				while(lolo.i <= lolo.dwLength && lolo.pText_bis[lolo.i] == 0)
					lolo.i ++;
				if(lolo.i < lolo.dwLength) 
					lolo.dwTokenCount ++;
				while(lolo.i <= lolo.dwLength && lolo.pText_bis[lolo.i])
					lolo.i ++;
			}
			lolo.local_7->dwTokenCount = lolo.dwTokenCount;
			lolo.local_7->ppToken = (char **)mem_calloc(lolo.dwTokenCount, sizeof(char *), __FF7FILE__, 0xb2);
			//-- gather tokens --
			lolo.i = 0;
			lolo.dwTokenCount = 0;
			while(lolo.i <= lolo.dwLength) {
				while(lolo.i <= lolo.dwLength && lolo.pText_bis[lolo.i] == 0)
					lolo.i ++;
				if(lolo.i < lolo.dwLength) {
					lolo.local_7->ppToken[lolo.dwTokenCount] = &(lolo.pText_bis[lolo.i]);
					lolo.dwTokenCount ++;
				}
				while(lolo.i <= lolo.dwLength && lolo.pText_bis[lolo.i])
					lolo.i ++;
			}
			//-- --
			if(lolo.dwTokenCount == lolo.local_7->dwTokenCount)
				lolo.dwHasError = 0;
			//-- --
		}
		if(lolo.dwHasError) {
			C_006B376D(lolo.local_7);//token:release?
			lolo.local_7 = 0;
		}
	}

	return lolo.local_7;
}

//token:alloc(2)?
struct t_token_14 *C_006B39CE(void (*bp08)(int, char*), const char *bp0c) {
	struct t_file_10 sLocator;

	file_initLocator(0/*READ*/, &sLocator);

	return C_006B37B7(bp08, &sLocator, bp0c);//token:alloc?
}

//token:get integer?
int C_006B39FA(int bp08, struct t_token_14 *bp0c) {
	int local_1;
	
	local_1 = 0;
	if(bp0c && bp08 >= 0 && bp08 < bp0c->dwTokenCount)
		local_1 = atoi(bp0c->ppToken[bp08]);

	return local_1;
}

//token:get float?
float C_006B3A3A(int bp08, struct t_token_14 *bp0c) {
	float local_1;
	
	local_1 = 0;
	if(bp0c && bp08 >= 0 && bp08 < bp0c->dwTokenCount)
		local_1 = C_006B3745(bp0c->ppToken[bp08]);

	return local_1;
}

//token:get token?
char *C_006B3A7A(int bp08, struct t_token_14 *bp0c) {
	char *local_1 = "";//D_00DB2D3C

	if(bp0c && bp08 >= 0 && bp08 < bp0c->dwTokenCount)
		local_1 = bp0c->ppToken[bp08];

	return local_1;
}

//(callback)
void C_006B3AB1(int dwLength/*bp08*/, char *bp0c) {
	int i;

	for(i = 0; i < dwLength; i ++) {
		if(bp0c[i] == ',')
			bp0c[i] = 0;
	}
}

//(unused callback)
void __006B3AEC(int dwLength/*bp08*/, char *bp0c) {
	int i;

	for(i = 0; i < dwLength; i ++) {
		if(bp0c[i] == ',')
			bp0c[i] = 0;
		if(bp0c[i] == '=')
			bp0c[i] = 0;
	}
}

//token:serialize something?[used by shp]
char *C_006B3B3E(void (*bp08)(int, char*), int *pdwCount/*bp0c*/, const char *szFileName/*bp10*/) {
	struct {
		int dwCount;//local_9
		int i;//local_8
		int dwOpenBrace;//local_7
		int dwIndex;//local_6
		int dwBraceStop;//local_5
		char *local_4;
		int dwBraceStart;//local_3
		struct t_token_14 *local_2;
		char *local_1;
	}lolo;

	lolo.local_1 = 0;
	lolo.local_2 = C_006B39CE(bp08, szFileName);//token:alloc(2)?
	if(lolo.local_2) {
		lolo.dwOpenBrace = 0;
		lolo.dwCount = 0;
		lolo.dwBraceStart = 0;
		lolo.dwBraceStop = 0;
		for(lolo.i = 0; lolo.i < lolo.local_2->dwTokenCount; lolo.i ++) {
			lolo.local_4 = C_006B3A7A(lolo.i, lolo.local_2);//token:get token?
			if(lolo.local_4[0] == '{') {
				lolo.dwBraceStart = lolo.i + 1;
				lolo.dwOpenBrace = 1;
			} else if(lolo.dwOpenBrace) {
				if(lolo.local_4[0] == '}') {
					lolo.dwBraceStop = lolo.i;
					break;
				}
				if(lolo.local_4[0] != ',')
					lolo.dwCount ++;
			}
		}//end for
		*pdwCount = lolo.dwCount;
		lolo.local_1 = (char *)mem_calloc(lolo.dwCount, sizeof(char), __FF7FILE__, 0x16c);
		if(lolo.local_1) {//else 006B3C87
			lolo.dwIndex = 0;
			for(lolo.i = lolo.dwBraceStart; lolo.i < lolo.dwBraceStop; lolo.i ++) {
				lolo.local_4 = C_006B3A7A(lolo.i, lolo.local_2);//token:get token?
				if(lolo.local_4[0] != ',') {
					lolo.local_1[lolo.dwIndex] = C_006B368B(1, lolo.local_4);//token:read HEX
					lolo.dwIndex ++;
				}
			}
		}
		C_006B376D(lolo.local_2);//token:release?
	}

	return lolo.local_1;
}
