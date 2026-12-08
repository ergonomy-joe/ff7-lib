/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\mem\\mem.cpp"

#include "../ff7.h"

////////////////////////////////////////
struct t_mem_18 {//size 0x18
	/*00*/int dwCount;
	/*04*/int dwSize;
	/*08*/int dwSourceLine;
	/*0c*/const char *pSourceFile;
	/*10*/void *pPtr;//actual memory
	/*14*/void *f_14;//header
};

struct tMem {//size 8
	/*00*/int f_00;//debug on/off flag?
	/*04*/struct t_list_List *f_04;//blocks list
};
////////////////////////////////////////
struct tMem D_00D8D480;

struct tMem *D_0090A838 = &D_00D8D480;
////////////////////////////////////////
void __0065FAC0(struct tMem *bp08) {
	if(bp08) {
		C_0069B131(&bp08->f_04);//list:free list[3]?
		free(bp08);
	}
}

struct tMem *__0065FAE6() {
	struct tMem *local_1;
	
	local_1 = (struct tMem *)mem_calloc(1, sizeof(struct tMem), __FF7FILE__, 0x28);
	if(local_1)
		local_1->f_00 = 1;

	return local_1;
}

void __0065FB16(int bp08, struct tMem *bp0c) {
	if(bp0c) {
		bp0c->f_00 = bp08;
	}
}

//(callback)
void C_0065FB29(void *bp08) {
	if(bp08)
		free(bp08);
}

/*0065FB40*/void mem_free(void *bp08, const char *bp0c, int bp10) {
	struct {
		int i;//local_58
		struct t_mem_18 *local_57;
		unsigned char *local_56;
		unsigned char *local_55;
		struct t_mem_18 *local_54;
		struct t_list_Node *local_53;
		int success;//local_52
		struct t_list_List *local_51;
		char bp_c8[200];
	} lolo;

	if(bp08) {
		if(D_0090A838 && D_0090A838->f_00) {//else 0065FD91
			if(D_0090A838->f_04) {//else 0065FD8F
				lolo.success = 0;
				lolo.local_51 = D_0090A838->f_04;
				lolo.local_53 = lolo.local_51->pHead;
				while(lolo.local_53) {
					lolo.local_54 = (struct t_mem_18 *)lolo.local_53->pData;
					if(lolo.local_54->pPtr == bp08) {//else 0065FD44
						lolo.local_57 = (struct t_mem_18 *)lolo.local_54->f_14;
						lolo.local_56 = (unsigned char *)lolo.local_57;
						lolo.local_55 = (unsigned char *)lolo.local_57 + 0x10 + lolo.local_54->dwCount * lolo.local_54->dwSize;
						for(lolo.i = 0; lolo.i < 0x10; lolo.i ++) {
							if(lolo.local_56[lolo.i] != lolo.i + 'M') {
								sprintf(lolo.bp_c8, "MEMORY ERROR: MEMORY HEADER CORRUPTED %d %d :MEMORY POINTER %p IN FILE %s LINE %d \n", lolo.i, lolo.local_56[lolo.i], bp08, bp0c, bp10);
								dx_dbg_puts(lolo.bp_c8);
								break;
							}
							if(lolo.local_55[lolo.i] != lolo.i + 'M') {
								sprintf(lolo.bp_c8, "MEMORY ERROR: MEMORY FOOTER CORRUPTED %d %d :MEMORY POINTER %p IN FILE %s LINE %d \n", lolo.i, lolo.local_55[lolo.i], bp08, bp0c, bp10);
								dx_dbg_puts(lolo.bp_c8);
								break;
							}
						}
						free(lolo.local_54->f_14);
						C_0069B240(lolo.local_53->pData, D_0090A838->f_04);//list:remove element from content?
						lolo.success = 1;
						break;
					}
					lolo.local_53 = lolo.local_53->pNext;
				}
				if(lolo.success == 0) {//else 0065FD8F
					sprintf(lolo.bp_c8, "MEMORY ERROR: TRIED TO FREE UNALLOCATED MEMORY POINTER %p IN FILE %s LINE %d \n", bp08, bp0c, bp10);
					dx_dbg_puts(lolo.bp_c8);
				}
			}
		} else {
			free(bp08);
		}
	}
}

