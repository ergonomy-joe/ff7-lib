/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\sort\\sort.cpp"

#include "../ff7.h"

////////////////////////////////////////
struct t_sort_node {//size 0xc
	/*00*/struct t_sort_node *pNext;
	/*04*/int dwValue;
	/*08*/int dwContent;
};

struct t_sort_20 {//size 0x20
	/*00*/int dwIndexCount;
	/*04*/int *pMasks;
	/*08*/int dwNodeCount,dwNodeMax;
	/*10*/struct t_sort_node **ppHeads,**ppTails;
	/*18*/struct t_sort_node *pNodes;
	/*1c*/struct t_sort_node *pNewNode;
};
////////////////////////////////////////
//sort:init?
struct t_sort_20 *C_006A4F10(int dwIndexCount/*bp08*/, int dwNodeMax/*bp0c*/) {
	struct {
		int i;//local_2
		struct t_sort_20 *local_1;
	}lolo;

	lolo.local_1 = (struct t_sort_20 *)mem_calloc(1, sizeof(struct t_sort_20), __FF7FILE__, 0x19);
	if(lolo.local_1 == 0)
		return 0;
	//-- --
	lolo.i = dwIndexCount >> 5;
	if(dwIndexCount % 0x20)
		lolo.i ++;
	lolo.local_1->pMasks = (int *)mem_calloc(lolo.i, 4, __FF7FILE__, 0x2e);
	if(lolo.local_1->pMasks == 0)
		return 0;
	//-- --
	lolo.local_1->ppHeads = (struct t_sort_node **)mem_calloc(dwIndexCount, sizeof(struct t_sort_node *), __FF7FILE__, 0x36);
	if(lolo.local_1->ppHeads == 0)
		return 0;
	//-- --
	lolo.local_1->ppTails = (struct t_sort_node **)mem_calloc(dwIndexCount, sizeof(struct t_sort_node *), __FF7FILE__, 0x3e);
	if(lolo.local_1->ppTails == 0)
		return 0;
	for(lolo.i = 0; lolo.i < dwIndexCount; lolo.i ++)
		lolo.local_1->ppTails[lolo.i] = 0;
	//-- --
	lolo.local_1->pNodes = (struct t_sort_node *)mem_calloc(dwNodeMax, sizeof(struct t_sort_node), __FF7FILE__, 0x4c);
	if(lolo.local_1->pNodes == 0)
		return 0;
	//-- --
	lolo.local_1->pNewNode = lolo.local_1->pNodes;
	lolo.local_1->dwIndexCount = dwIndexCount;
	lolo.local_1->dwNodeMax = dwNodeMax;
	lolo.local_1->dwNodeCount = 0;

	return lolo.local_1;
}

//sort:clean?
int C_006A505E(struct t_sort_20 *bp08) {
	if(bp08) {
		if(bp08->pNodes)
			mem_free(bp08->pNodes, __FF7FILE__, 0x73);
		if(bp08->ppTails)
			mem_free(bp08->ppTails, __FF7FILE__, 0x78);
		if(bp08->ppHeads)
			mem_free(bp08->ppHeads, __FF7FILE__, 0x7d);
		if(bp08->pMasks)
			mem_free(bp08->pMasks, __FF7FILE__, 0x82);
		mem_free(bp08, __FF7FILE__, 0x85);

		return 0;
	}

	return 1;
}

//sort:reset?
int C_006A510B(struct t_sort_20 *bp08) {
	struct {
		int i;//local_2
		int dwCount;//local_1
	}lolo;

	if(bp08) {
		bp08->pNewNode = bp08->pNodes;
		for(lolo.i = 0; lolo.i < bp08->dwIndexCount; lolo.i ++)
			bp08->ppTails[lolo.i] = 0;
		lolo.dwCount = bp08->dwIndexCount >> 5;
		if(bp08->dwIndexCount % 0x20)
			lolo.dwCount ++;
		for(lolo.i = 0; lolo.i < lolo.dwCount; lolo.i ++)
			bp08->pMasks[lolo.i] = 0;
		bp08->dwNodeCount = 0;

		return 0;
	}

	return 1;
}

