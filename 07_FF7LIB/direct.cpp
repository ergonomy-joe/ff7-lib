/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\file\\direct.cpp"

#include "../ff7.h"

//direct:not "." nor ".."
int C_0068F960(const char *bp08) {
	int local_1;
	
	local_1 = 1;
	if(strcmp(bp08, ".") == 0)
		local_1 = 0;
	if(strcmp(bp08, "..") == 0)
		local_1 = 0;

	return local_1;
}

//direct:release "struct t_direct_FileList"
void C_0068F9AA(struct t_direct_FileList *bp08) {
	if(bp08) {
		mem_free(bp08->f_04, __FF7FILE__, 0x26);
		mem_free(bp08, __FF7FILE__, 0x27);
	}
}

//direct:alloc "struct t_direct_FileList"
struct t_direct_FileList *C_0068F9DE(int dwCount/*bp08*/) {
	struct t_direct_FileList *local_1;
	
	local_1 = (struct t_direct_FileList *)mem_calloc(1, sizeof(struct t_direct_FileList), __FF7FILE__, 0x2f);
	if(local_1) {
		local_1->dwCount = dwCount;
		if(dwCount > 0)
			local_1->f_04 = (struct t_direct_20 *)mem_calloc(dwCount, sizeof(struct t_direct_20), __FF7FILE__, 0x35);
		else
			local_1->f_04 = 0;
	}

	return local_1;
}

//[local]get folder # elements?
int C_0068FA3A(int dwType/*bp08*/, const char *bp0c) {
	struct {
		int dwIndex;//local_75
		int local_74;
		int local_73_unused;
		int hFile;//local_72
		int dwValid;//local_71
		struct _finddata_t c_file;//local_70
	} lolo;

	lolo.dwIndex = 0;
	//-- --
	lolo.dwValid = 1;
	switch(dwType) {
		case 0: lolo.local_73_unused = 0; break;
		case 1: lolo.local_73_unused = 0x10; break;
		case 2: lolo.local_73_unused = 0x10; break;
		default:
			lolo.dwValid = 0;
	}//end switch
	//-- --
	if(lolo.dwValid) {
		lolo.local_74 = 0;
		if((lolo.hFile = _findfirst(bp0c, &lolo.c_file)) != -1) {
			while(lolo.local_74 == 0) {
				switch(dwType) {
					case 0://current dir
						if((lolo.c_file.attrib & _A_SUBDIR) == 0 && C_0068F960(lolo.c_file.name))//direct:not "." nor ".."
							lolo.dwIndex ++;
					break;
					case 1://subdir
						if((lolo.c_file.attrib & _A_SUBDIR) && C_0068F960(lolo.c_file.name))//direct:not "." nor ".."
							lolo.dwIndex ++;
					break;
					case 2:
						if(C_0068F960(lolo.c_file.name))//direct:not "." nor ".."
							lolo.dwIndex ++;
					break;
				}//end switch
				lolo.local_74 = _findnext(lolo.hFile, &lolo.c_file);
			}//end while
			_findclose(lolo.hFile);
		}
	}

	return lolo.dwIndex;
}

//direct:get folder content?
struct t_direct_FileList *C_0068FBDC(int dwType/*bp08*/, const char *bp0c) {
	struct {
		struct t_direct_FileList *local_77;
		int dwCount;//local_76
		int dwIndex;//local_75
		int local_74;
		int local_73;
		int hFile;//local_72
		int dwValid;//local_71
		struct _finddata_t c_file;//local_70
	} lolo;

	lolo.dwCount = C_0068FA3A(dwType, bp0c);//get folder # elements?
	lolo.local_77 = C_0068F9DE(lolo.dwCount);//direct:alloc "struct t_direct_FileList"
	if(lolo.local_77) {
		//-- --
		lolo.dwValid = 1;
		switch(dwType) {
			case 0: lolo.local_73 = 0; break;
			case 1: lolo.local_73 = 0x10; break;
			case 2: lolo.local_73 = 0x10; break;
			default:
				lolo.dwValid = 0;
		}//end switch
		//-- --
		if(lolo.dwValid) {
			lolo.dwIndex = 0;
			lolo.local_74 = 0;
			if((lolo.hFile = _findfirst(bp0c, &lolo.c_file)) != -1) {
				while(lolo.local_74 == 0) {
					if(lolo.dwIndex < lolo.dwCount) {
						switch(dwType) {
							case 0://current dir
								if((lolo.c_file.attrib & _A_SUBDIR) == 0 && C_0068F960(lolo.c_file.name)) {//direct:not "." nor ".."
									sprintf(lolo.local_77->f_04[lolo.dwIndex].__00, "%s", lolo.c_file.name);
									lolo.dwIndex ++;
								}
							break;
							case 1://subdir
								if((lolo.c_file.attrib & _A_SUBDIR) && C_0068F960(lolo.c_file.name)) {//direct:not "." nor ".."
									sprintf(lolo.local_77->f_04[lolo.dwIndex].__00, "%s", lolo.c_file.name);
									lolo.dwIndex ++;
								}
							break;
							case 2://
								if(C_0068F960(lolo.c_file.name)) {//direct:not "." nor ".."
									sprintf(lolo.local_77->f_04[lolo.dwIndex].__00, "%s", lolo.c_file.name);
									lolo.dwIndex ++;
								}
							break;
						}//end switch
					} else {
						break;
					}
					lolo.local_74 = _findnext(lolo.hFile, &lolo.c_file);
				}//end while
				_findclose(lolo.hFile);
			}
		}
	}