//[static]mem:error
/*<moved>*/static void C_0065FF19(int dwCount, int dwSize, const char *pSourceFile, int dwSourceLine) {
	char local_50[200];

	sprintf(local_50, "MEMORY ERROR: COULD NOT ALLOCATE MEMORY IN FILE %s LINE %d SIZE %d * %d \n", pSourceFile, dwSourceLine, dwCount, dwSize);
	dx_dbg_puts(local_50);
}

/*0065FDA1*/void *mem_malloc(int size/*bp08*/, const char *pSourceFile, int dwSourceLine) {
	struct {
		int i;//local_7
		char *local_6;
		char *local_5;
		struct t_mem_18 *pNode;
		unsigned char *local_3;
		void *local_2;
		//
		void *pRet;
	} lolo;

	if(D_0090A838 && D_0090A838->f_00) {//else 0065FEE7
		//
		lolo.pRet = malloc(size + 0x10 + 0x10);
		if(lolo.pRet) {//else 0065FECF
			//
			if(D_0090A838->f_04 == 0)
				D_0090A838->f_04 = C_0069B074((void (*)(void *))C_0065FB29);//list:create list[1]?
			lolo.local_2 = malloc(sizeof(struct t_mem_18));
			lolo.pNode = (struct t_mem_18 *)lolo.local_2;
			if(lolo.pNode) {//else 0065FECD
				lolo.local_3 = (unsigned char *)lolo.pRet;
				lolo.pNode->dwCount = 1;
				lolo.pNode->dwSize = size;
				lolo.pNode->dwSourceLine = dwSourceLine;
				lolo.pNode->pSourceFile = pSourceFile;
				lolo.pNode->pPtr = lolo.local_3 + 0x10;
				lolo.pNode->f_14 = lolo.pRet;
				lolo.local_6 = (char *)lolo.local_3;
				lolo.local_5 = lolo.pNode->dwCount * lolo.pNode->dwSize + (char *)lolo.local_3 + 0x10;
				for(lolo.i = 0; lolo.i < 0x10; lolo.i ++) {
					lolo.local_6[lolo.i] = lolo.i + 'M';
					lolo.local_5[lolo.i] = lolo.i + 'M';
				}
				lolo.pRet = lolo.pNode->pPtr;
				C_0069B1CF(lolo.local_2, D_0090A838->f_04);//list:add element(2)(add to tail)?
			}
		} else {
			C_0065FF19(1, size, pSourceFile, dwSourceLine);//[static]mem:error
		}
	} else {
		lolo.pRet = malloc(size);
		if(lolo.pRet == 0)
			C_0065FF19(1, size, pSourceFile, dwSourceLine);//[static]mem:error
	}

	return lolo.pRet;
}

//<moved>C_0065FF19

/*0065FF59*/void *mem_calloc(int num/*bp08*/, int size/*bp0c*/, const char *pSourceFile, int dwSourceLine) {
	struct {
		int i;//local_8
		char *local_7;
		char *local_6;
		struct t_mem_18 *pNode;
		unsigned char *local_4;
		void *local_3;
		int local_2;
		void *pRet;
	} lolo;

	if(D_0090A838 && D_0090A838->f_00) {//else 006600BA
		lolo.local_2 = num * size + 0x10 + 0x10;
		lolo.pRet = malloc(lolo.local_2);
		if(lolo.pRet) {//else 006600A0
			C_006600F2(lolo.local_2, lolo.pRet);//mem:ZeroMem
			if(D_0090A838->f_04 == 0)
				D_0090A838->f_04 = C_0069B074((void (*)(void *))C_0065FB29);//list:create list[1]?
			lolo.local_3 = malloc(sizeof(struct t_mem_18));
			lolo.pNode = (struct t_mem_18 *)lolo.local_3;
			if(lolo.pNode) {//else 0066009E
				lolo.local_4 = (unsigned char *)lolo.pRet;
				lolo.pNode->dwCount = num;
				lolo.pNode->dwSize = size;
				lolo.pNode->dwSourceLine = dwSourceLine;
				lolo.pNode->pSourceFile = pSourceFile;
				lolo.pNode->pPtr = lolo.local_4 + 0x10;
				lolo.pNode->f_14 = lolo.pRet;
				lolo.local_7 = (char *)lolo.local_4;
				lolo.local_6 = lolo.pNode->dwCount * lolo.pNode->dwSize + (char *)lolo.local_4 + 0x10;
				for(lolo.i = 0; lolo.i < 0x10; lolo.i ++) {
					lolo.local_7[lolo.i] = lolo.i + 'M';
					lolo.local_6[lolo.i] = lolo.i + 'M';
				}
				lolo.pRet = lolo.pNode->pPtr;
				C_0069B1CF(lolo.local_3, D_0090A838->f_04);//list:add element(2)(add to tail)?
			}
		} else {
			C_0065FF19(num, size, pSourceFile, dwSourceLine);//[static]mem:error
		}
	} else {
		lolo.pRet = calloc(num, size);
		if(lolo.pRet == 0)
			C_0065FF19(num, size, pSourceFile, dwSourceLine);//[static]mem:error
	}

	return lolo.pRet;
}

