/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\thread\\thread.cpp"

#include "../ff7.h"
////////////////////////////////////////
struct t_thread_24 {//size 0x24
	/*00*/struct t_thread_10 f_00;
	/*10*/char __10[4];
	/*14*/int dwState;//0(created)/1(started)/2(in execution)/3(ended)
	/*18*/int f_18;//alloc locally-->must release
	/*1c*/long hThread;
	/*20*/char __20[4];
};
////////////////////////////////////////
//00DB2C08:""
////////////////////////////////////////
//thread:init thread info?
void C_006892B0(void (*bp08)(void), struct t_thread_10 *bp0c) {
	if(bp0c) {
		C_006600F2(sizeof(struct t_thread_10), bp0c);//mem:ZeroMem
		bp0c->f_00 = 0;
		bp0c->dwStackSize = 0x10000;
		bp0c->pCallback = bp08;
	}
}

//thread:clean?
void C_006892E5(struct t_thread_24 *bp08) {
	if(bp08 && bp08->f_18)
		mem_free(bp08, __FF7FILE__, 0x23);
}

struct t_thread_24 *C_0068935D(struct t_thread_24 *, struct t_thread_10 *);//thread:set thread info?

//thread:alloc?
struct t_thread_24 *C_0068930C(struct t_thread_10 *bp08) {
	struct t_thread_24 *local_1;
	
	local_1 = 0;
	if(bp08) {
		local_1 = (struct t_thread_24 *)mem_calloc(1, sizeof(struct t_thread_24), __FF7FILE__, 0x3b);
		if(local_1) {
			local_1 = C_0068935D(local_1, bp08);//thread:set thread info?
			local_1->f_18 = 1;
		}
	}

	return local_1;
}

//thread:set thread info?
struct t_thread_24 *C_0068935D(struct t_thread_24 *bp08, struct t_thread_10 *bp0c) {
	if(bp08) {
		C_006600F2(sizeof(struct t_thread_24), bp08);//mem:ZeroMem
		bp08->f_00 = *bp0c;
	}

	return bp08;
}

//thread:getstate?
int C_00689395(struct t_thread_24 *bp08) {
	int dwState;
	
	dwState = 0;
	if(bp08)
		dwState = bp08->dwState;

	return dwState;
}

//thread:setstate?
void C_006893B6(int dwState/*bp08*/, struct t_thread_24 *bp0c) {
	if(bp0c)
		bp0c->dwState = dwState;
}

//(callback for _beginthread)
void C_006893CA(void *bp08) {
	struct t_thread_24 *local_1;

	local_1 = (struct t_thread_24 *)bp08;
	if(local_1) {//else 00689405
		if(local_1->f_00.pCallback) {
			C_006893B6(2, local_1);//thread:setstate?
			local_1->f_00.pCallback();
		}
		C_006893B6(3, local_1);//thread:setstate?
	}
	_endthread();
}

//thread:start?
int C_0068940E(struct t_thread_24 *bp08) {
	struct {
		int local_3;
		long hThread;//local_2
		int dwSuccess;//local_1
	}lolo;

	lolo.dwSuccess = 0;
	if(bp08) {
		C_006893B6(1, bp08);//thread:setstate?
		lolo.local_3 = bp08->f_00.f_00;
		if(lolo.local_3) {
			;//
		} else {
			lolo.hThread = _beginthread(C_006893CA, bp08->f_00.dwStackSize, bp08);
			if(lolo.hThread != -1) {
				bp08->hThread = lolo.hThread;
				lolo.dwSuccess = 1;
			} else {
				dx_dbg_puts("THREAD ERROR: THREAD COULD NOT BE CREATED \n");
			}
		}
	}

	return lolo.dwSuccess;
}

////////////////////////////////////////
//unused stuff
////////////////////////////////////////
struct tThreadSystem {//size 0x10
	/*00*/int dwNumThreads;
	/*04*/int dwMaxThreads;
	/*08*/struct t_heap_3c *f_08;
	/*0c*/struct t_thread_24 **f_0c;
};
////////////////////////////////////////
//thread:remove thread
void C_00689486(struct t_thread_24 *bp08, struct tThreadSystem *bp0c) {
	struct {
		char bp_d8[200];
		int i;//bp_10
		int dwFound;//bp_0c
		unsigned char *local_2;
		int dwIndex;//bp_04
	} lolo;

	if(bp08 && bp0c && bp0c->dwNumThreads > 0) {
		lolo.dwFound = 0;
		lolo.dwIndex = 0;
		for(lolo.i = 0; lolo.i < bp0c->dwMaxThreads; lolo.i ++) {
			if(bp0c->f_0c[lolo.i] == bp08) {
				lolo.dwIndex = lolo.i;
				lolo.dwFound = 1;
				break;
			}
		}//end for
		if(lolo.dwFound) {//else 006895B8
			if(C_00689395(bp08) == 0 || C_00689395(bp08) == 3) {//else 0068956B
				bp0c->f_0c[lolo.dwIndex] = 0;
				C_006892E5(bp08);//thread:clean?
				lolo.local_2 = (unsigned char *)bp08; C_006A584A(lolo.local_2, bp0c->f_08);//heap:delete element
				bp0c->dwNumThreads --;
				//goto 006895B6
			} else {
				sprintf(lolo.bp_d8, "THREAD SYSTEM WARNING: ATTEMPTED TO FREE RUNNING THREAD %s \n", /*lolo.bp_0dc*/bp08->f_00.szThreadName?bp08->f_00.szThreadName:""/*00DB2C08*/);
				dx_dbg_puts(lolo.bp_d8);
			}
		} else {
			dx_dbg_puts("THREAD SYSTEM ERROR: ATTEMPTED TO FREE THREAD NOT IN THREAD SYSTEM \n");
		}
	}
}

