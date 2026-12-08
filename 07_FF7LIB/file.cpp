/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\file\\file.cpp"

#include "../ff7.h"

////////////////////////////////////////
int D_00DB2BC8;//debug flag?
//00DB2BCC
struct t_dx_dbg_14 *D_00DB2BD0;//log file handle?
//00DB2BD4 ""
////////////////////////////////////////

////////////////////////////////////////
//debug stuff
////////////////////////////////////////

//debug:get debug flag
int __00681FF0() {
	return D_00DB2BC8;
}

//debug:set debug flag
void __00681FFA(int dwDebugFlag/*bp08*/) {
	D_00DB2BC8 = dwDebugFlag;
}

//debug:start
void __00682007(const char *szLogFile/*bp08*/) {
	if(szLogFile) {
		_unlink(szLogFile);
		D_00DB2BC8 = 1;
		D_00DB2BD0 = dx_dbg_fopen(szLogFile);
		if(D_00DB2BD0)
			D_00DB2BD0->f_04 = 0;
	}
}

//debug:stop
void __0068204F() {
	dx_dbg_fclose(D_00DB2BD0);
	D_00DB2BC8 = 0;
	D_00DB2BD0 = 0;
}

////////////////////////////////////////
//
////////////////////////////////////////

/*00682076*/void file_initLocator(int dwAccess/*bp08*/, struct t_file_10 *pLocator/*bp0c*/) {
	C_006600F2(sizeof(struct t_file_10), pLocator);
	pLocator->f_00 = dwAccess;
}

/*00682091*/void file_close(struct t_file_18 *pFile/*bp08*/) {
	if(pFile) {
		if(pFile->f_08.dwUseArchive) {
			//-- archive --
			//nothing
		} else if(pFile->f_04 != -1) {
			//-- file system --
			_close(pFile->f_04);
		}
		mem_free(pFile, __FF7FILE__, 0x5e);
	}
}

