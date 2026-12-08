/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//GRAPHIC_1? "Software renderer"?

#include "../ff7.h"

////////////////////////////////////////
//directx.cpp
extern int  C_00679D12(int);
extern int  C_00679F6E(int);
//sw.cpp
extern int  C_006801F8(struct t_aa0 *);
extern void C_006801D5(struct t_aa0 *);
extern void C_00680367(int,int,int,struct t_aa0 *);
extern void C_006806EF(struct t_aa0 *);
extern void C_00680706(int,int,int,int,struct t_aa0 *);
extern void C_00680765(struct fBGRA *,struct t_aa0 *);
extern int  C_006807A8(struct tPolygonInfo *);
extern int  C_006807D7(int, struct tMatrixInfo *, struct tRenderState *, struct t_g_drv_GroupInfo *, struct tPolygonData *, struct tPolygonInfo *, struct t_aa0 *);
extern void C_0068082D(int, LPD3DMATRIX, struct tMatrixInfo *, struct t_aa0 *);
extern void C_006808CD(struct tTextureObj *);
extern struct tTextureObj *C_006808D2(struct tTextureObj *, struct tTexHeader *, struct tTextureInfo *);
extern void C_00680AAE(struct t_aa0 *);
extern struct tBlendModeInfo *C_00680AB3(int,struct t_aa0 *);
extern void C_00680AC5(int,int,struct t_aa0 *);
extern void C_00680AEA(struct tRenderState *,struct t_aa0 *);
extern void C_00680AFF(struct tRenderState *,struct t_aa0 *);
extern void C_00680B14(int,struct t_aa0 *);
extern void C_00680B37(struct tRenderState *,struct t_aa0 *);
extern void C_00681075(struct t_dx_sfx_e0 *,struct t_aa0 *);
extern void C_00681093(int, struct t_aa0 *);
extern int C_00681125(int, struct t_aa0 *);
extern void C_006811E3(struct t_aa0 *);
extern int  C_0068125D(int,int,int,struct tPalette *,struct tTextureObj *);
extern int  C_00681267(int,int,tBGRA *,int,struct tPalette *,struct tTextureObj *);
extern void C_006812F0(struct tPolygonInfo *, struct t_light_5ac *);
extern void C_00681305(int, int);
extern void C_0068131D(struct tPolygonInfo *,struct t_aa0 *);//GRAPHIC_1_78:render "struct tPolygonInfo *"?
extern void C_00681C45(struct tTransparentElement *,struct t_aa0 *);//GRAPHIC_1_7C:RenderTransparent
extern void C_00681D13(struct t_aa0 *);
//C_006B6A10.cpp
extern void C_006B6B08(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_006B6B42(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_006B6B7C(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_006B6BB6(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_006B6BF0(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_006B6C40(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_006B6D53(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_006B70F7(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_006B71FE(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_006B72B5(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_006B736C(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_006B71AE(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_006B7423(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_006B7473(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_006B75BC(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_006B7626(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_006B7690(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_006B76BD(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
////////////////////////////////////////
struct t_f0 *C_006A9DF0(struct t_aa0 *_p08) {
	struct t_f0 *local_1;

	local_1 = C_006A675E();//graphics.driver:alloc "struct t_f0 *"
	if(local_1) {
		local_1->f_00 = C_006801F8;
		local_1->f_04 = C_006801D5;
		local_1->f_08 = C_00679D12;
		local_1->f_0c = C_00679F6E;
		local_1->f_14 = C_00680367;
		local_1->f_18 = C_006806EF;
		local_1->f_1c = C_00680706;
		local_1->f_20 = C_00680765;
		local_1->f_10 = C_00681D13;
		local_1->f_40 = C_006807A8;
		local_1->f_44 = C_006807D7;
		local_1->f_48 = C_0068082D;
		local_1->f_4c = C_006808CD;
		local_1->f_50 = C_006808D2;
		local_1->f_54 = C_0068125D;
		local_1->f_58 = C_00681267;
		local_1->f_5c = C_00680AB3;
		local_1->f_60 = C_006812F0;
		//-- render state --
		local_1->f_64 = C_00680AC5;
		local_1->f_68 = C_00680B37;
		local_1->f_6c = C_00680AEA;
		local_1->f_70 = C_00680AFF;
		local_1->f_74 = C_00680B14;
		//-- --
		local_1->f_78 = C_0068131D;
		local_1->f_7c = C_00681C45;
		local_1->f_80 = C_00681075;
		local_1->f_84 = C_00681093;
		local_1->f_88 = C_00681125;
		local_1->f_8c = C_006811E3;
		//-- --
		local_1->f_90 = C_00681305;
		//-- sprites related --
		local_1->f_94 = C_006B6B08;
		local_1->f_98 = C_006B6B08;
		local_1->f_9c = C_006B6B42;
		local_1->f_a0 = C_006B6B7C;
		local_1->f_a4 = C_006B6BB6;
		local_1->f_a8 = C_006B6BF0;
		local_1->f_ac = C_006B6BF0;
		local_1->f_b0 = C_006B6C40;
		local_1->f_b4 = C_006B6D53;
		//-- --
		local_1->f_b8 = C_006B70F7;
		local_1->f_bc = C_006B70F7;
		local_1->f_c0 = C_006B71FE;
		local_1->f_c4 = C_006B72B5;
		local_1->f_c8 = C_006B736C;
		local_1->f_cc = C_006B71AE;
		local_1->f_d0 = C_006B71AE;
		local_1->f_d4 = C_006B7423;
		local_1->f_d8 = C_006B7473;
		//-- lines --
		local_1->f_dc = C_006B75BC;
		local_1->f_e0 = C_006B7626;
		local_1->f_e4 = C_006B7690;
		local_1->f_e8 = C_006B76BD;
		//-- --
		local_1->f_ec = C_00680AAE;
	}

	return local_1;
}
