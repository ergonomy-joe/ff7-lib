/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\psxgraph.cpp"

#include "../ff7.h"
#include "psx.h"
////////////////////////////////////////
struct t_local_psxgraph_38 {//size 0x38
	struct t_dx_sfx_e0 *f_00;//for DX_SFX_TYPE_12 "flat line"
	char __04[8];
	struct t_dx_sfx_e0 *f_0c;//for DX_SFX_TYPE_13 "gouraud line"
	char __10[8];
	struct t_dx_sfx_e0 *f_18;//for DX_SFX_TYPE_00 "flat triangle"[POLY_F3]
	struct t_dx_sfx_e0 *f_1c;//for DX_SFX_TYPE_08 "flat quad"[POLY_F4]
	struct t_dx_sfx_e0 *f_20;//for DX_SFX_TYPE_02 "gouraud triangle"[POLY_G3]
	struct t_dx_sfx_e0 *f_24;//for DX_SFX_TYPE_0A "gouraud quad"[POLY_G4]
	//-- --
	struct t_dx_sfx_e0 *f_28;//for "flat textured triangle"[POLY_FT3]
	struct t_dx_sfx_e0 *f_2c;//for "flat textured quad"[POLY_FT4/SPRT/SPRT_8/SPRT_16]
	struct t_dx_sfx_e0 *f_30;//for "gouraud textured triangle"[POLY_GT3]
	struct t_dx_sfx_e0 *f_34;//for "gouraud textured quad"[POLY_GT4]
};
////////////////////////////////////////
float D_0090C9D8[4] = {1.0f,1.0f,1.0f,1.0};//global fRHW[]
unsigned char D_0090C9E8[4] = {0xff,0xff,0xff,0xff};//global alpha[]
int D_0090C9EC = 1;//blend mode
int D_0090C9F0 = 1;//"render on" flag
////////////////////////////////////////
char D_00D8E490[0x1000];//psxgraph:scratchpad
int D_00D8F490;//tpage[unused]?
int D_00D8F494;//alternate "sz"/"otz"/result from "C_00667667"?
D3DMATRIX D_00D8F498;//rot/trans matrix(i.e constant matrix) multiplied by "struct t_aa0::f_8d0" 4x4[transpose]
struct CVECTOR D_00D8F4D8;
struct tVECTOR_F4 D_00D8F4E0;//rot float vector[2]?
struct tVECTOR_F4 D_00D8F4F0;//rot float vector[3]?
struct tVECTOR_F4 D_00D8F500;//rot float vector[0]?
struct tVECTOR_F4 D_00D8F510;//rot float vector[1]?
D3DVECTOR D_00D8F520;//floatx3 vector[3](temp/result?)
D3DVECTOR D_00D8F530;//floatx3 vector[2](temp/result?)
D3DVECTOR D_00D8F540;//floatx3 vector[1](temp/result?)
D3DVECTOR D_00D8F550;//floatx3 vector[0](temp/result?)
struct SVECTOR *D_00D8F55C[3];//v0,v1,v2
struct SVECTOR *D_00D8F568;//v0(alt)
int D_00D8F56C;//"sz"/"otz"?
D3DMATRIX D_00D8F570;//rot/trans matrix(i.e constant matrix)
int D_00D8F5B0;//"dp"?
D3DVECTOR D_00D8F5B8;//floatx3 vector[3](temp/source?)
D3DVECTOR D_00D8F5C8;//floatx3 vector[1](temp/source?)
D3DVECTOR D_00D8F5D8;//floatx3 vector[2](temp/source?)
D3DVECTOR D_00D8F5E8;//floatx3 vector[0](temp/source?)
struct tVECTOR_F4 D_00D8F5F8;//floatx4 vector[1]
struct tVECTOR_F4 D_00D8F608;//floatx4 vector[0]
struct tVECTOR_F4 D_00D8F618;//floatx4 vector[3]
struct tVECTOR_F4 D_00D8F628;//floatx4 vector[2]
struct t_local_psxgraph_38 **D_00D8F638;//"PRIMITIVE SYSTEM"?
struct VECTOR D_00D8F640;//for C_00667B56/C_00667B6E(temp/result?)
int D_00D8F650;//vertex direct mode:use prim's vertices?
float D_00D8F654[4];//global fZ[]
int D_00D8F664;//another vertex flag(for POLY_G4)?
int D_00D8F668;//some flag for blend mode 0
int D_00D8F66C;//some flag for blend mode 4
////////////////////////////////////////
//psxgraph:set vertex direct mode
void __00666F60(int bp08) {
	D_00D8F650 = bp08;
}

//psxgraph:set global fZ[0]
void __00666F6D(float fZ0/*bp08*/) {
	D_00D8F654[0] = fZ0;//global fZ[0]
}

//psxgraph:set global fRHW[0]
void __00666F7A(float fRHW0/*bp08*/) {
	D_0090C9D8[0] = fRHW0;//global fRHW[0]
}

//psxgraph:set global fZ[0] fRHW[0]
void C_00666F87(float fZ0/*bp08*/, float fRHW0/*bp0c*/) {
	D_00D8F650 = 1;
	D_00D8F654[0] = fZ0; D_0090C9D8[0] = fRHW0;
}

//psxgraph:set global fZ[] fRHW[]
void C_00666FA7(
	float fZ0/*bp08*/, float fRHW0/*bp0c*/,
	float fZ1/*bp10*/, float fRHW1/*bp14*/,
	float fZ2/*bp18*/, float fRHW2/*bp1c*/,
	float fZ3/*bp20*/, float fRHW3/*bp24*/
) {
	D_00D8F650 = 1;
	D_00D8F664 = 1;
	D_00D8F654[0] = fZ0; D_0090C9D8[0] = fRHW0;
	D_00D8F654[1] = fZ1; D_0090C9D8[1] = fRHW1;
	D_00D8F654[2] = fZ2; D_0090C9D8[2] = fRHW2;
	D_00D8F654[3] = fZ3; D_0090C9D8[3] = fRHW3;
}

//psxgraph:get global vector[0~3](pointer)
struct tVECTOR_F4 *C_00667005(int bp08) {
	struct tVECTOR_F4 *bp_04;

	switch(bp08) {
		case 0: bp_04 = &D_00D8F500; break;
		case 1: bp_04 = &D_00D8F510; break;
		case 2: bp_04 = &D_00D8F4E0; break;
		case 3: bp_04 = &D_00D8F4F0; break;
	}//end switch

	return bp_04;
}

//psxgraph:"stsxy{0~3}"?
void C_0066705A(int bp08, struct tVECTOR_F4 *bp0c) {
	switch(bp08) {
		case 0: *bp0c = D_00D8F608; break;
		case 1: *bp0c = D_00D8F5F8; break;
		case 2: *bp0c = D_00D8F628; break;
		case 3: *bp0c = D_00D8F618; break;
		default:
			*bp0c = D_00D8F608;
	}//end switch
}

//psxgraph:set global vector[0~3]
void C_0066714B(int bp08, struct tVECTOR_F4 *bp0c) {
	switch(bp08) {
		case 0: D_00D8F608 = *bp0c; break;
		case 1: D_00D8F5F8 = *bp0c; break;
		case 2: D_00D8F628 = *bp0c; break;
		case 3: D_00D8F618 = *bp0c; break;
		default:
			D_00D8F608 = *bp0c;
	}//end switch
}

//psxgraph:set global alpha[0]?
void C_0066723C(unsigned bp08) {
	D_0090C9E8[0] = bp08;
}

//psxgraph:set global alpha[0~3]?
void C_00667249(unsigned bp08, unsigned bp0c, unsigned bp10, unsigned bp14) {
	D_0090C9E8[0] = bp08;
	D_0090C9E8[1] = bp0c;
	D_0090C9E8[2] = bp10;
	D_0090C9E8[3] = bp14;
}

//psxgraph:set blend mode?
void C_00667270(int bp08) {
	D_0090C9EC = bp08;
}

//psxgraph:set blend mode 0 related flag?
void C_0066727D(int bp08) {
	D_00D8F668 = bp08;
}

//psxgraph:set blend mode 4 related flag?
void __0066728A(int bp08) {
	D_00D8F66C = bp08;
}

//psxgraph:get some scratchpad[for primitives]?
void *C_00667297() {
	return D_00D8E490;
}

void __006672A1() {
	C_006617E9(C_0066100D(), &D_00D8F570);//psx:transformation to D3DMATRIX(3)
}

void __006672B9() {
	C_0067D2BF(&D_00D8F570, &D_00D8F498);//dx_mat:matrix multiplication by "struct t_aa0::f_8d0" 4x4[transpose]
}

//psxgraph:current matrix x projection matrix?
void C_006672D0() {
	C_006617E9(C_0066100D(), &D_00D8F570);//psx:transformation to D3DMATRIX(3)
	C_0067D2BF(&D_00D8F570, &D_00D8F498);//dx_mat:matrix multiplication by "struct t_aa0::f_8d0" 4x4[transpose]
}

//psxgraph:set polygon renderer
void C_006672FA(int dwType/*bp08*/, int dwBlendMode/*bp0c*/, struct t_dx_sfx_e0 *bp10) {
	//NOTE: called with 
	// dwType 0x09, 0x0b or 0x0f
	// dwBlendMode of BLEND_MODE_1 or BLEND_MODE_4 only?
	struct t_local_psxgraph_38 *bp_04;

	if(D_00D8F638) {
		if(D_00D8F668)
			bp_04 = D_00D8F638[5];
		else
			bp_04 = D_00D8F638[dwBlendMode];
		if(bp_04) {
			switch(dwType) {
				case 0x09: bp_04->f_28 = bp10; break;//POLY_FT3
				case 0x0b: bp_04->f_2c = bp10; break;//POLY_FT4
				case 0x0d: bp_04->f_30 = bp10; break;//POLY_GT3
				case 0x0f: bp_04->f_34 = bp10; break;//POLY_GT4
				case 0x19: bp_04->f_2c = bp10; break;//SPRT
				case 0x1d: bp_04->f_2c = bp10; break;//SPRT_8
				case 0x1f: bp_04->f_2c = bp10; break;//SPRT_16
			}//end switch
		}
	}
}

//psxgraph:make tBGRA(0x80~ set to 0xff)?
void C_006673E4(unsigned char bRed/*bp08*/, unsigned char bGreen/*bp0c*/, unsigned char bBlue/*bp10*/, int dwAlpha/*bp14*/, tBGRA *pBGRA/*bp18*/) {
	struct {
		int dwBlue;//local_3
		int dwGreen;//local_2
		int dwRed;//local_1
	}lolo;

	//-- --
	lolo.dwRed = bRed;
	if(lolo.dwRed >= 0x80)
		lolo.dwRed = 0xff;
	else
		lolo.dwRed <<= 1;
	//-- --
	lolo.dwGreen = bGreen;
	if(lolo.dwGreen >= 0x80)
		lolo.dwGreen = 0xff;
	else
		lolo.dwGreen <<= 1;
	//-- --
	lolo.dwBlue = bBlue;
	if(lolo.dwBlue >= 0x80)
		lolo.dwBlue = 0xff;
	else
		lolo.dwBlue <<= 1;
	//-- --
	pBGRA->c.r = lolo.dwRed;
	pBGRA->c.g = lolo.dwGreen;
	pBGRA->c.b = lolo.dwBlue;
	pBGRA->c.a = dwAlpha;
}

//psxgraph:something about texturing?
void C_00667482(int tpage/*bp08*/, int clut/*bp0c*/, struct t_dx_sfx_e0 *bp10, struct t_psxgraph_CLUT *bp14) {
	struct {
		int dwPalette;//local_4
		struct tTexHeader *local_3;
		int dwClutY;//local_2
		int dwClutX;//local_1
	}lolo;

	if(bp10) {
		lolo.local_3 = bp10->f_0c->f_14->f_84;
		if(lolo.local_3) {
			//-- tpage --
			switch(lolo.local_3->dwBPP) {
				case 4:
					bp14->f_0c = (tpage & 0x60) >> 5;//abr(alpha blend rate)
					bp14->f_08 = tpage & ~0x60;//tpage without abr
				break;
				case 8:
					bp14->f_0c = (tpage & 0x180) >> 7;//abr(alpha blend rate)
					bp14->f_08 = tpage & ~0x180;//tpage without abr
				break;
			}//end switch
			//-- clut --
			lolo.dwClutX = (clut & 0x3f) << 4;
			lolo.dwClutY = clut >> 6;
			if(0);
			if(0);
			lolo.dwPalette = lolo.dwClutY - lolo.local_3->f_e0;
			if(lolo.dwPalette < 0)
				lolo.dwPalette = 0;

			bp14->dwClutX = lolo.dwClutX;
			bp14->dwClutY = lolo.dwClutY;
			//-- --
		}
		bp14->dwPalette = lolo.dwPalette;
	} else {
		bp14->dwPalette = 0;
	}
}

