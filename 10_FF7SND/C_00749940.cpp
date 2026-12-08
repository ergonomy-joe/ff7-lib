/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"sound thread"

#include "../ff7.h"
////////////////////////////////////////
struct t_sound_thread_10 *D_00DE65C0;
//00DE65C4 padding?
struct t_thread_24 *D_00DE65C8[0x10];
int D_00DE6608;//"sound thread is running" flag?
int D_00DE660C;//index in D_00DE65C0/D_00DE65C8
////////////////////////////////////////
//(thread callback)
void C_00749940() {
	int i;

	for(i = 0; i < NUM_THREADSOUNDS; i ++) {
		if(D_00DE65C0[D_00DE660C].aSoundId[i])
			sound_load(D_00DE65C0[D_00DE660C].aSoundId[i], 0);
	}//end for
}

//[local]clean current thread?
void C_0074999E() {
	C_006892E5(D_00DE65C8[D_00DE660C]);//thread:clean?
	D_00DE65C8[D_00DE660C] = 0;
}

//sound_thread:start?
void C_007499C9(struct t_sound_thread_10 *bp08) {
	struct {
		int i;//local_5
		struct t_thread_10 sThreadInfo;//local_4
	}lolo;

	//-- ?!? --
	for(lolo.i = 0; lolo.i < 0x10; lolo.i ++) {
		if(D_00DE65C8[lolo.i]) {
			if(0)
				OutputDebugString("ERROR: SOUND THREAD ALREADY IN USE \n");
			return;
		}
		D_00DE65C8[lolo.i] = (struct t_thread_24 *)bp08[lolo.i].aSoundId[0];//I don't get it ?!?bug?
	}//end for
	//-- --
	D_00DE65C0 = bp08;
	//-- start first thread --
	C_006892B0(C_00749940, &lolo.sThreadInfo);//thread:init thread info?
	D_00DE660C = 0;
	D_00DE65C8[0] = C_0068930C(&lolo.sThreadInfo);//thread:alloc?
	if(D_00DE65C8[0]) {
		C_0068940E(D_00DE65C8[0]);//thread:start?
		if(0)
			OutputDebugString("SOUND THREAD START \n");
		D_00DE6608 = 1;
	} else {
		if(0)
			OutputDebugString("ERROR: COULD NOT START SOUND THREAD \n");
		memset(D_00DE65C8, 0, 0x10 * sizeof(struct t_thread_24 *));
	}
	//-- --
}

//sound_thread:refresh?
void C_00749AB1() {
	struct {
		struct t_thread_10 sThreadInfo;//local_5
		int dwState;//local_1
	}lolo;

	if(D_00DE65C8[D_00DE660C]) {
		lolo.dwState = C_00689395(D_00DE65C8[D_00DE660C]);//thread:getstate?
		if(lolo.dwState == 3) {
			if(0)
				OutputDebugString("SOUND THREAD END \n");
			C_0074999E();//[local]clean current thread?
			//-- next thread --
			D_00DE660C ++;
			//-- no more thread ? --
			if(D_00DE660C == 0x10) {
				D_00DE660C = 
				D_00DE6608 = 0;
				return;
			}
			//-- --
			if(D_00DE65C0[D_00DE660C].aSoundId[0]) {
				//-- start new thread --
				C_006892B0(C_00749940, &lolo.sThreadInfo);//thread:init thread info?
				D_00DE65C8[D_00DE660C] = C_0068930C(&lolo.sThreadInfo);//thread:alloc?
				if(D_00DE65C8[D_00DE660C]) {
					C_0068940E(D_00DE65C8[D_00DE660C]);//thread:start?
					if(0)
						OutputDebugString("\tSOUND THREAD START \n");
					D_00DE6608 = 1;
				} else {
					if(0)
						OutputDebugString("\tERROR: COULD NOT START SOUND THREAD \n");
					memset(D_00DE65C8, 0, 0x10 * sizeof(struct t_thread_24 *));
					D_00DE660C = 
					D_00DE6608 = 0;
				}
				//-- --
			} else {
				D_00DE660C = 
				D_00DE6608 = 0;
			}
		}
	}
}

//sound_thread:wait thread?
void C_00749C0D(int bp08) {
	struct t_thread_24 *local_1;

	if(bp08 < D_00DE660C)
		return;
	if(D_00DE6608 == 0)
		return;
	while(local_1 = D_00DE65C8[bp08])
		C_00749AB1();//sound_thread:refresh?
}