//thread_system:destroy
void C_006895C9(struct tThreadSystem *bp08) {
	struct {
		struct t_thread_24 *local_3;
		int i;//local_2
		int local_1;
	}lolo;

	if(bp08) {
		if(bp08->f_0c) {//else 00689669
			if(bp08->dwNumThreads > 0) {//else 00689650
				lolo.local_1 = 0;
				while(lolo.local_1 == 0) {
					for(lolo.i = 0; lolo.i < bp08->dwMaxThreads; lolo.i ++) {
						lolo.local_3 = bp08->f_0c[lolo.i];
						if(lolo.local_3)
							C_00689486(lolo.local_3, bp08);//thread:remove thread from system?
					}
					if(bp08->dwNumThreads == 0)
						lolo.local_1 = 1;
				}//end while
			}
			mem_free(bp08->f_0c, __FF7FILE__, 0x132);
		}
		C_006A5440(bp08->f_08);//heap:destroy[recursive]
		mem_free(bp08, __FF7FILE__, 0x137);
	}
}

//thread_system:create
struct tThreadSystem *__00689692(int dwMaxThreads/*bp08*/) {
	struct {
		int dwSuccess;//local_2
		struct tThreadSystem *local_1;
	}lolo;
	
	lolo.local_1 = (struct tThreadSystem *)mem_calloc(1, sizeof(struct tThreadSystem), __FF7FILE__, 0x13f);
	if(lolo.local_1) {
		lolo.dwSuccess = 1;
		lolo.local_1->dwMaxThreads = dwMaxThreads;
		lolo.local_1->f_0c = (struct t_thread_24 **)mem_calloc(dwMaxThreads, sizeof(struct t_thread_24 *), __FF7FILE__, 0x148);
		if(lolo.local_1->f_0c) {//else 0068971B
			lolo.local_1->f_08 = C_006A5630(sizeof(struct t_thread_24), dwMaxThreads * sizeof(struct t_thread_24), 0);//heap:create(malloc style)
			if(lolo.local_1->f_08)
				lolo.dwSuccess = 0;
		}
		if(lolo.dwSuccess) {
			dx_dbg_puts("THREAD SYSTEM ERROR: THREAD SYSTEM COULD NOT BE CREATED \n");
			C_006895C9(lolo.local_1);//destroy thread system
			lolo.local_1 = 0;
		}
	}

	return lolo.local_1;
}

//thread_system:add thread
struct t_thread_24 *__00689748(struct t_thread_10 *bp08, struct tThreadSystem *bp0c) {
	struct {
		void *local_4;
		int i;//local_3
		struct t_thread_24 *local_2;
		struct t_thread_24 *local_1;
	} lolo;

	lolo.local_1 = 0;
	if(bp08 && bp0c) {
		if(bp0c->dwNumThreads < bp0c->dwMaxThreads) {//else 00689805
			lolo.local_2 = (struct t_thread_24 *)(lolo.local_4 = C_006A56F5(bp0c->f_08));//heap:new element[recursive]
			if(lolo.local_2) {//else 00689803
				lolo.local_1 = lolo.local_2;
				lolo.local_1 = C_0068935D(lolo.local_1, bp08);//thread:set thread info?
				if(lolo.local_1) {//else 00689803
					for(lolo.i = 0; lolo.i < bp0c->dwMaxThreads; lolo.i ++) {
						if(bp0c->f_0c[lolo.i] == 0) {
							bp0c->f_0c[lolo.i] = lolo.local_1;
							break;
						}
					}//end for
					bp0c->dwNumThreads ++;
				}
			}
		} else {
			dx_dbg_puts("THREAD SYSTEM ERROR: OUT OF THREADS \n");
		}
	}

	return lolo.local_1;
}
