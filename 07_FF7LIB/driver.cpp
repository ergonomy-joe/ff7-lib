/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\driver.cpp"

#include "../ff7.h"

//graphics.driver:release "struct t_f0 *"
void C_006A6740(struct t_f0 *bp08) {
	if(bp08)
		mem_free(bp08, __FF7FILE__, 0x0a);
}

//graphics.driver:alloc "struct t_f0 *"
struct t_f0 *C_006A675E() {
	struct t_f0 *local_1;

	local_1 = (struct t_f0 *)mem_calloc(1, sizeof(struct t_f0), __FF7FILE__, 0x12);

	return local_1;
}