/*006820D2*/struct t_file_18 *file_open0(struct t_file_10 *pLocator/*bp08*/, const char *pPath/*bp0c*/) {
	struct {
		int bp_1a4;
		int bp_1a0;
		int bp_19c;
		const char *bp_198;
		struct t_file_18 *pFile;//bp_194
		char bp_190[200];
		char bp_c8[200];
	} lolo;

	//-- debug info --
	if(D_00DB2BC8) {//else 00682202
		switch(pLocator->f_00) {
			case 0: sprintf(lolo.bp_c8, "READ \n"); break;
			case 1: sprintf(lolo.bp_c8, "READ TEXT \n"); break;
			case 2: sprintf(lolo.bp_c8, "WRITE \n"); break;
			case 3: sprintf(lolo.bp_c8, "CREATE \n"); break;
			default:
				sprintf(lolo.bp_c8, "");
		}//end switch
		dx_dbg_fputs(lolo.bp_c8, D_00DB2BD0);
		if(C_006900FC(".", lolo.bp_190)) {
			sprintf(lolo.bp_c8, "%s \n", lolo.bp_190);
			dx_dbg_fputs(lolo.bp_c8, D_00DB2BD0);
		}
		sprintf(lolo.bp_c8, "%s \n", pPath);
		dx_dbg_fputs(lolo.bp_c8, D_00DB2BD0);
	}
	//-- file name obfuscator? --
	if(pLocator->f_0c)
		pLocator->f_0c(pPath, lolo.bp_190);
	//-- --
	lolo.pFile = 0;
	if(pLocator->dwUseArchive) {//else 00682440
		//-- archive --
		lolo.pFile = (struct t_file_18 *)mem_calloc(1, sizeof(struct t_file_18), __FF7FILE__, 0x93);
		if(lolo.pFile) {//else 0068243B
			lolo.pFile->f_00 = pPath;
			lolo.pFile->f_08 = *pLocator;
			switch(pLocator->f_00) {
				case 0://~~ READ ~~
					if(pLocator->f_0c)
						lolo.bp_198 = lolo.bp_190;
					else
						lolo.bp_198 = pPath;
					lolo.bp_19c = 1;
					C_006750E0(pLocator->dwArchiveId);//is_lib:set archive id(unused)
					lolo.pFile->f_04 = C_006759D2(lolo.bp_198, pLocator->dwArchiveId);//is_lib:get entry offset?
					if(lolo.pFile->f_04) {//else 00682378
						if(C_00676228(lolo.pFile->f_04 + 0x18, pLocator->dwArchiveId)) {//else 0068234F
							lolo.bp_19c = 0;
						} else {
							sprintf(lolo.bp_c8, "SEEK ERROR: %s \n", pPath);
							dx_dbg_puts(lolo.bp_c8);
						}
					} else {
						if(pLocator->f_0c)
							sprintf(lolo.bp_c8, "OFFSET ERROR: %s %s \n", pPath, lolo.bp_198);
						else
							sprintf(lolo.bp_c8, "OFFSET ERROR: %s \n", pPath);
						dx_dbg_puts(lolo.bp_c8);
					}
					if(lolo.bp_19c) {
						sprintf(lolo.bp_c8, "ERROR: COULD NOT OPEN FILE %s\n", pPath);
						dx_dbg_puts(lolo.bp_c8);
						file_close(lolo.pFile);
						lolo.pFile = 0;
					}
				break;
				case 2://~~ WRITE ~~
				case 3://~~ CREATE ~~
					sprintf(lolo.bp_c8, "ERROR: CANT CREATE/WRITE TO FILE %s; FILE SYSTEM IS READ ONLY \n", pPath);
					dx_dbg_puts(lolo.bp_c8);
				break;
			}//end switch
		}
	} else {
		//-- file system --
		switch(pLocator->f_00) {
			case 0://~~ READ ~~
				lolo.bp_1a0 = _O_BINARY|_O_RDONLY;//0x8000;
				lolo.bp_1a4 = _S_IREAD;//0x0100;
			break;
			case 1://~~ READ TEXT ~~
				lolo.bp_1a0 = _O_TEXT|_O_RDONLY;//0x4000;
				lolo.bp_1a4 = _S_IREAD;//0x0100;
			break;
			case 2://~~ WRITE ~~
				lolo.bp_1a0 = _O_BINARY|_O_CREAT|_O_RDWR;//0x8102
				lolo.bp_1a4 = _S_IREAD|_S_IWRITE;//0x0100|0x0080;
			break;
			case 3://~~ CREATE ~~
				lolo.bp_1a0 = _O_BINARY|_O_TRUNC|_O_CREAT|_O_RDWR;//0x8302
				lolo.bp_1a4 = _S_IREAD|_S_IWRITE;//0x0100|0x0080;
			break;
		}//end switch
		lolo.pFile = (struct t_file_18 *)mem_calloc(1, sizeof(struct t_file_18), __FF7FILE__, 0x100);
		if(lolo.pFile) {
			lolo.pFile->f_00 = pPath;
			if(pLocator->f_0c)
				lolo.pFile->f_04 = _open(lolo.bp_190, lolo.bp_1a0, lolo.bp_1a4);
			else
				lolo.pFile->f_04 = _open(pPath, lolo.bp_1a0, lolo.bp_1a4);
			lolo.pFile->f_08 = *pLocator;//struct copy(size 0x10)
			if(lolo.pFile->f_04 == -1) {
				sprintf(lolo.bp_c8, "ERROR: COULD NOT OPEN FILE %s\n", pPath);
				dx_dbg_puts(lolo.bp_c8);
				file_close(lolo.pFile);
				lolo.pFile = 0;
			}
		}
	}

	return lolo.pFile;
}

/*006825D7*/struct t_file_18 *file_open(int dwAccess/*bp08*/, const char *pPath/*bp0c*/) {
	struct t_file_10 sLocator;

	file_initLocator(dwAccess, &sLocator);

	return file_open0(&sLocator, pPath);
}

