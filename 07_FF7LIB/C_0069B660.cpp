/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#include "../ff7.h"

const char *D_00912088[] = {
	/*009120CC*/"p",
	/*009120D0*/"np",
	/*009120D4*/"sw",
	/*009120D8*/"hw",
	/*009120DC*/"sys",
	/*009120E0*/"full",
	/*009120E8*/"caps",
	/*009120F0*/"alpha",
	/*009120F8*/"d3d2",
	/*00912100*/"dx",
	/*00912104*/"sw",
	/*00912108*/"dll",
	/*0091210C*/"gl",
	/*00912110*/"log",
	/*00912114*/"debug",
	/*0091211C*/"sw_lock",
	/*00912124*/"riva"
};

//parse ".CFG" file?
void C_0069B660(const char *bp08, struct t_aa0 *bp0c) {
	struct {
		struct t_extdll_24 local_14;
		int dwHeight;//local_5
		int dwWidth;//local_4
		char *local_3;
		struct t_token_14 *local_2;
		struct t_token_14 *local_1;
	}lolo;

	if(bp0c) {
		lolo.local_1 = C_006B39CE(0, bp08);//token:alloc(2)?
		if(lolo.local_1) {
			lolo.local_3 = C_006B3A7A(0, lolo.local_1);//token:get token?
			if(lolo.local_3[0]) {//else 0069BBF3
				lolo.local_2 = C_006B39CE(0, lolo.local_3);//token:alloc(2)?
				if(lolo.local_2) {//else 0069BBF3
					//-- screen width --
					lolo.local_3 = C_006B3A7A(0, lolo.local_2);//token:get token?
					if(lolo.local_3[0]) {
						lolo.dwWidth = atoi(lolo.local_3);
						bp0c->dwDisplayWidth = lolo.dwWidth;
					}
					//-- screen height --
					lolo.local_3 = C_006B3A7A(1, lolo.local_2);//token:get token?
					if(lolo.local_3[0]) {
						lolo.dwHeight = atoi(lolo.local_3);
						bp0c->dwDisplayHeight = lolo.dwHeight;
					}
					//-- p/np --
					lolo.local_3 = C_006B3A7A(2, lolo.local_2);//token:get token?
					if(lolo.local_3[0]) {
						if(_stricmp(lolo.local_3, D_00912088[0]) == 0)
							bp0c->f_968 = 1;
						if(_stricmp(lolo.local_3, D_00912088[1]) == 0)
							bp0c->f_968 = 0;
					}
					//-- sw/hw --
					lolo.local_3 = C_006B3A7A(3, lolo.local_2);//token:get token?
					if(lolo.local_3[0]) {
						if(_stricmp(lolo.local_3, D_00912088[2]) == 0)
							bp0c->f_988 = 1;//HEL on
						if(_stricmp(lolo.local_3, D_00912088[3]) == 0)
							bp0c->f_988 = 0;//HEL off
					}
					//-- force to 0 anyway --
					bp0c->f_988 = 0;//HEL off
					//-- sys --
					lolo.local_3 = C_006B3A7A(4, lolo.local_2);//token:get token?
					if(lolo.local_3[0]) {
						if(_stricmp(lolo.local_3, D_00912088[4]) == 0)
							bp0c->f_96c = 1;
						else
							bp0c->f_96c = 0;
					}
					//-- full --
					lolo.local_3 = C_006B3A7A(5, lolo.local_2);//token:get token?
					if(lolo.local_3[0]) {
						if(_stricmp(lolo.local_3, D_00912088[5]) == 0)
							bp0c->dwIsFullScreen = 1;
						else
							bp0c->dwIsFullScreen = 0;
					}
					//-- caps --
					lolo.local_3 = C_006B3A7A(6, lolo.local_2);//token:get token?
					if(lolo.local_3[0]) {
						if(_stricmp(lolo.local_3, D_00912088[6]) == 0)
							bp0c->f_948 = 1;
						else
							bp0c->f_948 = 0;
					}
					//-- alpha --
					lolo.local_3 = C_006B3A7A(7, lolo.local_2);//token:get token?
					if(lolo.local_3[0]) {
						if(_stricmp(lolo.local_3, D_00912088[7]) == 0)
							bp0c->f_94c = 1;
						else
							bp0c->f_94c = 0;
					}
					//-- d3d2 --
					lolo.local_3 = C_006B3A7A(8, lolo.local_2);//token:get token?
					if(lolo.local_3[0]) {
						if(_stricmp(lolo.local_3, D_00912088[8]) == 0)
							bp0c->dwUseD3D2 = 1;
						else
							bp0c->dwUseD3D2 = 0;
					}
					//-- dx/sw/dll/gl --
					lolo.local_3 = C_006B3A7A(9, lolo.local_2);//token:get token?
					if(lolo.local_3[0]) {
						if(_stricmp(lolo.local_3, D_00912088[9]) == 0)
							bp0c->f_a60 = 0;
						if(_stricmp(lolo.local_3, D_00912088[10]) == 0)
							bp0c->f_a60 = 1;
						if(_stricmp(lolo.local_3, D_00912088[11]) == 0) {
							lolo.local_3 = C_006B3A7A(13, lolo.local_2);//token:get token?
							if(lolo.local_3[0]) {
								bp0c->f_a60 = 2;
								bp0c->f_a64 = mem_strdup(lolo.local_3);
								C_00666AB0(2, &lolo.local_14);
								lolo.local_14.f_04 = bp0c->f_a64;
								if(C_00666AD5(&lolo.local_14, bp0c)) {
									;//
								} else {
									bp0c->f_a60 = 1;
								}
							}
						}
						if(_stricmp(lolo.local_3, D_00912088[12]) == 0)
							bp0c->f_a60 = 3;
					}
					//-- log --
					lolo.local_3 = C_006B3A7A(10, lolo.local_2);//token:get token?
					if(lolo.local_3[0]) {
						if(_stricmp(lolo.local_3, D_00912088[13]) == 0)
							bp0c->f_838 = 1;
						else
							bp0c->f_838 = 0;
					}
					//-- debug --
					lolo.local_3 = C_006B3A7A(11, lolo.local_2);//token:get token?
					if(lolo.local_3[0]) {
						if(_stricmp(lolo.local_3, D_00912088[14]) == 0)
							bp0c->f_834 = 1;
						else
							bp0c->f_834 = 0;
					}
					//-- sw_lock --
					lolo.local_3 = C_006B3A7A(12, lolo.local_2);//token:get token?
					if(lolo.local_3[0]) {
						if(_stricmp(lolo.local_3, D_00912088[15]) == 0)
							bp0c->f_a30 = 1;
						else
							bp0c->f_a30 = 0;
					}
					//-- riva --
					bp0c->f_a90 = 0;
					lolo.local_3 = C_006B3A7A(14, lolo.local_2);//token:get token?
					if(lolo.local_3[0]) {
						if(_stricmp(lolo.local_3, D_00912088[16]) == 0)
							bp0c->f_a90 = 1;
						else
							bp0c->f_a90 = 0;
					}
					//-- --
					C_006B376D(lolo.local_2);//token:release?
				}
			}
			C_006B376D(lolo.local_1);//token:release?
		}
	}
}
