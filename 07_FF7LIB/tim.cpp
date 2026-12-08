/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\polygon\\tim.cpp"

#include "../ff7.h"

////////////////////////////////////////
//"TEX collection"
struct t_tim_08_ter {
	/*00*/int dwTexCount;
	/*04*/struct tTexHeader **f_04;
};
////////////////////////////////////////
int D_00DB2CE0;
int D_00DB2CE4;
////////////////////////////////////////
//[local]
void C_00696D00(struct t_tim_info *bp08) {
	struct {
		int dwHeight;//bp_14
		int dwTexWidth;//bp_10
		struct t_tim_08_bis *bp_0c;
		int dwWidth;//bp_08
		int dwTexHeight;//bp_04
	}lolo;

	if(bp08) {
		lolo.bp_0c = &(bp08->p_timPalette_DATA->f_04);
		lolo.dwWidth = lolo.bp_0c->w_W;
		lolo.dwHeight = lolo.bp_0c->w_H;
		bp08->dwTexX = 0;
		bp08->dwTexY = 0;
		bp08->f_2c = 0;
		switch(bp08->dwBPP) {
			case 4:
				lolo.dwWidth *= 4;
				bp08->dwTexX = lolo.bp_0c->w_DX % 0x40;
				bp08->dwTexX *= 4;
				bp08->dwTexY = lolo.bp_0c->w_DY % 0x100;
				bp08->f_2c = lolo.bp_0c->w_DX / 0x40;
				bp08->f_2c += (lolo.bp_0c->w_DY / 0x100) * 16;
			break;
			case 8:
				lolo.dwWidth *= 2;
				bp08->dwTexX = lolo.bp_0c->w_DX % 0x80;
				bp08->dwTexX *= 2;
				bp08->dwTexY = lolo.bp_0c->w_DY % 0x100;
				bp08->f_2c = lolo.bp_0c->w_DX / 0x80;
				bp08->f_2c += (lolo.bp_0c->w_DY / 0x100) * 8;
			break;
			case 16:
				lolo.dwWidth *= 1;
				bp08->dwTexX = lolo.bp_0c->w_DX % 0x100;
				bp08->dwTexX *= 1;
				bp08->dwTexY = lolo.bp_0c->w_DY % 0x100;
				bp08->f_2c = lolo.bp_0c->w_DX / 0x100;
				bp08->f_2c += (lolo.bp_0c->w_DY / 0x100) * 4;
			break;
			case 24:
				lolo.dwWidth = (lolo.dwWidth * 2) / 3;
			break;
		}//end switch
		bp08->dwTexX = 0;
		bp08->dwTexY = 0;
		lolo.dwTexWidth = lolo.dwWidth;
		if(!C_00690240(lolo.dwWidth))//plytopd:is power of 2?
			lolo.dwTexWidth = C_00690270(lolo.dwWidth);//plytopd:next power of 2?
		lolo.dwTexHeight = lolo.dwHeight;
		if(!C_00690240(lolo.dwHeight))//plytopd:is power of 2?
			lolo.dwTexHeight = C_00690270(lolo.dwHeight);//plytopd:next power of 2?
		bp08->dwTexWidth = lolo.dwTexWidth;
		bp08->dwTexHeight = lolo.dwTexHeight;
	}
}

//polygon.tim:release "struct t_tim_info"
void C_00696FBA(struct t_tim_info *bp08) {
	if(bp08) {
		if(bp08->p_timPalette_DATA) {
			mem_free(bp08->p_timPalette_DATA->f_0c, __FF7FILE__, 0x5e);
			mem_free(bp08->p_timPalette_DATA, __FF7FILE__, 0x5f);
		}
		if(bp08->p_timPalette_CLUT) {
			mem_free(bp08->p_timPalette_CLUT->f_0c, __FF7FILE__, 0x64);
			mem_free(bp08->p_timPalette_CLUT, __FF7FILE__, 0x65);
		}
		mem_free(bp08->f_00, __FF7FILE__, 0x68);
		mem_free(bp08, __FF7FILE__, 0x69);
	}
}

//[local]load TIM?
struct t_tim_info *C_00697061(struct t_file_10 *pLocator/*bp08*/, const char *szFileName/*bp0c*/) {
	struct {
		int dwDATASize;//bp_0e0
		int dwCLUTSize;//bp_0dc
		struct t_file_18 *bp_0d8;
		int dwError;//bp_0d4
		struct t_tim_info *bp_0d0;
		char bp_0cc[200];
		struct t_tim_fileHeader *bp_004;
	}lolo;