/*00682601*/int file_read(int dwCount/*bp08*/, void *pDstBuf/*bp0c*/, struct t_file_18 *pFile/*bp10*/) {
	struct {
		char local_52[200];
		int dwSuccess;//local_2
		int local_1;
	} lolo;

	lolo.dwSuccess = 0;
	if(pFile) {//else 00682690
		if(pFile->f_08.dwUseArchive) {
			//-- archive --
			lolo.dwSuccess = C_006763A5(pFile->f_08.dwArchiveId, pDstBuf, dwCount);//is_lib:read bytes[used by file.cpp]
		} else {
			//-- file system --
			lolo.local_1 = _read(pFile->f_04, pDstBuf, dwCount);
			if(lolo.local_1 == dwCount) {
				lolo.dwSuccess = 1;
			} else {
				sprintf(lolo.local_52, "ERROR: COULD NOT READ FROM FILE %s\n", pFile->f_00);
				dx_dbg_puts(lolo.local_52);
			}
		}
	}

	return lolo.dwSuccess;
}

//[used by sound.cpp]
/*00682697*/int file_read2(int dwCount/*bp08*/, void *pDstBuf/*bp0c*/, struct t_file_18 *pFile/*bp10*/) {
	int dwReadCount;

	dwReadCount = -1;
	if(pFile) {//else 0068271E
		if(pFile->f_08.dwUseArchive) {
			//-- archive --
			C_006763A5(pFile->f_08.dwArchiveId, pDstBuf, dwCount);//is_lib:read bytes[used by file.cpp]
			dwReadCount = dwCount;
		} else {
			//-- file system --
			dwReadCount = _read(pFile->f_04, pDstBuf, dwCount);
			if(dwReadCount == -1) {
				char local_51[200];
				sprintf(local_51, "ERROR: COULD NOT READ FROM FILE %s\n", pFile->f_00);
				dx_dbg_puts(local_51);
			}
		}
	}

	return dwReadCount;
}

/*00682725*/int file_write(int dwCount/*bp08*/, void *pSrcBuf/*bp0c*/, struct t_file_18 *pFile/*bp10*/) {
	struct {
		char local_52[200];
		int dwSuccess;//local_2
		int local_1;
	} lolo;

	lolo.dwSuccess = 0;
	if(pFile && dwCount > 0) {
		if(pFile->f_08.dwUseArchive) {
			//-- archive --
			//no write in archive
		} else {
			//-- file system --
#ifdef __JOE_FIX_BUGS__
			//problem occurs when we try to write a null pointer
			char dummy[8] = {0};
			if(pSrcBuf == 0) {
				if(dwCount > 8)
					dwCount = 8;
				pSrcBuf = dummy;
			}
#endif
			lolo.local_1 = _write(pFile->f_04, pSrcBuf, dwCount);
			if(lolo.local_1 == dwCount) {
				lolo.dwSuccess = 1;
			} else {
				sprintf(lolo.local_52, "ERROR: COULD NOT WRITE TO FILE %s\n", pFile->f_00);
				dx_dbg_puts(lolo.local_52);
			}
		}
	}

	return lolo.dwSuccess;
}

//(static)
void *C_006827A7(int dwExtraAlloc/*bp08*/, int dwSize/*bp0c*/, int dwCount/*bp10*/, struct t_file_18 *pFile/*bp14*/) {
	void *pDstBuf;
	
	pDstBuf = 0;
	if(dwCount > 0) {
		pDstBuf = mem_malloc(dwSize * dwCount + dwExtraAlloc, __FF7FILE__, 0x196);
		if(pDstBuf) {
			if(file_read(dwSize * dwCount, pDstBuf, pFile)) {
				;//ok
			} else {
				mem_free(pDstBuf, __FF7FILE__, 0x19f);
				pDstBuf = 0;
			}
		}
	}

	return pDstBuf;
}

/*00682820*/void *file_allocRead(int dwSize/*bp08*/, int dwCount/*bp0c*/, struct t_file_18 *pFile/*bp10*/) {
	return C_006827A7(0, dwSize, dwCount, pFile);//(static)
}