//[local]RotTransPers_nom[0]?
int C_0066755D(struct SVECTOR *bp08) {
	D_00D8F5E8.x = (float)bp08->vx; D_00D8F5E8.y = (float)bp08->vy; D_00D8F5E8.z = (float)bp08->vz;
	fast_multVectorByTransform(&D_00D8F498, &D_00D8F5E8, &D_00D8F608);
	//
	//
	//
	//
	//
	//
	//-- --
	fast_multVectorByRotTrans_Z_only(&D_00D8F570, &D_00D8F5E8, &D_00D8F550);
	//
	//
	//
	D_00D8F56C = (int)/*_ftol*/D_00D8F550.z;
	//-- --

	return D_00D8F56C;
}

//[local]RotTransPers_nom[1]?
int C_006675E2(struct SVECTOR *bp08) {
	//
	//
	D_00D8F5C8.x = (float)bp08->vx; D_00D8F5C8.y = (float)bp08->vy; D_00D8F5C8.z = (float)bp08->vz;
	fast_multVectorByTransform(&D_00D8F498, &D_00D8F5C8, &D_00D8F5F8);
	//
	//
	//
	//
	//-- --
	//
	fast_multVectorByRotTrans_Z_only(&D_00D8F570, &D_00D8F5C8, &D_00D8F540);
	//
	//
	D_00D8F56C = (int)/*_ftol*/D_00D8F540.z;
	//-- --

	return D_00D8F56C;
}

//[local]RotTransPers_nom[3]?
int C_00667667(struct SVECTOR *bp08) {
	//
	//
	//
	//
	//
	//
	D_00D8F5B8.x = (float)bp08->vx; D_00D8F5B8.y = (float)bp08->vy; D_00D8F5B8.z = (float)bp08->vz;
	fast_multVectorByTransform(&D_00D8F498, &D_00D8F5B8, &D_00D8F618);
	//-- --
	//
	//
	//
	fast_multVectorByRotTrans_Z_only(&D_00D8F570, &D_00D8F5B8, &D_00D8F520);
	D_00D8F494 = (int)/*_ftol*/D_00D8F520.z;
	//-- --

	return D_00D8F494;
}

//[local]{RotAverage3|RotTransPers3}_nom?
int C_006676EC(
	struct SVECTOR *v0/*bp08*/,
	struct SVECTOR *v1/*bp0c*/,
	struct SVECTOR *v2/*bp10*/
) {
	D_00D8F5E8.x = (float)v0->vx; D_00D8F5E8.y = (float)v0->vy; D_00D8F5E8.z = (float)v0->vz;
	fast_multVectorByTransform(&D_00D8F498, &D_00D8F5E8, &D_00D8F608);
	D_00D8F5C8.x = (float)v1->vx; D_00D8F5C8.y = (float)v1->vy; D_00D8F5C8.z = (float)v1->vz;
	fast_multVectorByTransform(&D_00D8F498, &D_00D8F5C8, &D_00D8F5F8);
	D_00D8F5D8.x = (float)v2->vx; D_00D8F5D8.y = (float)v2->vy; D_00D8F5D8.z = (float)v2->vz;
	fast_multVectorByTransform(&D_00D8F498, &D_00D8F5D8, &D_00D8F628);
	//
	//
	//-- --
	fast_multVectorByRotTrans_Z_only(&D_00D8F570, &D_00D8F5E8, &D_00D8F550);
	fast_multVectorByRotTrans_Z_only(&D_00D8F570, &D_00D8F5C8, &D_00D8F540);
	fast_multVectorByRotTrans_Z_only(&D_00D8F570, &D_00D8F5D8, &D_00D8F530);
	//
	D_00D8F56C = (int)/*_ftol*/((D_00D8F550.z + D_00D8F540.z + D_00D8F530.z) * (1.0f/3.0f));
	//-- --

	return D_00D8F56C;
}

//[local]{RotAverage4|RotTransPers4}_nom?
int C_0066784F(
	struct SVECTOR *v0/*bp08*/,
	struct SVECTOR *v1/*bp0c*/,
	struct SVECTOR *v2/*bp10*/,
	struct SVECTOR *v3/*bp14*/
) {
	D_00D8F5E8.x = (float)v0->vx; D_00D8F5E8.y = (float)v0->vy; D_00D8F5E8.z = (float)v0->vz;
	fast_multVectorByTransform(&D_00D8F498, &D_00D8F5E8, &D_00D8F608);
	D_00D8F5C8.x = (float)v1->vx; D_00D8F5C8.y = (float)v1->vy; D_00D8F5C8.z = (float)v1->vz;
	fast_multVectorByTransform(&D_00D8F498, &D_00D8F5C8, &D_00D8F5F8);
	D_00D8F5D8.x = (float)v2->vx; D_00D8F5D8.y = (float)v2->vy; D_00D8F5D8.z = (float)v2->vz;
	fast_multVectorByTransform(&D_00D8F498, &D_00D8F5D8, &D_00D8F628);
	D_00D8F5B8.x = (float)v3->vx; D_00D8F5B8.y = (float)v3->vy; D_00D8F5B8.z = (float)v3->vz;
	fast_multVectorByTransform(&D_00D8F498, &D_00D8F5B8, &D_00D8F618);
	//-- --
	fast_multVectorByRotTrans_Z_only(&D_00D8F570, &D_00D8F5E8, &D_00D8F550);
	fast_multVectorByRotTrans_Z_only(&D_00D8F570, &D_00D8F5C8, &D_00D8F540);
	fast_multVectorByRotTrans_Z_only(&D_00D8F570, &D_00D8F5D8, &D_00D8F530);
	fast_multVectorByRotTrans_Z_only(&D_00D8F570, &D_00D8F5B8, &D_00D8F520);
	D_00D8F56C = (int)/*_ftol*/((D_00D8F550.z + D_00D8F540.z + D_00D8F530.z + D_00D8F520.z) * (1.0/4.0));
	//-- --

	return D_00D8F56C;
}

//psxgraph:"gte_ldv0"?
void C_00667A1E(struct SVECTOR *bp08) {
	D_00D8F55C[0] = bp08;
}

/*00667A2B*/void psxgraph_gte_ldv3(
	struct SVECTOR *bp08,
	struct SVECTOR *bp0c,
	struct SVECTOR *bp10
) {
	D_00D8F55C[0] = bp08;
	D_00D8F55C[1] = bp0c;
	D_00D8F55C[2] = bp10;
}

//psxgraph:"gte_rtps"?
//r(ot)
//t(rans)
//p(ers)
//s(ingle)
void C_00667A4A() {
	C_0066755D(D_00D8F55C[0]);//[local]RotTransPers_nom[0]?
}

//r(ot)
//t(rans)
//p(ers)
//t(riple)
/*00667A5D*/int psxgraph_gte_rtpt() {
	return C_006676EC(D_00D8F55C[0], D_00D8F55C[1], D_00D8F55C[2]);//[local]{RotAverage3|RotTransPers3}_nom?
}

//psxgraph:"gte_ldv0"(alt)?
void C_00667A7E(struct SVECTOR *bp08) {
	D_00D8F568 = bp08;
}

//psxgraph:"gte_rtps"(alt)?
//r(ot)
//t(rans)
//p(ers)
//s(ingle)
void C_00667A8B() {
	C_00667667(D_00D8F568);//[local]RotTransPers_nom[3]?
}

//(always 0/tested with 0x60000)
//bit 17:The Z coordinate is smaller than h/2 after perspective transformation
//bit 18:The value of Z in the screen coordinate system exceeds (0, 2^16)
/*00667A9E*/void psxgraph_gte_stflg(int *bp08) {
	*bp08 = 0;
}

//psxgraph:"gte_stszotz"?
void C_00667AAC(int *bp08) {
	*bp08 = D_00D8F56C >> 2;
}

//psxgraph:"gte_stotz"?
void C_00667ABE(int *bp08) {
	*bp08 = D_00D8F56C >> 2;
}

//psxgraph:"gte_stopz"?
//(always 1)
void C_00667AD0(int *bp08) {
	*bp08 = 1;
}

/*00667ADE*/void psxgraph_gte_lddp(int bp08) {
	D_00D8F5B0 = bp08;
}

/*00667AEB*/void psxgraph_gte_ldrgb(unsigned char *bp08) {
	D_00D8F4D8.r = bp08[0];
	D_00D8F4D8.g = bp08[1];
	D_00D8F4D8.b = bp08[2];
}

/*00667B12*/void psxgraph_gte_strgb(unsigned char *bp08) {
	bp08[0] = D_00D8F4D8.r;
	bp08[1] = D_00D8F4D8.g;
	bp08[2] = D_00D8F4D8.b;
}

/*00667B39*/void psxgraph_gte_dpcs() {
	psxgraph_DpqColor(&D_00D8F4D8, D_00D8F5B0, &D_00D8F4D8);
}

//(used by magic/brizag2 only)
//psxgraph:"gte_rtv0"?
void C_00667B56() {
	psx_ApplyRotMatrix(D_00D8F55C[0], &D_00D8F640);
}

//(used by magic/brizag2 only)
//psxgraph:"gte_stlvnl"?
void C_00667B6E(struct VECTOR *bp08) {
	bp08->vx = D_00D8F640.vx;
	bp08->vy = D_00D8F640.vy;
	bp08->vz = D_00D8F640.vz;
}

//psxgraph:"RotTransPers"[0]?
int C_00667B95(
	struct SVECTOR *v0/*bp08*/,
	int *p_unused/*_p0c*/,
	int *flag/*bp10*/
) {
	int dwOTZ;

	dwOTZ = C_0066755D(v0) >> 2;//[local]RotTransPers_nom[0]?
	*flag = 0;

	return dwOTZ;
}

//psxgraph:"RotTransPers"[1]?
int C_00667BBB(
	struct SVECTOR *v0/*bp08*/,
	int *p_unused/*_p0c*/,
	int *flag/*bp10*/
) {
	int dwOTZ;

	dwOTZ	= C_006675E2(v0) >> 2;//[local]RotTransPers_nom[1]?
	*flag = 0;

	return dwOTZ;

}

//psxgraph:"RotAverage3[alt]"?[identical to C_00667E43]
int C_00667BE1(
	struct SVECTOR *v0/*bp08*/, struct SVECTOR *v1/*bp0c*/, struct SVECTOR *v2/*bp10*/,
	//
	int *p_unused/*_p14*/,
	int *flag/*bp18*/
) {
	int dwOTZ;

	dwOTZ = C_006676EC(v0, v1, v2) >> 2;//[local]{RotAverage3|RotTransPers3}_nom?
	//
	//
	//
	//
	//
	//
	*flag = 0;

	return dwOTZ;
}

//psxgraph:"RotAverage4[alt]"?[identical to C_00667F35]
int C_00667C0F(
	struct SVECTOR *v0/*bp08*/, struct SVECTOR *v1/*bp0c*/, struct SVECTOR *v2/*bp10*/, struct SVECTOR *v3/*bp14*/,
	//
	int *p_unused/*_p18*/,
	int *flag/*bp1c*/
) {
	int dwOTZ;

	dwOTZ = C_0066784F(v0, v1, v2, v3) >> 2;//[local]{RotAverage4|RotTransPers4}_nom?
	//
	//
	//
	//
	//
	//
	//
	//
	*flag = 0;

	return dwOTZ;
}

//[local]concatenate 16bit (x,y) to 32 bit value?
void C_00667C41(float fX/*bp08*/, float fY/*bp0c*/, float fW/*bp10*/, int *pSxy/*bp14*/) {
	if(fW > 0)
		*pSxy = ((int)fX & 0xffff) | ((int)fY << 16);
	else
		*pSxy = 0;
}

//psxgraph:"RotAverage3"?[identical to C_00667E71]
int C_00667C85(
	struct SVECTOR *v0/*bp08*/, struct SVECTOR *v1/*bp0c*/, struct SVECTOR *v2/*bp10*/,
	int *sxy0/*bp14*/, int *sxy1/*bp18*/, int *sxy2/*bp1c*/,
	int *p_unused/*_p20*/,
	int *flag/*bp24*/
) {
	int dwOTZ;

	dwOTZ = C_006676EC(v0, v1, v2) >> 2;//[local]{RotAverage3|RotTransPers3}_nom?
	C_0067B9F7(&D_00D8F608, &D_00D8F500);//dx_mat:homogenize vector
	C_00667C41(D_00D8F500.x, D_00D8F500.y, D_00D8F500.w, sxy0);//[local]concatenate 16bit (x,y) to 32 bit value?
	C_0067B9F7(&D_00D8F5F8, &D_00D8F510);//dx_mat:homogenize vector
	C_00667C41(D_00D8F510.x, D_00D8F510.y, D_00D8F510.w, sxy1);//[local]concatenate 16bit (x,y) to 32 bit value?
	C_0067B9F7(&D_00D8F628, &D_00D8F4E0);//dx_mat:homogenize vector
	C_00667C41(D_00D8F4E0.x, D_00D8F4E0.y, D_00D8F4E0.w, sxy2);//[local]concatenate 16bit (x,y) to 32 bit value?
	*flag = 0;

	return dwOTZ;
}

