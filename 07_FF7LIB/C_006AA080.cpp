/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//GRAPHIC_0? "hardware renderer"?

#include "../ff7.h"

////////////////////////////////////////
//dx_3d2d.cpp
extern void C_0066542A(int,int);
//dx_spr.cpp
extern void C_0066D060(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_0066D08A(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_0066D0B4(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_0066D100(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_0066D12A(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_0066D1B3(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_0066D23C(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_0066D2EB(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_0066D374(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_0066D39E(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_0066D4A5(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_0066D67E(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_0066D724(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
extern void C_0066D7CA(struct tPolygonInfo *,struct tIndexedVertices *,struct t_aa0 *);
//directx.cpp
extern void C_00677067(struct t_aa0 *);
extern int C_00677DAF(struct t_aa0 *);
extern void C_00677DB9(struct t_aa0 *);
extern int C_00679D12(int);
extern int C_00679F6E(int);
//dx_mat.cpp
extern void C_0067C863(int, LPD3DMATRIX, struct tMatrixInfo *, struct t_aa0 *);
//dx_graph.cpp
extern void C_0068799B(struct tTextureObj *);
extern struct tTextureObj *C_00687B7A(struct tTextureObj *, struct tTexHeader *, struct tTextureInfo *);
//C_0068D6F0.cpp
extern void C_0068E92D(struct tPolygonInfo *, struct t_light_5ac *);
//dx_rendi.cpp
extern void C_0068AD1C(int,int,struct t_aa0 *);
extern void C_0068B187(struct tRenderState *,struct t_aa0 *);
extern void C_0068B1A8(struct tRenderState *,struct t_aa0 *);
extern void C_0068B5A4(int,struct t_aa0 *);
extern void C_0068C933(struct tPolygonInfo *,struct t_aa0 *);
extern void C_0068CE0D(struct tTransparentElement *,struct t_aa0 *);//[option 1]GRAPHIC_0_7C:RenderTransparent
extern void C_0068CC9C(struct tTransparentElement *,struct t_aa0 *);//[option 0]GRAPHIC_0_7C:RenderTransparent
extern void C_0068C9B1(struct t_dx_sfx_e0 *,struct t_aa0 *);
extern void C_0068CA35(int,struct t_aa0 *);
extern int C_0068CAE1(int,struct t_aa0 *);
extern void C_0068CBE6(struct t_aa0 *);
//dx_rend.cpp
extern int C_0069FEFF(struct tPolygonInfo *);
extern int C_0069FF72(int, struct tMatrixInfo *, struct tRenderState *, struct t_g_drv_GroupInfo *, struct tPolygonData *, struct tPolygonInfo *, struct t_aa0 *);
extern void C_006A219D(struct t_aa0 *);
//dx_rend5.cpp
extern int C_006A3C82(struct tPolygonInfo *);
extern int C_006A3CCB(int, struct tMatrixInfo *, struct tRenderState *, struct t_g_drv_GroupInfo *, struct tPolygonData *, struct tPolygonInfo *, struct t_aa0 *);
extern void C_006A3D30(struct tRenderState *,struct t_aa0 *);
//dx_pal.cpp
extern int C_006A652A(int,int,int,struct tPalette *,struct tTextureObj *);
extern int C_006A66F5(int,int,tBGRA *,int,struct tPalette *,struct tTextureObj *);
//dx_view.cpp
extern void C_006A96F2(int,int,int,struct t_aa0 *);
extern void C_006A98BF(struct t_aa0 *);
extern void C_006A98D6(int,int,int,int,struct t_aa0 *);
extern void C_006A9A17(struct fBGRA *,struct t_aa0 *);
//C_006B76F0.cpp
extern struct tBlendModeInfo *C_006B779F(int,struct t_aa0 *);
////////////////////////////////////////
struct t_f0 *C_006AA080(struct t_aa0 *bp08) {
	struct t_f0 *local_1;

	local_1 = C_006A675E();//graphics.driver:alloc "struct t_f0 *"
	if(local_1) {
		local_1->f_00 = C_00677DAF;
		local_1->f_04 = C_00677DB9;
		local_1->f_08 = C_00679D12;
		local_1->f_0c = C_00679F6E;
		local_1->f_14 = C_006A96F2;
		local_1->f_18 = C_006A98BF;
		local_1->f_1c = C_006A98D6;
		local_1->f_20 = C_006A9A17;
		local_1->f_10 = C_00677067;
		if(bp08->dwUseD3D2) {
			local_1->f_40 = C_006A3C82;
			local_1->f_44 = C_006A3CCB;
		} else {
			local_1->f_40 = C_0069FEFF;
			local_1->f_44 = C_0069FF72;
		}
		local_1->f_48 = C_0067C863;
		local_1->f_4c = C_0068799B;
		local_1->f_50 = C_00687B7A;
		local_1->f_54 = C_006A652A;
		local_1->f_58 = C_006A66F5;
		local_1->f_5c = C_006B779F;
		local_1->f_60 = C_0068E92D;
		//-- render state --
		local_1->f_64 = C_0068AD1C;
		local_1->f_68 = C_006A3D30;
		local_1->f_6c = C_0068B187;
		local_1->f_70 = C_0068B1A8;
		local_1->f_74 = C_0068B5A4;
		//-- --
		local_1->f_78 = C_0068C933;
		if(bp08->dwUseD3D2) {
			local_1->f_7c = C_0068CE0D;
		} else {
			local_1->f_7c = C_0068CC9C;
		}
		local_1->f_80 = C_0068C9B1;
		local_1->f_84 = C_0068CA35;
		local_1->f_88 = C_0068CAE1;
		local_1->f_8c = C_0068CBE6;
		//-- --
		local_1->f_90 = C_0066542A;
		//-- sprites related --
		local_1->f_94 = C_0066D060;
		local_1->f_98 = C_0066D060;
		local_1->f_9c = C_0066D08A;
		local_1->f_a0 = C_0066D0B4;
		local_1->f_a4 = C_0066D100;
		local_1->f_a8 = C_0066D39E;
		local_1->f_ac = C_0066D39E;
		local_1->f_b0 = C_0066D39E;
		local_1->f_b4 = C_0066D4A5;
		//-- --
		local_1->f_b8 = C_0066D12A;
		local_1->f_bc = C_0066D12A;
		local_1->f_c0 = C_0066D1B3;
		local_1->f_c4 = C_0066D23C;
		local_1->f_c8 = C_0066D2EB;
		local_1->f_cc = C_0066D724;
		local_1->f_d0 = C_0066D724;
		local_1->f_d4 = C_0066D724;
		local_1->f_d8 = C_0066D7CA;
		//-- lines --
		local_1->f_dc = C_0066D374;
		local_1->f_e0 = C_0066D374;
		local_1->f_e4 = C_0066D67E;
		local_1->f_e8 = C_0066D67E;
		//-- --
		local_1->f_ec = C_006A219D;
	}

	return local_1;
}
