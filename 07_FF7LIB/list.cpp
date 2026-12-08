/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\list\\list.cpp"

#include "../ff7.h"

//[local]alloc 1 node
struct t_list_Node *C_0069AFC0(struct t_list_List *pList/*bp08*/) {
	struct t_list_Node *pNode;

	if(pList->f_00)
		pNode = (struct t_list_Node *)calloc(1, sizeof(struct t_list_Node));
	else
		pNode = (struct t_list_Node *)mem_calloc(1, sizeof(struct t_list_Node), __FF7FILE__, 0x13);

	return pNode;
}

//[local]free 1 node
void C_0069AFFA(struct t_list_Node *pNode/*bp08*/, struct t_list_List *pList/*bp0c*/) {
	if(pNode) {
		if(pList->f_00)
			free(pNode);
		else
			mem_free(pNode, __FF7FILE__, 0x23);
	}
}

//[local]free all nodes[recursive]
void C_0069B02E(struct t_list_Node *pNode/*bp08*/, struct t_list_List *pList/*bp0c*/) {
	if(pNode) {
		C_0069B02E(pNode->pNext, pList);//[local]free all nodes[recursive]
		if(pList->f_14)
			pList->f_14(pNode->pData);
		C_0069AFFA(pNode, pList);//[local]free 1 node
	}
}

//list:create list[1]?
struct t_list_List *C_0069B074(void (*bp08)(void *)) {
	struct t_list_List *pList;

	pList = (struct t_list_List *)calloc(1, sizeof(struct t_list_List));
	if(pList) {
		pList->f_00 = 1;
		pList->f_04 = 1;
		pList->f_14 = bp08;
	}

	return pList;
}

//list:create list[2]?
struct t_list_List *C_0069B0B0(void (*bp08)(void *)) {
	struct t_list_List *pList;

	pList = (struct t_list_List *)mem_calloc(1, sizeof(struct t_list_List), __FF7FILE__, 0x4c);
	if(pList) {
		//
		pList->f_04 = 1;
		pList->f_14 = bp08;
	}

	return pList;
}

//list:free list[2]?
void C_0069B0EA(struct t_list_List *pList/*bp08*/) {
	if(pList) {
		C_0069B02E(pList->pHead, pList);//[local]free all nodes[recursive]
		if(pList->f_00)
			free(pList);
		else
			mem_free(pList, __FF7FILE__, 0x62);
	}
}

//list:free list[3]?
void C_0069B131(struct t_list_List **bp08) {
	C_0069B0EA(*bp08);//list:free list[2]?
	*bp08 = 0;
}

//list:# of elements
int C_0069B14D(struct t_list_List *pList/*bp08*/) {
	int dwCount;

	dwCount = 0;
	if(pList)
		dwCount = pList->dwCount;

	return dwCount;
}

//list:add element(1)(add to head)?
void C_0069B16E(void *bp08, struct t_list_List *pList/*bp0c*/) {
	struct t_list_Node *pNode;

	if(pList) {
		pNode = C_0069AFC0(pList);//[local]alloc 1 node
		if(pNode) {
			if(pList->pHead == 0)
				pList->pTail = pNode;

			pNode->pNext = pList->pHead;
			pNode->pData = bp08;
			pList->pHead = pNode;
			pList->dwCount ++;
		}
	}
}

//list:add element(2)(add to tail)?
void C_0069B1CF(void *bp08, struct t_list_List *pList/*bp0c*/) {
	struct t_list_Node *local_2;
	struct t_list_Node *local_1;

	if(pList) {
		local_2 = C_0069AFC0(pList);//[local]alloc 1 node
		if(local_2) {
			local_1 = pList->pTail;
			if(local_1)
				local_1->pNext = local_2;
			else
				pList->pHead = local_2;

			pList->pTail = local_2;
			local_2->pNext = 0;
			local_2->pData = bp08;
			pList->dwCount ++;
		}
	}
}

//list:remove element from content?
void C_0069B240(void *bp08, struct t_list_List *pList/*bp0c*/) {
	struct t_list_Node *local_2;
	struct t_list_Node *local_1;

	if(pList) {
		local_1 = 0;
		local_2 = pList->pHead;
		while(local_2) {
			if(local_2->pData == bp08) {//else 0069B2E0
				if(pList->pTail == local_2)
					pList->pTail = local_1;
				if(local_1)
					local_1->pNext = local_2->pNext;
				else
					pList->pHead = local_2->pNext;
				if(pList->f_14)
					pList->f_14(local_2->pData);
				C_0069AFFA(local_2, pList);//[local]free 1 node
				pList->dwCount --;
				break;
			}
			local_1 = local_2;
			local_2 = local_2->pNext;
		}//end while
	}
}

void C_0069B328(struct t_list_Node *, void **, struct t_list_List *);//[local]call function on all nodes[recursive]

//list:call function on all elements?
void C_0069B2F7(int (*bp08)(void *, void **), void **bp0c, struct t_list_List *pList/*bp10*/) {
	if(pList && bp08) {
		pList->f_18 = bp08;
		C_0069B328(pList->pHead, bp0c, pList);//[local]call function on all nodes[recursive]
	}
}

