/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//SF related

#include "../ff7.h"
////////////////////////////////////////
#define SFERR_BASE_INVALID    100L
#define SFERR_BASE_CONTENTION 200L
#define SFERR_BASE_API        400L
#define SFERR_BASE_EXIT       800L
#define SFERR_BASE_UNDEFINE   900L

#define SFERR_LAST_INVALID (SFERR_BASE_INVALID+17)
#define SFERR_LAST_CONTENTION (SFERR_BASE_CONTENTION+6)
#define SFERR_LAST_API (SFERR_BASE_API+5)
////////////////////////////////////////
//SFERR_BASE_API
char D_00969228[][60] = {
	"Unknown",
	"Error loading the SoundFont Master Manager",
	"Error receiving the SF Master Manager entry point",
	"No SoundFont Compatible Device with the given index.",
	"This version of the SFMan API is not supported."
};

//SFERR_BASE_INVALID
char D_00969358[][60] = {
	"Unknown Invalid Error",
	"Unknown",
	"Invalid User ID",
	"Unknown",
	"Unknown",
	"Invalid Synthesizer Emulation Index",
	"Invalid Bank Index",
	"File not found",
	"Bad file format",
	"Invalid preset index",
	"Invalid message",
	"Access denied",
	"Invalid version",
	"Invalid SoundFont device",
	"Feature not supported by SoundFont device",
	"Wrong sound ROM",
	"Synthesizer does not support static memory"
};

//SFERR_BASE_CONTENTION
char D_00969758[][60] = {
	"Unknown Contention Error",
	"Manager DLL is busy",
	"MIDI Output Driver is busy",
	"Insufficient resources",
	"Insufficient system memory",
	"Insufficient sound memory"
};

char D_009698C0[][60] = {
	"Unknown Misc Error",
	"Undefined error"
};
////////////////////////////////////////
char D_00DE6798[128];//check
////////////////////////////////////////
int __0074B8C0(int  bp08) {
	return !(bp08 / 100);
}

//SFERR_BASE_UNDEFINE
const char *C_0074B8D5(const char *bp08, unsigned bp10) {
	char local_3[12];

	local_3[0] = 0;
	D_00DE6798[0] = 0;
	strcat(D_00DE6798, bp08);
	sprintf(local_3, " (%u)", bp10);
	strcat(D_00DE6798, local_3);

	return D_00DE6798;
}

//get SF error string?
const char *C_0074B96C(int bp08) {
	unsigned local_2;
	unsigned local_1;

	local_2 = (bp08 / 100) * 100;
	local_1 = bp08 % 100;
	switch(local_2) {
		case 0:
			return "Success";
		case SFERR_BASE_INVALID:
			if(bp08 < SFERR_LAST_INVALID)
				return D_00969358[local_1];
			else
				return C_0074B8D5(D_00969358[0], bp08);
		case SFERR_BASE_CONTENTION:
			if(bp08 < SFERR_LAST_CONTENTION)
				return D_00969758[local_1];
			else
				return C_0074B8D5(D_00969758[0], bp08);
		case SFERR_BASE_API:
			if(bp08 < SFERR_LAST_API)
				return D_00969228[local_1];
			else
				return C_0074B8D5(D_00969228[0], bp08);
		case SFERR_BASE_UNDEFINE:
			return C_0074B8D5(D_009698C0[0], bp08);
		default:
			return C_0074B8D5(D_009698C0[0], bp08);
	}//end switch
}
