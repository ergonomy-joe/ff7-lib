/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\instance.cpp"

#include "../ff7.h"

//instance:reset(2)
void C_0068F7A0(struct t_instance_18 *bp08) {
	C_006600F2(sizeof(struct t_instance_18), bp08);
	bp08->f_08 = 2;//some matrix attribute
}

//instance:clean
void C_0068F7BD(struct t_instance_8 *bp08) {
	if(bp08) {
		C_006A5440(bp08->f_04);//heap:destroy[recursive]
		mem_free(bp08, __FF7FILE__, 0x15);
	}
}

//instance:init
struct t_instance_8 *C_0068F7EA(int dwCapacity/*bp08*/) {
	struct t_instance_8 *local_1;
	
	local_1 = (struct t_instance_8 *)mem_calloc(1, sizeof(struct t_instance_8), __FF7FILE__, 0x1d);
	if(local_1) {
		local_1->dwFrameCounter = 1;
		local_1->f_04 = C_006A5630(sizeof(struct t_instance_90), dwCapacity * sizeof(struct t_instance_90), 0);//heap:create(malloc style)
	}

	return local_1;
}

//instance:reset
void C_0068F839(struct t_instance_8 *bp08) {
	if(bp08) {
		bp08->dwFrameCounter ++;
		C_006A5686(bp08->f_04);//heap:reset[recursive]
	}
}

//instance:allocate new
struct t_instance_90 *C_0068F860(struct t_instance_18 *bp08, struct t_instance_8 *bp0c) {
	struct {
		void *local_2;
		struct t_instance_90 *local_1;
	}lolo;

	lolo.local_1 = 0;
	if(bp08) {
		//-- out of sync? --
		if(bp08->dwFrameCounter < bp0c->dwFrameCounter) {
			bp08->dwActive = 1;
			bp08->f_10 = 0;
			bp08->f_04 = 0;
			bp08->dwFrameCounter = bp0c->dwFrameCounter;
		}
		//-- --
		lolo.local_1 = (struct t_instance_90 *)(lolo.local_2 = C_006A56F5(bp0c->f_04));//heap:new element[recursive]
		if(lolo.local_1) {
			lolo.local_1->f_08 = 0;
			if(bp08->f_10) {
				lolo.local_1->pNext = bp08->f_10;
				bp08->f_10 = lolo.local_1;
			} else {
				lolo.local_1->pNext = 0;
				bp08->f_10 = lolo.local_1;
			}
			bp08->f_04 ++;
		}
	}

	return lolo.local_1;
}

//instance:delete 1 element[unused]
void __0068F91B(struct t_instance_18 *bp08, struct t_instance_8 *bp0c) {
	unsigned char *local_1;

	if(bp08 && bp0c) {
		bp08->dwActive = 0;
		bp08->dwFrameCounter = 0;
		local_1 = (unsigned char *)bp08->f_10; C_006A584A(local_1, bp0c->f_04);//heap:delete element[recursive]
	}
}