	lolo.dwError = 1;
	lolo.bp_0d0 = (struct t_tim_info *)mem_calloc(1, sizeof(struct t_tim_info), __FF7FILE__, 0x77);
	if(lolo.bp_0d0) {//else 0069751C
		lolo.bp_004 =
		lolo.bp_0d0->f_00 = (struct t_tim_fileHeader *)mem_calloc(1, sizeof(struct t_tim_fileHeader), __FF7FILE__, 0x7a);
		if(lolo.bp_004) {//else 0069751C
			lolo.bp_0d8 = file_open0(pLocator, szFileName);
			if(lolo.bp_0d8) {//else 0069751C
				//read header (size 8)
				if(file_read(sizeof(struct t_tim_fileHeader), lolo.bp_0d0->f_00, lolo.bp_0d8)) {//else 0069750D
					//check TIM signature
					if((lolo.bp_004->dw_ID & 0xff) == 0x10) {//else 006974E6
						//check TIM version
						if((lolo.bp_004->dw_ID & 0xff00) == 0) {//else 006974BD
							//-- CLUT INFO OPT --
							if(lolo.bp_004->dw_FLAG & 8) {//else 0069727B
								lolo.bp_0d0->p_timPalette_CLUT = (struct t_tim_palette *)mem_calloc(1, sizeof(struct t_tim_palette), __FF7FILE__, 0x8d);
								if(lolo.bp_0d0->p_timPalette_CLUT) {//else 00697279
									if(
										file_read(sizeof(int), &(lolo.bp_0d0->p_timPalette_CLUT->dw_BNUM), lolo.bp_0d8) &&
										file_read(sizeof(struct t_tim_08_bis), &(lolo.bp_0d0->p_timPalette_CLUT->f_04), lolo.bp_0d8)
									) {//else 00697279
										lolo.dwCLUTSize = lolo.bp_0d0->p_timPalette_CLUT->dw_BNUM - 0xc;
										if(lolo.dwCLUTSize > 0) {//else 00697279
											lolo.bp_0d0->p_timPalette_CLUT->f_0c = (unsigned short *)file_allocRead(lolo.dwCLUTSize, 1, lolo.bp_0d8);
											if(lolo.bp_0d0->p_timPalette_CLUT->f_0c) {//else 00697279
												switch(lolo.bp_0d0->f_00->dw_FLAG & 7) {
													case 0: lolo.bp_0d0->f_04 = lolo.dwCLUTSize / 0x20; break;
													case 1: lolo.bp_0d0->f_04 = lolo.dwCLUTSize / 0x200; break;
												}//end switch
												lolo.dwError = 0;
											}
										}
									}
								}
//00697279	goto 00697285
							} else {
								lolo.dwError = 0;
							}
//00697285
							//-- --
							if(lolo.dwError == 0) {//else 006974BB
								lolo.dwError = 1;
								lolo.bp_0d0->p_timPalette_DATA = (struct t_tim_palette *)mem_calloc(1, sizeof(struct t_tim_palette), __FF7FILE__, 0xb7);
								if(lolo.bp_0d0->p_timPalette_DATA) {//else 006974BB
									if(
										file_read(sizeof(int), &(lolo.bp_0d0->p_timPalette_DATA->dw_BNUM), lolo.bp_0d8) &&
										file_read(sizeof(struct t_tim_08_bis), &(lolo.bp_0d0->p_timPalette_DATA->f_04), lolo.bp_0d8)
									) {//else 006974BB
										lolo.dwDATASize = lolo.bp_0d0->p_timPalette_DATA->dw_BNUM - 0xc;
										if(lolo.dwDATASize > 0) {//else 006974B1
											lolo.bp_0d0->p_timPalette_DATA->f_0c = (unsigned short *)file_allocRead(lolo.dwDATASize, 1, lolo.bp_0d8);
											if(lolo.bp_0d0->p_timPalette_DATA->f_0c) {
												switch(lolo.bp_0d0->f_00->dw_FLAG & 7) {
													case 0://4-bit CLUT
														lolo.bp_0d0->dwBPP = 4;
														lolo.bp_0d0->dwWidth = lolo.bp_0d0->p_timPalette_DATA->f_04.w_W * 4;
														lolo.bp_0d0->dwHeight = lolo.bp_0d0->p_timPalette_DATA->f_04.w_H;
													break;
													case 1://8-bit CLUT
														lolo.bp_0d0->dwBPP = 8;
														lolo.bp_0d0->dwWidth = lolo.bp_0d0->p_timPalette_DATA->f_04.w_W * 2;
														lolo.bp_0d0->dwHeight = lolo.bp_0d0->p_timPalette_DATA->f_04.w_H;
													break;
													case 2://15-bit direct
														lolo.bp_0d0->dwBPP = 16;
														lolo.bp_0d0->dwWidth = lolo.bp_0d0->p_timPalette_DATA->f_04.w_W;
														lolo.bp_0d0->dwHeight = lolo.bp_0d0->p_timPalette_DATA->f_04.w_H;
													break;
													case 3://24-bit direct
														lolo.bp_0d0->dwBPP = 24;
														lolo.bp_0d0->dwWidth = (lolo.bp_0d0->p_timPalette_DATA->f_04.w_W * 2) / 3;
														lolo.bp_0d0->dwHeight = lolo.bp_0d0->p_timPalette_DATA->f_04.w_H;
													break;
												}
												C_00696D00(lolo.bp_0d0);//[local]
												lolo.dwError = 0;
											}
											//goto 006974BB
										} else {
											lolo.dwError = 0;
										}
									}
								}
							}
//006974BB	goto 006974E4
						} else {
							sprintf(lolo.bp_0cc, "ERROR: INCORRECT TIM VERSION FOR FILE %s \n", szFileName);
							dx_dbg_puts(lolo.bp_0cc);
						}

//006974E4	goto 0069750D
					} else {
						sprintf(lolo.bp_0cc, "ERROR: FILE %s IS NOT A TIM FILE \n", szFileName);
						dx_dbg_puts(lolo.bp_0cc);
					}
				}
//0069750D
				file_close(lolo.bp_0d8);
			}
		}
	}
	if(lolo.dwError) {
		C_00696FBA(lolo.bp_0d0);//polygon.tim:release "struct t_tim_info"
		lolo.bp_0d0 = 0;
	}

	return lolo.bp_0d0;
}

//tim:load TIM?
struct t_tim_info *C_00697558(const char *szFileName/*bp08*/) {
	struct t_file_10 sLocator;

	file_initLocator(0/*READ*/, &sLocator);

	return C_00697061(&sLocator, szFileName);//[local]load TIM?
}

//[local]width to byte count?
int C_00697580(int dw_PMODE/*bp08*/, int dwWidth/*bp0c*/) {
	int dwResult;
	
	dwResult = 0;
	switch(dw_PMODE) {
		case 0: dwResult = dwWidth * 4; break;
		case 1: dwResult = dwWidth * 2; break;
		case 2: dwResult = dwWidth; break;
		case 3: dwResult = (dwWidth * 2) / 3; break;
	}//end switch

	return dwResult;
}

//[local]4444 to 8888?
int C_006975E7(int bp08) {
	int local_1;
	
	local_1 =
		(bp08 & 0x000f) |
		((bp08 & 0x00f0) << 4) |
		((bp08 & 0x0f00) << 8) |
		((bp08 & 0xf000) << 12)
	;

	return local_1;
}

char __00697625(unsigned short bp08) {
	char local_1;
	
	local_1 = (bp08 & 0xf) | ((bp08 & 0xf00) >> 4);

	return local_1;
}