//psxgraph:"RotAverage4"?[identical to C_00667F67]
int C_00667D49(
	struct SVECTOR *v0/*bp08*/, struct SVECTOR *v1/*bp0c*/, struct SVECTOR *v2/*bp10*/, struct SVECTOR *v3/*bp14*/,
	int *sxy0/*bp18*/, int *sxy1/*bp1c*/, int *sxy2/*bp20*/, int *sxy3/*bp24*/,
	int *p_unused/*_p28*/,
	int *flag/*bp2c*/
) {
	int dwOTZ;

	dwOTZ = C_0066784F(v0, v1, v2, v3) >> 2;//[local]{RotAverage4|RotTransPers4}_nom?
	C_0067B9F7(&D_00D8F608, &D_00D8F500);//dx_mat:homogenize vector
	C_00667C41(D_00D8F500.x, D_00D8F500.y, D_00D8F500.w, sxy0);//[local]concatenate 16bit (x,y) to 32 bit value?
	C_0067B9F7(&D_00D8F5F8, &D_00D8F510);//dx_mat:homogenize vector
	C_00667C41(D_00D8F510.x, D_00D8F510.y, D_00D8F510.w, sxy1);//[local]concatenate 16bit (x,y) to 32 bit value?
	C_0067B9F7(&D_00D8F628, &D_00D8F4E0);//dx_mat:homogenize vector
	C_00667C41(D_00D8F4E0.x, D_00D8F4E0.y, D_00D8F4E0.w, sxy2);//[local]concatenate 16bit (x,y) to 32 bit value?
	C_0067B9F7(&D_00D8F618, &D_00D8F4F0);//dx_mat:homogenize vector
	C_00667C41(D_00D8F4F0.x, D_00D8F4F0.y, D_00D8F4F0.w, sxy3);//[local]concatenate 16bit (x,y) to 32 bit value?
	*flag = 0;

	return dwOTZ;
}

//psxgraph:"RotTransPers3[alt]"?[identical to C_00667BE1]
int C_00667E43(
	struct SVECTOR *v0/*bp08*/, struct SVECTOR *v1/*bp0c*/, struct SVECTOR *v2/*bp10*/,
	//
	int *p_unused/*_p14*/,
	int *flag/*bp18*/
) {
	int dwOTZ;

	dwOTZ = C_006676EC(v0, v1, v2) >> 2;//[local]{RotAverage3|RotTransPers3}_nom?
	//
	//
	//
	//
	//
	//
	*flag = 0;

	return dwOTZ;
}

//psxgraph:"RotTransPers3"?[identical to C_00667C85]
int C_00667E71(
	struct SVECTOR *v0/*bp08*/, struct SVECTOR *v1/*bp0c*/, struct SVECTOR *v2/*bp10*/,
	int *sxy0/*bp14*/, int *sxy1/*bp18*/, int *sxy2/*bp1c*/,
	int *p_unused/*_p20*/,
	int *flag/*bp24*/
) {
	int dwOTZ;

	dwOTZ = C_006676EC(v0, v1, v2) >> 2;//[local]{RotAverage3|RotTransPers3}_nom?
	C_0067B9F7(&D_00D8F608, &D_00D8F500);//dx_mat:homogenize vector
	C_00667C41(D_00D8F500.x, D_00D8F500.y, D_00D8F500.w, sxy0);//[local]concatenate 16bit (x,y) to 32 bit value?
	C_0067B9F7(&D_00D8F5F8, &D_00D8F510);//dx_mat:homogenize vector
	C_00667C41(D_00D8F510.x, D_00D8F510.y, D_00D8F510.w, sxy1);//[local]concatenate 16bit (x,y) to 32 bit value?
	C_0067B9F7(&D_00D8F628, &D_00D8F4E0);//dx_mat:homogenize vector
	C_00667C41(D_00D8F4E0.x, D_00D8F4E0.y, D_00D8F4E0.w, sxy2);//[local]concatenate 16bit (x,y) to 32 bit value?
	*flag = 0;

	return dwOTZ;
}

//psxgraph:"RotTransPers4[alt]"?identical to C_00667C0F]
int C_00667F35(
	struct SVECTOR *v0/*bp08*/, struct SVECTOR *v1/*bp0c*/, struct SVECTOR *v2/*bp10*/, struct SVECTOR *v3/*bp14*/,
	//
	int *p_unused/*_p18*/,
	int *flag/*bp1c*/
) {
	int dwOTZ;

	dwOTZ = C_0066784F(v0, v1, v2, v3) >> 2;//[local]{RotAverage4|RotTransPers4}_nom?
	//
	//
	//
	//
	//
	//
	//
	//
	*flag = 0;

	return dwOTZ;
}

//psxgraph:"RotTransPers4"?[identical to C_00667D49]
int C_00667F67(
	struct SVECTOR *v0/*bp08*/, struct SVECTOR *v1/*bp0c*/, struct SVECTOR *v2/*bp10*/, struct SVECTOR *v3/*bp14*/,
	int *sxy0/*bp18*/, int *sxy1/*bp1c*/, int *sxy2/*bp20*/, int *sxy3/*bp24*/,
	int *p_unused/*_p28*/,
	int *flag/*bp2c*/
) {
	int dwOTZ;

	dwOTZ = C_0066784F(v0, v1, v2, v3) >> 2;//[local]{RotAverage4|RotTransPers4}_nom?
	C_0067B9F7(&D_00D8F608, &D_00D8F500);//dx_mat:homogenize vector
	C_00667C41(D_00D8F500.x, D_00D8F500.y, D_00D8F500.w, sxy0);//[local]concatenate 16bit (x,y) to 32 bit value?
	C_0067B9F7(&D_00D8F5F8, &D_00D8F510);//dx_mat:homogenize vector
	C_00667C41(D_00D8F510.x, D_00D8F510.y, D_00D8F510.w, sxy1);//[local]concatenate 16bit (x,y) to 32 bit value?
	C_0067B9F7(&D_00D8F628, &D_00D8F4E0);//dx_mat:homogenize vector
	C_00667C41(D_00D8F4E0.x, D_00D8F4E0.y, D_00D8F4E0.w, sxy2);//[local]concatenate 16bit (x,y) to 32 bit value?
	C_0067B9F7(&D_00D8F618, &D_00D8F4F0);//dx_mat:homogenize vector
	C_00667C41(D_00D8F4F0.x, D_00D8F4F0.y, D_00D8F4F0.w, sxy3);//[local]concatenate 16bit (x,y) to 32 bit value?
	*flag = 0;

	return dwOTZ;
}

////////////////////////////////////////

//[local]LINE_F2[transformed]
void C_00668061(
	unsigned dwBGRA/*bp08*/,
	struct tVECTOR_F4 *pfXYZW0/*bp0c*/,
	struct tVECTOR_F4 *pfXYZW1/*bp10*/,
	struct t_dx_sfx_e0 *bp14
) {
	if(pfXYZW0->w > 0.0 && pfXYZW1->w > 0.0) {
		if(dx_spr_StartLine(1, bp14)) {
			MK_VERTEX_NOTEX_F4(pfXYZW0, dwBGRA, 0, bp14);
			MK_VERTEX_NOTEX_F4(pfXYZW1, dwBGRA, 1, bp14);
		}
	}
}

//[local]LINE_F2[]
void C_0066815C(
	unsigned dwBGRA/*bp08*/,
	float fX0/*bp0c*/, float fY0/*bp10*/,
	float fX1/*bp14*/, float fY1/*bp18*/,
	float fZ/*bp1c*/, float fRHW/*bp20*/,
	struct t_dx_sfx_e0 *bp24
) {
	if(dx_spr_StartLine(1, bp24)) {
		MK_VERTEX_NOTEXTURE_1(bp24, 0, fX0, fY0, fZ, fRHW, dwBGRA);
		MK_VERTEX_NOTEXTURE_1(bp24, 1, fX1, fY1, fZ, fRHW, dwBGRA);
	}
}

//[local]LINE_G2[transformed]
void C_006681E5(
	unsigned dwBGRA0/*bp08*/,
	unsigned dwBGRA1/*bp0c*/,
	struct tVECTOR_F4 *pfXYZW0/*bp10*/,
	struct tVECTOR_F4 *pfXYZW1/*bp14*/,
	struct t_dx_sfx_e0 *bp18
) {
	if(pfXYZW0->w > 0.0 && pfXYZW1->w > 0.0) {
		if(dx_spr_StartLine(1, bp18)) {
			MK_VERTEX_NOTEX_F4(pfXYZW0, dwBGRA0, 0, bp18);
			MK_VERTEX_NOTEX_F4(pfXYZW1, dwBGRA1, 1, bp18);
		}
	}
}

//[local]LINE_G2[]
void C_006682E0(
	unsigned dwBGRA0/*bp08*/,
	unsigned dwBGRA1/*bp0c*/,
	float fX0/*bp10*/, float fY0/*bp14*/,
	float fX1/*bp18*/, float fY1/*bp1c*/,
	float fZ/*bp20*/, float fRHW/*bp24*/,
	struct t_dx_sfx_e0 *bp28
) {
	if(dx_spr_StartLine(1, bp28)) {
		MK_VERTEX_NOTEXTURE_1(bp28, 0,fX0, fY0, fZ, fRHW, dwBGRA0);
		MK_VERTEX_NOTEXTURE_1(bp28, 1,fX1, fY1, fZ, fRHW, dwBGRA1);
	}
}

//[local]LINE_G3[transformed]
void C_00668369(
	unsigned dwBGRA0/*bp08*/,
	unsigned dwBGRA1/*bp0c*/,
	unsigned dwBGRA2/*bp10*/,
	struct tVECTOR_F4 *pfXYZW0/*bp14*/,
	struct tVECTOR_F4 *pfXYZW1/*bp18*/,
	struct tVECTOR_F4 *pfXYZW2/*bp1c*/,
	struct t_dx_sfx_e0 *bp20
) {
	if(pfXYZW0->w > 0.0 && pfXYZW1->w > 0.0 && pfXYZW2->w > 0.0) {
		if(dx_spr_StartLine(2, bp20)) {
			MK_VERTEX_NOTEX_F4(pfXYZW0, dwBGRA0, 0, bp20);
			MK_VERTEX_NOTEX_F4(pfXYZW1, dwBGRA1, 1, bp20);

			MK_VERTEX_NOTEX_F4(pfXYZW1, dwBGRA1, 2, bp20);
			MK_VERTEX_NOTEX_F4(pfXYZW2, dwBGRA2, 3, bp20);
		}
	}
}

//[local]LINE_G3[]
void C_0066852B(
	unsigned dwBGRA0/*bp08*/,
	unsigned dwBGRA1/*bp0c*/,
	unsigned dwBGRA2/*bp10*/,
	float fX0/*bp14*/, float fY0/*bp18*/,
	float fX1/*bp1c*/, float fY1/*bp20*/,
	float fX2/*bp24*/, float fY2/*bp28*/,
	float fZ/*bp2c*/, float fRHW/*bp30*/,
	struct t_dx_sfx_e0 *bp34
) {
	if(dx_spr_StartLine(2, bp34)) {
		MK_VERTEX_NOTEXTURE_1(bp34, 0, fX0, fY0, fZ, fRHW, dwBGRA0);
		MK_VERTEX_NOTEXTURE_1(bp34, 1, fX1, fY1, fZ, fRHW, dwBGRA1);

		MK_VERTEX_NOTEXTURE_1(bp34, 2, fX1, fY1, fZ, fRHW, dwBGRA1);
		MK_VERTEX_NOTEXTURE_1(bp34, 3, fX2, fY2, fZ, fRHW, dwBGRA2);
	}
}

//[local]POLY_F3[transformed]
void C_00668628(
	unsigned dwBGRA/*bp08*/,
	struct tVECTOR_F4 *pfXYZW0/*bp0c*/,
	struct tVECTOR_F4 *pfXYZW1/*bp10*/,
	struct tVECTOR_F4 *pfXYZW2/*bp14*/,
	struct t_dx_sfx_e0 *bp18
) {
	if(pfXYZW0->w > 0.0 && pfXYZW1->w > 0.0 && pfXYZW2->w > 0.0) {
		if(dx_spr_StartPolygon(1, bp18)) {
			MK_VERTEX_NOTEX_F4(pfXYZW0, dwBGRA, 0, bp18);
			MK_VERTEX_NOTEX_F4(pfXYZW1, dwBGRA, 1, bp18);
			MK_VERTEX_NOTEX_F4(pfXYZW2, dwBGRA, 2, bp18);
		}
	}
}

//[local]POLY_F4[transformed]
void C_00668792(
	unsigned dwBGRA/*bp08*/,
	struct tVECTOR_F4 *pfXYZW0/*bp0c*/,
	struct tVECTOR_F4 *pfXYZW1/*bp10*/,
	struct tVECTOR_F4 *pfXYZW2/*bp14*/,
	struct tVECTOR_F4 *pfXYZW3/*bp18*/,
	struct t_dx_sfx_e0 *bp1c
) {
	if(pfXYZW0->w > 0.0 && pfXYZW1->w > 0.0 && pfXYZW2->w > 0.0 && pfXYZW3->w > 0.0) {
		if(dx_spr_StartPolygon(1, bp1c)) {
			MK_VERTEX_NOTEX_F4(pfXYZW0, dwBGRA, 0, bp1c);
			MK_VERTEX_NOTEX_F4(pfXYZW1, dwBGRA, 1, bp1c);
			MK_VERTEX_NOTEX_F4(pfXYZW2, dwBGRA, 2, bp1c);
			MK_VERTEX_NOTEX_F4(pfXYZW3, dwBGRA, 3, bp1c);
		}
	}
}

