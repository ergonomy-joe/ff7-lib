/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#include "../ff7.h"

//error description(DirectSound)?
const char *C_0074AB90(HRESULT hResult/*bp08*/) {
	switch(hResult) {
		case /*0x8878000a*/DSERR_ALLOCATED: return "The request failed because resources, such as a priority level, were already in use by another caller.";
		case /*0x88780082*/DSERR_ALREADYINITIALIZED: return "The object is already initialized.";
		case /*0x88780064*/DSERR_BADFORMAT: return "The specified wave format is not supported.";
		case /*0x88780096*/DSERR_BUFFERLOST: return "The buffer memory has been lost and must be restored.";
		case /*0x8878001e*/DSERR_CONTROLUNAVAIL: return "The control (volume, pan, and so forth) requested by the caller is not available.";
		case /*0x80004005*/DSERR_GENERIC: return "An undetermined error occurred inside the DirectSound subsystem.";
		case /*0x88780032*/DSERR_INVALIDCALL: return "This function is not valid for the current state of this object.";
		case /*0x80070057*/DSERR_INVALIDPARAM: return "An invalid parameter was passed to the returning function.";
		case /*0x80040110*/DSERR_NOAGGREGATION: return "The object does not support aggregation.";
		case /*0x88780078*/DSERR_NODRIVER: return "No sound driver is available for use.";
		case /*0x80004002*/DSERR_NOINTERFACE: return "The requested COM interface is not available.";
		case /*0x887800a0*/DSERR_OTHERAPPHASPRIO: return "Another application has a higher priority level, preventing this call from succeeding";
		case /*0x8007000E*/DSERR_OUTOFMEMORY: return "The DirectSound subsystem could not allocate sufficient memory to complete the caller's request.";
		case /*0x88780046*/DSERR_PRIOLEVELNEEDED: return "The caller does not have the priority level required for the function to succeed.";
		case /*0x887800aa*/DSERR_UNINITIALIZED: return "The IDirectSound::Initialize method has not been called or has not been called successfully before other methods were called.";
		case /*0x80004001*/DSERR_UNSUPPORTED: return "The function called is not supported at this time.";
		default:
			return "Unrecognized error value.";
	}//end switch
}

//checkDirectSoundError?
int C_0074AD6D(HRESULT hResult/*bp08*/, const char *bp0c, int bp10) {
	int local_1;
	
	local_1 = 1;
	if(hResult) {
		OutputDebugString("DIRECT SOUND ERROR\n");
		char local_129[512];
		sprintf(local_129, "   ERROR: %s in FILE %s LINE %d \n", C_0074AB90(hResult), bp0c, bp10);
		OutputDebugString(local_129);
		local_1 = 0;
	}

	return local_1;
}