//sort:add node?
int C_006A51C1(struct t_sort_20 *bp08, int dwValue/*bp0c*/, int dwIndex/*bp10*/, int dwContent/*bp14*/) {
	struct {
		int dwBitIndex;//local_5
		unsigned dwMaskIndex;//local_4
		int dwMask;//local_3
		struct t_sort_node *pCurNode;//local_2
		struct t_sort_node *pInsertNode;//local_1
	}lolo;

	if(bp08->dwNodeCount < bp08->dwNodeMax) {
		//-- --
		bp08->pNewNode->dwValue = dwValue;
		bp08->pNewNode->dwContent = dwContent;
		bp08->pNewNode->pNext = 0;
		//-- --
		lolo.dwMaskIndex = dwIndex >> 5;
		lolo.dwBitIndex = dwIndex - (lolo.dwMaskIndex << 5);
		lolo.dwMask = bp08->pMasks[lolo.dwMaskIndex];
		if(!((lolo.dwMask >> lolo.dwBitIndex) & 1)) {
			//first element in this list
			bp08->pMasks[lolo.dwMaskIndex] = lolo.dwMask | BIT(lolo.dwBitIndex);
			bp08->ppHeads[dwIndex] = bp08->pNewNode;
			bp08->ppTails[dwIndex] = bp08->pNewNode;
			bp08->ppTails[dwIndex]->pNext = 0;
		} else {
			//-- compare values in this list --
			lolo.pInsertNode = bp08->ppHeads[dwIndex];
			lolo.pCurNode = bp08->ppHeads[dwIndex];
			while(lolo.pCurNode && lolo.pCurNode->dwValue < dwValue && lolo.pInsertNode != bp08->ppTails[dwIndex]) {
				lolo.pInsertNode = lolo.pCurNode;
				lolo.pCurNode = lolo.pCurNode->pNext;
			}//end while
			//-- insert node --
			if(lolo.pCurNode == lolo.pInsertNode) {
				//insert at head
				bp08->pNewNode->pNext = bp08->ppHeads[dwIndex];
				bp08->ppHeads[dwIndex] = bp08->pNewNode;
			} else if(lolo.pInsertNode == bp08->ppTails[dwIndex]) {
				//insert at tail
				bp08->ppTails[dwIndex]->pNext = bp08->pNewNode;
				bp08->ppTails[dwIndex] = bp08->pNewNode;
			} else {
				//insert in the middle
				lolo.pInsertNode->pNext = bp08->pNewNode;
				bp08->pNewNode->pNext = lolo.pCurNode;
			}
			//-- --
		}
		bp08->pNewNode ++;
		bp08->dwNodeCount ++;

		return 0;
	}

	return 1;
}

//unused callback?
void __006A5382(int _p08, int _p0c) {
}

//sort:call function an all elements(already sorted)?
void C_006A5387(struct t_sort_20 *bp08, void (*bp0c)(int, int)) {
	struct {
		int dwBitIndex;//local_8
		int dwMaskIndex;//local_7
		int local_6;
		int dwMask;//local_5
		int local_4;
		int i;//local_3
		struct t_sort_node *local_2;
		struct t_sort_node *local_1;
	}lolo;

#if (_MSC_VER < 1500)
	//
#else
	lolo.local_4 = 0;
#endif
	lolo.local_6 = 0;
	for(lolo.i = 0; lolo.i < bp08->dwIndexCount; lolo.i ++) {
		lolo.local_6 = 0;
		lolo.dwMaskIndex = lolo.i >> 5;
		lolo.dwBitIndex = lolo.i - (lolo.dwMaskIndex << 5);
		lolo.dwMask = bp08->pMasks[lolo.dwMaskIndex];
		if((lolo.dwMask >> lolo.dwBitIndex) & 1) {
			lolo.local_2 = bp08->ppHeads[lolo.i];
			do {
				bp0c(lolo.local_2->dwContent, lolo.local_4);
				lolo.local_1 = lolo.local_2;
				lolo.local_2 = lolo.local_2->pNext;
			} while(lolo.local_1 != bp08->ppTails[lolo.i]);
		}
	}//end for
}