//tim:create TEX from TIM?
struct tTexHeader *C_00697652(
	int dwX/*bp08*/, int dwY/*bp0c*/, int dwWidth/*bp10*/, int dwHeight/*bp14*/,
	struct t_tim_info *bp18,
	const char *szFileName/*bp1c*/
) {
	struct {
		//int bp_474;
		//-- --
		//unsigned char *pNewData;//bp_470
		//unsigned char *pSrcData;//bp_46c
		//unsigned char *pDstData;//bp_468
		//int dwNewWidth;//bp_464
		//char bp_460[200];
		//int dwNewHeight;//bp_398
		//int dwDiffHeight;//bp_394
		//int dwDiffWidth;//bp_390
		//-- --
		//DECL_unsigned_short(bp_38c);
		//-- --
		//int bp_388;
		//unsigned char *bp_384;
		//int bp_380;
		//-- --
		//unsigned short *bp_37c;
		//-- --
		//unsigned char *bp_378;
		//int bp_374;
		//-- --
		//int bp_370;
		//int bp_36c;
		//-- --
		//char bp_368[200];
		//-- --
		//tBGRA *bp_2a0;
		//-- --
		//int bp_29c;
		//int bp_298;
		//int bp_294;
		//int bp_290;
		//tBGRA *bp_28c;
		//unsigned bp_288;
		//tBGRA *bp_284;
		//int bp_280;
		//-- --
		//char bp_27c[200];
		//-- --
		//DECL_unsigned_short(wPalEntry);//bp_1b4
		//-- --
		//char bp_1b0[200];
		//-- --
		int dwPal_index0;//bp_e8
		int *bp_e4;
		int bp_e0;
		int dwPal_index1;//bp_dc
		int blueMask;//bp_d8
		struct tTextureInfo *bp_d4;
		int dwError;//bp_d0
		int bp_cc;
		int bp_c8;
		int bp_c4;
		struct t_tim_palette *bp_c0;
		struct tTexHeader *bp_bc;
		int bp_b8;
		int bp_b4;
		int bp_b0;
		int bp_ac;
		int greenMask;//bp_a8
		int bp_a4;
		struct tTextureInfo *bp_a0;
		int bp_9c;
		int bp_98;
		int *bp_94;
		int redMask;//bp_90;
		int alphaMask;//bp_8c;
		int bp_88;
		int bitCount;//bp_84;
		struct tTextureInfo bp_80;
	}lolo;

	//-- --
	lolo.bp_d4 = &lolo.bp_80;
	memset(lolo.bp_d4, 0, sizeof(struct tTextureInfo));
	//-- --
	if(dwWidth > 0 && dwHeight > 0)
		lolo.bp_cc = 0;
	else
		lolo.bp_cc = 1;
	//-- --
	lolo.dwError = 1;
	lolo.bp_bc = 0;
	if(bp18) {//else 00698E42
		lolo.bp_bc = C_00688C46();//dx_graph:alloc "struct tTexHeader *"
		if(lolo.bp_bc) {//else 00698E42
			lolo.bp_e4 = 0;
			lolo.bp_a0 = &(lolo.bp_bc->f_3c);
			lolo.bp_c0 = bp18->p_timPalette_DATA;
			//-- --
			lolo.bitCount = 16;
			lolo.redMask = 0x001f;
			lolo.greenMask = 0x03e0;
			lolo.blueMask = 0x7c00;
			lolo.alphaMask = 0x8000;
			C_00685E62(lolo.bitCount, lolo.redMask, lolo.greenMask, lolo.blueMask, lolo.alphaMask, lolo.bp_d4);//dx_graph:"make_pixelformat"?
			//-- --
			lolo.bp_c4 = 0;
			lolo.bp_98 = 0;

			lolo.bp_bc->f_04 = 0;
			lolo.bp_bc->f_08 = 0;
			lolo.bp_bc->f_0c = 0;
			lolo.bp_bc->f_14 = 4;
			lolo.bp_bc->f_18 = 8;
			lolo.bp_bc->f_1c = 0;
			lolo.bp_bc->f_20 = 8;
			lolo.bp_bc->f_24 = 8;
			lolo.bp_bc->f_28 = 32;
			lolo.bp_bc->f_e4 = bp18->p_timPalette_DATA->f_04.w_DX;
			lolo.bp_bc->f_e8 = bp18->p_timPalette_DATA->f_04.w_DY;
			switch(bp18->f_00->dw_FLAG & 7) {
				case 0: case 1://4-bit CLUT//8-bit CLUT
					lolo.bp_a0->dwBitsPerPixel = 8;
					lolo.bp_a0->dwBytesPerPixel = 1;
					switch(bp18->f_00->dw_FLAG & 7) {
						case 0://4-bit CLUT
							lolo.bp_bc->dwPaletteEntryCount = 0x10;
							lolo.bp_bc->dwBPP = 4;
						break;
						case 1://8-bit CLUT
							lolo.bp_bc->dwPaletteEntryCount = 0x100;
							lolo.bp_bc->dwBPP = 8;
						break;
					}//end switch
					if(lolo.bp_bc->dwPaletteEntryCount > 0)
						lolo.bp_bc->dwPaletteCount = bp18->f_04;
					lolo.bp_a0->dwUsePalette = 1;
					lolo.bp_a0->dwBitsPerIndex = 8;
					lolo.bp_a0->f_18 = 0;
					if(bp18->f_38)
						lolo.bp_a0->f_1c = lolo.bp_bc->dwPaletteEntryCount;
					else
						lolo.bp_a0->f_1c = lolo.bp_bc->dwPaletteEntryCount * lolo.bp_bc->dwPaletteCount;
					lolo.bp_a0->f_20 = lolo.bp_bc->dwPaletteEntryCount;
					lolo.bp_a0->f_24 = (tBGRA *)mem_calloc(lolo.bp_a0->f_1c, sizeof(tBGRA), __FF7FILE__, 0x1d4);
					//-- --
					if(0) {
						char bp_1b0[200];

						sprintf(bp_1b0, "%s TOTAL PALETTES %d ENTRIES PER PALETTE %d \n", szFileName, lolo.bp_bc->dwPaletteCount, lolo.bp_bc->dwPaletteEntryCount);
						dx_dbg_puts(bp_1b0);
					}
					//-- --
					lolo.bp_bc->f_dc = bp18->p_timPalette_CLUT->f_04.w_DX;
					lolo.bp_bc->f_e0 = bp18->p_timPalette_CLUT->f_04.w_DY;
					if(bp18->f_38) {
						lolo.dwPal_index0 = bp18->f_3c * lolo.bp_a0->f_20;
						lolo.dwPal_index1 = lolo.dwPal_index0 + lolo.bp_a0->f_20;
					} else {
						lolo.dwPal_index0 = 0;
						lolo.dwPal_index1 = lolo.bp_a0->f_1c;
					}
					lolo.bp_c8 = 0;
					for(lolo.bp_e0 = lolo.dwPal_index0; lolo.bp_e0 < lolo.dwPal_index1; lolo.bp_e0 ++) {
						unsigned short wPalEntry;//bp_1b4

						wPalEntry = bp18->p_timPalette_CLUT->f_0c[lolo.bp_e0];
						if(wPalEntry == 0) {
							lolo.bp_a0->f_24[lolo.bp_c8].bgra = 0;
							lolo.bp_c4 = 1;
							//goto 00697D37
						} else if(wPalEntry & 0x8000) {//else 00697C80
							if(wPalEntry & (~0x8000)) {//else 00697BD7
								lolo.bp_a0->f_24[lolo.bp_c8] = C_00686514(wPalEntry, lolo.bp_d4);//dx_graph:[16bpp,24bpp,32bpp]
								lolo.bp_a0->f_24[lolo.bp_c8].c.a = 0xfe;
								if(
									lolo.bp_a0->f_24[lolo.bp_c8].c.r < 1 &&
									lolo.bp_a0->f_24[lolo.bp_c8].c.g < 1 &&
									lolo.bp_a0->f_24[lolo.bp_c8].c.b < 1
								) {//else 00697BC8
									if(0) {
										lolo.bp_a0->f_24[lolo.bp_c8].c.r = 0xff;
										lolo.bp_a0->f_24[lolo.bp_c8].c.g = 0;
										lolo.bp_a0->f_24[lolo.bp_c8].c.b = 0;
										lolo.bp_a0->f_24[lolo.bp_c8].c.a = 0xff;
									}
								} else {
									lolo.bp_98 = 1;
								}
								//goto 00697C7B
							} else {
								lolo.bp_a0->f_24[lolo.bp_c8].c.r = 1;
								lolo.bp_a0->f_24[lolo.bp_c8].c.g = 1;
								lolo.bp_a0->f_24[lolo.bp_c8].c.b = 1;
								lolo.bp_a0->f_24[lolo.bp_c8].c.a = 0xff;
								if(0) {//else 00697C7B
									lolo.bp_a0->f_24[lolo.bp_c8].c.r = 0xff;
									lolo.bp_a0->f_24[lolo.bp_c8].c.g = 0;
									lolo.bp_a0->f_24[lolo.bp_c8].c.b = 0;
									lolo.bp_a0->f_24[lolo.bp_c8].c.a = 0xff;
								}
							}
//00697C7B	goto 00697D37
						} else {
							lolo.bp_a0->f_24[lolo.bp_c8] = C_00686514(wPalEntry, lolo.bp_d4);//dx_graph:[16bpp,24bpp,32bpp]
							lolo.bp_a0->f_24[lolo.bp_c8].c.a = 0xff;
							if(0) {//else 00697D37
								if(
									lolo.bp_a0->f_24[lolo.bp_c8].c.r < 1 &&
									lolo.bp_a0->f_24[lolo.bp_c8].c.g < 1 &&
									lolo.bp_a0->f_24[lolo.bp_c8].c.b < 1
								) {//else 00697D37
									lolo.bp_a0->f_24[lolo.bp_c8].bgra = 0;
								}
							}
						}
//00697D37
						//-- --
						if(0) {
							lolo.bp_a0->f_24[lolo.bp_c8].c.r = 0xff;
							lolo.bp_a0->f_24[lolo.bp_c8].c.g = 0;
							lolo.bp_a0->f_24[lolo.bp_c8].c.b = 0;
							lolo.bp_a0->f_24[lolo.bp_c8].c.a = 0xff;
						}
						//-- --
						if(0) {//else 00697E47
							char bp_27c[200];
							if(lolo.bp_c8 == 0) {
								sprintf(bp_27c, "TIM FILE %s \n", szFileName);
								dx_dbg_puts(bp_27c);
							}
							sprintf(bp_27c, "PALETTE INDEX %d RGBA %2X %2X %2X %2X \n", lolo.bp_c8,
								lolo.bp_a0->f_24[lolo.bp_c8].c.r,
								lolo.bp_a0->f_24[lolo.bp_c8].c.g,
								lolo.bp_a0->f_24[lolo.bp_c8].c.b,
								lolo.bp_a0->f_24[lolo.bp_c8].c.a
							);
							dx_dbg_puts(bp_27c);
						}
						//-- --
						lolo.bp_c8 ++;
					}//end for
				break;
			}//end switch
			//-- --
			if(lolo.bp_c4 && lolo.bp_a0->f_1c > 0) {//else 006980BD
				lolo.bp_e4 = (int *)mem_calloc(lolo.bp_a0->f_1c, sizeof(int), __FF7FILE__, 0x264);
				for(lolo.bp_c8 = 0; lolo.bp_c8 < lolo.bp_bc->dwPaletteEntryCount; lolo.bp_c8 ++)
					lolo.bp_e4[lolo.bp_c8] = lolo.bp_c8;
				//-- inhibited by RSD_04 --
				if(bp18->f_34) {//else 006980BD
					struct {
						int bp_29c;
						int bp_298;
						int bp_294;
						int bp_290;
						tBGRA *bp_28c;
						unsigned bp_288;
						tBGRA *bp_284;
						int bp_280;
					}lolo2;

					if(bp18->f_38) {
						lolo2.bp_290 = bp18->f_3c;
						lolo2.bp_294 = lolo2.bp_290 + 1;
					} else {
						lolo2.bp_290 = 0;
						lolo2.bp_294 = lolo.bp_bc->dwPaletteCount;
					}
					lolo2.bp_28c = lolo.bp_a0->f_24;
					for(lolo2.bp_280 = lolo2.bp_290; lolo2.bp_280 < lolo2.bp_294; lolo2.bp_280 ++) {
						lolo2.bp_298 = 0;
						lolo2.bp_29c = 0;
						lolo2.bp_284 = lolo2.bp_28c;
						lolo2.bp_288 = lolo2.bp_284->bgra;
						for(lolo.bp_c8 = 0; lolo.bp_c8 < lolo.bp_bc->dwPaletteEntryCount; lolo.bp_c8 ++) {
							lolo.bp_e4[lolo.bp_c8] = lolo.bp_c8;
							if(lolo2.bp_28c->bgra == 0) {//else 006980A4
								if(lolo.bp_c8 == 0) {//else 0069802D
									if(0) {
										lolo2.bp_28c->c.r = 0xff;
										lolo2.bp_28c->c.g = 0;
										lolo2.bp_28c->c.b = 0;
										lolo2.bp_28c->c.a = 0xff;
									}
									lolo2.bp_298 = 1;
									//goto 006980A4
								} else {
									if(lolo2.bp_298) {
										lolo2.bp_298 = 1;
										//goto 00698087
									} else {
										lolo2.bp_284->bgra = 0;
										lolo2.bp_28c->bgra = lolo2.bp_288;
										lolo.bp_e4[0] = lolo.bp_c8;
										if(0)
											dx_dbg_puts("COLOR SWAP \n");
										lolo2.bp_298 = 1;
									}
									lolo.bp_e4[lolo.bp_c8] = 0;
									lolo2.bp_29c = 1;
								}
							}
							lolo2.bp_28c ++;
						}//end for
					}//end for
				}
				//-- --
			}
			//-- --
			if(lolo.bp_a0->f_1c > 0) {//else 00698224
				tBGRA *bp_2a0;

				bp_2a0 = lolo.bp_a0->f_24;
				for(lolo.bp_c8 = 0; lolo.bp_c8 < lolo.bp_a0->f_1c; lolo.bp_c8 ++) {
					//-- debug option --
					if(bp18->f_30 & 0x10000) {//else 006981A9
						char bp_368[200];

						if(lolo.bp_c8 == 0) {
							sprintf(bp_368, "TIM FILE %s \n", szFileName);
							dx_dbg_puts(bp_368);
						}
						sprintf(bp_368, "P %03d RGBA %2X %2X %2X %2X \n", lolo.bp_c8,
							bp_2a0->c.r,
							bp_2a0->c.g,
							bp_2a0->c.b,
							bp_2a0->c.a
						);
						dx_dbg_puts(bp_368);
					}
					//-- color "low" threshold? --
					if(bp18->f_30 & 1) {
						if(
							bp_2a0->c.r <= bp18->f_40.c.r &&
							bp_2a0->c.g <= bp18->f_40.c.g &&
							bp_2a0->c.b <= bp18->f_40.c.b
						) bp_2a0->bgra &= 0xff000000;
					}
					//-- --
					bp_2a0 ++;
				}//end for
			}
			//-- --
			lolo.bp_a4 = C_00697580(bp18->f_00->dw_FLAG & 7, lolo.bp_c0->f_04.w_W);//[local]width to byte count?
			lolo.bp_9c = lolo.bp_c0->f_04.w_H;
			if(lolo.bp_cc) {
				lolo.bp_a0->dwWidth = lolo.bp_a4;
				lolo.bp_a0->dwHeight = lolo.bp_9c;
			} else {
				struct {
					int bp_370;
					int bp_36c;
				}lolo2;

				lolo.bp_a0->dwWidth = dwWidth;
				lolo.bp_a0->dwHeight = dwHeight;
				lolo2.bp_36c = lolo.bp_a4 - dwX;
				lolo2.bp_370 = lolo.bp_9c - dwY;
				if(dwWidth > lolo2.bp_36c)
					lolo.bp_a0->dwWidth = lolo2.bp_36c;
				if(dwHeight > lolo2.bp_370)
					lolo.bp_a0->dwHeight = lolo2.bp_370;
			}
			//-- --
			switch(bp18->f_00->dw_FLAG & 7) {
				case 0://4-bit CLUT
					lolo.bp_bc->f_d4 = (unsigned char *)mem_calloc(lolo.bp_a0->dwWidth * lolo.bp_a0->dwHeight, sizeof(unsigned char), __FF7FILE__, 0x30c);
					lolo.bp_94 = (int *)lolo.bp_bc->f_d4;
					if(lolo.bp_94) {//else 006984EC
						lolo.bp_b4 = lolo.bp_a4 / 4;
						lolo.bp_88 = dwY * lolo.bp_b4 + dwX / 4;
						lolo.bp_c8 = 0;
						for(lolo.bp_b8 = 0; lolo.bp_b8 < lolo.bp_a0->dwHeight; lolo.bp_b8 ++) {
							lolo.bp_ac = lolo.bp_88;
							for(lolo.bp_b0 = 0; lolo.bp_b0 < lolo.bp_a0->dwWidth; lolo.bp_b0 += 4) {
								lolo.bp_94[lolo.bp_c8] = C_006975E7(lolo.bp_c0->f_0c[lolo.bp_ac]);//[local]4444 to 8888?
								if(lolo.bp_e4) {//else 006984B2
									struct {
										unsigned char *bp_378;
										int bp_374;
									}lolo2;

									lolo2.bp_378 = (unsigned char *)&(lolo.bp_94[lolo.bp_c8]);
									for(lolo2.bp_374 = 0; lolo2.bp_374 < 4; lolo2.bp_374 ++) {
										D_00DB2CE0 = lolo2.bp_378[lolo2.bp_374];
										lolo2.bp_378[lolo2.bp_374] = lolo.bp_e4[D_00DB2CE0];
									}//end for
								}
								lolo.bp_ac ++;
								lolo.bp_c8 ++;
							}//end for
							lolo.bp_88 += lolo.bp_b4;
						}//end for
					}
				break;
				case 1://8-bit CLUT
					lolo.bp_bc->f_d4 = (unsigned char *)mem_calloc(lolo.bp_a0->dwWidth * lolo.bp_a0->dwHeight, 1, __FF7FILE__, 0x344);
					{
						unsigned short *bp_37c;

						bp_37c = (unsigned short *)lolo.bp_bc->f_d4;
						if(bp_37c) {//else 00698639
							lolo.bp_b4 = lolo.bp_a4 / 2;
							lolo.bp_88 = dwY * lolo.bp_b4 + dwX / 2;
							lolo.bp_c8 = 0;
							for(lolo.bp_b8 = 0; lolo.bp_b8 < lolo.bp_a0->dwHeight; lolo.bp_b8 ++) {
								lolo.bp_ac = lolo.bp_88;
								for(lolo.bp_b0 = 0; lolo.bp_b0 < lolo.bp_a0->dwWidth; lolo.bp_b0 += 2) {
									bp_37c[lolo.bp_c8] = lolo.bp_c0->f_0c[lolo.bp_ac];
									lolo.bp_ac ++;
									lolo.bp_c8 ++;
								}//end for
								lolo.bp_88 += lolo.bp_b4;
							}//end for
						}
					}
					if(lolo.bp_e4) {//else 006986CD
						struct {
							int bp_388;
							unsigned char *bp_384;
							int bp_380;
						}lolo2;

						lolo2.bp_384 = (unsigned char *)lolo.bp_bc->f_d4;
						lolo2.bp_388 = lolo.bp_a0->dwWidth * lolo.bp_a0->dwHeight;
						for(lolo2.bp_380 = 0; lolo2.bp_380 < lolo2.bp_388; lolo2.bp_380 ++) {
							D_00DB2CE4 = lolo2.bp_384[lolo2.bp_380];
							lolo2.bp_384[lolo2.bp_380] = lolo.bp_e4[D_00DB2CE4];
						}//end for
					}
				break;
				case 2://15-bit direct
					lolo.bp_bc->dwBPP = 16;
					//-- --
					lolo.bitCount = 16;
					lolo.redMask = 0x001f;
					lolo.greenMask = 0x03e0;
					lolo.blueMask = 0x7c00;
					lolo.alphaMask = 0x8000;
					C_00685E62(lolo.bitCount, lolo.redMask, lolo.greenMask, lolo.blueMask, lolo.alphaMask, lolo.bp_a0);//dx_graph:"make_pixelformat"?
					//-- --
					lolo.bp_c8 = 0;
					for(lolo.bp_b8 = 0; lolo.bp_b8 < lolo.bp_c0->f_04.w_H; lolo.bp_b8 ++) {
						unsigned short bp_38c = lolo.bp_c0->f_0c[lolo.bp_c8];
						for(lolo.bp_b0 = 0; lolo.bp_b0 < lolo.bp_c0->f_04.w_W; lolo.bp_b0 ++) {
							if(bp_38c == 0)
								lolo.bp_c4 = 1;
							else if(bp_38c & 0x8000)
								lolo.bp_98 = 1;
							lolo.bp_c8 ++;
						}//end for
					}//end for
					lolo.bp_bc->f_d4 = (unsigned char *)mem_memdup(lolo.bp_a0->dwWidth * lolo.bp_a0->dwHeight * lolo.bp_a0->dwBytesPerPixel, lolo.bp_c0->f_0c);
				break;
				case 3://24-bit direct
					lolo.bp_bc->dwBPP = 24;
					//-- --
					lolo.bitCount = 24;
					lolo.redMask = 0x0000ff;
					lolo.greenMask = 0x00ff00;
					lolo.blueMask = 0xff0000;
					lolo.alphaMask = 0;
					C_00685E62(lolo.bitCount, lolo.redMask, lolo.greenMask, lolo.blueMask, lolo.alphaMask, lolo.bp_a0);//dx_graph:"make_pixelformat"?
					//-- --
					lolo.bp_bc->f_d4 = (unsigned char *)mem_memdup(lolo.bp_a0->dwWidth * lolo.bp_a0->dwHeight * lolo.bp_a0->dwBytesPerPixel, lolo.bp_c0->f_0c);
				break;
			}//end switch
			//-- --
			if(lolo.bp_bc->f_d4) {//else 00698E29
				struct {
					unsigned char *pNewData;//bp_470
					unsigned char *pSrcData;//bp_46c
					unsigned char *pDstData;//bp_468
					int dwNewWidth;//bp_464
					char bp_460[200];
					int dwNewHeight;//bp_398
					int dwDiffHeight;//bp_394
					int dwDiffWidth;//bp_390
				}lolo2;

				//-- adjust width and height to power of 2 --
				if(C_00690240(lolo.bp_a0->dwWidth) && C_00690240(lolo.bp_a0->dwHeight)) {//plytopd:is power of 2?
					lolo.dwError = 0;
					//goto 00698D41
				} else {
					lolo2.dwNewWidth = lolo.bp_a0->dwWidth;
					if(!C_00690240(lolo.bp_a0->dwWidth)) {//plytopd:is power of 2?//else 006989BF
						lolo2.dwNewWidth = C_00690270(lolo.bp_a0->dwWidth);//plytopd:next power of 2?
						if(0) {
							sprintf(lolo2.bp_460, "TIM FILE %s: WIDTH %d IS NOT A POWER OF TWO \n", szFileName, lolo.bp_a0->dwWidth);
							dx_dbg_puts(lolo2.bp_460);
						}
					}
					lolo2.dwNewHeight = lolo.bp_a0->dwHeight;
					if(!C_00690240(lolo.bp_a0->dwHeight)) {//plytopd:is power of 2?//else 00698A33
						lolo2.dwNewHeight = C_00690270(lolo.bp_a0->dwHeight);//plytopd:next power of 2?
						if(0) {
							sprintf(lolo2.bp_460, "TIM FILE %s: HEIGHT %d IS NOT A POWER OF TWO \n", szFileName, lolo.bp_a0->dwHeight);
							dx_dbg_puts(lolo2.bp_460);
						}
					}
					lolo2.dwDiffWidth = lolo2.dwNewWidth - lolo.bp_a0->dwWidth;
					lolo2.dwDiffHeight = lolo2.dwNewHeight - lolo.bp_a0->dwHeight;//unused
					lolo2.pNewData = (unsigned char *)mem_calloc(1, lolo2.dwNewWidth * lolo2.dwNewHeight * lolo.bp_a0->dwBytesPerPixel, __FF7FILE__, 0x3e2);
					if(lolo2.pNewData) {//else 00698D41
						//-- copy data in new array --
						lolo2.pDstData = lolo2.pNewData;
						lolo2.pSrcData = lolo.bp_bc->f_d4;
						for(lolo.bp_b8 = 0; lolo.bp_b8 < lolo.bp_a0->dwHeight; lolo.bp_b8 ++) {
							memcpy(lolo2.pDstData, lolo2.pSrcData, lolo.bp_a0->dwWidth * lolo.bp_a0->dwBytesPerPixel);
							lolo2.pSrcData += lolo.bp_a0->dwWidth * lolo.bp_a0->dwBytesPerPixel;
							lolo2.pDstData += lolo2.dwNewWidth * lolo.bp_a0->dwBytesPerPixel;
						}//end for
						mem_free(lolo.bp_bc->f_d4, __FF7FILE__, 0x3f1);
						//-- flag 2 & flag 4 --
						if(lolo.bp_a0->dwBytesPerPixel == 1) {//else 00698D08
							//-- looks like WRAP_S:GL_CLAMP --
							if((bp18->f_30 & 2) && lolo2.dwDiffWidth > 0) {//else 00698C36
								lolo2.pDstData = lolo2.pNewData;
								for(lolo.bp_b8 = 0; lolo.bp_b8 < lolo.bp_a0->dwHeight; lolo.bp_b8 ++) {
									C_0069BC10(
										lolo2.pDstData[lolo.bp_a0->dwWidth - 1],
										lolo2.dwDiffWidth * lolo.bp_a0->dwBytesPerPixel,
										lolo2.pDstData + lolo.bp_a0->dwWidth
									);//kind of memset?
									lolo2.pDstData += lolo2.dwNewWidth * lolo.bp_a0->dwBytesPerPixel;
								}//end for
							}
							//-- looks like WRAP_T::GL_CLAMP --
							if(bp18->f_30 & 4) {//else 00698D08
								lolo2.pDstData = lolo2.pNewData + lolo.bp_a0->dwHeight * lolo2.dwNewWidth * lolo.bp_a0->dwBytesPerPixel;
								for(lolo.bp_b8 = lolo.bp_a0->dwHeight; lolo.bp_b8 < lolo2.dwNewHeight; lolo.bp_b8 ++) {
									C_0069BD1A(
										lolo.bp_a0->dwWidth * lolo.bp_a0->dwBytesPerPixel,
										lolo2.pDstData,
										lolo2.pNewData + (lolo.bp_a0->dwHeight - 1) * lolo2.dwNewWidth * lolo.bp_a0->dwBytesPerPixel
									);//some "fast" memcpy?
									lolo2.pDstData += lolo2.dwNewWidth * lolo.bp_a0->dwBytesPerPixel;
								}//end for
							}
							//-- --
						}
						//-- --00698D08
						lolo.bp_a0->dwWidth = lolo2.dwNewWidth;
						lolo.bp_a0->dwHeight = lolo2.dwNewHeight;
						lolo.bp_bc->f_d4 = lolo2.pNewData;
						lolo.dwError = 0;
					}
				}
				//-- --00698D41
				if(lolo.bp_98)
					lolo.bp_bc->f_1c = 4;
				lolo.bp_bc->f_08 = lolo.bp_c4;
				lolo.bp_bc->f_0c = lolo.bp_98;
				lolo.bp_bc->f_10 = bp18->f_2c;
				//-- COLOR KEY --
				if(0) {//else 00698E29
					if(lolo.bp_bc->dwPaletteCount > 0) {//else 00698E29
						lolo.bp_bc->f_bc = 1;
						lolo.bp_bc->f_c0 = (unsigned char *)mem_calloc(lolo.bp_bc->dwPaletteCount, sizeof(unsigned char), __FF7FILE__, 0x433);
						for(int bp_474 = 0; bp_474 < lolo.bp_bc->dwPaletteCount; bp_474 ++) {
							if(bp_474 & 1)
								lolo.bp_bc->f_c0[bp_474] = 1;
						}//end for
					}
				}
				//-- --
			}
			//-- --00698E29
			mem_free(lolo.bp_e4, __FF7FILE__, 0x443);
		}
	}
//00698E42
	if(lolo.dwError) {
		C_00688B95(lolo.bp_bc);//dx_graph:registry.clean "struct tTexHeader *"
		lolo.bp_bc = 0;
	}

	return lolo.bp_bc;
}


