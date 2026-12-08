/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//GRAPHIC_3? "OpenGL" ?

#include "../ff7.h"

////////////////////////////////////////
//sw.cpp
extern int C_006807A8(struct tPolygonInfo *);//GRAPHIC_1_40:PolyAllocMemory//GRAPHIC_3_40:PolyAllocMemory
extern int C_006807D7(int, struct tMatrixInfo *, struct tRenderState *, struct t_g_drv_GroupInfo *, struct tPolygonData *, struct tPolygonInfo *, struct t_aa0 *);//GRAPHIC_1_44:PolyLoad//GRAPHIC_3_44:PolyLoad
extern void C_006812F0(struct tPolygonInfo *, struct t_light_5ac *);//GRAPHIC_1_60:PolyApplyLight//GRAPHIC_3_60:PolyApplyLight
//gl.cpp
extern int C_006B3FBD(struct t_aa0 *);//GRAPHIC_3_00:Start
extern void C_006B3F9D(struct t_aa0 *);//GRAPHIC_3_04:Stop
extern int C_006B4051(int);//GRAPHIC_3_08:Lock
extern int C_006B4086(int);//GRAPHIC_3_0C:Unlock
extern void C_006B4174(struct t_aa0 *);//GRAPHIC_3_18:ClearAll
extern void C_006B418B(int, int, int, struct t_aa0 *);//GRAPHIC_3_14:Clear
extern void C_006B4090(int, int, int, int, struct t_aa0 *);//GRAPHIC_3_1C:Viewport
extern void C_006B4215(struct fBGRA *, struct t_aa0 *);//GRAPHIC_3_20:ClearColor
extern void C_006B424B(struct tTextureObj *);//GRAPHIC_3_4C:ReleaseTexture
extern struct tTextureObj *C_006B466F(struct tTextureObj *, struct tTexHeader *, struct tTextureInfo *);//GRAPHIC_3_50:CreateTexture
extern struct tBlendModeInfo *C_006B4996(int, struct t_aa0 *);//GRAPHIC_3_5C?blendmode
extern void C_006B4A0A(int, int, struct t_aa0 *);//GRAPHIC_3_64?
extern void C_006B4A2F(struct tRenderState *, struct t_aa0 *);//GRAPHIC_3_6C:SetRenderState[b]
extern void C_006B4A44(struct tRenderState *, struct t_aa0 *);//GRAPHIC_3_70:SetRenderState[c]
extern void C_006B4ABC(int, struct t_aa0 *);//GRAPHIC_3_74:SetBlendMode
extern void C_006B5122(struct t_dx_sfx_e0 *, struct t_aa0 *);//GRAPHIC_3_80?
extern void C_006B5140(int, struct t_aa0 *);//GRAPHIC_3_84?change_layer
extern int C_006B51D2(int, struct t_aa0 *);//GRAPHIC_3_88:BeginScene
extern void C_006B5297(struct t_aa0 *);//GRAPHIC_3_8C:EndScene
extern int C_006B52BB(int, int, int, struct tPalette *, struct tTextureObj *);//GRAPHIC_3_54:PaletteChanged
extern int C_006B5380(int, int, tBGRA *, int, struct tPalette *, struct tTextureObj *);//GRAPHIC_3_58:SetPaletteData
extern void C_006B5453(int, int);//GRAPHIC_3_90?callback for "sort"
extern void C_006B546B(int, LPD3DMATRIX, struct tMatrixInfo *, struct t_aa0 *);//GRAPHIC_3_48:SetMatrix
extern void C_006B57B8(struct tPolygonInfo *, struct t_aa0 *);//GRAPHIC_3_78?
extern void C_006B6090(struct tTransparentElement *, struct t_aa0 *);//GRAPHIC_3_7C:RenderTransparent
extern void C_006B6156(struct t_aa0 *);//GRAPHIC_3_10:Flip
extern void C_006B6170(struct t_aa0 *);//GRAPHIC_3_EC?
//C_006B6180.cpp
extern void C_006B6229(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_94:state(polygon type 0/8)//GRAPHIC_3_98:state(polygon type 2/0xa)
extern void C_006B6247(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_9C:state(polygon type 4/6/0xc/0xe/0x11)[ter]
extern void C_006B6265(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_A0:state(polygon type 4/6/0xc/0xe/0x11)
extern void C_006B6283(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_A4:state(polygon type 4/6/0xc/0xe/0x11)[bis]
extern void C_006B62A1(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_A8:render(polygon type 0/8)//GRAPHIC_3_AC:render(polygon type 2/0xa)
extern void C_006B62FA(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_B0:render(polygon type 4/6/0xc/0xe/0x11)[ter]
extern void C_006B63F7(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_B4:render(polygon type 4/6/0xc/0xe/0x11)
extern void C_006B65A4(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_B8:state(polygon type 1/9)//GRAPHIC_3_BC:state(polygon type 3/0xb)
extern void C_006B6678(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_C0:state(polygon type 5/7/0xd/0xf)[ter]
extern void C_006B66E6(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_C4:state(polygon type 5/7/0xd/0xf)
extern void C_006B6754(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_C8:state(polygon type 5/7/0xd/0xf)[bis]
extern void C_006B6612(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_CC:render(polygon type 1/9)//GRAPHIC_3_D0:render(polygon type 3/0xb)
extern void C_006B67C2(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_D4:render(polygon type 5/7/0xd/0xf)[ter]
extern void C_006B6828(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_D8:render(polygon type 5/7/0xd/0xf)
extern void C_006B698A(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_DC:state(polygon type 0x12)
extern void C_006B69A8(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_E0:state(polygon type 0x13)
extern void C_006B69C6(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_E4:render(polygon type 0x12)
extern void C_006B69E8(struct tPolygonInfo *, struct tIndexedVertices *, struct t_aa0 *);//GRAPHIC_3_E8:render(polygon type 0x13)
////////////////////////////////////////
struct t_f0 *C_006A9B60(struct t_aa0 *_p08) {
	struct t_f0 *local_1;

	local_1 = C_006A675E();//graphics.driver:alloc "struct t_f0 *"
	if(local_1) {
		local_1->f_00 = C_006B3FBD;
		local_1->f_04 = C_006B3F9D;
		local_1->f_08 = C_006B4051;
		local_1->f_0c = C_006B4086;
		local_1->f_14 = C_006B418B;
		local_1->f_18 = C_006B4174;
		local_1->f_1c = C_006B4090;
		local_1->f_20 = C_006B4215;
		local_1->f_10 = C_006B6156;
		local_1->f_40 = C_006807A8;
		local_1->f_44 = C_006807D7;
		local_1->f_48 = C_006B546B;
		local_1->f_4c = C_006B424B;
		local_1->f_50 = C_006B466F;
		local_1->f_54 = C_006B52BB;
		local_1->f_58 = C_006B5380;
		local_1->f_5c = C_006B4996;
		local_1->f_60 = C_006812F0;
		//-- render state --
		local_1->f_64 = C_006B4A0A;
		local_1->f_68 = C_006B4AF2;
		local_1->f_6c = C_006B4A2F;
		local_1->f_70 = C_006B4A44;
		local_1->f_74 = C_006B4ABC;
		//-- --
		local_1->f_78 = C_006B57B8;
		local_1->f_7c = C_006B6090;
		local_1->f_80 = C_006B5122;
		local_1->f_84 = C_006B5140;
		local_1->f_88 = C_006B51D2;
		local_1->f_8c = C_006B5297;
		//-- --
		local_1->f_90 = C_006B5453;
		//-- sprites related --
		local_1->f_94 = C_006B6229;
		local_1->f_98 = C_006B6229;
		local_1->f_9c = C_006B6247;
		local_1->f_a0 = C_006B6265;
		local_1->f_a4 = C_006B6283;
		local_1->f_a8 = C_006B62A1;
		local_1->f_ac = C_006B62A1;
		local_1->f_b0 = C_006B62FA;
		local_1->f_b4 = C_006B63F7;
		//-- --
		local_1->f_b8 = C_006B65A4;
		local_1->f_bc = C_006B65A4;
		local_1->f_c0 = C_006B6678;
		local_1->f_c4 = C_006B66E6;
		local_1->f_c8 = C_006B6754;
		local_1->f_cc = C_006B6612;
		local_1->f_d0 = C_006B6612;
		local_1->f_d4 = C_006B67C2;
		local_1->f_d8 = C_006B6828;
		//-- lines --
		local_1->f_dc = C_006B698A;
		local_1->f_e0 = C_006B69A8;
		local_1->f_e4 = C_006B69C6;
		local_1->f_e8 = C_006B69E8;
		//-- --
		local_1->f_ec = C_006B6170;
	}

	return local_1;
}
