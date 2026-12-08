/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\shp.cpp"

#include "../ff7.h"

////////////////////////////////////////
//struct t_shp_08
struct t_shp_SPT_Header_bis {//size 8
	/*00*/unsigned char bMagic;//0x23
	/*01*/unsigned char bVersion;//0x10 or 0x20
	/*02*/unsigned char __02[2];
	/*04*/unsigned short f_04;//wFrameCount
	/*06*/char __06[2];
};

struct t_shp_0c {//size 0xc
	/*00*/struct t_shp_SPT_Header_bis *f_00;
	/*04*/struct t_shp_08_bis *f_04;
	/*08*/void *f_08;
};
////////////////////////////////////////
char D_00912A64[] = "S";
////////////////////////////////////////
//[local]release "struct t_shp_0c *"
void C_006A2AB0(struct t_shp_0c *bp08) {
	if(bp08) {
		mem_free(bp08->f_04, __FF7FILE__, 0xf);
		mem_free(bp08->f_08, __FF7FILE__, 0x10);
		mem_free(bp08, __FF7FILE__, 0x11);
	}
}

void __006A2AFA(struct t_shp_0c **bp08) {
	if(bp08) {
		C_006A2AB0(*bp08);//[local]release "struct t_shp_0c *"
		*bp08 = 0;
	}
}

struct t_shp_0c *__006A2B1C(const char *szFileName/*bp08*/, struct t_rsd_74 *bp0c) {
	struct {
		char local_105[200];
		int i;//local_55
		char local_54[200];
		struct t_shp_0c *local_4;
		int dwError;//local_3
		int local_2;
		unsigned char *local_1;
	}lolo;

	lolo.dwError = 1;
	lolo.local_4 = (struct t_shp_0c *)mem_calloc(1, sizeof(struct t_shp_0c), __FF7FILE__, 0x26);
	if(lolo.local_4) {//else 006A2CEE
		//-- --
		if(bp0c && bp0c->szDir)
			C_006901DD(&(bp0c->f_40), bp0c->szDir, lolo.local_54);//direct:set some current path?
		//-- --
		lolo.local_4->f_08 = file_allocLoad(&lolo.local_2, szFileName);
		if(lolo.local_4->f_08) {//else 006A2CC7
			//
			lolo.local_1 = (unsigned char *)lolo.local_4->f_08;
			lolo.local_4->f_00 = (struct t_shp_SPT_Header_bis *)lolo.local_1;
			lolo.local_1 += sizeof(struct t_shp_SPT_Header_bis);
			if(
				lolo.local_4->f_00->bMagic == 0x23 &&
				(lolo.local_4->f_00->bVersion == 0x10 || lolo.local_4->f_00->bVersion == 0x20)
			) {//else 006A2CA0
				lolo.local_4->f_04 = (struct t_shp_08_bis *)mem_calloc(lolo.local_4->f_00->f_04, sizeof(struct t_shp_08_bis), __FF7FILE__, 0x3a);
				if(lolo.local_4->f_04) {//else 006A2C9E
					for(lolo.i = 0; lolo.i < lolo.local_4->f_00->f_04; lolo.i ++) {
						lolo.local_4->f_04[lolo.i].pFrameInfo = (struct t_shp_Frame_Info *)lolo.local_1;
						lolo.local_1 += sizeof(struct t_shp_Frame_Info);
						//
						lolo.local_4->f_04[lolo.i].pSprites = (struct t_shp_Sprite *)lolo.local_1;
						lolo.local_1 += lolo.local_4->f_04[lolo.i].pFrameInfo->wCount * sizeof(struct t_shp_Sprite);
						lolo.dwError = 0;
					}//end for
				}
				//goto 006A2CC7
			} else {
				sprintf(lolo.local_105, "SHP ERROR: INCORRECT FILE TYPE OR VERSION %s \n", szFileName);
				dx_dbg_puts(lolo.local_105);
			}
		}
		//-- --//006A2CC7
		if(bp0c && bp0c->szDir)
			C_006901DD(&(bp0c->f_40), lolo.local_54, 0);//direct:set some current path?
		//-- --
	}
	//-- --//006A2CEE
	if(lolo.dwError) {
		C_006A2AB0(lolo.local_4);//[local]release "struct t_shp_0c *"
		lolo.local_4 = 0;
	}

	return lolo.local_4;
}

////////////////////////////////////////

//[local]convert .SPT to .S file?
//.SPT file contains C style array with byte values in hexadecimal form
// ex: { 0xaa, 0xbb, 0xcc ... }
int C_006A2D0E(const char *szFileName/*bp08*/) {
	struct {
		struct t_file_18 *f;//local_104
		char local_103[200];
		char local_53[200];
		int dwCount;//local_3
		int dwSuccess;//local_2
		char *local_1;
	}lolo;

	lolo.dwSuccess = 0;
	lolo.local_1 = C_006B3B3E(C_006B3AB1, &lolo.dwCount, szFileName);//token:serialize something?
	if(lolo.local_1) {
		file_extRemove(szFileName, lolo.local_103);
		sprintf(lolo.local_53, "%s.%s", lolo.local_103, D_00912A64);
		lolo.f = file_open(3/*CREATE*/, lolo.local_53);
		if(lolo.f) {
			if(file_write(lolo.dwCount, lolo.local_1, lolo.f))
				lolo.dwSuccess = 1;
			file_close(lolo.f);
		}
		mem_free(lolo.local_1, __FF7FILE__, 0x90);
	}

	return lolo.dwSuccess;
}