//tim:create TEX from TIM(0)?
struct tTexHeader *C_00698E80(struct t_tim_info *bp08, char const *szFileName/*bp0c*/) {
	struct tTexHeader *local_1;

	//-- --
	if(0) {//else 00698F02
		if(
			(
				(bp08->f_00->dw_FLAG & 8) &&
				(bp08->f_00->dw_FLAG & 7) == 0 &&
				(bp08->p_timPalette_DATA->f_04.w_W * 4) > 0x100
			) || (
				(bp08->f_00->dw_FLAG & 7) == 1 &&
				(bp08->p_timPalette_DATA->f_04.w_W * 2) > 0x100
			)
		) {//else 00698F02
			local_1 = C_00697652(0x100, 0, 64, 64, bp08, szFileName);//tim:create TEX from TIM?

			return local_1;
		}
	}
	//-- --
	local_1 = C_00697652(0, 0, 0, 0, bp08, szFileName);//tim:create TEX from TIM?

	return local_1;
}

//release TEX collection
void __00698F24(int bp08, struct t_tim_08_ter *bp0c) {
	int i;

	if(bp0c) {
		if(bp0c->f_04) {//else 00698F89
			if(bp08) {//else 00698F70
				for(i = 0; i < bp0c->dwTexCount; i ++)
					C_00688B95(bp0c->f_04[i]);//dx_graph:registry.clean "struct tTexHeader *"
			}
			mem_free(bp0c->f_04, __FF7FILE__, 0x477);
		}
		mem_free(bp0c, __FF7FILE__, 0x47a);
	}
}