//mem:ZeroMem
void C_006600F2(int bp08, void *bp0c) {
	memset(bp0c, 0, bp08);
}

//note:use of inner classes adds to visibility but doesn't fix
//the order problem in .rdata
////////////////////////////////////////
//verbose
void C_0066010F(struct tMem *bp08) {
	struct inner {
		/*<moved>*/static int C_00660193(void *bp08, int *bp0c) {
			struct {
				struct t_mem_18 *pNode;
				char local_50[200];
			}lolo;

			if(bp08) {
				lolo.pNode = (struct t_mem_18 *)bp08;
				sprintf(lolo.local_50, /*D_0090A998*/"  MEMORY BLOCK: FILE %s LINE %d PTR 0x%p SIZE %d * %d \n",
					lolo.pNode->pSourceFile,
					lolo.pNode->dwSourceLine,
					lolo.pNode->pPtr,
					lolo.pNode->dwCount,
					lolo.pNode->dwSize
				);
				*bp0c += lolo.pNode->dwCount * lolo.pNode->dwSize;
				dx_dbg_puts(lolo.local_50);
			}

			return 1;
		}
	};
	//-- --
	struct {
		char local_51[200];
		int local_1;
	}lolo;
	
	lolo.local_1 = 0;
	if(bp08 && bp08->f_00 && bp08->f_04) {
		dx_dbg_puts(/*D_0090A9D0*/"HEAP START \n");
		C_0069B361((int (*)(void *, void **))inner::C_00660193, (void **)&lolo.local_1, bp08->f_04);
		sprintf(lolo.local_51, /*D_0090A9E0*/"  HEAP USAGE %d \n", lolo.local_1);
		dx_dbg_puts(lolo.local_51);
		dx_dbg_puts(/*D_0090A9F0*/"HEAP END \n");
	}
}

//<moved>C_00660193
////////////////////////////////////////
//no verbose
void C_00660226(struct tMem *bp08) {
	struct inner {
		/*<moved>*/static int C_00660290(void *bp08, int *bp0c) {
			struct t_mem_18 *pNode;

			if(bp08) {
				pNode = (struct t_mem_18 *)bp08;
				*bp0c += pNode->dwCount * pNode->dwSize;
			}

			return 1;
		}
	};
	//-- --
	struct {
		char local_51[200];
		int local_1;
	}lolo;

	lolo.local_1 = 0;
	if(bp08 && bp08->f_00 && bp08->f_04) {

		C_0069B361((int (*)(void *, void **))inner::C_00660290, (void **)&lolo.local_1, bp08->f_04);
		sprintf(lolo.local_51, /*D_0090AA00*/"  HEAP USAGE %d \n", lolo.local_1);
		dx_dbg_puts(lolo.local_51);
	}
}

//<moved>C_00660290
////////////////////////////////////////
//mem:set debug on/off?
void C_006602C1(int bp08) {
	if(D_0090A838)
		D_0090A838->f_00 = bp08;
}

//mem:USAGE(1)?
void C_006602D9() {
	C_0066010F(D_0090A838);//verbose
}

//mem:USAGE(2)?
void C_006602EC() {
	C_00660226(D_0090A838);//no verbose
}

/*006602FF*/void *mem_memdup(int bp08, void *bp0c) {
	void *local_1;
	
	local_1 = mem_malloc(bp08, __FF7FILE__, 0x18a);
	if(local_1)
		memcpy(local_1, bp0c, bp08);

	return local_1;
}

/*00660344*/char *mem_strdup(const char *bp08) {
	return (char *)mem_memdup(strlen(bp08) + 1, (void *)bp08);
}

int __00660364() {
	return 0;
}