//filelength
int C_0068283B(struct t_file_18 *pFile/*bp08*/) {
	int local_2;
	int local_1;
	
	local_1 = 0;
	if(pFile) {//else 0068288A
		if(pFile->f_08.dwUseArchive) {
			//-- archive --
			local_2 = pFile->f_04;
			local_1 = C_006762EA(local_2, pFile->f_08.dwArchiveId);//is_lib:get entry size
		} else {
			//-- file system --
			local_1 = _filelength(pFile->f_04);
		}
	}

	return local_1;
}

/*00682891*/int file_tell(struct t_file_18 *pFile/*bp08*/) {
	struct {
		char local_51[200];
		int local_1;
	}lolo;
	
	lolo.local_1 = 0;
	if(pFile) {//else 006828F3
		if(pFile->f_08.dwUseArchive) {
			//-- archive --
			//nothing
		} else {
			//-- file system --
			lolo.local_1 = _tell(pFile->f_04);
			if(lolo.local_1 == -1) {
				sprintf(lolo.local_51, "ERROR: COULD NOT GET FILE POINTER%s\n", pFile->f_00);
				dx_dbg_puts(lolo.local_51);
			}
		}
	}

	return lolo.local_1;
}

/*006828FA*/void file_lseek(struct t_file_18 *pFile/*bp08*/, int bp0c) {
	struct {
		char local_51[200];
		int local_1;
	}lolo;
	
	if(pFile) {//else 0068295B
		if(pFile->f_08.dwUseArchive) {
			//-- archive --
			//nothing
		} else {
			//-- file system --
			lolo.local_1 = _lseek(pFile->f_04, bp0c, SEEK_SET);
			if(lolo.local_1 == -1) {
				sprintf(lolo.local_51, "ERROR: COULD NOT SEEK FILE %s\n", pFile->f_00);
				dx_dbg_puts(lolo.local_51);
			}
		}
	}
}

//file:...
//[used by token.cpp]
void *C_0068295F(struct t_file_10 *pLocator/*bp08*/, int dwExtraAlloc/*bp0c*/, int *pFileSize/*bp10*/, const char *pPath/*bp14*/) {
	struct {
		struct t_file_18 *pFile;//local_3
		void *pDstBuf;//local_2
		int dwSize;//local_1
	} lolo;

	lolo.pDstBuf = 0;
	lolo.pFile = file_open0(pLocator, pPath);
	if(lolo.pFile) {//else 006829C7
		lolo.dwSize = C_0068283B(lolo.pFile);//filelength
		if(lolo.dwSize)
			lolo.pDstBuf = C_006827A7(dwExtraAlloc, lolo.dwSize, 1, lolo.pFile);//(static)
		*pFileSize = lolo.dwSize;
		file_close(lolo.pFile);
	}

	return lolo.pDstBuf;
}

//(static)
void *C_006829CE(int dwExtraAlloc/*bp08*/, int *pFileSize/*bp0c*/, const char *pPath/*bp10*/) {
	struct t_file_10 sLocator;

	file_initLocator(0/*READ*/, &sLocator);

	return C_0068295F(&sLocator, dwExtraAlloc, pFileSize, pPath);
}

//file:...
void *C_006829FE(struct t_file_10 *pLocator/*bp08*/, int *pFileSize/*bp0c*/, const char *pPath/*bp10*/) {
	return C_0068295F(pLocator, 0, pFileSize, pPath);
}

/*00682A19*/void *file_allocLoad(int *pFileSize/*bp08*/, const char *pPath/*bp0c*/) {
	return C_006829CE(0, pFileSize, pPath);//(static)
}

/*00682A30*/int file_save(int dwCount/*bp08*/, const char *pPath/*bp0c*/, void *pSrcBuf/*bp10*/) {
	struct {
		struct t_file_18 *pFile;//local_2
		int dwSuccess;//local_1
	}lolo;

	lolo.dwSuccess = 0;
	lolo.pFile = file_open(3/*CREATE*/, pPath);
	if(lolo.pFile) {
		if(file_write(dwCount, pSrcBuf, lolo.pFile))
			lolo.dwSuccess = 1;
		file_close(lolo.pFile);
	}

	return lolo.dwSuccess;
}

