/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\file\\registry.cpp"

#include "../ff7.h"

//file.registry:clean?
void C_006A9060(struct t_registry_04 *bp08) {
	if(bp08) {
		C_0069B0EA(bp08->f_00);//list:free list[2]?
		mem_free(bp08, __FF7FILE__, 0xe);
	}
}

//file.registry:create?
struct t_registry_04 *C_006A908C(void (*bp08)(void *)) {
	int local_2;
	struct t_registry_04 *local_1;

	local_2 = 1;
	local_1 = (struct t_registry_04 *)mem_calloc(1, sizeof(struct t_registry_04), __FF7FILE__, 0x18);
	if(local_1) {
		local_1->f_00 = C_0069B0B0(bp08);//list:create list[2]?
		if(local_1->f_00)
			local_2 = 0;
	}
	if(local_2) {
		C_006A9060(local_1);//file.registry:clean?
		local_1 = 0;
	}

	return local_1;
}

//file.registry:search element(1)?
//for bp0c type, see C_00682C4E in file.cpp
int C_006A90F5(void *bp08, int (*bp0c)(void *, void *), struct t_registry_04 *bp10) {
	struct {
		void *local_3;
		int local_2;
		int local_1;
	}lolo;
	
	lolo.local_2 = 0;
	if(bp10)
		lolo.local_2 = (int)(lolo.local_3 = C_0069B493(&lolo.local_1, bp0c, bp08, bp10->f_00));//list:search element(2)?

	return lolo.local_2;
}

//file.registry:search element(2)?
//bp08 is "registry index"?
//for bp10 type, see C_00682C63 in file.cpp
void *C_006A9132(int bp08, void *bp0c, int (*bp10)(int, void *, void *), struct t_registry_04 *bp14) {
	struct t_list_Node *local_2;
	void *local_1;
	
	local_1 = 0;
	if(bp14) {//else 006A9184
		local_2 = bp14->f_00->pHead;
		while(local_2) {
			if(bp10(bp08, bp0c, local_2->pData)) {
				local_1 = local_2->pData;
				break;
			}
			local_2 = local_2->pNext;
		}//end while
	}

	return local_1;
}

//file.registry:add element?
void C_006A918B(void *bp08, struct t_registry_04 *bp0c) {
	if(bp0c)
		C_0069B1CF(bp08, bp0c->f_00);//list:add element(2)?
}

//file.registry:remove element?
void C_006A91A8(void *bp08, struct t_registry_04 *bp0c) {
	if(bp0c)
		C_0069B240(bp08, bp0c->f_00);//list:remove element from content?
}

//file.registry:call function on each element?
void C_006A91C5(int (*bp08)(void *, void **), int *bp0c, struct t_registry_04 *bp10) {
	if(bp10)
		C_0069B361(bp08, (void **)bp0c, bp10->f_00);//list: call function on each element?
}
