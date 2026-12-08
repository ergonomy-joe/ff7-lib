/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#include "../ff7.h"

////////////////////////////////////////
void __0068CF70() {
}

//init/reset object struct t_ComplexBlendInfo *
void C_0068CF75(int bp08, struct t_ComplexBlendInfo *bp0c) {
	int *local_1;
	
	//-- some memset/ZeroMemory? --
	local_1 = (int *)(bp0c->f_00);
	local_1[0] = 0;//0~3
	local_1[1] = 0;//4~7
	//-- --
	bp0c->f_00[0] = bp08;
	bp0c->f_30 = 0;
	//-- some memset/ZeroMemory? --
	local_1 = (int *)(bp0c->f_34);
	local_1[0] = 0;//0~3
	local_1[1] = 0;//4~7
	local_1[2] = 0;//8~11
	local_1[3] = 0;//12~15
	//-- --
}

//[local]vertex buffer:set [u,v]
void C_0068CFD8(int dwBufferIndex/*bp08*/, struct tPolygonInfo *bp0c) {
	struct {
		int i;//local_5
		struct t_dx_rend_vertex_20 *pVertex;//local_4
		struct t_g_drv_FTexCoord *pTexCoord;//local_3
		struct t_g_drv_LockedVertexBuffer *pLockedVertexBuffer;//local_2
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.pLockedVertexBuffer = C_00670196(dwBufferIndex, bp0c, lolo.local_1)) {//dx_sfx:lock vertex buffer
		if(lolo.pLockedVertexBuffer->f_1c) {
			lolo.pTexCoord = lolo.pLockedVertexBuffer->f_1c;
			lolo.pVertex = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_08;
			for(lolo.i = 0; lolo.i < lolo.pLockedVertexBuffer->dwVertexCount; lolo.i ++) {
				lolo.pVertex->tu = lolo.pTexCoord->fU;
				lolo.pVertex->tv = lolo.pTexCoord->fV;
				lolo.pVertex ++;
				lolo.pTexCoord ++;
			}//end for
		}
		C_00670144(dwBufferIndex, bp0c, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

//[local]vertex buffer:apply to [u,v]
void C_0068D07E(float bp08, float bp0c, int dwBufferIndex/*bp10*/, struct tPolygonInfo *bp14) {
	struct {
		int i;//local_5
		struct t_dx_rend_vertex_20 *pVertex;//local_4
		struct t_g_drv_FTexCoord *pTexCoord;//local_3
		struct t_g_drv_LockedVertexBuffer *pLockedVertexBuffer;//local_2
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.pLockedVertexBuffer = C_00670196(dwBufferIndex, bp14, lolo.local_1)) {//dx_sfx:lock vertex buffer
		if(lolo.pLockedVertexBuffer->f_1c) {//else 0068D167
			lolo.pTexCoord = lolo.pLockedVertexBuffer->f_1c;
			lolo.pVertex = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_08;
			for(lolo.i = 0; lolo.i < lolo.pLockedVertexBuffer->dwVertexCount; lolo.i ++) {
				//-- --
				lolo.pVertex->tu = lolo.pTexCoord->fU + bp08;
				if(lolo.pVertex->tu >= 1.0f)
					lolo.pVertex->tu -= 1.0f;
				//-- --
				lolo.pVertex->tv = lolo.pTexCoord->fV + bp0c;
				if(lolo.pVertex->tv >= 1.0f)
					lolo.pVertex->tv -= 1.0f;
				//-- --
				lolo.pVertex ++;
				lolo.pTexCoord ++;
			}//end for
		}
		C_00670144(dwBufferIndex, bp14, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

//[local]vertex buffer:set [v]
void C_0068D17F(int dwBufferIndex/*bp08*/, struct tPolygonInfo *bp0c) {
	struct {
		int i;//local_5
		struct t_dx_rend_vertex_20 *pVertex;//local_4
		struct t_g_drv_FTexCoord *pTexCoord;//local_3
		struct t_g_drv_LockedVertexBuffer *pLockedVertexBuffer;//local_2
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.pLockedVertexBuffer = C_00670196(dwBufferIndex, bp0c, lolo.local_1)) {//dx_sfx:lock vertex buffer
		if(lolo.pLockedVertexBuffer->f_1c) {
			lolo.pTexCoord = lolo.pLockedVertexBuffer->f_1c;
			lolo.pVertex = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_08;
			for(lolo.i = 0; lolo.i < lolo.pLockedVertexBuffer->dwVertexCount; lolo.i ++) {
				lolo.pVertex->tv = lolo.pTexCoord->fV;
				lolo.pVertex ++;
				lolo.pTexCoord ++;
			}//end for
		}
		C_00670144(dwBufferIndex, bp0c, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

//[local]vertex buffer:something with [v]
void C_0068D21A(float bp08, int dwBufferIndex/*bp0c*/, struct tPolygonInfo *bp10) {
	struct {
		int i;//local_5
		struct t_dx_rend_vertex_20 *pVertex;//local_4
		struct t_g_drv_FTexCoord *pTexCoord;//local_3
		struct t_g_drv_LockedVertexBuffer *pLockedVertexBuffer;//local_2
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.pLockedVertexBuffer = C_00670196(dwBufferIndex, bp10, lolo.local_1)) {//dx_sfx:lock vertex buffer
		if(lolo.pLockedVertexBuffer->f_1c) {
			lolo.pTexCoord = lolo.pLockedVertexBuffer->f_1c;
			lolo.pVertex = (struct t_dx_rend_vertex_20 *)lolo.pLockedVertexBuffer->f_08;
			for(lolo.i = 0; lolo.i < lolo.pLockedVertexBuffer->dwVertexCount; lolo.i ++) {
				lolo.pVertex->tv = bp08 - lolo.pTexCoord->fV;
				lolo.pVertex ++;
				lolo.pTexCoord ++;
			}//end for
		}
		C_00670144(dwBufferIndex, bp10, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

//vertex buffer:complex blend?
void C_0068D2B8(int dwBufferIndex/*bp08*/, struct tPolygonInfo *bp0c, struct t_ComplexBlendInfo *bp10) {
	struct {
		struct fBGRA bp_24;
		struct fBGRA bp_14;
		float fAlpha;//bp_04
	}lolo;

	//-- --
	switch(bp10->f_00[0]) {
		case 0x00:
		break;
		case 0x01:
			C_0068E071(bp10->f_08.c.a, dwBufferIndex, bp0c);//vertex buffer:set alpha
		break;
		case 0x05:
			C_0068DFF4(bp10->f_08.bgra, dwBufferIndex, bp0c);//vertex buffer:set bgra
		break;
		case 0x08:
			C_0068E0FD(bp10->f_08.c.a, dwBufferIndex, bp0c);//vertex buffer:"apply" alpha?
		break;
		case 0x09:
			lolo.fAlpha = bp10->f_08.c.a * (1.0f / 255.0f);
			lolo.bp_14.b = bp10->f_08.c.b;
			lolo.bp_14.g = bp10->f_08.c.g;
			lolo.bp_14.r = bp10->f_08.c.r;
			lolo.bp_14.a = 255.0f;
			C_0068F19E(lolo.fAlpha, 1.0f - lolo.fAlpha, &lolo.bp_14, dwBufferIndex, bp0c);//vertex buffer:blend colors?
		break;
		case 0x0a:
			lolo.fAlpha = bp10->f_08.c.a * (1.0f / 255.0f);
			C_0068F0F8(lolo.fAlpha, dwBufferIndex, bp0c);//vertex buffer:scale colors?
		break;
		case 0x0b:
			lolo.fAlpha = bp10->f_08.c.a * (1.0f / 255.0f);
			lolo.bp_14.b = bp10->f_08.c.b;
			lolo.bp_14.g = bp10->f_08.c.g;
			lolo.bp_14.r = bp10->f_08.c.r;
			lolo.bp_14.a = 255.0f;
			if(dwBufferIndex < 0x10)
				C_0068F413(lolo.fAlpha, 1.0f - lolo.fAlpha, &lolo.bp_14, bp10->f_34[dwBufferIndex], dwBufferIndex, bp0c);//vertex buffer:...
		break;
		case 0x0c:
			lolo.fAlpha = bp10->f_08.c.a * (1.0f / 255.0f);
			if(dwBufferIndex < 0x10)
				C_0068F2D6(lolo.fAlpha, bp10->f_34[dwBufferIndex], dwBufferIndex, bp0c);//vertex buffer:...
		break;
		case 0x0d:
			if(dwBufferIndex < 0x10) {
				C_0069BF90(bp10->f_08, &lolo.bp_24);//light:tBGRA to fBGRA?
				C_0068F557(&lolo.bp_24, bp10->f_34[dwBufferIndex], dwBufferIndex, bp0c);//vertex buffer:...
			}
		break;
		case 0x0f:
			C_0068E39D(dwBufferIndex, bp0c);//vertex buffer:apply restore color
		break;
		case 0x10:
			C_0068E1EF((void (*)(tBGRA *, struct t_ComplexBlendInfo *))bp10->f_10, bp10, dwBufferIndex, bp0c);//vertex buffer:apply callback(1)
		break;
		case 0x11:
			C_0068E274((void (*)(struct t_dx_rend_vertex_20 *, tBGRA *))bp10->f_10, dwBufferIndex, bp0c);//vertex buffer:apply callback(2)
		break;
		case 0x12:
			C_0068E2F9((void (*)(tBGRA *, struct t_dx_rend_vertex_20 *, tBGRA *))bp10->f_10, dwBufferIndex, bp0c);//vertex buffer:apply callback(3)
		break;
	}//end switch
	//-- --
	switch(bp10->f_00[5]) {
		case 0: break;
		case 1: C_00660CF6(bp10->f_30, C_00676578()); break;//G_DRV_70:SetRenderState[c]
	}//end switch
	//-- --
	switch(bp10->f_00[2]) {
		case 0: break;
		case 1: C_0068CFD8(dwBufferIndex, bp0c); break;//[local]vertex buffer:set [u,v]
		case 2: C_0068D07E(bp10->f_24, bp10->f_28, dwBufferIndex, bp0c); break;//[local]vertex buffer:apply to [u,v]
	}//end switch
	//-- for texture animation? --
	switch(bp10->f_00[3]) {
		case 0: break;
		case 1: C_0068D17F(dwBufferIndex, bp0c); break;//[local]vertex buffer:set [v]
		case 2: C_0068D21A(bp10->f_28, dwBufferIndex, bp0c); break;//[local]vertex buffer:something with [v]
	}//end switch
	//-- --
	switch(bp10->f_00[4]) {
		case 0: break;
		case 1: C_0068B239(bp10->f_2c, bp10->f_30); break;//dx_rendi:change palette?
	}//end switch
	//-- --
}

//polygon/vertex buffer:complex blend?
void C_0068D68F(struct t_ComplexBlendInfo *bp08, struct tPolygonInfo *bp0c) {
	int i;

	if(bp0c) {
		bp0c->f_94 = 1;
		bp0c->f_9c = bp08;
		for(i = 0; i < bp0c->dwGroupCount; i ++)
			C_0068D2B8(i, bp0c, bp08);//vertex buffer:complex blend?
	}
}
