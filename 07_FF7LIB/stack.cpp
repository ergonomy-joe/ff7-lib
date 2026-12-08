/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\stack\\stack.cpp"

#include "../ff7.h"

//stack:destroy
void C_006A28F0(struct tStack *bp08) {
	if(bp08) {
		mem_free(bp08->f_08, __FF7FILE__, 0xc);
		mem_free(bp08, __FF7FILE__, 0xd);
	}
}

//stack:create
struct tStack *C_006A2924(int dwCount) {
	struct tStack *local_1;
	
	local_1 = (struct tStack *)mem_calloc(1, sizeof(struct tStack), __FF7FILE__, 0x15);
	if(local_1) {
		local_1->f_00 = dwCount;
		local_1->f_04 = 0;
		local_1->f_08 = (void **)mem_calloc(dwCount, sizeof(void *), __FF7FILE__, 0x1a);
		if(local_1->f_08 == 0) {
			C_006A28F0(local_1);//stack:destroy
			local_1 = 0;
		}
	}

	return local_1;
}

//stack:unused_push
void __006A2994(void *bp08, struct tStack *bp0c) {
	if(bp0c && bp0c->f_00) {
		if(bp0c->f_04 < bp0c->f_00) {
			bp0c->f_08[bp0c->f_04] = bp08;
			bp0c->f_04 ++;
		} else {
			dx_dbg_puts("ERROR: STACK OVERFLOW \n");
		}
	}
}

//stack:push
void C_006A29E4(struct tStack *bp08) {
	if(bp08 && bp08->f_00) {
		if(bp08->f_04 < bp08->f_00) {
			bp08->f_04 ++;
		} else {
			dx_dbg_puts("ERROR: STACK OVERFLOW \n");
		}
	}
}

//stack:pop
void *C_006A2A22(struct tStack *bp08) {
	void *local_1;
	
	local_1 = 0;
	if(bp08) {
		if(bp08->f_04 > 0) {
			bp08->f_04 --;
			local_1 = bp08->f_08[bp08->f_04];
		} else {
			dx_dbg_puts("ERROR: STACK UNDERFLOW \n");
		}
	}

	return local_1;
}

//stack:peek
void *C_006A2A73(struct tStack *bp08) {
	void *local_1;
	
	local_1 = 0;
	if(bp08 && bp08->f_04 > 0)
		local_1 = bp08->f_08[bp08->f_04 - 1];

	return local_1;
}