//[local]POLY_F3[]
void C_0066896B(
	unsigned dwBGRA/*bp08*/,
	float fX0/*bp0c*/, float fY0/*bp10*/,
	float fX1/*bp14*/, float fY1/*bp18*/,
	float fX2/*bp1c*/, float fY2/*bp20*/,
	float fZ/*bp24*/, float fRHW/*bp28*/,
	struct t_dx_sfx_e0 *bp2c
) {
	if(dx_spr_StartPolygon(1, bp2c)) {
		MK_VERTEX_NOTEXTURE_1(bp2c, 0, fX0, fY0, fZ, fRHW, dwBGRA);
		MK_VERTEX_NOTEXTURE_1(bp2c, 1, fX1, fY1, fZ, fRHW, dwBGRA);
		MK_VERTEX_NOTEXTURE_1(bp2c, 2, fX2, fY2, fZ, fRHW, dwBGRA);
	}
}

//[local]POLY_F4[]
void C_00668A30(
	unsigned dwBGRA/*bp08*/,
	float fX0/*bp0c*/, float fY0/*bp10*/,
	float fX1/*bp14*/, float fY1/*bp18*/,
	float fX2/*bp1c*/, float fY2/*bp20*/,
	float fX3/*bp24*/, float fY3/*bp28*/,
	float fZ/*bp2c*/, float fRHW/*bp30*/,
	struct t_dx_sfx_e0 *bp34
) {
	if(dx_spr_StartPolygon(1, bp34)) {
		MK_VERTEX_NOTEXTURE_1(bp34, 0, fX0, fY0, fZ, fRHW, dwBGRA);
		MK_VERTEX_NOTEXTURE_1(bp34, 1, fX1, fY1, fZ, fRHW, dwBGRA);
		MK_VERTEX_NOTEXTURE_1(bp34, 2, fX2, fY2, fZ, fRHW, dwBGRA);
		MK_VERTEX_NOTEXTURE_1(bp34, 3, fX3, fY3, fZ, fRHW, dwBGRA);
	}
}

//[local]POLY_G3[transformed]
void C_00668B2D(
	unsigned dwBGRA0/*bp08*/,
	unsigned dwBGRA1/*bp0c*/,
	unsigned dwBGRA2/*bp10*/,
	struct tVECTOR_F4 *pfXYZW0/*bp14*/,
	struct tVECTOR_F4 *pfXYZW1/*bp18*/,
	struct tVECTOR_F4 *pfXYZW2/*bp1c*/,
	struct t_dx_sfx_e0 *bp20
) {
	if(pfXYZW0->w > 0.0 && pfXYZW1->w > 0.0 && pfXYZW2->w > 0.0) {
		if(dx_spr_StartPolygon(1, bp20)) {
			MK_VERTEX_NOTEX_F4(pfXYZW0, dwBGRA0, 0, bp20);
			MK_VERTEX_NOTEX_F4(pfXYZW1, dwBGRA1, 1, bp20);
			MK_VERTEX_NOTEX_F4(pfXYZW2, dwBGRA2, 2, bp20);
		}
	}
}

//[local]POLY_G4[transformed]
void C_00668C97(
	unsigned dwBGRA0/*bp08*/,
	unsigned dwBGRA1/*bp0c*/,
	unsigned dwBGRA2/*bp10*/,
	unsigned dwBGRA3/*bp14*/,
	struct tVECTOR_F4 *pfXYZW0/*bp18*/,
	struct tVECTOR_F4 *pfXYZW1/*bp1c*/,
	struct tVECTOR_F4 *pfXYZW2/*bp20*/,
	struct tVECTOR_F4 *pfXYZW3/*bp24*/,
	struct t_dx_sfx_e0 *bp28
) {
	if(pfXYZW0->w > 0.0 && pfXYZW1->w > 0.0 && pfXYZW2->w > 0.0 && pfXYZW3->w > 0.0) {
		if(dx_spr_StartPolygon(1, bp28)) {
			MK_VERTEX_NOTEX_F4(pfXYZW0, dwBGRA0, 0, bp28);
			MK_VERTEX_NOTEX_F4(pfXYZW1, dwBGRA1, 1, bp28);
			MK_VERTEX_NOTEX_F4(pfXYZW2, dwBGRA2, 2, bp28);
			MK_VERTEX_NOTEX_F4(pfXYZW3, dwBGRA3, 3, bp28);
		}
	}
}

//[local]POLY_G3[]
void C_00668E70(
	unsigned dwBGRA0/*bp08*/,
	unsigned dwBGRA1/*bp0c*/,
	unsigned dwBGRA2/*bp10*/,
	float fX0/*bp14*/, float fY0/*bp18*/,
	float fX1/*bp1c*/, float fY1/*bp20*/,
	float fX2/*bp24*/, float fY2/*bp28*/,
	float fZ/*bp2c*/, float fRHW/*bp30*/,
	struct t_dx_sfx_e0 *bp34
) {
	if(dx_spr_StartPolygon(1, bp34)) {
		MK_VERTEX_NOTEXTURE_1(bp34, 0, fX0, fY0, fZ, fRHW, dwBGRA0);
		MK_VERTEX_NOTEXTURE_1(bp34, 1, fX1, fY1, fZ, fRHW, dwBGRA1);
		MK_VERTEX_NOTEXTURE_1(bp34, 2, fX2, fY2, fZ, fRHW, dwBGRA2);
	}
}

//[local]POLY_G4[]
void C_00668F35(
	unsigned dwBGRA0/*bp08*/,
	unsigned dwBGRA1/*bp0c*/,
	unsigned dwBGRA2/*bp10*/,
	unsigned dwBGRA3/*bp14*/,
	float fX0/*bp18*/, float fY0/*bp1c*/,
	float fX1/*bp20*/, float fY1/*bp24*/,
	float fX2/*bp28*/, float fY2/*bp2c*/,
	float fX3/*bp30*/, float fY3/*bp34*/,
	float fZ/*bp38*/, float fRHW/*bp3c*/,
	struct t_dx_sfx_e0 *bp40
) {
	if(dx_spr_StartPolygon(1, bp40)) {
		MK_VERTEX_NOTEXTURE_1(bp40, 0, fX0, fY0, fZ, fRHW, dwBGRA0);
		MK_VERTEX_NOTEXTURE_1(bp40, 1, fX1, fY1, fZ, fRHW, dwBGRA1);
		MK_VERTEX_NOTEXTURE_1(bp40, 2, fX2, fY2, fZ, fRHW, dwBGRA2);
		MK_VERTEX_NOTEXTURE_1(bp40, 3, fX3, fY3, fZ, fRHW, dwBGRA3);
	}
}

//[local]POLY_G4[kind of transformed]
void C_00669032(
	unsigned dwBGRA0/*bp08*/,
	unsigned dwBGRA1/*bp0c*/,
	unsigned dwBGRA2/*bp10*/,
	unsigned dwBGRA3/*bp14*/,
	float fX0/*bp18*/, float fY0/*bp1c*/,
	float fX1/*bp20*/, float fY1/*bp24*/,
	float fX2/*bp28*/, float fY2/*bp2c*/,
	float fX3/*bp30*/, float fY3/*bp34*/,
	float fZ0/*bp38*/, float fRHW0/*bp3c*/,
	float fZ1/*bp40*/, float fRHW1/*bp44*/,
	float fZ2/*bp48*/, float fRHW2/*bp4c*/,
	float fZ3/*bp50*/, float fRHW3/*bp54*/,
	struct t_dx_sfx_e0 *bp58
) {
	if(dx_spr_StartPolygon(1, bp58)) {
		MK_VERTEX_NOTEXTURE_1(bp58, 0, fX0, fY0, fZ0, fRHW0, dwBGRA0);
		MK_VERTEX_NOTEXTURE_1(bp58, 1, fX1, fY1, fZ1, fRHW1, dwBGRA1);
		MK_VERTEX_NOTEXTURE_1(bp58, 2, fX2, fY2, fZ2, fRHW2, dwBGRA2);
		MK_VERTEX_NOTEXTURE_1(bp58, 3, fX3, fY3, fZ3, fRHW3, dwBGRA3);
	}
}

//[local]TILE_1[transformed]
void C_0066912F(
	unsigned dwBGRA/*bp08*/,
	struct t_dx_sfx_e0 *bp0c
) {
	struct {
		float fZ;//local_4
		float fY;//local_3
		float fX;//local_2
		float fRHW;//local_1
	}lolo;

	if(D_00D8F608.w > 0.0) {
		lolo.fRHW = 1.0f / D_00D8F608.w;
		if(dx_spr_StartPolygon(1, bp0c)) {
			lolo.fX = D_00D8F608.x * lolo.fRHW;
			lolo.fY = D_00D8F608.y * lolo.fRHW;
			lolo.fZ = D_00D8F608.z * lolo.fRHW;
			MK_VERTEX_NOTEXTURE_1(bp0c, 0, lolo.fX,        lolo.fY,        lolo.fZ, lolo.fRHW, dwBGRA);
			MK_VERTEX_NOTEXTURE_1(bp0c, 1, lolo.fX + 1.0f, lolo.fY,        lolo.fZ, lolo.fRHW, dwBGRA);
			MK_VERTEX_NOTEXTURE_1(bp0c, 2, lolo.fX,        lolo.fY + 1.0f, lolo.fZ, lolo.fRHW, dwBGRA);
		}
	}
}

//[local]TILE_1[]
void C_0066924A(
	int dwX/*bp08*/, int dwY/*bp0c*/,
	float fZ/*bp10*/, float fRHW/*bp14*/,
	unsigned dwBGRA/*bp18*/,
	struct t_dx_sfx_e0 *bp1c
) {
	struct {
		float fY;//local_2
		float fX;//local_1
	}lolo;

	if(dx_spr_StartPolygon(1, bp1c)) {
		lolo.fX = (float)dwX;
		lolo.fY = (float)dwY;
		MK_VERTEX_NOTEXTURE_1(bp1c, 0, lolo.fX,        lolo.fY,        fZ, fRHW, dwBGRA);
		MK_VERTEX_NOTEXTURE_1(bp1c, 1, lolo.fX + 1.0f, lolo.fY,        fZ, fRHW, dwBGRA);
		MK_VERTEX_NOTEXTURE_1(bp1c, 2, lolo.fX,        lolo.fY + 1.0f, fZ, fRHW, dwBGRA);
	}
}

//[local]TILE_*[]
void C_00669327(
	int dwX/*bp08*/, int dwY/*bp0c*/, int dwWidth/*bp10*/, int dwHeight/*bp14*/,
	float fZ/*bp18*/, float fRHW/*bp1c*/,
	unsigned dwBGRA/*bp20*/,
	struct t_dx_sfx_e0 *bp24
) {
	struct {
		float fX0;//local_4
		float fX1;//local_3
		float fY0;//local_2
		float fY1;//local_1
	}lolo;

	lolo.fX0 = (float)dwX;
	lolo.fY0 = (float)dwY;
	lolo.fX1 = (float)(dwX + dwWidth);
	lolo.fY1 = (float)(dwY + dwHeight);
	if(dx_spr_StartPolygon(1, bp24)) {
		MK_VERTEX_NOTEXTURE_1(bp24, 0, lolo.fX0, lolo.fY0, fZ, fRHW, dwBGRA);
		MK_VERTEX_NOTEXTURE_1(bp24, 1, lolo.fX1, lolo.fY0, fZ, fRHW, dwBGRA);
		MK_VERTEX_NOTEXTURE_1(bp24, 2, lolo.fX0, lolo.fY1, fZ, fRHW, dwBGRA);
		MK_VERTEX_NOTEXTURE_1(bp24, 3, lolo.fX1, lolo.fY1, fZ, fRHW, dwBGRA);
	}
}

//[local]POLY_FT3[transformed]
void C_0066944E(
	unsigned dwBGRA/*bp08*/,
	struct tVECTOR_F4 *pfXYZW0/*bp0c*/,
	struct tVECTOR_F4 *pfXYZW1/*bp10*/,
	struct tVECTOR_F4 *pfXYZW2/*bp14*/,
	int dwTexX0/*bp18*/, int dwTexY0/*bp1c*/,
	int dwTexX1/*bp20*/, int dwTexY1/*bp24*/,
	int dwTexX2/*bp28*/, int dwTexY2/*bp2c*/,
	int dwPalette/*bp30*/,
	struct t_dx_sfx_e0 *bp34
) {
	if(pfXYZW0->w > 0.0 && pfXYZW1->w > 0.0 && pfXYZW2->w > 0.0) {
		if(dx_spr_StartPolygon(1, bp34)) {
			MK_VERTEX_0_F4(pfXYZW0, dwBGRA, dwTexX0 * bp34->f_24, dwTexY0 * bp34->f_28, 0, bp34);
			MK_VERTEX_0_F4(pfXYZW1, dwBGRA, dwTexX1 * bp34->f_24, dwTexY1 * bp34->f_28, 1, bp34);
			MK_VERTEX_0_F4(pfXYZW2, dwBGRA, dwTexX2 * bp34->f_24, dwTexY2 * bp34->f_28, 2, bp34);
			SET_PALETTE(bp34, dwPalette);
		}
	}
}