//[local]call function on all nodes[recursive]
void C_0069B328(struct t_list_Node *pNode/*bp08*/, void **bp0c, struct t_list_List *pList/*bp10*/) {
	if(pNode) {
		if(pList->f_18(pNode->pData, bp0c))
			C_0069B328(pNode->pNext, bp0c, pList);//[local]call function on all nodes[recursive]
	}
}

//list: call function on each element?
void C_0069B361(int (*bp08)(void *, void **), void **bp0c, struct t_list_List *pList/*bp10*/) {
	struct t_list_Node *pNode;

	if(pList && bp08) {
		pList->f_18 = bp08;
		pNode = pList->pHead;
		while(pNode) {
			if(bp08(pNode->pData, bp0c))
				pNode = pNode->pNext;
			else
				break;
		}//end while
	}
}

//list:(callback)
void C_0069B3B0(void *bp08) {
	mem_free(bp08, __FF7FILE__, 0x10a);
}

//list:serialize?
void *C_0069B3CB(int bp08, int dwSize/*bp0c*/, struct t_list_List *pList/*bp10*/) {
	struct {
		struct t_list_Node *pNode;//local_3
		unsigned char *local_2;
		void *local_1;
	}lolo;

	lolo.local_1 = 0;
	if(pList && C_0069B14D(pList) > 0) {
		lolo.local_1 = mem_malloc(dwSize * C_0069B14D(pList), __FF7FILE__, 0x117);
		if(lolo.local_1) {
			lolo.local_2 = (unsigned char *)lolo.local_1;
			lolo.pNode = pList->pHead;
			while(lolo.pNode) {
				if(bp08) //content as pointer
					memcpy(lolo.local_2, lolo.pNode->pData, dwSize);
				else //content as value
					memcpy(lolo.local_2, (unsigned char *)&(lolo.pNode->pData), dwSize);
				lolo.pNode = lolo.pNode->pNext;
				lolo.local_2 += dwSize;
			}//end while
		}
	}

	return lolo.local_1;
}

//list:search element(2)?
void *C_0069B493(int *bp08, int (*bp0c)(void *, void *), void *bp10, struct t_list_List *pList/*bp14*/) {
	struct {
		struct t_list_Node *pNode;//local_3
		int local_2;
		void *local_1;
	}lolo;

	lolo.local_2 = 0;
	lolo.local_1 = 0;
	*bp08 = -1;
	if(pList && bp0c) {
		lolo.pNode = pList->pHead;
		while(lolo.pNode) {
			if(bp0c(bp10, lolo.pNode->pData)) {
				*bp08 = lolo.local_2;
				lolo.local_1 = lolo.pNode->pData;
				break;
			}
			lolo.pNode = lolo.pNode->pNext;
			lolo.local_2 ++;
		}//end while
	}

	return lolo.local_1;
}

//list:search element?
int C_0069B50D(int *bp08, int (*bp0c)(void *, void *), void *bp10, struct t_list_List *pList/*bp14*/) {
	struct {
		void *local_3;
		int local_2;
		int local_1;
	}lolo;


	lolo.local_2 = 0;
	lolo.local_1 = 0;
	*bp08 = -1;
	if(pList && bp0c) {
		bp10 = (lolo.local_3 = C_0069B493(bp08, bp0c, bp10, pList));//list:search element(2)?
		if(*bp08 >= 0)
			lolo.local_1 = 1;
	}

	return lolo.local_1;
}

//list:insert element+sort?
void C_0069B56D(int (*bp08)(void *, void *), void *bp0c, struct t_list_List *pList/*bp10*/) {
	struct {
		int local_4;
		struct t_list_Node *local_3;
		struct t_list_Node *local_2;
		struct t_list_Node *local_1;
	}lolo;

	if(pList && bp08) {
		lolo.local_1 = 0;
		lolo.local_2 = pList->pHead;
		if(lolo.local_2) {
			lolo.local_4 = 0;
			while(lolo.local_2) {
				if(bp08(bp0c, lolo.local_2->pData) <= 0) {//else 0069B60B
					lolo.local_3 = C_0069AFC0(pList);//[local]alloc 1 node
					if(lolo.local_3) {//else 0069B602
						lolo.local_3->pNext = lolo.local_2;
						lolo.local_3->pData = bp0c;
						if(lolo.local_1)
							lolo.local_1->pNext = lolo.local_3;
						else
							pList->pHead = lolo.local_3;
					}
					lolo.local_4 = 1;
					break;
				}
				lolo.local_1 = lolo.local_2;
				lolo.local_2 = lolo.local_2->pNext;
			}//end while
			if(lolo.local_4 == 0)
				C_0069B1CF(bp0c, pList);//list:add element(2)(add to tail)?
		} else {
			C_0069B1CF(bp0c, pList);//list:add element(2)(add to tail)?
		}
	}
}

//(callback)
int C_0069B647(void *bp08, void *bp0c) {
	return bp08 == bp0c;
}
