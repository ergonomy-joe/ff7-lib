/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\mem\\heap.cpp"

#include "../ff7.h"

//heap:destroy[recursive]
void C_006A5440(struct t_heap_3c *pHeap/*bp08*/) {
	if(pHeap) {
		C_006A5440(pHeap->pNext);//heap:destroy[recursive]
		//
		mem_free(pHeap->f_30, __FF7FILE__, 0x11);
		mem_free(pHeap->f_14, __FF7FILE__, 0x12);
		mem_free(pHeap, __FF7FILE__, 0x13);
	}
}

//heap:create
struct t_heap_3c *C_006A5498(int nGranularity, int nSize, int bp10, int dwUser/*bp14*/, void (*bp18)(int, struct t_heap_3c *)) {
	struct {
		unsigned int local_2;
		struct t_heap_3c *pHeap;//local_1
	}lolo;

	lolo.pHeap = 0;
	if(nGranularity > 0 && nSize > 0) {//else 006A5629
		lolo.pHeap = (struct t_heap_3c *)mem_calloc(1, sizeof(struct t_heap_3c), __FF7FILE__, 0x1e);
		if(lolo.pHeap) {
			lolo.pHeap->f_04 = bp10;
			lolo.pHeap->f_34 = dwUser;
			lolo.pHeap->f_38 = bp18;
			lolo.pHeap->f_08 = 0;
			lolo.pHeap->f_0c = nSize;
			lolo.pHeap->f_14 = (unsigned char *)mem_calloc(nSize + 0x20, 1, __FF7FILE__, 0x28);
			if(lolo.pHeap->f_14) {//else 006A5616
				lolo.local_2 = (unsigned int)lolo.pHeap->f_14;
				lolo.pHeap->f_10 = (unsigned char *)ALIGN(lolo.local_2, 0x20);
				lolo.pHeap->f_18 = nGranularity;
				lolo.pHeap->f_20 = nSize / nGranularity;
				lolo.pHeap->f_24 = lolo.pHeap->f_10;
				if(lolo.pHeap->f_20 <= 0x100) {//else 006A55A2
					lolo.pHeap->f_28 = HEAP_0;
					lolo.pHeap->f_30 = mem_calloc(lolo.pHeap->f_20, 1, __FF7FILE__, 0x3b);
				} else if(lolo.pHeap->f_20 <= 0x10000) {//else 006A55D8
					lolo.pHeap->f_28 = HEAP_1;
					lolo.pHeap->f_30 = mem_calloc(lolo.pHeap->f_20, 2, __FF7FILE__, 0x42);
				} else {
					lolo.pHeap->f_28 = HEAP_2;
					lolo.pHeap->f_30 = mem_calloc(lolo.pHeap->f_20, 4, __FF7FILE__, 0x47);
				}
				if(bp18)
					bp18(dwUser, lolo.pHeap);
			} else {
				C_006A5440(lolo.pHeap);//heap:destroy[recursive]
				lolo.pHeap = 0;
			}
		}
	}

	return lolo.pHeap;
}

//heap:create(malloc style)
struct t_heap_3c *C_006A5630(int nGranularity, int nSize, int bp10) {
	int dwUser;

	dwUser = 0;

	return C_006A5498(nGranularity, nSize, bp10, dwUser, 0);//heap:create
}

//heap:create(calloc style)
struct t_heap_3c *C_006A5659(int nNumElements, int nElementSize, int bp10) {
	int dwUser;

	dwUser = 0;

	return C_006A5498(nElementSize, nNumElements * nElementSize, bp10, dwUser, 0);//heap:create
}

//heap:reset[recursive]
void C_006A5686(struct t_heap_3c *pHeap/*bp08*/) {
	if(pHeap) {
		pHeap->f_1c = 0;
		pHeap->f_24 = pHeap->f_10;
		pHeap->f_2c = 0;
		if(pHeap->pNext)
			C_006A5686(pHeap->pNext);//heap:reset[recursive]
	}
}

//heap:destroy+reset?
void C_006A56C7(struct t_heap_3c *pHeap/*bp08*/) {
	if(pHeap) {
		C_006A5440(pHeap->pNext);//heap:destroy[recursive]
		pHeap->pNext = 0;
		C_006A5686(pHeap);//heap:reset[recursive]
	}
}