//an inline version of MK_VERTEX_0_F4?
void __00669626(
	struct tVECTOR_F4 *pfXYZW/*bp08*/,
	unsigned dwBGRA/*bp0c*/,
	float fU/*bp10*/, float fV/*bp14*/,
	int bp18,
	struct t_dx_sfx_e0 *bp1c
) {
	MK_VERTEX_0_F4(pfXYZW, dwBGRA, fU, fV, bp18, bp1c);
}

//[local]POLY_FT4[transformed]
void C_0066969F(
	unsigned dwBGRA/*bp08*/,
	struct tVECTOR_F4 *pfXYZW0/*bp0c*/,
	struct tVECTOR_F4 *pfXYZW1/*bp10*/,
	struct tVECTOR_F4 *pfXYZW2/*bp14*/,
	struct tVECTOR_F4 *pfXYZW3/*bp18*/,
	int dwTexX0/*bp1c*/, int dwTexY0/*bp20*/,
	int dwTexX1/*bp24*/, int dwTexY1/*bp28*/,
	int dwTexX2/*bp2c*/, int dwTexY2/*bp30*/,
	int dwTexX3/*bp34*/, int dwTexY3/*bp38*/,
	int dwPalette/*bp3c*/,
	struct t_dx_sfx_e0 *bp40
) {
	if(pfXYZW0->w > 0.0 && pfXYZW1->w > 0.0 && pfXYZW2->w > 0.0 && pfXYZW3->w > 0.0) {
		if(dx_spr_StartPolygon(1, bp40)) {
			MK_VERTEX_0_F4(pfXYZW0, dwBGRA, dwTexX0 * bp40->f_24, dwTexY0 * bp40->f_28, 0, bp40);
			MK_VERTEX_0_F4(pfXYZW1, dwBGRA, dwTexX1 * bp40->f_24, dwTexY1 * bp40->f_28, 1, bp40);
			MK_VERTEX_0_F4(pfXYZW2, dwBGRA, dwTexX2 * bp40->f_24, dwTexY2 * bp40->f_28, 2, bp40);
			MK_VERTEX_0_F4(pfXYZW3, dwBGRA, dwTexX3 * bp40->f_24, dwTexY3 * bp40->f_28, 3, bp40);
			SET_PALETTE(bp40, dwPalette);
		}
	}
}

//[local]POLY_FT3[]
void C_00669904(
	unsigned dwBGRA/*bp08*/,
	float fX0/*bp0c*/, float fY0/*bp10*/,
	float fX1/*bp14*/, float fY1/*bp18*/,
	float fX2/*bp1c*/, float fY2/*bp20*/,
	int dwTexX0/*bp24*/, int dwTexY0/*bp28*/,
	int dwTexX1/*bp2c*/, int dwTexY1/*bp30*/,
	int dwTexX2/*bp34*/, int dwTexY2/*bp38*/,
	int dwPalette/*bp3c*/,
	float fZ/*bp40*/, float fRHW/*bp44*/,
	struct t_dx_sfx_e0 *bp48
) {
	if(dx_spr_StartPolygon(1, bp48)) {
		MK_VERTEX_0(bp48, 0, fX0, fY0, fZ, fRHW, dwBGRA, dwTexX0 * bp48->f_24, dwTexY0 * bp48->f_28);
		MK_VERTEX_0(bp48, 1, fX1, fY1, fZ, fRHW, dwBGRA, dwTexX1 * bp48->f_24, dwTexY1 * bp48->f_28);
		MK_VERTEX_0(bp48, 2, fX2, fY2, fZ, fRHW, dwBGRA, dwTexX2 * bp48->f_24, dwTexY2 * bp48->f_28);
		SET_PALETTE(bp48, dwPalette);
	}
}

//psxgraph:POLY_FT4[]
void C_00669A37(
	unsigned dwBGRA/*bp08*/,
	float fX0/*bp0c*/, float fY0/*bp10*/,
	float fX1/*bp14*/, float fY1/*bp18*/,
	float fX2/*bp1c*/, float fY2/*bp20*/,
	float fX3/*bp24*/, float fY3/*bp28*/,
	int dwTexX0/*bp2c*/, int dwTexY0/*bp30*/,
	int dwTexX1/*bp34*/, int dwTexY1/*bp38*/,
	int dwTexX2/*bp3c*/, int dwTexY2/*bp40*/,
	int dwTexX3/*bp44*/, int dwTexY3/*bp48*/, 
	int dwPalette/*bp4c*/,
	float fZ/*bp50*/, float fRHW/*bp54*/,
	struct t_dx_sfx_e0 *bp58
) {
	if(dx_spr_StartPolygon(1, bp58)) {
		MK_VERTEX_0(bp58, 0, fX0, fY0, fZ, fRHW, dwBGRA, (float)dwTexX0 * bp58->f_24, (float)dwTexY0 * bp58->f_28);
		MK_VERTEX_0(bp58, 1, fX1, fY1, fZ, fRHW, dwBGRA, (float)dwTexX1 * bp58->f_24, (float)dwTexY1 * bp58->f_28);
		MK_VERTEX_0(bp58, 2, fX2, fY2, fZ, fRHW, dwBGRA, (float)dwTexX2 * bp58->f_24, (float)dwTexY2 * bp58->f_28);
		MK_VERTEX_0(bp58, 3, fX3, fY3, fZ, fRHW, dwBGRA, (float)dwTexX3 * bp58->f_24, (float)dwTexY3 * bp58->f_28);
		SET_PALETTE(bp58, dwPalette);
	}
}

//[local]POLY_GT3[transformed]
void C_00669BC0(
	unsigned dwBGRA0/*bp08*/,
	unsigned dwBGRA1/*bp0c*/,
	unsigned dwBGRA2/*bp10*/,
	struct tVECTOR_F4 *pfXYZW0/*bp14*/,
	struct tVECTOR_F4 *pfXYZW1/*bp18*/,
	struct tVECTOR_F4 *pfXYZW2/*bp1c*/,
	int dwTexX0/*bp20*/, int dwTexY0/*bp24*/,
	int dwTexX1/*bp28*/, int dwTexY1/*bp2c*/,
	int dwTexX2/*bp30*/, int dwTexY2/*bp34*/,
	int dwPalette/*bp38*/,
	struct t_dx_sfx_e0 *bp3c
) {
	if(pfXYZW0->w > 0.0 && pfXYZW1->w > 0.0 && pfXYZW2->w > 0.0) {
		if(dx_spr_StartPolygon(1, bp3c)) {
			MK_VERTEX_0_F4(pfXYZW0, dwBGRA0, dwTexX0 * bp3c->f_24, dwTexY0 * bp3c->f_28, 0, bp3c);
			MK_VERTEX_0_F4(pfXYZW1, dwBGRA1, dwTexX1 * bp3c->f_24, dwTexY1 * bp3c->f_28, 1, bp3c);
			MK_VERTEX_0_F4(pfXYZW2, dwBGRA2, dwTexX2 * bp3c->f_24, dwTexY2 * bp3c->f_28, 2, bp3c);
			SET_PALETTE(bp3c, dwPalette);
		}
	}
}

//[local]POLY_GT4[transformed]
void C_00669D98(
	unsigned dwBGRA0/*bp08*/,
	unsigned dwBGRA1/*bp0c*/,
	unsigned dwBGRA2/*bp10*/,
	unsigned dwBGRA3/*bp14*/,
	struct tVECTOR_F4 *pfXYZW0/*bp18*/,
	struct tVECTOR_F4 *pfXYZW1/*bp1c*/,
	struct tVECTOR_F4 *pfXYZW2/*bp20*/,
	struct tVECTOR_F4 *pfXYZW3/*bp24*/,
	int dwTexX0/*bp28*/, int dwTexY0/*bp2c*/,
	int dwTexX1/*bp30*/, int dwTexY1/*bp34*/,
	int dwTexX2/*bp38*/, int dwTexY2/*bp3c*/,
	int dwTexX3/*bp40*/, int dwTexY3/*bp44*/,
	int dwPalette/*bp48*/,
	struct t_dx_sfx_e0 *bp4c
) {
	if(pfXYZW0->w > 0.0 && pfXYZW1->w > 0.0 && pfXYZW2->w > 0.0 && pfXYZW3->w > 0.0) {
		if(dx_spr_StartPolygon(1, bp4c)) {
			MK_VERTEX_0_F4(pfXYZW0, dwBGRA0, dwTexX0 * bp4c->f_24, dwTexY0 * bp4c->f_28, 0, bp4c);
			MK_VERTEX_0_F4(pfXYZW1, dwBGRA1, dwTexX1 * bp4c->f_24, dwTexY1 * bp4c->f_28, 1, bp4c);
			MK_VERTEX_0_F4(pfXYZW2, dwBGRA2, dwTexX2 * bp4c->f_24, dwTexY2 * bp4c->f_28, 2, bp4c);
			MK_VERTEX_0_F4(pfXYZW3, dwBGRA3, dwTexX3 * bp4c->f_24, dwTexY3 * bp4c->f_28, 3, bp4c);
			SET_PALETTE(bp4c, dwPalette);
		}
	}
}

//[local]POLY_GT3[]
void C_00669FFD(
	unsigned dwBGRA0/*bp08*/,
	unsigned dwBGRA1/*bp0c*/,
	unsigned dwBGRA2/*bp10*/,
	float fX0/*bp14*/, float fY0/*bp18*/,
	float fX1/*bp1c*/, float fY1/*bp20*/,
	float fX2/*bp24*/, float fY2/*bp28*/,
	int dwTexX0/*bp2c*/, int dwTexY0/*bp30*/,
	int dwTexX1/*bp34*/, int dwTexY1/*bp38*/,
	int dwTexX2/*bp3c*/, int dwTexY2/*bp40*/,
	int dwPalette/*bp44*/,
	float fZ/*bp48*/, float fRHW/*bp4c*/,
	struct t_dx_sfx_e0 *bp50
) {
	if(dx_spr_StartPolygon(1, bp50)) {
		MK_VERTEX_0(bp50, 0, fX0, fY0, fZ, fRHW, dwBGRA0, dwTexX0 * bp50->f_24, dwTexY0 * bp50->f_28);
		MK_VERTEX_0(bp50, 1, fX1, fY1, fZ, fRHW, dwBGRA1, dwTexX1 * bp50->f_24, dwTexY1 * bp50->f_28);
		MK_VERTEX_0(bp50, 2, fX2, fY2, fZ, fRHW, dwBGRA2, dwTexX2 * bp50->f_24, dwTexY2 * bp50->f_28);
		SET_PALETTE(bp50, dwPalette);
	}
}

//[local]POLY_GT4[]
void C_0066A130(
	unsigned dwBGRA0/*bp08*/,
	unsigned dwBGRA1/*bp0c*/,
	unsigned dwBGRA2/*bp10*/,
	unsigned dwBGRA3/*bp14*/,
	float fX0/*bp18*/, float fY0/*bp1c*/,
	float fX1/*bp20*/, float fY1/*bp24*/,
	float fX2/*bp28*/, float fY2/*bp2c*/,
	float fX3/*bp30*/, float fY3/*bp34*/,
	int dwTexX0/*bp38*/, int dwTexY0/*bp3c*/,
	int dwTexX1/*bp40*/, int dwTexY1/*bp44*/,
	int dwTexX2/*bp48*/, int dwTexY2/*bp4c*/,
	int dwTexX3/*bp50*/, int dwTexY3/*bp54*/,
	int dwPalette/*bp58*/,
	float fZ/*bp5c*/, float fRHW/*bp60*/,
	struct t_dx_sfx_e0 *bp64
) {
	if(dx_spr_StartPolygon(1, bp64)) {
		MK_VERTEX_0(bp64, 0, fX0, fY0, fZ, fRHW, dwBGRA0, dwTexX0 * bp64->f_24, dwTexY0 * bp64->f_28);
		MK_VERTEX_0(bp64, 1, fX1, fY1, fZ, fRHW, dwBGRA1, dwTexX1 * bp64->f_24, dwTexY1 * bp64->f_28);
		MK_VERTEX_0(bp64, 2, fX2, fY2, fZ, fRHW, dwBGRA2, dwTexX2 * bp64->f_24, dwTexY2 * bp64->f_28);
		MK_VERTEX_0(bp64, 3, fX3, fY3, fZ, fRHW, dwBGRA3, dwTexX3 * bp64->f_24, dwTexY3 * bp64->f_28);
		SET_PALETTE(bp64, dwPalette);
	}
}