	return lolo.local_77;
}

//direct:get file list content[no alloc]
void C_0068FE4E(struct t_direct_20 **bp08, struct t_direct_FileList *bp0c) {
	int i;

	if(bp08 && bp0c) {
		for(i = 0; i < bp0c->dwCount; i ++)
			bp08[i] = &(bp0c->f_04[i]);
	}
}

//direct:get file list content
struct t_direct_20 **C_0068FE97(struct t_direct_FileList *bp08) {
	struct {
		int i;//local_2
		struct t_direct_20 **local_1;
	}lolo;

	lolo.local_1 = 0;
	if(bp08) {
		lolo.local_1 = (struct t_direct_20 **)mem_calloc(bp08->dwCount, sizeof(struct t_direct_20 *), __FF7FILE__, 0xfe);
		for(lolo.i = 0; lolo.i < bp08->dwCount; lolo.i ++)
			lolo.local_1[lolo.i] = &(bp08->f_04[lolo.i]);
	}

	return lolo.local_1;
}

//(qsort callback)
int C_0068FF03(const void *bp08, const void *bp0c) {
	const char **local_2;
	const char **local_1;

	local_2 = (const char **)bp08;
	local_1 = (const char **)bp0c;

	return _stricmp(*local_2, *local_1);
}

void __0068FF2D(int dwCount/*bp08*/, char **bp0c) {
	if(dwCount > 1 && bp0c) {
		qsort(bp0c, dwCount, sizeof(char *), C_0068FF03);
	}
}

//(qsort callback)
int C_0068FF55(const void *bp08, const void *bp0c) {
	const char *local_2;
	const char *local_1;

	local_1 = (const char *)bp08;
	local_2 = (const char *)bp0c;

	return _stricmp(local_1, local_2);
}


//direct:qsort
void C_0068FF7B(struct t_direct_FileList *bp08) {
	if(bp08->dwCount > 1)
		qsort(bp08->f_04, bp08->dwCount, sizeof(struct t_direct_20), C_0068FF55);
}

void __0068FFA4(int dwType/*bp08*/) {
	struct {
		char bp_d0[200];
		struct t_direct_FileList *bp_08;
		int i;//bp_04
	}lolo;

	lolo.bp_08 = 0;
	switch(dwType) {
		case 0: break;
		case 1: lolo.bp_08 = C_0068FBDC(0/*current dir*/, "*.C"); break;
		case 2: lolo.bp_08 = C_0068FBDC(0/*current dir*/, "*.X"); break;
		case 3: lolo.bp_08 = C_0068FBDC(0/*current dir*/, "*.*"); break;
		case 4: lolo.bp_08 = C_0068FBDC(1/*subdir*/, "*.*"); break;
		case 5: lolo.bp_08 = C_0068FBDC(1/*subdir*/, "*."); break;
		case 6: lolo.bp_08 = C_0068FBDC(2/**/, "*.*"); break;
	}//end switch
	if(lolo.bp_08) {//else 006900D0
		C_0068FF7B(lolo.bp_08);//direct:qsort
		sprintf(lolo.bp_d0, "DIRECTORY START \n");
		OutputDebugString(lolo.bp_d0);
		for(lolo.i = 0; lolo.i < lolo.bp_08->dwCount; lolo.i ++) {
			sprintf(lolo.bp_d0, "  %s \n", lolo.bp_08->f_04[lolo.i].__00);
			OutputDebugString(lolo.bp_d0);
		}//end for
	}
	C_0068F9AA(lolo.bp_08);//direct:release "struct t_direct_FileList"
}

//direct:change directory?
int C_006900FC(const char *szNewDir/*bp08*/, char *szCurDir/*bp0c*/) {
	struct {
		int local_52;
		int dwResult;//local_51
		char local_50[200];
	} lolo;

	lolo.dwResult = 0;
	if(szCurDir)
		szCurDir[0] = 0;
	if(szNewDir && szNewDir[0]) {
		//-- get current directory --
		lolo.local_52 = 1;
		if(szCurDir) {
			if(_getcwd(szCurDir, 200)) {
				;//
			} else {
				sprintf(lolo.local_50, "ERROR: COULD NOT GET CURRENT DIRECTORY \n");
				dx_dbg_puts(lolo.local_50);
				lolo.local_52 = 0;
			}
		}
		//-- --
		if(lolo.local_52) {
			if(_chdir(szNewDir) == 0) {
				lolo.dwResult = 1;
			} else {
				sprintf(lolo.local_50, "ERROR: COULD NOT CHANGE TO DIRECTORY %s \n", szNewDir);
				dx_dbg_puts(lolo.local_50);
			}
		}
	}

	return lolo.dwResult;
}

//direct:set some current path?
int C_006901DD(struct t_file_10 *pLocator/*bp08*/, const char *szNewDir/*bp0c*/, char *szCurDir/*bp10*/) {
	int dwResult;
	
	dwResult = 0;
	if(pLocator->dwUseArchive) {//else 00690218
		//-- archive --
		if(szCurDir) {//else 00690211
			szCurDir[0] = 0;
			if(szNewDir)
				C_006758C3(szNewDir);//is_lib:set "virtual path"
		} else {
			C_00675949();//is_lib:"virtual path" off
		}
	} else {
		//-- file system --
		dwResult = C_006900FC(szNewDir, szCurDir);//direct:change directory?
	}

	return dwResult;
}
