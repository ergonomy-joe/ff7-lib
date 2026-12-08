/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#include "../ff7.h"

#include <mmreg.h>
#include <msacm.h>

//error description(MULTIMEDIA)?
const char *C_00749EE0(int bp08) {
	switch(bp08) {
		case MMSYSERR_NOERROR: return "No error.";
		case MMSYSERR_INVALFLAG: return "At least one flag is invalid.";
		case MMSYSERR_INVALHANDLE: return "The specified handle is invalid.";
		case MMSYSERR_INVALPARAM: return "At least one parameter is invalid.";
		case MMSYSERR_NOMEM: return "The system is unable to allocate resources.";
		case MMSYSERR_BADDEVICEID: return "The specified device identifier is out of range.";
		case MMSYSERR_NOTSUPPORTED: return "The function is not supported.";

		case ACMERR_BUSY: return "The conversion stream cannot be closed because an asynchronous conversion is still in progress.";
		case ACMERR_NOTPOSSIBLE: return "The requested operation cannot be performed.";
		case ACMERR_UNPREPARED: return "The stream header specified in pash is currently not prepared by the acmStreamPrepareHeader function.";

		case MIDIERR_STILLPLAYING: return "The buffer pointed to by lpMidiOutHdr is still in the queue.";
		case MIDIERR_NODEVICE: return "No MIDI port was found. This error occurs only when the mapper is opened.";

		case MMSYSERR_ALLOCATED: return "The specified resource is already allocated.";
		case MMSYSERR_ERROR: return "unspecified error";
		case MMSYSERR_NOTENABLED: return "driver failed enable";
		case MMSYSERR_NODRIVER: return "no device driver present";
		case MMSYSERR_BADERRNUM: return "error value out of range";
		case MMSYSERR_HANDLEBUSY: return "handle being used simultaneously on another thread (eg callback)";
		case MMSYSERR_INVALIDALIAS: return "specified alias not found";
		case MMSYSERR_BADDB: return "bad registry database";
		case MMSYSERR_KEYNOTFOUND: return "registry key not found";
		case MMSYSERR_READERROR: return "registry read error";
		case MMSYSERR_WRITEERROR: return "registry write error";
		case MMSYSERR_DELETEERROR: return "registry delete error";
		case MMSYSERR_VALNOTFOUND: return "registry value not found";
		case MMSYSERR_NODRIVERCB: return "driver does not call DriverCallback";

		default:
			return "Unrecognized error value.";
	}//end switch
}

//checkMultimediaError?
int C_0074A071(int bp08, const char *bp0c, int bp10) {
	int local_1;
	
	local_1 = 1;
	if(bp08) {
		char local_129[512];
		sprintf(local_129, "MULTIMEDIA ERROR: %s in FILE %s LINE %d \n", C_00749EE0(bp08), bp0c, bp10);
		dx_dbg_puts(local_129);
		local_1 = 0;
	}

	return local_1;
}