//psxgraph:SPRT_*[]
void C_0066A2B9(
	int dwX/*bp08*/, int dwY/*bp0c*/, int dwWidth/*bp10*/, int dwHeight/*bp14*/,
	int dwTexX/*bp18*/, int dwTexY/*bp1c*/,
	float fZ/*bp20*/, float fRHW/*bp24*/,
	unsigned dwBGRA/*bp28*/,
	int dwPalette/*bp2c*/,
	struct t_dx_sfx_e0 *bp30
) {
	struct {
		float fV0;//local_8
		float fU1;//local_7
		float fU0;//local_6
		float fX0;//local_5
		float fX1;//local_4
		float fY0;//local_3
		float fY1;//local_2
		float fV1;//local_1
	}lolo;

	lolo.fU0 = dwTexX * bp30->f_24;
	lolo.fU1 = (dwTexX + dwWidth) * bp30->f_24;
	lolo.fV0 = dwTexY * bp30->f_28;
	lolo.fV1 = (dwTexY + dwHeight) * bp30->f_28;
	lolo.fX0 = (float)dwX;
	lolo.fY0 = (float)dwY;
	lolo.fX1 = (float)(dwX + dwWidth);
	lolo.fY1 = (float)(dwY + dwHeight);
	if(dx_spr_StartPolygon(1, bp30)) {
		MK_VERTEX_0(bp30, 0, lolo.fX0, lolo.fY0, fZ, fRHW, dwBGRA, lolo.fU0, lolo.fV0);
		MK_VERTEX_0(bp30, 1, lolo.fX1, lolo.fY0, fZ, fRHW, dwBGRA, lolo.fU1, lolo.fV0);
		MK_VERTEX_0(bp30, 2, lolo.fX0, lolo.fY1, fZ, fRHW, dwBGRA, lolo.fU0, lolo.fV1);
		MK_VERTEX_0(bp30, 3, lolo.fX1, lolo.fY1, fZ, fRHW, dwBGRA, lolo.fU1, lolo.fV1);
		SET_PALETTE(bp30, dwPalette);
	}
}

