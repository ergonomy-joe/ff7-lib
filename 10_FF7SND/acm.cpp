/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\sound\\acm.cpp"

#include "../ff7.h"

#include <mmreg.h>
#include <msacm.h>

//acmStreamConvertCallback?
void CALLBACK __0074A900(HACMSTREAM hACM/*bp08*/, UINT uMsg/*bp0c*/, DWORD dwInstance/*_p10*/, LPARAM lParam1/*_p14*/, LPARAM lParam2/*_p18*/) {
	switch(uMsg) {
		//case MM_ACM_CLOSE:
		//case MM_ACM_DONE:
		//case MM_ACM_OPEN:
		case 0://just for the compiler
			;
	}//end switch
}

//acm:init WAVEFORMATEX?
void C_0074A910(int cbLength, LPWAVEFORMATEX bp0c, LPWAVEFORMATEX bp10) {
	*bp10 = *bp0c;
	bp10->wFormatTag = WAVE_FORMAT_PCM;
	bp10->wBitsPerSample = 16;
	bp10->nBlockAlign = (bp10->nChannels * bp10->wBitsPerSample) / 8;
	bp10->nAvgBytesPerSec = bp10->nSamplesPerSec * bp10->nBlockAlign;
	bp10->cbSize = 0;
}

/*0074A992*/int ACM_STREAMSIZE_SRC2DEST(HACMSTREAM hACM, int bp0c) {
	DWORD local_1;

	if(C_0074A071(acmStreamSize(hACM, bp0c, &local_1, ACM_STREAMSIZEF_SOURCE), __FF7FILE__, 0x4e))
		return local_1;

	return 0;
}

/*0074A9C8*/int ACM_STREAMSIZE_DEST2SRC(HACMSTREAM hACM, int bp0c) {
	DWORD local_1;

	if(C_0074A071(acmStreamSize(hACM, bp0c, &local_1, ACM_STREAMSIZEF_DESTINATION), __FF7FILE__, 0x5b))
		return local_1;

	return 0;
}

/*0074A9FE*/int ACM_STREAMOPEN(LPHACMSTREAM hACM, LPWAVEFORMATEX bp0c, LPWAVEFORMATEX bp10, int bp14) {
	switch(bp14) {
		case 0: return C_0074A071(acmStreamOpen(hACM, 0, bp0c, bp10, 0, 0, 0, 0), __FF7FILE__, 0x6a);
		case 1: return C_0074A071(acmStreamOpen(hACM, 0, bp0c, bp10, 0, 0, 0, ACM_STREAMOPENF_ASYNC), __FF7FILE__, 0x6d);
	}//end switch

	return 0;
}

/*0074AA76*/void ACM_STREAMCONVERT(HACMSTREAM hACM, LPACMSTREAMHEADER lpAcmStreamHeader, int bp10) {
	switch(bp10) {
		case 0: C_0074A071(acmStreamConvert(hACM, lpAcmStreamHeader, 0), __FF7FILE__, 0x93); break;
		case 1: C_0074A071(acmStreamConvert(hACM, lpAcmStreamHeader, ACM_STREAMCONVERTF_BLOCKALIGN), __FF7FILE__, 0x96); break;
	}//end switch
}

/*0074AAD8*/void ACM_PREPAREHEADER(HACMSTREAM hACM, LPACMSTREAMHEADER lpAcmStreamHeader, unsigned char *bp10, int bp14, unsigned char*bp18, int bp1c) {
	memset(lpAcmStreamHeader, 0, sizeof(ACMSTREAMHEADER));
	lpAcmStreamHeader->cbStruct = sizeof(ACMSTREAMHEADER);//0x54
	lpAcmStreamHeader->pbSrc = bp10;
	lpAcmStreamHeader->cbSrcLength = bp14;
	lpAcmStreamHeader->pbDst = bp18;
	lpAcmStreamHeader->cbDstLength = bp1c;
	C_0074A071(acmStreamPrepareHeader(hACM, lpAcmStreamHeader, 0), __FF7FILE__, 0xa5);
}

/*0074AB3A*/void ACM_UNPREPAREHEADER(HACMSTREAM hACM, LPACMSTREAMHEADER lpAcmStreamHeader) {
	C_0074A071(acmStreamUnprepareHeader(hACM, lpAcmStreamHeader, 0), __FF7FILE__, 0xaa);
}

/*0074AB61*/void ACM_STREAMCLOSE(HACMSTREAM hACM) {
	C_0074A071(acmStreamClose(hACM, 0), __FF7FILE__, 0xaf);
}
