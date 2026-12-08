/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\sw\\z.cpp"

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
//sw.z:clean
void C_006AB9C0(struct t_ZBuffer *bp08) {
	if(bp08) {
		if(bp08->own_buffer)
			mem_free(bp08->buffer, __FF7FILE__, 0x12);
		mem_free(bp08, __FF7FILE__, 0x15);
	}
}

//sw.z:init[+alloc]
struct t_ZBuffer *C_006AB9FD(int width/*bp08*/, int height/*bp0c*/, int byte_per_pixel/*bp10*/, int clear_value/*bp14*/) {
	struct t_ZBuffer *local_1;
	
	local_1 = (struct t_ZBuffer *)mem_calloc(1, sizeof(struct t_ZBuffer), __FF7FILE__, 0x1d);
	if(local_1) {
		local_1->max_counter = 1;
		local_1->clear_value = clear_value;
		local_1->byte_per_pixel = byte_per_pixel;
		local_1->buffer_size = width * height * byte_per_pixel;
		local_1->pitch = width * byte_per_pixel;
		local_1->own_buffer = 1;
		local_1->buffer = mem_calloc(width * height, byte_per_pixel, __FF7FILE__, 0x28);
		if(local_1->buffer == 0) {
			C_006AB9C0(local_1);//sw.z:clean
			local_1 = 0;
		}
	}

	return local_1;
}

//sw.z:init
struct t_ZBuffer *C_006ABAA9(int width/*bp08*/, int height/*bp0c*/, int byte_per_pixel/*bp10*/, int clear_value/*bp14*/, int pitch/*bp18*/, void *bp1c/*buffer*/) {
	struct t_ZBuffer *local_1;
	
	local_1 = (struct t_ZBuffer *)mem_calloc(1, sizeof(struct t_ZBuffer), __FF7FILE__, 0x37);
	if(local_1) {
		local_1->max_counter = 1;
		local_1->clear_value = clear_value;
		local_1->byte_per_pixel = byte_per_pixel;
		local_1->buffer_size = width * height * byte_per_pixel;
		local_1->pitch = pitch;
		local_1->own_buffer = 0;
		local_1->buffer = bp1c;
		if(local_1->buffer == 0) {
			C_006AB9C0(local_1);//sw.z:clean
			local_1 = 0;
		}
	}

	return local_1;
}

void __006ABB35(struct t_ZBuffer *bp08) {
	if(bp08 && bp08->own_buffer)
		C_0069BCF8(bp08->clear_value, bp08->buffer_size, bp08->buffer);//kind of memsetdw?
}

//sw.z:clear
void C_006ABB66(int x/*bp08*/, int y/*bp0c*/, int width/*bp10*/, int height/*bp14*/, struct t_ZBuffer *bp18) {
	struct {
		int local_3;
		unsigned char *local_2;
		int clear_pitch;//local_1
	}lolo;

	if(bp18) {
		if(bp18->counter <= 0) {//else 006ABC41
			lolo.local_3 = 1;
			lolo.local_2 = (unsigned char *)bp18->buffer;
			switch(bp18->byte_per_pixel) {
				case 1://sizeof(unsigned char)
					lolo.clear_pitch = width;
					lolo.local_2 += x;
				break;
				case 2://sizeof(unsigned short)
					lolo.clear_pitch = width * 2;
					lolo.local_2 += x * 2;
				break;
				case 4://sizeof(unsigned)
					lolo.clear_pitch = width * 4;
					lolo.local_2 += x * 4;
				break;
				default:
					lolo.local_3 = 0;
			}
			if(lolo.local_3) {//else 006ABC31
				lolo.local_2 += y * bp18->pitch;
				C_0069BE5F(bp18->clear_value, lolo.clear_pitch, height, bp18->pitch - lolo.clear_pitch, lolo.local_2);//kind of memsetdw(2)?
			}
			bp18->counter = bp18->max_counter - 1;
		} else {
			bp18->counter --;
		}
	}
}