//psxgraph:DrawPrim?
//(maybe called through a macro "AddPrim")
void C_0066A47E(void *bp08) {
	struct {
		//bp_9c and above for compiler
		//struct SPRT_16 *bp_98;
		//struct SPRT_8 *bp_94;
		//struct SPRT *bp_90;
		//struct POLY_GT4 *bp_8c;
		//struct POLY_GT3 *bp_88;
		//struct POLY_FT4 *bp_84;
		//struct POLY_FT3 *bp_80;
		//struct TILE_16 *bp_7c;
		//struct TILE_8 *bp_78;
		//struct TILE_1 *bp_74;
		//struct TILE *bp_70;
		//struct POLY_G4 *bp_6c;
		//struct POLY_G3 *bp_68;
		//struct POLY_F4 *bp_64;
		//struct POLY_F3 *bp_60;
		//struct LINE_G3 *bp_5c;
		//struct LINE_G2 *bp_58;
		//struct LINE_F2 *bp_54;
		int dwCode;//bp_50
		tBGRA bgra2;//bp_4c
		tBGRA bgra3;//bp_48
		int bp_44_unused;
		int dwPalette;//bp_40
		tBGRA bgra0;//bp_3c
		int bp_38;
		float fZ0;//bp_34
		tBGRA bgra1;//bp_30
		float fRHW0;//bp_2c
		struct t_psxgraph_CLUT *bp_28;
		tBGRA bgra_;//bp_24
		struct t_psxgraph_CLUT bp_20;
		struct P_TAG *pTag;//bp_0c
		struct t_local_psxgraph_38 *bp_08;
		int dwAlpha;//bp_04
	}lolo;

	lolo.bp_28 = &lolo.bp_20;
	lolo.bp_44_unused = 0;
	lolo.bp_08 = 0;
	lolo.pTag = (struct P_TAG *)bp08;
	lolo.dwCode = getcode(lolo.pTag);
	lolo.bp_38 = lolo.dwCode >> 2;
	//-- pick polygon renderer --
	if(D_00D8F638 && D_0090C9F0) {
		if(lolo.dwCode & 2) {//semi-transparent?
			switch(D_0090C9EC) {
				case 0:
					if(D_00D8F668)
						lolo.bp_08 = D_00D8F638[5];
					else
						lolo.bp_08 = D_00D8F638[0];
					lolo.dwAlpha = D_0090C9E8[0];
				break;
				case 1:
					lolo.bp_08 = D_00D8F638[1];
					lolo.dwAlpha = 0xff;
				break;
				case 3:
					lolo.bp_08 = D_00D8F638[1];
					lolo.dwAlpha = 0x40;
				break;
			}//end switch
		} else {
			if(D_00D8F66C)
				lolo.bp_08 = D_00D8F638[6];
			else
				lolo.bp_08 = D_00D8F638[4];
			lolo.dwAlpha = 0xff;
		}
	}
	//-- --
	if(lolo.bp_08) {
		lolo.fZ0 = D_00D8F654[0];//global fZ[0]
		lolo.fRHW0 = D_0090C9D8[0];//global fRHW[0]
		switch(lolo.bp_38) {
			case 0x10: {//LINE_F2
				struct LINE_F2 *bp_54 = (struct LINE_F2 *)bp08;
				lolo.bgra_.c.r = bp_54->r0; lolo.bgra_.c.g = bp_54->g0; lolo.bgra_.c.b = bp_54->b0; lolo.bgra_.c.a = lolo.dwAlpha;
				if(D_00D8F650 == 0)
					C_00668061(
						lolo.bgra_.bgra,
						&D_00D8F608,//floatx4 vector[0]
						&D_00D8F5F8,//floatx4 vector[1]
						lolo.bp_08->f_00
					);//[local]LINE_F2[transformed]
				else
					C_0066815C(
						lolo.bgra_.bgra,
						bp_54->x0, bp_54->y0,
						bp_54->x1, bp_54->y1,
						lolo.fZ0, lolo.fRHW0,
						lolo.bp_08->f_00
					);//[local]LINE_F2[]
			} break;
			case 0x14: {//LINE_G2
				struct LINE_G2 *bp_58 = (struct LINE_G2 *)bp08;
				lolo.bgra0.c.r = bp_58->r0; lolo.bgra0.c.g = bp_58->g0; lolo.bgra0.c.b = bp_58->b0; lolo.bgra0.c.a = lolo.dwAlpha;
				lolo.bgra1.c.r = bp_58->r1; lolo.bgra1.c.g = bp_58->g1; lolo.bgra1.c.b = bp_58->b1; lolo.bgra1.c.a = lolo.dwAlpha;
				if(D_00D8F650 == 0)
					C_006681E5(
						lolo.bgra0.bgra,
						lolo.bgra1.bgra,
						&D_00D8F608,//floatx4 vector[0]
						&D_00D8F5F8,//floatx4 vector[1]
						lolo.bp_08->f_0c
					);//[local]LINE_G2[transformed]
				else
					C_006682E0(
						lolo.bgra0.bgra,
						lolo.bgra1.bgra,
						bp_58->x0, bp_58->y0,
						bp_58->x1, bp_58->y1,
						lolo.fZ0, lolo.fRHW0,
						lolo.bp_08->f_0c
					);//[local]LINE_G2[]
			} break;
			case 0x16: {//LINE_G3
				struct LINE_G3 *bp_5c = (struct LINE_G3 *)bp08;
				lolo.bgra0.c.r = bp_5c->r0; lolo.bgra0.c.g = bp_5c->g0; lolo.bgra0.c.b = bp_5c->b0; lolo.bgra0.c.a = lolo.dwAlpha;
				lolo.bgra1.c.r = bp_5c->r1; lolo.bgra1.c.g = bp_5c->g1; lolo.bgra1.c.b = bp_5c->b1; lolo.bgra1.c.a = lolo.dwAlpha;
				lolo.bgra2.c.r = bp_5c->r2; lolo.bgra2.c.g = bp_5c->g2; lolo.bgra2.c.b = bp_5c->b2; lolo.bgra2.c.a = lolo.dwAlpha;
				if(D_00D8F650 == 0)
					C_00668369(
						lolo.bgra0.bgra,
						lolo.bgra1.bgra,
						lolo.bgra2.bgra,
						&D_00D8F608,//floatx4 vector[0]
						&D_00D8F5F8,//floatx4 vector[1]
						&D_00D8F628,//floatx4 vector[2]
						lolo.bp_08->f_0c
					);//[local]LINE_G3[transformed]
				else
					C_0066852B(
						lolo.bgra0.bgra,
						lolo.bgra1.bgra,
						lolo.bgra2.bgra,
						bp_5c->x0, bp_5c->y0,
						bp_5c->x1, bp_5c->y1,
						bp_5c->x2, bp_5c->y2,
						lolo.fZ0, lolo.fRHW0,
						lolo.bp_08->f_0c
					);//[local]LINE_G3[]
			} break;
			case 0x08: {//POLY_F3
				struct POLY_F3 *bp_60 = (struct POLY_F3 *)bp08;
				lolo.bgra_.c.r = bp_60->r0; lolo.bgra_.c.g = bp_60->g0; lolo.bgra_.c.b = bp_60->b0; lolo.bgra_.c.a = lolo.dwAlpha;
				if(D_00D8F650 == 0)
					C_00668628(
						lolo.bgra_.bgra,
						&D_00D8F608,//floatx4 vector[0]
						&D_00D8F5F8,//floatx4 vector[1]
						&D_00D8F628,//floatx4 vector[2]
						lolo.bp_08->f_18
					);//[local]POLY_F3[transformed]
				else
					C_0066896B(
						lolo.bgra_.bgra,
						bp_60->x0, bp_60->y0,
						bp_60->x1, bp_60->y1,
						bp_60->x2, bp_60->y2,
						lolo.fZ0, lolo.fRHW0,
						lolo.bp_08->f_18
					);//[local]POLY_F3[]
			} break;
			case 0x0a: {//POLY_F4
				struct POLY_F4 *bp_64 = (struct POLY_F4 *)bp08;
				lolo.bgra_.c.r = bp_64->r0; lolo.bgra_.c.g = bp_64->g0; lolo.bgra_.c.b = bp_64->b0; lolo.bgra_.c.a = lolo.dwAlpha;
				if(D_00D8F650 == 0)
					C_00668792(
						lolo.bgra_.bgra,
						&D_00D8F608,//floatx4 vector[0]
						&D_00D8F5F8,//floatx4 vector[1]
						&D_00D8F628,//floatx4 vector[2]
						&D_00D8F618,//floatx4 vector[3]
						lolo.bp_08->f_1c
					);//[local]POLY_F4[transformed]
				else
					C_00668A30(
						lolo.bgra_.bgra,
						bp_64->x0, bp_64->y0,
						bp_64->x1, bp_64->y1,
						bp_64->x2, bp_64->y2,
						bp_64->x3, bp_64->y3,
						lolo.fZ0, lolo.fRHW0,
						lolo.bp_08->f_1c
					);//[local]POLY_F4[]
			} break;
			case 0x0c: {//POLY_G3
				struct POLY_G3 *bp_68 = (struct POLY_G3 *)bp08;
				lolo.bgra0.c.r = bp_68->r0; lolo.bgra0.c.g = bp_68->g0; lolo.bgra0.c.b = bp_68->b0; lolo.bgra0.c.a = lolo.dwAlpha;
				lolo.bgra1.c.r = bp_68->r1; lolo.bgra1.c.g = bp_68->g1; lolo.bgra1.c.b = bp_68->b1; lolo.bgra1.c.a = lolo.dwAlpha;
				lolo.bgra2.c.r = bp_68->r2; lolo.bgra2.c.g = bp_68->g2; lolo.bgra2.c.b = bp_68->b2; lolo.bgra2.c.a = lolo.dwAlpha;
				if(D_00D8F650 == 0)
					C_00668B2D(
						lolo.bgra0.bgra,
						lolo.bgra1.bgra,
						lolo.bgra2.bgra,
						&D_00D8F608,//floatx4 vector[0]
						&D_00D8F5F8,//floatx4 vector[1]
						&D_00D8F628,//floatx4 vector[2]
						lolo.bp_08->f_20
					);//[local]POLY_G3[transformed]
				else
					C_00668E70(
						lolo.bgra0.bgra,
						lolo.bgra1.bgra,
						lolo.bgra2.bgra,
						bp_68->x0, bp_68->y0,
						bp_68->x1, bp_68->y1,
						bp_68->x2, bp_68->y2,
						lolo.fZ0, lolo.fRHW0,
						lolo.bp_08->f_20
					);//[local]POLY_G3[]
			} break;
			case 0x0e: {//POLY_G4
				struct POLY_G4 *bp_6c = (struct POLY_G4 *)bp08;
				lolo.bgra0.c.r = bp_6c->r0; lolo.bgra0.c.g = bp_6c->g0; lolo.bgra0.c.b = bp_6c->b0; lolo.bgra0.c.a = D_0090C9E8[0];
				lolo.bgra1.c.r = bp_6c->r1; lolo.bgra1.c.g = bp_6c->g1; lolo.bgra1.c.b = bp_6c->b1; lolo.bgra1.c.a = D_0090C9E8[1];
				lolo.bgra2.c.r = bp_6c->r2; lolo.bgra2.c.g = bp_6c->g2; lolo.bgra2.c.b = bp_6c->b2; lolo.bgra2.c.a = D_0090C9E8[2];
				lolo.bgra3.c.r = bp_6c->r3; lolo.bgra3.c.g = bp_6c->g3; lolo.bgra3.c.b = bp_6c->b3; lolo.bgra3.c.a = D_0090C9E8[3];
				if(D_00D8F650 == 0) {
					C_00668C97(
						lolo.bgra0.bgra,
						lolo.bgra1.bgra,
						lolo.bgra2.bgra,
						lolo.bgra3.bgra,
						&D_00D8F608,//floatx4 vector[0]
						&D_00D8F5F8,//floatx4 vector[1]
						&D_00D8F628,//floatx4 vector[2]
						&D_00D8F618,//floatx4 vector[3]
						lolo.bp_08->f_24
					);//[local]POLY_G4[transformed]
				} else{
					if(D_00D8F664) {
						C_00669032(
							lolo.bgra0.bgra,
							lolo.bgra1.bgra,
							lolo.bgra2.bgra,
							lolo.bgra3.bgra,
							bp_6c->x0, bp_6c->y0,
							bp_6c->x1, bp_6c->y1,
							bp_6c->x2, bp_6c->y2,
							bp_6c->x3, bp_6c->y3,
							lolo.fZ0, lolo.fRHW0,
							D_00D8F654[1], D_0090C9D8[1],
							D_00D8F654[2], D_0090C9D8[2],
							D_00D8F654[3], D_0090C9D8[3],
							lolo.bp_08->f_24
						);//[local]POLY_G4[kind of transformed]
						D_00D8F664 = 0;
					} else {
						C_00668F35(
							lolo.bgra0.bgra,
							lolo.bgra1.bgra,
							lolo.bgra2.bgra,
							lolo.bgra3.bgra,
							bp_6c->x0, bp_6c->y0,
							bp_6c->x1, bp_6c->y1,
							bp_6c->x2, bp_6c->y2,
							bp_6c->x3, bp_6c->y3,
							lolo.fZ0, lolo.fRHW0,
							lolo.bp_08->f_24
						);//[local]POLY_G4[]
					}
				}
			} break;
			case 0x18: {//TILE
				struct TILE *bp_70 = (struct TILE *)bp08;
				lolo.bgra_.c.r = bp_70->r0; lolo.bgra_.c.g = bp_70->g0; lolo.bgra_.c.b = bp_70->b0; lolo.bgra_.c.a = lolo.dwAlpha;
				if(D_00D8F650 == 0)
					;
				else
					C_00669327(
						bp_70->x0, bp_70->y0, bp_70->w, bp_70->h,
						lolo.fZ0,
						lolo.fRHW0,
						lolo.bgra_.bgra,
						lolo.bp_08->f_1c
					);//[local]TILE_*[]
			} break;
			case 0x1a: {//TILE_1
				struct TILE_1 *bp_74 = (struct TILE_1 *)bp08;
				lolo.bgra_.c.r = bp_74->r0; lolo.bgra_.c.g = bp_74->g0; lolo.bgra_.c.b = bp_74->b0; lolo.bgra_.c.a = lolo.dwAlpha;
				if(D_00D8F650 == 0)
					C_0066912F(lolo.bgra_.bgra, lolo.bp_08->f_18);//[local]TILE_1[transformed]
				else
					C_0066924A(
						bp_74->x0, bp_74->y0,
						lolo.fZ0,
						lolo.fRHW0,
						lolo.bgra_.bgra,
						lolo.bp_08->f_18
					);//[local]TILE_1[]
			} break;
			case 0x1c: {//TILE_8
				struct TILE_8 *bp_78 = (struct TILE_8 *)bp08;
				lolo.bgra_.c.r = bp_78->r0; lolo.bgra_.c.g = bp_78->g0; lolo.bgra_.c.b = bp_78->b0; lolo.bgra_.c.a = lolo.dwAlpha;
				if(D_00D8F650 == 0)
					;
				else
					C_00669327(
						bp_78->x0, bp_78->y0, 8, 8,
						lolo.fZ0,
						lolo.fRHW0,
						lolo.bgra_.bgra,
						lolo.bp_08->f_1c
					);//[local]TILE_*[]
			} break;
			case 0x1e: {//TILE_16
				struct TILE_16 *bp_7c = (struct TILE_16 *)bp08;
				lolo.bgra_.c.r = bp_7c->r0; lolo.bgra_.c.g = bp_7c->g0; lolo.bgra_.c.b = bp_7c->b0; lolo.bgra_.c.a = lolo.dwAlpha;
				if(D_00D8F650 == 0)
					;
				else
					C_00669327(
						bp_7c->x0, bp_7c->y0, 16, 16,
						lolo.fZ0,
						lolo.fRHW0,
						lolo.bgra_.bgra,
						lolo.bp_08->f_1c
					);//[local]TILE_*[]
			} break;
			case 0x09: {//POLY_FT3
				struct POLY_FT3 *bp_80 = (struct POLY_FT3 *)bp08;
				C_00667482(bp_80->tpage, bp_80->clut, lolo.bp_08->f_28, lolo.bp_28);//psxgraph:something about texturing?
				lolo.dwPalette = lolo.bp_28->dwPalette;
				C_006673E4(bp_80->r0, bp_80->g0, bp_80->b0, lolo.dwAlpha, &lolo.bgra_);//psxgraph:make tBGRA(0x80~ set to 0xff)?
				if(D_00D8F650 == 0)
					C_0066944E(
						lolo.bgra_.bgra,
						&D_00D8F608,//floatx4 vector[0]
						&D_00D8F5F8,//floatx4 vector[1]
						&D_00D8F628,//floatx4 vector[2]
						bp_80->u0, bp_80->v0,
						bp_80->u1, bp_80->v1,
						bp_80->u2, bp_80->v2,
						lolo.dwPalette,
						lolo.bp_08->f_28
					);//[local]POLY_FT3[transformed]
				else
					C_00669904(
						lolo.bgra_.bgra,
						bp_80->x0, bp_80->y0,
						bp_80->x1, bp_80->y1,
						bp_80->x2, bp_80->y2,
						bp_80->u0, bp_80->v0,
						bp_80->u1, bp_80->v1,
						bp_80->u2, bp_80->v2,
						lolo.dwPalette,
						lolo.fZ0, lolo.fRHW0,
						lolo.bp_08->f_28
					);//[local]POLY_FT3[]
			} break;
			case 0x0b: {//POLY_FT4
				struct POLY_FT4 *bp_84 = (struct POLY_FT4 *)bp08;
				C_00667482(bp_84->tpage, bp_84->clut, lolo.bp_08->f_2c, lolo.bp_28);//psxgraph:something about texturing?
				lolo.dwPalette = lolo.bp_28->dwPalette;
				C_006673E4(bp_84->r0, bp_84->g0, bp_84->b0, lolo.dwAlpha, &lolo.bgra_);//psxgraph:make tBGRA(0x80~ set to 0xff)?
				if(D_00D8F650 == 0)
					C_0066969F(
						lolo.bgra_.bgra,
						&D_00D8F608,//floatx4 vector[0]
						&D_00D8F5F8,//floatx4 vector[1]
						&D_00D8F628,//floatx4 vector[2]
						&D_00D8F618,//floatx4 vector[3]
						bp_84->u0, bp_84->v0,
						bp_84->u1, bp_84->v1,
						bp_84->u2, bp_84->v2,
						bp_84->u3, bp_84->v3,
						lolo.dwPalette,
						lolo.bp_08->f_2c
					);//[local]POLY_FT4[transformed]
				else
					C_00669A37(
						lolo.bgra_.bgra,
						bp_84->x0, bp_84->y0,
						bp_84->x1, bp_84->y1,
						bp_84->x2, bp_84->y2,
						bp_84->x3, bp_84->y3,
						bp_84->u0, bp_84->v0,
						bp_84->u1, bp_84->v1,
						bp_84->u2, bp_84->v2,
						bp_84->u3, bp_84->v3,
						lolo.dwPalette, lolo.fZ0, lolo.fRHW0,
						lolo.bp_08->f_2c
					);//psxgraph:POLY_FT4[]
			} break;
			case 0x0d: {//POLY_GT3
				struct POLY_GT3 *bp_88 = (struct POLY_GT3 *)bp08;
				C_00667482(bp_88->tpage, bp_88->clut, lolo.bp_08->f_30, lolo.bp_28);//psxgraph:something about texturing?
				lolo.dwPalette = lolo.bp_28->dwPalette;
				C_006673E4(bp_88->r0, bp_88->g0, bp_88->b0, lolo.dwAlpha, &lolo.bgra0);//psxgraph:make tBGRA(0x80~ set to 0xff)?
				C_006673E4(bp_88->r1, bp_88->g1, bp_88->b1, lolo.dwAlpha, &lolo.bgra1);//psxgraph:make tBGRA(0x80~ set to 0xff)?
				C_006673E4(bp_88->r2, bp_88->g2, bp_88->b2, lolo.dwAlpha, &lolo.bgra2);//psxgraph:make tBGRA(0x80~ set to 0xff)?
				if(D_00D8F650 == 0)
					C_00669BC0(
						lolo.bgra0.bgra,
						lolo.bgra1.bgra,
						lolo.bgra2.bgra,
						&D_00D8F608,//floatx4 vector[0]
						&D_00D8F5F8,//floatx4 vector[1]
						&D_00D8F628,//floatx4 vector[2]
						bp_88->u0, bp_88->v0,
						bp_88->u1, bp_88->v1,
						bp_88->u2, bp_88->v2,
						lolo.dwPalette,
						lolo.bp_08->f_30
					);//[local]POLY_GT3[transformed]
				else
					C_00669FFD(
						lolo.bgra0.bgra,
						lolo.bgra1.bgra,
						lolo.bgra2.bgra,
						bp_88->x0, bp_88->y0,
						bp_88->x1, bp_88->y1,
						bp_88->x2, bp_88->y2,
						bp_88->u0, bp_88->v0,
						bp_88->u1, bp_88->v1,
						bp_88->u2, bp_88->v2,
						lolo.dwPalette,
						lolo.fZ0, lolo.fRHW0,
						lolo.bp_08->f_30
					);//[local]POLY_GT3[]
			} break;
			case 0x0f: {//POLY_GT4
				struct POLY_GT4 *bp_8c = (struct POLY_GT4 *)bp08;
				C_00667482(bp_8c->tpage, bp_8c->clut, lolo.bp_08->f_34, lolo.bp_28);//psxgraph:something about texturing?
				lolo.dwPalette = lolo.bp_28->dwPalette;
				C_006673E4(bp_8c->r0, bp_8c->g0, bp_8c->b0, lolo.dwAlpha, &lolo.bgra0);//psxgraph:make tBGRA(0x80~ set to 0xff)?
				C_006673E4(bp_8c->r1, bp_8c->g1, bp_8c->b1, lolo.dwAlpha, &lolo.bgra1);//psxgraph:make tBGRA(0x80~ set to 0xff)?
				C_006673E4(bp_8c->r2, bp_8c->g2, bp_8c->b2, lolo.dwAlpha, &lolo.bgra2);//psxgraph:make tBGRA(0x80~ set to 0xff)?
				C_006673E4(bp_8c->r3, bp_8c->g3, bp_8c->b3, lolo.dwAlpha, &lolo.bgra3);//psxgraph:make tBGRA(0x80~ set to 0xff)?
				if(D_00D8F650 == 0)
					C_00669D98(
						lolo.bgra0.bgra,
						lolo.bgra1.bgra,
						lolo.bgra2.bgra,
						lolo.bgra3.bgra,
						&D_00D8F608,//floatx4 vector[0]
						&D_00D8F5F8,//floatx4 vector[1]
						&D_00D8F628,//floatx4 vector[2]
						&D_00D8F618,//floatx4 vector[3]
						bp_8c->u0, bp_8c->v0,
						bp_8c->u1, bp_8c->v1,
						bp_8c->u2, bp_8c->v2,
						bp_8c->u3, bp_8c->v3,
						lolo.dwPalette,
						lolo.bp_08->f_34
					);//[local]POLY_GT4[transformed]
				else
					C_0066A130(
						lolo.bgra0.bgra,
						lolo.bgra1.bgra,
						lolo.bgra2.bgra,
						lolo.bgra3.bgra,
						bp_8c->x0, bp_8c->y0,
						bp_8c->x1, bp_8c->y1,
						bp_8c->x2, bp_8c->y2,
						bp_8c->x3, bp_8c->y3,
						bp_8c->u0, bp_8c->v0,
						bp_8c->u1, bp_8c->v1,
						bp_8c->u2, bp_8c->v2,
						bp_8c->u3, bp_8c->v3,
						lolo.dwPalette,
						lolo.fZ0, lolo.fRHW0,
						lolo.bp_08->f_34
					);//[local]POLY_GT4[]
			} break;
			case 0x19: {//SPRT
				struct SPRT *bp_90 = (struct SPRT *)bp08;
				C_00667482(D_00D8F490, bp_90->clut, lolo.bp_08->f_2c, lolo.bp_28);//psxgraph:something about texturing?
				lolo.dwPalette = lolo.bp_28->dwPalette;
				C_006673E4(bp_90->r0, bp_90->g0, bp_90->b0, lolo.dwAlpha, &lolo.bgra_);//psxgraph:make tBGRA(0x80~ set to 0xff)?
				if(D_00D8F650 == 0)
					;
				else
					C_0066A2B9(
						bp_90->x0, bp_90->y0, bp_90->w, bp_90->h,
						bp_90->u0, bp_90->v0,
						lolo.fZ0,
						lolo.fRHW0,
						lolo.bgra_.bgra,
						lolo.dwPalette,
						lolo.bp_08->f_2c
					);//psxgraph:SPRT_*[]
			} break;
			case 0x1d: {//SPRT_8
				struct SPRT_8 *bp_94 = (struct SPRT_8 *)bp08;
				C_00667482(D_00D8F490, bp_94->clut, lolo.bp_08->f_2c, lolo.bp_28);//psxgraph:something about texturing?
				lolo.dwPalette = lolo.bp_28->dwPalette;
				C_006673E4(bp_94->r0, bp_94->g0, bp_94->b0, lolo.dwAlpha, &lolo.bgra_);//psxgraph:make tBGRA(0x80~ set to 0xff)?
				if(D_00D8F650 == 0)
					;
				else
					C_0066A2B9(
						bp_94->x0, bp_94->y0, 8, 8,
						bp_94->u0, bp_94->v0,
						lolo.fZ0,
						lolo.fRHW0,
						lolo.bgra_.bgra,
						lolo.dwPalette,
						lolo.bp_08->f_2c
					);//psxgraph:SPRT_*[]
			} break;
			case 0x1f: {//SPRT_16
				struct SPRT_16 *bp_98 = (struct SPRT_16 *)bp08;
				C_00667482(D_00D8F490, bp_98->clut, lolo.bp_08->f_2c, lolo.bp_28);//psxgraph:something about texturing?
				lolo.dwPalette = lolo.bp_28->dwPalette;
				C_006673E4(bp_98->r0, bp_98->g0, bp_98->b0, lolo.dwAlpha, &lolo.bgra_);//psxgraph:make tBGRA(0x80~ set to 0xff)?
				if(D_00D8F650 == 0)
					;
				else
					C_0066A2B9(
						bp_98->x0, bp_98->y0, 16, 16,
						bp_98->u0, bp_98->v0,
						lolo.fZ0,
						lolo.fRHW0,
						lolo.bgra_.bgra,
						lolo.dwPalette,
						lolo.bp_08->f_2c
					);//psxgraph:SPRT_*[]
			} break;
		}//end switch
	}
	//-- reset flags --
	D_00D8F650 = 0;
	D_0090C9EC = 1;
	D_00D8F668 = 0;
	D_00D8F66C = 0;
}