//[local]allocate TEX collection
struct t_tim_08_ter *C_00698FA3(int dwTexCount/*bp08*/) {
	struct t_tim_08_ter *local_1;
	
	local_1 = 0;
	if(dwTexCount > 0) {
		local_1 = (struct t_tim_08_ter *)mem_calloc(1, sizeof(struct t_tim_08_ter), __FF7FILE__, 0x485);
		if(local_1) {
			local_1->dwTexCount = dwTexCount;
			local_1->f_04 = (struct tTexHeader **)mem_calloc(dwTexCount, sizeof(struct tTexHeader *), __FF7FILE__, 0x489);
		}
	}

	return local_1;
}

//create TEX collection from TIM?
struct t_tim_08_ter *__00699000(
	int dwMaxWidth/*bp08*/, int dwMaxHeight/*bp0c*/,
	struct t_tim_info *bp10,
	const char *szFileName/*bp14*/
) {
	struct {
		int local_9;
		int dwHeight;//local_8
		int dwTexCount;//local_7
		struct t_tim_palette *local_6;
		struct tTexHeader *local_5;
		struct t_tim_08_ter *local_4;
		int dwY;//local_3
		int dwX;//local_2
		int dwWidth;//local_1
	}lolo;

	lolo.local_6 = bp10->p_timPalette_DATA;
	lolo.dwWidth = C_00697580(bp10->f_00->dw_FLAG & 7, lolo.local_6->f_04.w_W);//[local]width to byte count?
	lolo.dwHeight = lolo.local_6->f_04.w_H;
	lolo.dwTexCount = 0;
	for(lolo.dwY = 0; lolo.dwY < lolo.dwHeight + dwMaxHeight - 1; lolo.dwY += dwMaxHeight) {
		for(lolo.dwX = 0; lolo.dwX < lolo.dwWidth + dwMaxWidth - 1; lolo.dwX += dwMaxWidth) {
			lolo.dwTexCount ++;
		}//end for
	}//end for
	lolo.local_4 = C_00698FA3(lolo.dwTexCount);//[local]allocate TEX collection
	if(lolo.local_4) {
		lolo.local_9 = 0;
		for(lolo.dwY = 0; lolo.dwY < lolo.dwHeight + dwMaxHeight - 1; lolo.dwY += dwMaxHeight) {
			for(lolo.dwX = 0; lolo.dwX < lolo.dwWidth + dwMaxWidth - 1; lolo.dwX += dwMaxWidth) {
				lolo.local_5 = C_00697652(lolo.dwX, lolo.dwY, dwMaxWidth, dwMaxHeight, bp10, szFileName);//tim:create TEX from TIM?
				if(lolo.local_5) {
					lolo.local_4->f_04[lolo.local_9] = lolo.local_5;
					lolo.local_9 ++;
				}
			}//end for
		}//end for
	}

	return lolo.local_4;
}