//heap:new element[recursive]
void *C_006A56F5(struct t_heap_3c *pHeap/*bp08*/) {
	struct {
		void *local_4;
		void *local_3;
		unsigned int local_2;
		void *pRet;//local_1
	}lolo;

	lolo.pRet = 0;
	if(pHeap) {
		if(pHeap->f_2c > 0) {//else 006A579E
			pHeap->f_2c --;
			switch(pHeap->f_28) {
				case HEAP_0: lolo.local_2 = *((unsigned char *)pHeap->f_30 + pHeap->f_2c); break;
				case HEAP_1: lolo.local_2 = *((unsigned short *)pHeap->f_30 + pHeap->f_2c); break;
				case HEAP_2: lolo.local_2 = *((unsigned int *)pHeap->f_30 + pHeap->f_2c); break;
			}//end switch
			lolo.pRet = pHeap->f_10 + pHeap->f_18 * lolo.local_2;
		} else if(pHeap->f_1c < pHeap->f_20) {
			lolo.pRet = pHeap->f_24;
			pHeap->f_24 += pHeap->f_18;
			pHeap->f_1c ++;
		} else if(pHeap->pNext) {
			lolo.pRet = lolo.local_3 = C_006A56F5(pHeap->pNext);//heap:new element[recursive]
		} else {
			//
			//
			//
				pHeap->pNext = C_006A5498(pHeap->f_18, pHeap->f_0c, pHeap->f_04 + 1, pHeap->f_34, pHeap->f_38);//heap:create
			//
			lolo.pRet = lolo.local_4 = C_006A56F5(pHeap->pNext);//heap:new element[recursive]
		}
	}

	return lolo.pRet;
}

//heap:delete element[recursive]
int C_006A584A(unsigned char *bp08, struct t_heap_3c *pHeap/*bp0c*/) {
	struct {
		int local_4;
		int local_3;
		int local_2;
		int dwResult;//local_1
	}lolo;

	lolo.dwResult = 0;
	if(pHeap) {
		lolo.local_2 = bp08 - pHeap->f_10;
		if(lolo.local_2 >= 0 && lolo.local_2 < pHeap->f_0c) {//else 006A5932
			lolo.local_3 = bp08 - pHeap->f_24;
			if(lolo.local_2 + pHeap->f_18 == lolo.local_3) {
				pHeap->f_24 -= pHeap->f_18;
				//goto 006A5929
			} else {
				lolo.local_4 = lolo.local_2 / pHeap->f_18;
				switch(pHeap->f_28) {
					case HEAP_0: *((unsigned char *)pHeap->f_30 + pHeap->f_2c) = lolo.local_4; break;
					case HEAP_1: *((unsigned short *)pHeap->f_30 + pHeap->f_2c) = lolo.local_4; break;
					case HEAP_2: *((unsigned int *)pHeap->f_30 + pHeap->f_2c) = lolo.local_4; break;
				}//end switch
				pHeap->f_2c ++;
			}
			lolo.dwResult = 1;
		} else {
			return C_006A584A(bp08, pHeap->pNext);//heap:delete element[recursive]
		}
	}

	return lolo.dwResult;
}

//heap:new elements[recursive]
void *C_006A594D(int dwCount/*bp08*/, struct t_heap_3c *pHeap/*bp0c*/) {
	struct {
		void *local_3;
		void *local_2;
		void *pRet;//local_1
	}lolo;

	lolo.pRet = 0;
	if(pHeap) {
		//
		//
		//
		//
		//
		//
		//
		//
		if(pHeap->f_1c + dwCount <= pHeap->f_20) {
			lolo.pRet = pHeap->f_24;
			pHeap->f_24 += dwCount * pHeap->f_18;
			pHeap->f_1c += dwCount;
		} else if(pHeap->pNext) {
			lolo.pRet = lolo.local_2 = C_006A594D(dwCount, pHeap->pNext);//heap:new elements[recursive]
		} else {
			if(dwCount > pHeap->f_20) {
				pHeap->pNext = C_006A5498(pHeap->f_18, dwCount * pHeap->f_18, pHeap->f_04 + 1, pHeap->f_34, pHeap->f_38);//heap:create
			} else {
				pHeap->pNext = C_006A5498(pHeap->f_18, pHeap->f_0c, pHeap->f_04 + 1, pHeap->f_34, pHeap->f_38);//heap:create
			}
			lolo.pRet = lolo.local_3 = C_006A594D(dwCount, pHeap->pNext);//heap:new elements[recursive]
		}
	}

	return lolo.pRet;
}