//[static]release "renderer context"?
void C_0066BD4B(struct t_local_psxgraph_38 *bp08) {
	if(bp08) {
		C_00670FD3(bp08->f_00);//dx_sfx:release "struct t_dx_sfx_e0 *"
		C_00670FD3(bp08->f_0c);//dx_sfx:release "struct t_dx_sfx_e0 *"
		C_00670FD3(bp08->f_18);//dx_sfx:release "struct t_dx_sfx_e0 *"
		C_00670FD3(bp08->f_1c);//dx_sfx:release "struct t_dx_sfx_e0 *"
		C_00670FD3(bp08->f_20);//dx_sfx:release "struct t_dx_sfx_e0 *"
		C_00670FD3(bp08->f_24);//dx_sfx:release "struct t_dx_sfx_e0 *"
		mem_free(bp08, __FF7FILE__, 0x775);
	}
}

//[static]create "renderer context"?
struct t_local_psxgraph_38 *C_0066BDC5(int dwBlendMode/*bp08*/, struct t_instance_8 *bp0c, struct t_dx_sfx_70 *bp10) {
	struct {
		struct t_rsd_74 *local_32;
		int dwType;//local_31
		struct t_local_psxgraph_38 *local_30;
		struct t_rsd_74 local_29;
	}lolo;

	lolo.local_32 = &lolo.local_29;
	C_006745E6(dwBlendMode, lolo.local_32);//rsd:init with blend mode?
	lolo.local_32->f_10 = 1;//some matrix attribute
	lolo.local_32->f_18 = bp0c;
	lolo.local_32->f_2c = 2;//LH/RH related?
	lolo.local_30 = (struct t_local_psxgraph_38 *)mem_calloc(1, sizeof(struct t_local_psxgraph_38), __FF7FILE__, 0x788);
	if(lolo.local_30) {
		//-- DX_SFX_TYPE_12 "flat line" --
		lolo.dwType = DX_SFX_TYPE_12;
		lolo.local_30->f_00 = C_006710AC(1, lolo.dwType, lolo.local_32, 0, bp10);//dx_sfx:alloc/create?
		//-- DX_SFX_TYPE_13 "gouraud line" --
		lolo.dwType = DX_SFX_TYPE_13;
		lolo.local_30->f_0c = C_006710AC(1, lolo.dwType, lolo.local_32, 0, bp10);//dx_sfx:alloc/create?
		//-- DX_SFX_TYPE_00 "flat triangle" --
		lolo.dwType = DX_SFX_TYPE_00;
		lolo.local_30->f_18 = C_006710AC(1, lolo.dwType, lolo.local_32, 0, bp10);//dx_sfx:alloc/create?
		//-- DX_SFX_TYPE_08 "flat quad" --
		lolo.dwType = DX_SFX_TYPE_08;
		lolo.local_30->f_1c = C_006710AC(1, lolo.dwType, lolo.local_32, 0, bp10);//dx_sfx:alloc/create?
		//-- DX_SFX_TYPE_02 "gouraud triangle" --
		lolo.dwType = DX_SFX_TYPE_02;
		lolo.local_30->f_20 = C_006710AC(1, lolo.dwType, lolo.local_32, 0, bp10);//dx_sfx:alloc/create?
		//-- DX_SFX_TYPE_0A "gouraud quad" --
		lolo.dwType = DX_SFX_TYPE_0A;
		lolo.local_30->f_24 = C_006710AC(1, lolo.dwType, lolo.local_32, 0, bp10);//dx_sfx:alloc/create?
		//-- --
	}

	return lolo.local_30;
}

//psxgraph:clean "PRIMITIVE SYSTEM"?
void C_0066BF08() {
	int i;

	if(D_00D8F638) {
		for(i = 0; i < 5; i ++)
			C_0066BD4B(D_00D8F638[i]);//[static]release "renderer context"?
		C_0066BD4B(D_00D8F638[5]);//[static]release "renderer context"?
		C_0066BD4B(D_00D8F638[6]);//[static]release "renderer context"?
		mem_free(D_00D8F638, __FF7FILE__, 0x7b1);
		D_00D8F638 = 0;
	}
}

//psxgraph:"CREATE PRIMITIVE SYSTEM"
int C_0066BF8E(struct t_instance_8 *bp08, struct t_dx_sfx_70 *bp0c) {
	struct {
		int local_4;
		struct t_local_psxgraph_38 *local_3;
		int i;//local_2
		int dwSuccess;//local_1
	}lolo;

	lolo.dwSuccess = 0;
	//-- --
	if(D_00D8F638)
		C_0066BF08();//psxgraph:clean "PRIMITIVE SYSTEM"?
	//-- --
	D_00D8F638 = (struct t_local_psxgraph_38 **)mem_calloc(1, 7 * sizeof(struct t_local_psxgraph_38 *), __FF7FILE__, 0x7c2);
	if(D_00D8F638) {
		for(lolo.i = 0; lolo.i < 5; lolo.i ++) {
			switch(lolo.i) {
				case BLEND_MODE_0: D_00D8F638[lolo.i] = C_0066BDC5(lolo.i, bp08, bp0c); break;//[static]create "renderer context"?
				case BLEND_MODE_1: D_00D8F638[lolo.i] = C_0066BDC5(lolo.i, bp08, bp0c); break;//[static]create "renderer context"?
				case BLEND_MODE_4: D_00D8F638[lolo.i] = C_0066BDC5(lolo.i, bp08, bp0c); break;//[static]create "renderer context"?
			}//end switch
		}//end for
		//-- alternate for blend 0 --
		D_00D8F638[5] = C_0066BDC5(BLEND_MODE_0, bp08, bp0c);//[static]create "renderer context"?
		lolo.local_3 = D_00D8F638[5];
		if(lolo.local_3) {
			lolo.local_4 = SWRENDERFLAG_14;
			C_0066C49E(lolo.local_4, lolo.local_3->f_18);//set state related[sw only?](3)?
			C_0066C49E(lolo.local_4, lolo.local_3->f_1c);//set state related[sw only?](3)?
		}
		//-- unused? --
		D_00D8F638[6] = C_0066BDC5(BLEND_MODE_4, bp08, bp0c);//[static]create "renderer context"?
		//-- --
		lolo.dwSuccess = 1;
	}

	return lolo.dwSuccess;
}

//[static]render something?
void C_0066C0F3(struct t_local_psxgraph_38 *bp08) {
	struct t_aa0 *local_1;

	if(bp08) {
		local_1 = C_00676578();
		g_drv_setRenderState(G_DRV_STATE_0E, 1, local_1);
		//-- DX_SFX_TYPE_12 "flat line" --
		dx_spr_Render(bp08->f_00, local_1);
		//-- DX_SFX_TYPE_13 "gouraud line" --
		dx_spr_Render(bp08->f_0c, local_1);
		//-- DX_SFX_TYPE_00 "flat triangle" --
		dx_spr_Render(bp08->f_18, local_1);
		//-- DX_SFX_TYPE_08 "flat quad" --
		dx_spr_Render(bp08->f_1c, local_1);
		//-- DX_SFX_TYPE_02 "gouraud triangle" --
		dx_spr_Render(bp08->f_20, local_1);
		//-- DX_SFX_TYPE_0A "gouraud quad" --
		dx_spr_Render(bp08->f_24, local_1);
		//-- --
		g_drv_setRenderState(G_DRV_STATE_0E, 0, local_1);
	}
}

//psxgraph:render "PRIMITIVE SYSTEM"?
void C_0066C19E(int dwPrimitiveType/*bp08*/) {
	struct t_aa0 *bp_04;

	if(D_00D8F638) {
		switch(dwPrimitiveType) {
			case 0://solid?
				C_0066C0F3(D_00D8F638[4]);//[static]render something?
			break;
			case 1://semi-transparent?
				C_0066C0F3(D_00D8F638[0]);//[static]render something?
				C_0066C0F3(D_00D8F638[1]);//[static]render something?
			break;
			case 2://fade-in/out?
				C_0066C0F3(D_00D8F638[5]);//[static]render something?
			break;
			case 3://unused?
				bp_04 = C_00676578();
				g_drv_setRenderState(G_DRV_STATE_0F, 0, bp_04);
				g_drv_setRenderState(G_DRV_STATE_10, 0, bp_04);
				C_0066C0F3(D_00D8F638[6]);//[static]render something?
				g_drv_setRenderState(G_DRV_STATE_0F, 1, bp_04);
				g_drv_setRenderState(G_DRV_STATE_10, 1, bp_04);
			break;
		}//end switch
	}
}

/*0066C287*/void psxgraph_DpqColor(
	struct CVECTOR *bp08,
	int bp0c,
	struct CVECTOR *bp10
) {
	struct {
		struct fBGRA fbgra_far;//local_11
		struct fBGRA fbgra_src;//local_7
		float local_3;
		tBGRA bgra_res;//local_2
		tBGRA local_1;
	}lolo;

	if(bp0c >= 0x1000)
		lolo.local_3 = 1.0f;
	else
		lolo.local_3 = bp0c / 4096.0f;

	lolo.fbgra_src.b = (float)bp08->b;
	lolo.fbgra_src.g = (float)bp08->g;
	lolo.fbgra_src.r = (float)bp08->r;
	lolo.fbgra_src.a = 255.0f;

	lolo.local_1 = /*lolo.local_12 = */C_0066101A();//psx:get FarColor
	lolo.fbgra_far.b = (float)lolo.local_1.c.b;
	lolo.fbgra_far.g = (float)lolo.local_1.c.g;
	lolo.fbgra_far.r = (float)lolo.local_1.c.r;
	lolo.fbgra_far.a = 255.0f;

	C_0068F079(
		1.0f - lolo.local_3,
		lolo.local_3,
		&lolo.fbgra_far,
		&lolo.fbgra_src,
		&lolo.bgra_res
	);//blend:a * color_0 + b * color_1?
	bp10->r = lolo.bgra_res.c.r;
	bp10->g = lolo.bgra_res.c.g;
	bp10->b = lolo.bgra_res.c.b;
}

/*0066C371*/void psxgraph_DpqColor3(
	struct CVECTOR *bp08, struct CVECTOR *bp0c, struct CVECTOR *bp10,
	int bp14,
	struct CVECTOR *bp18, struct CVECTOR *bp1c, struct CVECTOR *bp20
) {
	psxgraph_DpqColor(bp08, bp14, bp18);
	psxgraph_DpqColor(bp0c, bp14, bp1c);
	psxgraph_DpqColor(bp10, bp14, bp20);
}

//psxgraph:set "render on" flag
void C_0066C3B2(int bp08) {
	D_0090C9F0 = bp08;
}

//psxgraph:get "render on" flag
int C_0066C3BF() {
	return D_0090C9F0;
}