//save TIM as file
int __0069913C(
	int bp08,
	int dwX/*bp0c*/, int dwY/*bp10*/, int dwWidth/*bp14*/, int dwHeight/*bp18*/,
	struct t_tim_info *bp1c,
	const char *szFileName/*bp20*/
) {
	struct {
		int i;//bp_34
		unsigned short *pDataSrc;//bp_30
		int dwXOffset;//bp_2c
		int dwLineByteCount;//bp_28
		struct t_tim_08_bis bp_24;
		int dwDATASize;//bp_1c
		int dwTexWidth;//bp_18
		int bp_14;
		int dwDATA_BNUM;//bp_10
		int dwCLUTSize;//bp_0c
		struct t_file_18 *bp_08;
		int dwError;//bp_04
	}lolo;

	lolo.dwError = 1;
	if(bp1c) {//else 0069944E
		lolo.bp_08 = file_open(3/*CREATE*/, szFileName);
		if(lolo.bp_08) {//else 0069944E
			if(file_write(sizeof(struct t_tim_fileHeader), bp1c->f_00, lolo.bp_08)) {//else 00699442
				//-- CLUT INFO OPT --
				if(bp1c->f_00->dw_FLAG & 8) {//else 00699212
					if(
						bp1c->p_timPalette_CLUT &&
						file_write(4, &(bp1c->p_timPalette_CLUT->dw_BNUM), lolo.bp_08) &&
						file_write(sizeof(struct t_tim_08_bis), &(bp1c->p_timPalette_CLUT->f_04), lolo.bp_08)
					) {//else 00699210
						lolo.dwCLUTSize = bp1c->p_timPalette_CLUT->dw_BNUM - 0xc;
						if(
							lolo.dwCLUTSize > 0 &&
							file_write(lolo.dwCLUTSize, bp1c->p_timPalette_CLUT->f_0c, lolo.bp_08)
						) {//else 00699210
							lolo.dwError = 0;
						}
					}
//00699210	goto 00699219
				} else {
					lolo.dwError = 0;
				}
				//-- --
				if(lolo.dwError == 0) {//else 00699442
					lolo.dwError = 1;
					if(bp1c->p_timPalette_DATA) {//else 00699442
						lolo.bp_24 = bp1c->p_timPalette_DATA->f_04;
						lolo.dwTexWidth = lolo.bp_24.w_W;
						if(bp08) {
							dwWidth = dwWidth;
							dwHeight = dwHeight;
						} else {
							dwX = 0;
							dwY = 0;
							dwWidth = bp1c->dwWidth;
							dwHeight = bp1c->dwHeight;
						}
						switch(bp1c->f_00->dw_FLAG & 7) {
							case 0://4-bit CLUT
								lolo.bp_24.w_W = dwWidth / 4;
								lolo.bp_24.w_H = dwHeight;
								lolo.dwDATASize = (lolo.bp_24.w_W * lolo.bp_24.w_H) * 2;
								lolo.dwXOffset = dwX / 4;
							break;
							case 1://8-bit CLUT
								lolo.bp_24.w_W = dwWidth / 2;
								lolo.bp_24.w_H = dwHeight;
								lolo.dwDATASize = (lolo.bp_24.w_W * lolo.bp_24.w_H) * 2;
								lolo.dwXOffset = dwX / 2;
							break;
							case 2://15-bit direct
								lolo.bp_24.w_W = dwWidth;
								lolo.bp_24.w_H = dwHeight;
								lolo.dwDATASize = (lolo.bp_24.w_W * lolo.bp_24.w_H) * 2;
								lolo.dwXOffset = dwX;
							break;
							case 3://24-bit direct
								lolo.bp_24.w_W = (dwWidth * 3) / 2;
								lolo.bp_24.w_H = dwHeight;
								lolo.dwDATASize = (lolo.bp_24.w_W * lolo.bp_24.w_H) * 2;
								lolo.dwXOffset = (dwX * 3) / 2;
							break;
						}//end switch
						lolo.bp_14 = lolo.bp_24.w_W;
						lolo.dwLineByteCount = lolo.bp_14 * 2;
						lolo.dwDATA_BNUM = lolo.dwDATASize + 0xc;
						if(
							file_write(4, &lolo.dwDATA_BNUM, lolo.bp_08) &&
							file_write(sizeof(struct t_tim_08_bis), &lolo.bp_24, lolo.bp_08) &&
							bp1c->p_timPalette_DATA->f_0c
						) {//else 00699442
							lolo.dwError = 0;
							lolo.pDataSrc = bp1c->p_timPalette_DATA->f_0c;
							lolo.pDataSrc += dwY * lolo.dwTexWidth;
							lolo.pDataSrc += lolo.dwXOffset;
							for(lolo.i = 0; lolo.i < dwHeight; lolo.i ++) {
								if(file_write(lolo.dwLineByteCount, lolo.pDataSrc, lolo.bp_08)) {
									;//
								} else {
									lolo.dwError = 1;
									break;
								}
								lolo.pDataSrc += lolo.dwTexWidth;
							}//end for
						}
					}
				}
			}
			file_close(lolo.bp_08);
		}
	}

	return lolo.dwError == 0;
}