//[local]release "struct t_shp_30 *"
void C_006A2DE1(struct t_shp_30 *bp08) {
	if(bp08) {
		mem_free(bp08->f_08, __FF7FILE__, 0x9b);
		mem_free(bp08->f_04, __FF7FILE__, 0x9c);
		mem_free(bp08, __FF7FILE__, 0x9d);
	}
}

//shp:release SPT?
void C_006A2E34(struct t_shp_30 **bp08) {
	if(bp08) {
		C_006A2DE1(*bp08);//[local]release "struct t_shp_30 *"
		*bp08 = 0;
	}
}

//shp:open SPT file?
struct t_shp_30 *C_006A2E56(const char *szFileName/*bp08*/, struct t_rsd_74 *bp0c) {
	struct {
		int dwIsSamePage;//local_211
		int k;//local_210
		int j;//local_209
		int i;//local_208
		int dwSpriteCount;//local_207
		struct t_shp_Sprite *pSprite;//local_206
		int dwTexturePage;//local_205
		char local_204[200];
		int dwError;//local_154
		char local_153[200];
		int dwLength;//local_103
		struct t_shp_30 *local_102;
		unsigned char *local_101;
		char local_100[200];
		char local_50[200];
	}lolo;

	lolo.dwError = 1;
	lolo.local_102 = (struct t_shp_30 *)mem_calloc(1, sizeof(struct t_shp_30), __FF7FILE__, 0xb6);
	if(lolo.local_102) {//else 006A3251
		//-- --
		if(bp0c && bp0c->szDir)
			C_006901DD(&(bp0c->f_40), bp0c->szDir, lolo.local_204);//direct:set some current path?
		//-- --
		if(bp0c->dwUsePSXResources)
			C_006A2D0E(szFileName);//[local]convert .SPT to .S file?
		//-- --
		file_extRemove(szFileName, lolo.local_153);
		sprintf(lolo.local_50, "%s.%s", lolo.local_153, D_00912A64);
		lolo.local_102->f_08 = C_006829FE(&(bp0c->f_40), &lolo.dwLength, lolo.local_50);//file:...
		if(lolo.local_102->f_08) {//else 006A322A
			lolo.dwTexturePage = 0;
			lolo.local_101 = (unsigned char *)lolo.local_102->f_08;
			lolo.local_102->f_00 = (struct t_shp_SPT_Header *)lolo.local_101;
			lolo.local_101 += sizeof(struct t_shp_SPT_Header);
			if(
				lolo.local_102->f_00->bMagic == 0x23 &&
				(lolo.local_102->f_00->bVersion == 0x10 || lolo.local_102->f_00->bVersion == 0x20)
			) {//else 006A31F4
				lolo.local_102->f_04 = (struct t_shp_08_bis *)mem_calloc(lolo.local_102->f_00->dwFrameCount, sizeof(struct t_shp_08_bis), __FF7FILE__, 0xd9);
				if(lolo.local_102->f_04) {//else 006A31F2
					for(lolo.i = 0; lolo.i < lolo.local_102->f_00->dwFrameCount; lolo.i ++) {
						lolo.local_102->f_04[lolo.i].pFrameInfo = (struct t_shp_Frame_Info *)lolo.local_101;
						lolo.local_101 += sizeof(struct t_shp_Frame_Info);
						lolo.dwSpriteCount = lolo.local_102->f_04[lolo.i].pFrameInfo->wCount;
						lolo.local_102->f_04[lolo.i].pSprites = (struct t_shp_Sprite *)lolo.local_101;
						lolo.pSprite = lolo.local_102->f_04[lolo.i].pSprites;
						for(lolo.j = 0; lolo.j < lolo.dwSpriteCount; lolo.j ++) {
							if(lolo.dwTexturePage == 0) {
								lolo.local_102->f_10[lolo.dwTexturePage] = lolo.pSprite->tpage;
								lolo.dwTexturePage ++;
							} else {
								lolo.dwIsSamePage = 0;
								for(lolo.k = 0; lolo.k < lolo.dwTexturePage; lolo.k ++) {
									if(lolo.local_102->f_10[lolo.k] == lolo.pSprite->tpage) {
										lolo.dwIsSamePage = 1;
										break;
									}
								}//end for
								if(lolo.dwIsSamePage) {
									;
								} else {
									if(lolo.dwTexturePage >= 4) {
										sprintf(lolo.local_100, "SPT ERROR: FILE %s, MAXIMUM TEXTURE PAGES EXCEEDED \n", szFileName);
										dx_dbg_puts(lolo.local_100);
									} else {
										lolo.local_102->f_10[lolo.dwTexturePage] = lolo.pSprite->tpage;
										lolo.dwTexturePage ++;
									}
								}
							}
							lolo.pSprite ++;
						}//end for
						lolo.local_101 += lolo.dwSpriteCount * sizeof(struct t_shp_Sprite);
						lolo.dwError = 0;
					}//end for
				}
				//goto 006A321B
			} else {
				sprintf(lolo.local_100, "SPT ERROR: FILE %s, INCORRECT FILE TYPE OR VERSION \n", szFileName);
				dx_dbg_puts(lolo.local_100);
			}
			lolo.local_102->f_0c = lolo.dwTexturePage;
		}
		//-- --
		if(bp0c && bp0c->szDir)
			C_006901DD(&(bp0c->f_40), lolo.local_204, 0);//direct:set some current path?
		//-- --
	}
	//-- --
	if(lolo.dwError) {
		C_006A2DE1(lolo.local_102);//[local]release "struct t_shp_30 *"
		lolo.local_102 = 0;
	}

	return lolo.local_102;
}