////////////////////////////////////////
//Texture registry
////////////////////////////////////////

//file:release registry entry
//[used by dx_graph]
void C_00682A86(struct t_file_20_bis *bp08) {
	char local_50[200];

	if(bp08) {
		if(0 != 0) {
			sprintf(local_50, "FREEING FILE %s %s\n", bp08->pDirectory, bp08->pFileName);
			dx_dbg_puts(local_50);
		}
		mem_free(bp08->pDirectory, __FF7FILE__, 0x24e);
		mem_free(bp08->pFileName, __FF7FILE__, 0x24f);
		mem_free(bp08, __FF7FILE__, 0x250);
	}
}

//(callback)
void C_00682B18(struct t_file_20_bis *bp08) {
	C_00682A86(bp08);//file:release registry entry
}

//file:create registry entry
//[used by dx_graph]
struct t_file_20_bis *C_00682B29(int bp08, const char *pFileName/*bp0c*/, const char *pDir/*bp10*/) {
	struct {
		char local_51[200];
		struct t_file_20_bis *local_1;
	}lolo;
	
	lolo.local_1 = (struct t_file_20_bis *)mem_calloc(1, sizeof(struct t_file_20_bis), __FF7FILE__, 0x25e);
	if(lolo.local_1) {//else 00682BBE
		lolo.local_1->f_00 = bp08;
		lolo.local_1->pFileName = mem_strdup(pFileName);
		if(pDir) {
			lolo.local_1->pDirectory = mem_strdup(pDir);
		} else {
			if(_getcwd(lolo.local_51, 200)) {
				lolo.local_1->pDirectory = mem_strdup(lolo.local_51);
			} else {
				lolo.local_1->pDirectory = 0;
			}
		}
	}

	return lolo.local_1;
}

//(static)
int C_00682BC5(struct t_file_20_bis *bp08, struct t_file_20_bis *bp0c) {
	int local_1;
	
	local_1 = 0;
	if(
		bp08 && bp0c && 
		bp08->f_00 == bp0c->f_00 && 
		bp08->pFileName && bp0c->pFileName &&
		bp08->pDirectory && bp0c->pDirectory &&
		_stricmp(bp08->pFileName, bp0c->pFileName) == 0 &&
		_stricmp(bp08->pDirectory, bp0c->pDirectory) == 0
	) local_1 = 1;

	return local_1;
}

//(callback)compare element from list[used by dx_graph]?
int C_00682C4E(void *bp08, void *bp0c) {
	return C_00682BC5((struct t_file_20_bis *)bp08, (struct t_file_20_bis *)bp0c);
}

//file:(callback)
//[used by dx_graph]
//bp08 is "registry index"?
//	0 for tTexHeader
//	1 for tTextureObj
int C_00682C63(int bp08, void *bp0c, void *bp10) {
	int local_1;
	
	local_1 = 0;
	if(bp10 && ((struct t_file_20_bis *)bp10)->f_10[bp08].pPointer == bp0c)
		local_1 = 1;

	return local_1;
}

////////////////////////////////////////
//some direct access
////////////////////////////////////////

/*00682C91*/void file_extRemove(const char *bp08, char *bp0c) {
	int local_2;
	int local_1;

	sprintf(bp0c, bp08);
	local_1 = strlen(bp08);
	if(local_1 > 0) {
		for(local_2 = local_1 - 1; local_2 >= 0; local_2 --) {
			if(bp0c[local_2] == '.') {
				bp0c[local_2] = 0;
				break;
			}
		}//end for
	}
}

/*00682CFA*/void file_extSetCharDigitDigit(char bp08, int bp0c, const char *bp10, char *bp14) {
	char local_50[200];

	file_extRemove(bp10, local_50);//file:remove file extension
	sprintf(bp14, "%s.%c%02d", local_50, bp08, bp0c);
}

/*00682D3B*/void file_extChange(const char *bp08, const char *bp0c, char *bp10) {
	char local_50[200];

	file_extRemove(bp0c, local_50);//file:remove file extension
	sprintf(bp10, "%s.%s", local_50, bp08);
}
