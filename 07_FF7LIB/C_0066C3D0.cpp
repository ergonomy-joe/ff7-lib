/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//used by SWIRL, BATTLE?

#include "../ff7.h"
////////////////////////////////////////
//reset state[sw only?]
void C_0066C3D0(int dwFlags/*bp08*/, struct tPolygonInfo *bp0c) { if(bp0c) bp0c->dwSWRenderFlags &= dwFlags; }

//set state[sw only?]
void C_0066C3F0(int dwFlags/*bp08*/, struct tPolygonInfo *bp0c) { if(bp0c) bp0c->dwSWRenderFlags |= dwFlags; }
////////////////////////////////////////
//reset state related[sw only?](1)
void __0066C410(int dwFlags/*bp08*/, struct t_rsd_0c *bp0c) { if(bp0c) C_0066C3D0(dwFlags, bp0c->f_04); }

//set state related[sw only](1)
void C_0066C42E(int dwFlags/*bp08*/, struct t_rsd_0c *bp0c) { if(bp0c) C_0066C3F0(dwFlags, bp0c->f_04); }
////////////////////////////////////////
//reset state related[sw only?](2)
void __0066C44C(int dwFlags/*bp08*/, struct tListOfRSD *bp0c) { C_00675098(dwFlags, C_0066C3D0, bp0c); }

//set state related[sw only?](2)
void __0066C466(int dwFlags/*bp08*/, struct tListOfRSD *bp0c) { C_00675098(dwFlags, C_0066C3F0, bp0c); }
////////////////////////////////////////
//reset state related[sw only?](3)?
void __0066C480(int dwFlags/*bp08*/, struct t_dx_sfx_e0 *bp0c) { if(bp0c) C_0066C3D0(dwFlags, bp0c->f_14); }

//set state related[sw only?](3)?
void C_0066C49E(int dwFlags/*bp08*/, struct t_dx_sfx_e0 *bp0c) { if(bp0c) C_0066C3F0(dwFlags, bp0c->f_14); }
////////////////////////////////////////
//reset state related[sw only?](4)?
void C_0066C4BC(int dwFlags/*bp08*/, struct tSkeleton *bp0c) { C_00685028((void *)dwFlags, (void (*)(void *, struct tPolygonInfo *))C_0066C3D0, bp0c); }

//set state related[sw only?](4)?
void __0066C4D6(int dwFlags/*bp08*/, struct tSkeleton *bp0c) { C_00685028((void *)dwFlags, (void (*)(void *, struct tPolygonInfo *))C_0066C3F0, bp0c); }
////////////////////////////////////////
