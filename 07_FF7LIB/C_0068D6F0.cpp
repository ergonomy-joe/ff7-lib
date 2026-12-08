/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//light related?

#include "../ff7.h"
////////////////////////////////////////
#define A_MACRO_R(d, s, col)        \
			__asm MOV EAX,col       \
			__asm FLD s             \
			__asm FMUL [EAX]fBGRA.r \
			__asm FISTP d

#define A_MACRO_G(d, s, col)        \
			__asm MOV EAX,col       \
			__asm FLD s             \
			__asm FMUL [EAX]fBGRA.g \
			__asm FISTP d

#define A_MACRO_B(d, s, col)        \
			__asm MOV EAX,col       \
			__asm FLD s             \
			__asm FMUL [EAX]fBGRA.b \
			__asm FISTP d
////////////////////////////////////////
//[local]<empty operation>
void C_0068D6F0(int dwBufferIndex/*bp08*/, struct tPolygonInfo *bp0c) {
	struct {
		int i;//local_5
		struct t_dx_rend_vertex_20 *local_4;
		struct t_light_18_bis *local_3;
		struct t_g_drv_LockedVertexBuffer *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.local_2 = C_00670196(dwBufferIndex, bp0c, lolo.local_1)) {//dx_sfx:lock vertex buffer
		lolo.local_3 = lolo.local_2->f_18;
		if(lolo.local_3) {
			lolo.local_4 = (struct t_dx_rend_vertex_20 *)lolo.local_2->f_08;
			for(lolo.i = 0; lolo.i < lolo.local_2->dwVertexCount; lolo.i ++) {
				//...
				//...
				lolo.local_3 ++;
				lolo.local_4 ++;
			}//end for
		}
		C_00670144(dwBufferIndex, bp0c, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

//polygon/vertex buffer:<empty operation>
void __0068D77C(struct tPolygonInfo *bp08) {
	int i;

	if(bp08) {
		for(i = 0; i < bp08->dwGroupCount; i ++)
			C_0068D6F0(i, bp08);//<empty operation>
	}
}

//[local]color1 + color2?
void C_0068D7B9(struct fBGRA *bp08, struct fBGRA *bp0c, tBGRA *bp10) {
	int dwTemp;//local_1

	//-- red --
	{
		float fRed = bp0c->r + bp08->r;
		if(fRed < 0.0f)
			fRed = 0.0f;
		if(fRed > 1.0f)
			fRed = 1.0f;
		fRed *= 255.0f;
		fFloat2Int(dwTemp, fRed);
		bp10->c.r = dwTemp;
	}
	//-- green --
	{
		float fGreen = bp0c->g + bp08->g;
		if(fGreen < 0.0f)
			fGreen = 0.0f;
		if(fGreen > 1.0f)
			fGreen = 1.0f;
		fGreen *= 255.0f;
		fFloat2Int(dwTemp, fGreen);
		bp10->c.g = dwTemp;
	}
	//-- blue --
	{
		float fBlue = bp0c->b + bp08->b;
		if(fBlue < 0.0f)
			fBlue = 0.0f;
		if(fBlue > 1.0f)
			fBlue = 1.0f;
		fBlue *= 255.0f;
		fFloat2Int(dwTemp, fBlue);
		bp10->c.b = dwTemp;
	}
}

//[local]color_1 * color_2[1]
void C_0068D8CE(struct fBGRA *bp08, struct fBGRA *bp0c, tBGRA *bp10) {
	int dwTemp;//local_1

	//-- red --
	{
		float fRed = bp0c->r * bp08->r * 255.0f;
		fFloat2Int(dwTemp, fRed);
		bp10->c.r = dwTemp;
	}
	//-- green --
	{
		float fGreen = bp0c->g * bp08->g * 255.0f;
		fFloat2Int(dwTemp, fGreen);
		bp10->c.g = dwTemp;
	}
	//-- blue --
	{
		float fBlue = bp0c->b * bp08->b * 255.0f;
		fFloat2Int(dwTemp, fBlue);
		bp10->c.b = dwTemp;
	}
}

//color_1 * color_2[2]
void C_0068D947(struct fBGRA *bp08, struct fBGRA *bp0c, tBGRA *bp10) {
	int dwTemp;//local_1

	//-- red --
	{
		float fRed = bp0c->r * bp08->r * (1.0f/255.0f);
		fFloat2Int(dwTemp, fRed);
		bp10->c.r = dwTemp;
	}
	//-- green --
	{
		float fGreen = bp0c->g * bp08->g * (1.0f/255.0f);
		fFloat2Int(dwTemp, fGreen);
		bp10->c.g = dwTemp;
	}
	//-- blue --
	{
		float fBlue = bp0c->b * bp08->b * (1.0f/255.0f);
		fFloat2Int(dwTemp, fBlue);
		bp10->c.b = dwTemp;
	}
}

//compute light at vertex(unused)?
void __0068D9C0(LPD3DMATRIX bp08, LPD3DVECTOR pNormal/*bp0c*/, struct fBGRA *bp10, tBGRA *bp14, tBGRA *bp18) {
	struct {
		float fBlue;//local_7
		float fGreen;//local_6
		float fRed;//local_5
		int dwTemp;//local_4
		D3DVECTOR sIntensity;//local_3
	}lolo;

	fast_multRotTransByVector(bp08, pNormal, &lolo.sIntensity);
	//-- red --
	if(lolo.sIntensity.x < 0.0f) {
		//
		//
		bp18->c.r = 0;
	} else if(lolo.sIntensity.x >= 1.0f) {
		bp18->c.r = bp14->c.r;
	} else {
		//
		lolo.fRed = bp10->r * lolo.sIntensity.x;
			fFloat2Int(lolo.dwTemp, lolo.fRed);
			bp18->c.r = lolo.dwTemp;
		//
	}
	//-- green --
	if(lolo.sIntensity.y < 0.0f) {
		//
		//
		bp18->c.g = 0;
	} else if(lolo.sIntensity.y >= 1.0f) {
		bp18->c.g = bp14->c.g;
	} else {
		//
		lolo.fGreen = bp10->g * lolo.sIntensity.y;
			fFloat2Int(lolo.dwTemp, lolo.fGreen);
			bp18->c.g = lolo.dwTemp;
		//
	}
	//-- blue --
	if(lolo.sIntensity.z < 0.0f) {
		//
		//
		bp18->c.b = 0;
	} else if(lolo.sIntensity.z >= 1.0f) {
		bp18->c.b = bp14->c.b;
	} else {
		//
		lolo.fBlue = bp10->b * lolo.sIntensity.z;
			fFloat2Int(lolo.dwTemp, lolo.fBlue);
			bp18->c.b = lolo.dwTemp;
		//
	}
	//-- alpha --
	bp18->c.a = bp14->c.a;
}

//compute light at vertex(no flag)
void C_0068DAE1(LPD3DMATRIX bp08, LPD3DVECTOR pNormal/*bp0c*/, struct fBGRA *bp10, tBGRA *bp14, tBGRA *bp18) {
	struct {
		float fBlue;//local_7
		float fGreen;//local_6
		float fRed;//local_5
		int dwTemp;//
		D3DVECTOR sIntensity;//local_3
	}lolo;

	fast_multRotTransByVector(bp08, pNormal, &lolo.sIntensity);
	//-- red --
	if(lolo.sIntensity.x < 0.0f) {
		//
		//
		bp18->c.r = 0;
	} else {
		lolo.fRed = bp10->r * lolo.sIntensity.x;
		if(lolo.fRed >= 255.0f) {
			bp18->c.r = 255;
		} else {
			fFloat2Int(lolo.dwTemp, lolo.fRed);
			bp18->c.r = lolo.dwTemp;
		}
	}
	//-- green --
	if(lolo.sIntensity.y < 0.0f) {
		//
		//
		bp18->c.g = 0;
	} else {
		lolo.fGreen = bp10->g * lolo.sIntensity.y;
		if(lolo.fGreen >= 255.0f) {
			bp18->c.g = 255;
		} else {
			fFloat2Int(lolo.dwTemp, lolo.fGreen);
			bp18->c.g = lolo.dwTemp;
		}
	}
	//-- blue --
	if(lolo.sIntensity.z < 0.0f) {
		//
		//
		bp18->c.b = 0;
	} else {
		lolo.fBlue = bp10->b * lolo.sIntensity.z;
		if(lolo.fBlue >= 255.0f) {
			bp18->c.b = 255;
		} else {
			fFloat2Int(lolo.dwTemp, lolo.fBlue);
			bp18->c.b = lolo.dwTemp;
		}
	}
	//-- alpha --
	bp18->c.a = bp14->c.a;
}

//compute light at vertex(flag_4)
void C_0068DBF4(tBGRA saturation/*bp08*/, struct fBGRA *bp0c, LPD3DMATRIX bp10, LPD3DVECTOR pNormal/*bp14*/, struct fBGRA *bp18, tBGRA *bp1c, tBGRA *bp20) {
	struct {
		float fBlue;//local_7
		float fGreen;//local_6
		float fRed;//local_5
		int dwTemp;//local_4
		D3DVECTOR sIntensity;//local_3
	}lolo;

	fast_multRotTransByVector(bp10, pNormal, &lolo.sIntensity);
	//-- red --
	if(lolo.sIntensity.x < 0.0f) {
		//
		//
		bp20->c.r = 0;
	} else {
		lolo.fRed = bp18->r * lolo.sIntensity.x;
		if(lolo.fRed >= 255.0f) {
			bp20->c.r = saturation.c.r;
		} else {
			A_MACRO_R(lolo.dwTemp, lolo.fRed, bp0c);
			bp20->c.r = lolo.dwTemp;
		}
	}
	//-- green --
	if(lolo.sIntensity.y < 0.0f) {
		//
		//
		bp20->c.g = 0;
	} else {
		lolo.fGreen = bp18->g * lolo.sIntensity.y;
		if(lolo.fGreen >= 255.0f) {
			bp20->c.g = saturation.c.g;
		} else {
			A_MACRO_G(lolo.dwTemp, lolo.fGreen, bp0c);
			bp20->c.g = lolo.dwTemp;
		}
	}
	//-- blue --
	if(lolo.sIntensity.z < 0.0f) {
		//
		//
		bp20->c.b = 0;
	} else {
		lolo.fBlue = bp18->b * lolo.sIntensity.z;
		if(lolo.fBlue >= 255.0f) {
			bp20->c.b = saturation.c.b;
		} else {
			A_MACRO_B(lolo.dwTemp, lolo.fBlue, bp0c);
			bp20->c.b = lolo.dwTemp;
		}
	}
	//-- alpha --
	bp20->c.a = bp1c->c.a;
}

//compute light at vertex(flag_8)
void C_0068DD1E(LPD3DMATRIX bp08, LPD3DVECTOR pNormal/*bp0c*/, struct fBGRA *bp10, tBGRA *bp14, tBGRA *bp18) {
	struct {
		float fBlue;//local_7
		float fGreen;//local_6
		float fRed;//local_5
		int dwTemp;//local_4
		D3DVECTOR sIntensity;//local_3
	}lolo;

	fast_multRotTransByVector(bp08, pNormal, &lolo.sIntensity);
	//-- red --
	if(lolo.sIntensity.x < bp08->_14) {
		lolo.fRed = bp10->r * bp08->_14;
		fFloat2Int(lolo.dwTemp, lolo.fRed);
		bp18->c.r = lolo.dwTemp;
	} else {
		lolo.fRed = bp10->r * lolo.sIntensity.x;
		if(lolo.fRed >= 255.0f) {
			bp18->c.r = 255;
		} else {
			fFloat2Int(lolo.dwTemp, lolo.fRed);
			bp18->c.r = lolo.dwTemp;
		}
	}
	//-- green --
	if(lolo.sIntensity.y < bp08->_24) {
		lolo.fGreen = bp10->g * bp08->_24;
		fFloat2Int(lolo.dwTemp, lolo.fGreen);
		bp18->c.g = lolo.dwTemp;
	} else {
		lolo.fGreen = bp10->g * lolo.sIntensity.y;
		if(lolo.fGreen >= 255.0f) {
			bp18->c.g = 255;
		} else {
			fFloat2Int(lolo.dwTemp, lolo.fGreen);
			bp18->c.g = lolo.dwTemp;
		}
	}
	//-- blue --
	if(lolo.sIntensity.z < bp08->_34) {
		lolo.fBlue = bp10->b * bp08->_34;
		fFloat2Int(lolo.dwTemp, lolo.fBlue);
		bp18->c.b = lolo.dwTemp;
	} else {
		lolo.fBlue = bp10->b * lolo.sIntensity.z;
		if(lolo.fBlue >= 255.0f) {
			bp18->c.b = 255;
		} else {
			fFloat2Int(lolo.dwTemp, lolo.fBlue);
			bp18->c.b = lolo.dwTemp;
		}
	}
	//-- alpha --
	bp18->c.a = bp14->c.a;
}

//compute light at vertex(flag_8|flag_4)
void C_0068DE75(tBGRA saturation/*bp08*/, struct fBGRA *bp0c, LPD3DMATRIX bp10, LPD3DVECTOR pNormal/*bp14*/, struct fBGRA *bp18, tBGRA *bp1c, tBGRA *bp20) {
	struct {
		float fBlue;//local_7
		float fGreen;//local_6
		float fRed;//local_5
		int dwTemp;//local_4
		D3DVECTOR sIntensity;//local_3
	}lolo;

	fast_multRotTransByVector(bp10, pNormal, &lolo.sIntensity);
	//-- red --
	if(lolo.sIntensity.x < bp10->_14) {
		lolo.fRed = bp18->r * bp10->_14;
		A_MACRO_R(lolo.dwTemp, lolo.fRed, bp0c);
		bp20->c.r = lolo.dwTemp;
	} else {
		lolo.fRed = bp18->r * lolo.sIntensity.x;
		if(lolo.fRed >= 255.0f) {
			bp20->c.r = saturation.c.r;
		} else {
			A_MACRO_R(lolo.dwTemp, lolo.fRed, bp0c);
			bp20->c.r = lolo.dwTemp;
		}
	}
	//-- green --
	if(lolo.sIntensity.y < bp10->_24) {
		lolo.fGreen = bp18->g * bp10->_24;
		A_MACRO_G(lolo.dwTemp, lolo.fGreen, bp0c);
		bp20->c.g = lolo.dwTemp;
	} else {
		lolo.fGreen = bp18->g * lolo.sIntensity.y;
		if(lolo.fGreen >= 255.0f) {
			bp20->c.g = saturation.c.g;
		} else {
			A_MACRO_G(lolo.dwTemp, lolo.fGreen, bp0c);
			bp20->c.g = lolo.dwTemp;
		}
	}
	//-- blue --
	if(lolo.sIntensity.z < bp10->_34) {
		lolo.fBlue = bp18->b * bp10->_34;
		A_MACRO_B(lolo.dwTemp, lolo.fBlue, bp0c);
		bp20->c.b = lolo.dwTemp;
	} else {
		lolo.fBlue = bp18->b * lolo.sIntensity.z;
		if(lolo.fBlue >= 255.0f) {
			bp20->c.b = saturation.c.b;
		} else {
			A_MACRO_B(lolo.dwTemp, lolo.fBlue, bp0c);
			bp20->c.b = lolo.dwTemp;
		}
	}
	//-- alpha --
	bp20->c.a = bp1c->c.a;
}

//vertex buffer:set bgra
void C_0068DFF4(unsigned dwBGRA/*bp08*/, int dwBufferIndex/*bp0c*/, struct tPolygonInfo *bp10) {
	struct {
		int i;//local_4
		struct t_dx_rend_vertex_20 *local_3;
		struct t_g_drv_LockedVertexBuffer *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.local_2 = C_00670196(dwBufferIndex, bp10, lolo.local_1)) {//dx_sfx:lock vertex buffer
		lolo.local_3 = (struct t_dx_rend_vertex_20 *)lolo.local_2->f_08;
		for(lolo.i = 0; lolo.i < lolo.local_2->dwVertexCount; lolo.i ++) {
			lolo.local_3->color.bgra = dwBGRA;
			lolo.local_3 ++;
		}//end for
		C_00670144(dwBufferIndex, bp10, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

//vertex buffer:set alpha
void C_0068E071(unsigned char bp08, int dwBufferIndex/*bp0c*/, struct tPolygonInfo *bp10) {
	struct {
		int i;//local_5
		struct t_dx_rend_vertex_20 *local_4;
		tBGRA local_3;
		struct t_g_drv_LockedVertexBuffer *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.local_2 = C_00670196(dwBufferIndex, bp10, lolo.local_1)) {//dx_sfx:lock vertex buffer
		lolo.local_4 = (struct t_dx_rend_vertex_20 *)lolo.local_2->f_08;
		for(lolo.i = 0; lolo.i < lolo.local_2->dwVertexCount; lolo.i ++) {
			lolo.local_3 = lolo.local_4->color;
			lolo.local_3.c.a = bp08;
			lolo.local_4->color = lolo.local_3;
			lolo.local_4 ++;
		}//end for
		C_00670144(dwBufferIndex, bp10, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

//vertex buffer:"apply" alpha?
void C_0068E0FD(unsigned bp08, int dwBufferIndex/*bp0c*/, struct tPolygonInfo *bp10) {
	struct {
		int i;//local_6
		struct t_dx_rend_vertex_20 *local_5;
		tBGRA local_4;
		struct t_light_18_bis *local_3;
		struct t_g_drv_LockedVertexBuffer *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.local_2 = C_00670196(dwBufferIndex, bp10, lolo.local_1)) {//dx_sfx:lock vertex buffer
		lolo.local_3 = lolo.local_2->f_18;
		if(lolo.local_3) {
			lolo.local_5 = (struct t_dx_rend_vertex_20 *)lolo.local_2->f_08;
			for(lolo.i = 0; lolo.i < lolo.local_2->dwVertexCount; lolo.i ++) {
				lolo.local_4 = lolo.local_3->f_14;
				lolo.local_4.c.a = 0xff;
				lolo.local_4.c.r = (int)(lolo.local_4.c.r * bp08) / 0xff;
				lolo.local_4.c.g = (int)(lolo.local_4.c.g * bp08) / 0xff;
				lolo.local_4.c.b = (int)(lolo.local_4.c.b * bp08) / 0xff;
				lolo.local_5->color = lolo.local_4;
				lolo.local_3 ++;
				lolo.local_5 ++;
			}//end for
		}
		C_00670144(dwBufferIndex, bp10, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

//vertex buffer:apply callback(1)
void C_0068E1EF(void (*bp08)(tBGRA *, struct t_ComplexBlendInfo *), struct t_ComplexBlendInfo *bp0c, int dwBufferIndex/*bp10*/, struct tPolygonInfo *bp14) {
	struct {
		int i;//local_4
		struct t_dx_rend_vertex_20 *local_3;
		struct t_g_drv_LockedVertexBuffer *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.local_2 = C_00670196(dwBufferIndex, bp14, lolo.local_1)) {//dx_sfx:lock vertex buffer
		lolo.local_3 = (struct t_dx_rend_vertex_20 *)lolo.local_2->f_08;
		for(lolo.i = 0; lolo.i < lolo.local_2->dwVertexCount; lolo.i ++) {
			bp08(&(lolo.local_3->color), bp0c);
			lolo.local_3 ++;
		}//end for
		C_00670144(dwBufferIndex, bp14, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

//vertex buffer:apply callback(2)
void C_0068E274(void (*bp08)(struct t_dx_rend_vertex_20 *, tBGRA *), int dwBufferIndex/*bp0c*/, struct tPolygonInfo *bp10) {
	struct {
		int i;//local_4
		struct t_dx_rend_vertex_20 *local_3;
		struct t_g_drv_LockedVertexBuffer *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.local_2 = C_00670196(dwBufferIndex, bp10, lolo.local_1)) {//dx_sfx:lock vertex buffer
		lolo.local_3 = (struct t_dx_rend_vertex_20 *)lolo.local_2->f_08;
		for(lolo.i = 0; lolo.i < lolo.local_2->dwVertexCount; lolo.i ++) {
			bp08(lolo.local_3, &(lolo.local_3->color));
			lolo.local_3 ++;
		}//end for
		C_00670144(dwBufferIndex, bp10, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

//vertex buffer:apply callback(3)
void C_0068E2F9(void (*bp08)(tBGRA *, struct t_dx_rend_vertex_20 *, tBGRA *), int dwBufferIndex/*bp0c*/, struct tPolygonInfo *bp10) {
	struct {
		int i;//local_5
		struct t_dx_rend_vertex_20 *local_4;
		struct t_light_18_bis *local_3;
		struct t_g_drv_LockedVertexBuffer *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.local_2 = C_00670196(dwBufferIndex, bp10, lolo.local_1)) {//dx_sfx:lock vertex buffer
		lolo.local_3 = lolo.local_2->f_18;
		if(lolo.local_3) {
			lolo.local_4 = (struct t_dx_rend_vertex_20 *)lolo.local_2->f_08;
			for(lolo.i = 0; lolo.i < lolo.local_2->dwVertexCount; lolo.i ++) {
				bp08(&(lolo.local_3->f_14), lolo.local_4, &(lolo.local_4->color));//light vertex
				lolo.local_3 ++;
				lolo.local_4 ++;
			}//end for
		}
		C_00670144(dwBufferIndex, bp10, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

//vertex buffer:apply restore color
void C_0068E39D(int dwBufferIndex/*bp08*/, struct tPolygonInfo *bp0c) {
	struct {
		int i;//local_5
		struct t_dx_rend_vertex_20 *local_4;
		struct t_light_18_bis *local_3;
		struct t_g_drv_LockedVertexBuffer *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.local_2 = C_00670196(dwBufferIndex, bp0c, lolo.local_1)) {//dx_sfx:lock vertex buffer
		lolo.local_3 = lolo.local_2->f_18;
		if(lolo.local_3) {
			lolo.local_4 = (struct t_dx_rend_vertex_20 *)lolo.local_2->f_08;
			for(lolo.i = 0; lolo.i < lolo.local_2->dwVertexCount; lolo.i ++) {
				lolo.local_4->color.bgra = lolo.local_3->f_14.bgra;
				//
				lolo.local_4 ++;
				lolo.local_3 ++;
			}//end for
		}
		C_00670144(dwBufferIndex, bp0c, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

//[local]apply backup color
void C_0068E435(int dwBufferIndex/*bp08*/, struct tPolygonInfo *bp0c) {
	struct {
		int i;//local_5
		struct t_dx_rend_vertex_20 *local_4;
		struct t_light_18_bis *local_3;
		struct t_g_drv_LockedVertexBuffer *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.local_2 = C_00670196(dwBufferIndex, bp0c, lolo.local_1)) {//dx_sfx:lock vertex buffer
		lolo.local_3 = lolo.local_2->f_18;
		if(lolo.local_3) {
			lolo.local_4 = (struct t_dx_rend_vertex_20 *)lolo.local_2->f_08;
			for(lolo.i = 0; lolo.i < lolo.local_2->dwVertexCount; lolo.i ++) {
				lolo.local_3->f_14.bgra = lolo.local_4->color.bgra;
				C_0069BF90(lolo.local_3->f_14, &(lolo.local_3->color));//light:tBGRA to fBGRA?
				lolo.local_4 ++;
				lolo.local_3 ++;
			}//end for
		}
		C_00670144(dwBufferIndex, bp0c, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

//polygon/vertex buffer:set bgra
void C_0068E4E3(unsigned dwBGRA/*bp08*/, struct tPolygonInfo *bp0c) {
	int i;

	if(bp0c) {
		for(i = 0; i < bp0c->dwGroupCount; i ++)
			C_0068DFF4(dwBGRA, i, bp0c);//vertex buffer:set bgra
	}
}

//[unused]polygon/vertex buffer:set alpha
void __0068E524(unsigned bp08, struct tPolygonInfo *bp0c) {
	int i;

	if(bp0c) {
		for(i = 0; i < bp0c->dwGroupCount; i ++)
			C_0068E071(bp08, i, bp0c);//vertex buffer:set alpha
	}
}

//polygon/vertex buffer:multiply by color[1]?
//(called by unused stuff)
void C_0068E565(tBGRA bp08, struct tPolygonInfo *bp0c) {
	struct {
		struct fBGRA local_13;
		int j;//local_9
		struct t_dx_rend_vertex_20 *local_8;
		int i;//local_7
		struct t_g_drv_LockedVertexBuffer *local_6;
		struct t_aa0 *local_5;
		struct fBGRA local_4;
	}lolo;

	C_0069BF90(bp08, &lolo.local_4);//light:tBGRA to fBGRA?
	C_0069C11F(&lolo.local_4);//light:normalize fBGRA[no copy]?
	if(bp0c) {
		lolo.local_5 = C_00676578();
		for(lolo.i = 0; lolo.i < bp0c->dwGroupCount; lolo.i ++) {
			if(lolo.local_6 = C_00670196(lolo.i, bp0c, lolo.local_5)) {//dx_sfx:lock vertex buffer
				lolo.local_8 = (struct t_dx_rend_vertex_20 *)lolo.local_6->f_08;
				for(lolo.j = 0; lolo.j < lolo.local_6->dwVertexCount; lolo.j ++) {
					C_0069BF90(lolo.local_8->color, &lolo.local_13);//light:tBGRA to fBGRA?
					C_0069C11F(&lolo.local_13);//light:normalize fBGRA[no copy]?
					C_0068D8CE(&lolo.local_4, &lolo.local_13, &(lolo.local_8->color));//[local]color_1 * color_2[1]
					lolo.local_8 ++;
				}//end for
				C_00670144(lolo.i, bp0c, lolo.local_5);//dx_sfx:unlock vertex buffer
			}
		}//end for
	}
}

//polygon/vertex buffer:add color?
void C_0068E65B(struct fBGRA *bp08, struct tPolygonInfo *bp0c) {
	struct {
		struct fBGRA local_9;
		int j;//local_5
		struct t_dx_rend_vertex_20 *local_4;
		int i;//local_3
		struct t_g_drv_LockedVertexBuffer *local_2;
		struct t_aa0 *local_1;
	}lolo;

	//
	//
	if(bp0c) {
		lolo.local_1 = C_00676578();
		for(lolo.i = 0; lolo.i < bp0c->dwGroupCount; lolo.i ++) {
			if(lolo.local_2 = C_00670196(lolo.i, bp0c, lolo.local_1)) {//dx_sfx:lock vertex buffer
				lolo.local_4 = (struct t_dx_rend_vertex_20 *)lolo.local_2->f_08;
				for(lolo.j = 0; lolo.j < lolo.local_2->dwVertexCount; lolo.j ++) {
					C_0069BF90(lolo.local_4->color, &lolo.local_9);//light:tBGRA to fBGRA?
					C_0069C11F(&lolo.local_9);//light:normalize fBGRA[no copy]?
					C_0068D7B9(bp08, &lolo.local_9, &(lolo.local_4->color));//color1 + color2?
					lolo.local_4 ++;
				}//end for
				C_00670144(lolo.i, bp0c, lolo.local_1);//dx_sfx:unlock vertex buffer
			}
		}
	}
}

//polygon/vertex buffer:apply restore color
void C_0068E735(struct tPolygonInfo *bp08) {
	int i;

	if(bp08) {
		for(i = 0; i < bp08->dwGroupCount; i ++)
			C_0068E39D(i, bp08);//vertex buffer:apply restore color
	}
}

//polygon/vertex buffer:apply backup color
void C_0068E772(struct tPolygonInfo *bp08) {
	int i;

	if(bp08) {
		for(i = 0; i < bp08->dwGroupCount; i ++)
			C_0068E435(i, bp08);//[local]apply backup color
	}
}

//(callback)D_00910A08[0]
void C_0068E7AF(struct t_dx_rend_vertex_20 *bp08, struct t_light_5ac *_p0c) {
	bp08->specular = 0xff000000;
}

//(callback)D_00910A08[1]
void C_0068E7BE(struct t_dx_rend_vertex_20 *bp08, struct t_light_5ac *bp0c) {
	bp08->specular = bp0c->fogColor.bgra;
}

//(callback)D_00910A08[2]
void C_0068E7D2(struct t_dx_rend_vertex_20 *bp08, struct t_light_5ac *bp0c) {
	bp08->specular = bp0c->fogCurColor.bgra;
}

//(callback)D_00910A08[3]
void C_0068E7E6(struct t_dx_rend_vertex_20 *bp08, struct t_light_5ac *bp0c) {
	struct {
		int local_5;
		float local_4;
		D3DVECTOR local_3;
	}lolo;

	fast_multVectorByRotTrans_Z_only(bp0c->f_19c, (LPD3DVECTOR)bp08, &lolo.local_3);
	if(lolo.local_3.z <= bp0c->fFogNear) {
		bp08->specular = 0xff000000;
	} else if(lolo.local_3.z >= bp0c->fFogFar) {
		bp08->specular = bp0c->fogColor.bgra;
	} else {
		lolo.local_4 = lolo.local_3.z * bp0c->fFogStep;
		fFloat2Int(lolo.local_5, lolo.local_4);
		bp08->specular = bp0c->aFogPalette[lolo.local_5].bgra;
	}
}

//(callback)D_00910A08[4]
void C_0068E87B(struct t_dx_rend_vertex_20 *_p08, struct t_light_5ac *_p0c) {
}

//prepare for fogType 2
void C_0068E880(struct t_light_5ac *bp08) {
	struct {
		int dwFogType;//local_3
		int local_2;
		float local_1;
	}lolo;

	//-- --
	lolo.dwFogType = bp08->dwFogType;
	if(lolo.dwFogType != 2)
		return;
	//-- --
	if(bp08->fFogCurDistance <= bp08->fFogNear) {
		bp08->fogCurColor.bgra = 0xff000000;
	} else if(bp08->fFogCurDistance >= bp08->fFogFar) {
		bp08->fogCurColor.bgra = bp08->fogColor.bgra;
	} else {
		lolo.local_1 = bp08->fFogCurDistance * bp08->fFogStep;
		fFloat2Int(lolo.local_2, lolo.local_1);
		bp08->fogCurColor.bgra = bp08->aFogPalette[lolo.local_2].bgra;
	}

}

//-- specular related callbacks? --
void (*D_00910A08[])(struct t_dx_rend_vertex_20 *, struct t_light_5ac *) = {
	C_0068E7AF,
	C_0068E7BE,
	C_0068E7D2,
	C_0068E7E6,
	C_0068E87B
};

//GRAPHIC_0_60:PolyApplyLight
void C_0068E92D(struct tPolygonInfo *bp08, struct t_light_5ac *bp0c) {
	struct {
		struct fBGRA bp_7c;
		struct fBGRA bp_6c;
		int j_3;//bp_5c
		struct t_dx_rend_vertex_20 *pVertex_3;//bp_58
		struct t_light_18_bis *bp_54;
		int j_2;//bp_50
		struct t_dx_rend_vertex_20 *pVertex_2;//bp_4c
		struct t_light_18_bis *bp_48;
		struct fBGRA bp_44;
		struct fBGRA bp_34;
		int j_1;//bp_24
		struct t_dx_rend_vertex_20 *pVertex_1;//bp_20
		struct t_light_18_bis *bp_1c;
		int dwLightType;//bp_18
		int i;//bp_14
		struct t_dx_rend_vertex_20 *bp_10;
		void (*bp_0c)(struct t_dx_rend_vertex_20 *, struct t_light_5ac *);
		struct t_g_drv_LockedVertexBuffer *bp_08;
		struct t_aa0 *bp_04;
	}lolo;

	if(bp08 && bp0c) {
		lolo.bp_04 = C_00676578();
		lolo.dwLightType = bp0c->dwFlags & 3;
		switch(lolo.dwLightType) {
			case 0:
			break;
			case 1://color
				for(lolo.i = 0; lolo.i < bp08->dwGroupCount; lolo.i ++) {
					if(lolo.bp_08 = C_00670196(lolo.i, bp08, lolo.bp_04)) {//dx_sfx:lock vertex buffer
						lolo.bp_1c = lolo.bp_08->f_18;
						if(lolo.bp_1c) {//else 0068EBDD
							lolo.pVertex_1 = (struct t_dx_rend_vertex_20 *)lolo.bp_08->f_08;
							//
								if(bp0c->dwFlags & 8) {//else 0068EAE6
									if(bp0c->dwFlags & 4) {//else 0068EA86
										C_0069BF90(bp0c->f_5a8, &lolo.bp_34);//light:tBGRA to fBGRA?
										C_0069C11F(&lolo.bp_34);//light:normalize fBGRA[no copy]?
										for(lolo.j_1 = lolo.bp_08->dwVertexCount; lolo.j_1 > 0; lolo.j_1 --) {
											//
											//
											C_0068DE75(bp0c->f_5a8, &lolo.bp_34, &(bp0c->f_0f8), lolo.bp_1c->pNormal, &(lolo.bp_1c->color), &(lolo.bp_1c->f_14), &(lolo.pVertex_1->color));//compute light at vertex(flag_8|flag_4)
											//
											//
											lolo.pVertex_1 ++;
											lolo.bp_1c ++;
										}//end for
									} else {
										for(lolo.j_1 = lolo.bp_08->dwVertexCount; lolo.j_1 > 0; lolo.j_1 --) {
											//
											//
											C_0068DD1E(&(bp0c->f_0f8), lolo.bp_1c->pNormal, &(lolo.bp_1c->color), &(lolo.bp_1c->f_14), &(lolo.pVertex_1->color));//compute light at vertex(flag_8)
											//
											//
											lolo.pVertex_1 ++;
											lolo.bp_1c ++;
										}//end for
									}
								} else {
									if(bp0c->dwFlags & 4) {//else 0068EB83
										C_0069BF90(bp0c->f_5a8, &lolo.bp_44);//light:tBGRA to fBGRA?
										C_0069C11F(&lolo.bp_44);//light:normalize fBGRA[no copy]?
										for(lolo.j_1 = lolo.bp_08->dwVertexCount; lolo.j_1 > 0; lolo.j_1 --) {
											//
											//
											C_0068DBF4(bp0c->f_5a8, &lolo.bp_44, &(bp0c->f_0f8), lolo.bp_1c->pNormal, &(lolo.bp_1c->color), &(lolo.bp_1c->f_14), &(lolo.pVertex_1->color));//compute light at vertex(flag_4)
											//
											//
											lolo.pVertex_1 ++;
											lolo.bp_1c ++;
										}//end for
									} else {
										for(lolo.j_1 = lolo.bp_08->dwVertexCount; lolo.j_1 > 0; lolo.j_1 --) {
											//
											//
											C_0068DAE1(&(bp0c->f_0f8), lolo.bp_1c->pNormal, &(lolo.bp_1c->color), &(lolo.bp_1c->f_14), &(lolo.pVertex_1->color));//compute light at vertex(no flag)
											//
											//
											lolo.pVertex_1 ++;
											lolo.bp_1c ++;
										}//end for
									}
								}
							//
						}
						C_00670144(lolo.i, bp08, lolo.bp_04);//dx_sfx:unlock vertex buffer
					}
				}//end for
			break;
			case 2://specular
				C_0068E880(bp0c);//prepare for fogType 2
				lolo.bp_0c = D_00910A08[bp0c->dwFogType];
				for(lolo.i = 0; lolo.i < bp08->dwGroupCount; lolo.i ++) {
					if(lolo.bp_08 = C_00670196(lolo.i, bp08, lolo.bp_04)) {//dx_sfx:lock vertex buffer
						lolo.bp_48 = lolo.bp_08->f_18;
						if(lolo.bp_48) {//else 0068ECB2
							lolo.pVertex_2 = (struct t_dx_rend_vertex_20 *)lolo.bp_08->f_08;
							for(lolo.j_2 = lolo.bp_08->dwVertexCount; lolo.j_2 > 0; lolo.j_2 --) {
								lolo.bp_10 = lolo.pVertex_2;
								lolo.bp_0c(lolo.bp_10, bp0c);
								lolo.pVertex_2 ++;
								lolo.bp_48 ++;
							}//end for
						}
						C_00670144(lolo.i, bp08, lolo.bp_04);//dx_sfx:unlock vertex buffer
					}
				}//end for
			break;
			case 3://color+specular
				C_0068E880(bp0c);//prepare for fogType 2
				lolo.bp_0c = D_00910A08[bp0c->dwFogType];
				for(lolo.i = 0; lolo.i < bp08->dwGroupCount; lolo.i ++) {
					if(lolo.bp_08 = C_00670196(lolo.i, bp08, lolo.bp_04)) {//dx_sfx:lock vertex buffer
						lolo.bp_54 = lolo.bp_08->f_18;
						if(lolo.bp_54) {//else 0068EFA1
							lolo.pVertex_3 = (struct t_dx_rend_vertex_20 *)lolo.bp_08->f_08;
							//
								if(bp0c->dwFlags & 8) {//else 0068EE81
									if(bp0c->dwFlags & 4) {//else 0068EE0E
										C_0069BF90(bp0c->f_5a8, &lolo.bp_6c);//light:tBGRA to fBGRA?
										C_0069C11F(&lolo.bp_6c);//light:normalize fBGRA[no copy]?
										for(lolo.j_3 = lolo.bp_08->dwVertexCount; lolo.j_3 > 0; lolo.j_3 --) {
											//
											//
											C_0068DE75(bp0c->f_5a8, &lolo.bp_6c, &(bp0c->f_0f8), lolo.bp_54->pNormal, &(lolo.bp_54->color), &(lolo.bp_54->f_14), &(lolo.pVertex_3->color));//compute light at vertex(flag_8|flag_4)
											lolo.bp_10 = lolo.pVertex_3;
											lolo.bp_0c(lolo.bp_10, bp0c);
											lolo.pVertex_3 ++;
											lolo.bp_54 ++;
										}//end for
									} else {
										for(lolo.j_3 = lolo.bp_08->dwVertexCount; lolo.j_3 > 0; lolo.j_3 --) {
											//
											//
											C_0068DD1E(&(bp0c->f_0f8), lolo.bp_54->pNormal, &(lolo.bp_54->color), &(lolo.bp_54->f_14), &(lolo.pVertex_3->color));//compute light at vertex(flag_8)
											lolo.bp_10 = lolo.pVertex_3;
											lolo.bp_0c(lolo.bp_10, bp0c);
											lolo.pVertex_3 ++;
											lolo.bp_54 ++;
										}//end for
									}
								} else {
									if(bp0c->dwFlags & 4) {//else 0068EF32
										C_0069BF90(bp0c->f_5a8, &lolo.bp_7c);//light:tBGRA to fBGRA?
										C_0069C11F(&lolo.bp_7c);//light:normalize fBGRA[no copy]?
										for(lolo.j_3 = lolo.bp_08->dwVertexCount; lolo.j_3 > 0; lolo.j_3 --) {
											//
											//
											C_0068DBF4(bp0c->f_5a8, &lolo.bp_7c, &(bp0c->f_0f8), lolo.bp_54->pNormal, &(lolo.bp_54->color), &(lolo.bp_54->f_14), &(lolo.pVertex_3->color));//compute light at vertex(flag_4)
											lolo.bp_10 = lolo.pVertex_3;
											lolo.bp_0c(lolo.bp_10, bp0c);
											lolo.pVertex_3 ++;
											lolo.bp_54 ++;
										}//end for
									} else {
										for(lolo.j_3 = lolo.bp_08->dwVertexCount; lolo.j_3 > 0; lolo.j_3 --) {
											//
											//
											C_0068DAE1(&(bp0c->f_0f8), lolo.bp_54->pNormal, &(lolo.bp_54->color), &(lolo.bp_54->f_14), &(lolo.pVertex_3->color));//compute light at vertex(no flag)
											lolo.bp_10 = lolo.pVertex_3;
											lolo.bp_0c(lolo.bp_10, bp0c);
											lolo.pVertex_3 ++;
											lolo.bp_54 ++;
										}//end for
									}
								}
							//
						}
						C_00670144(lolo.i, bp08, lolo.bp_04);//dx_sfx:unlock vertex buffer
					}
				}//end for
			break;
		}//end switch
	}
}

//scale color?
void C_0068EFCE(float bp08, struct fBGRA *bp0c, tBGRA *bp10) {
#if 0
	bp10->c.b = (unsigned char)(bp08 * bp0c->b);
	bp10->c.g = (unsigned char)(bp08 * bp0c->g);
	bp10->c.r = (unsigned char)(bp08 * bp0c->r);
#else
	int local_1;

	__asm {
		MOV EBX,bp0c
		MOV EDX,bp10

		FLD bp08
		FMUL [EBX]fBGRA.b
		FLD bp08
		FMUL [EBX]fBGRA.g
		FLD bp08
		FMUL [EBX]fBGRA.r

		FXCH ST(2)

		FISTP local_1	;local_1 = bp08 * bp08->b
		MOV EAX,local_1	;EAX = bp08 * bp08->b
		FISTP local_1	;local_1 = bp08 * bp08->g

		MOV [EDX]tBGRA.c.b,AL

		MOV ECX,local_1	;EAX = bp08 * bp08->g
		FISTP local_1	;local_1 = bp08 * bp08->r
		MOV EAX,local_1	;EAX = bp08 * bp08->r

		MOV [EDX]tBGRA.c.g,CL
		MOV [EDX]tBGRA.c.r,AL
	}
#endif
}

//blend:a * color_1 + b * color_2[red only]
void __0068F00F(float bp08, float bp0c, struct fBGRA *bp10, struct fBGRA *bp14, tBGRA *bp18) {
	int dwTemp;//local_1

	//-- red --
	{
		float fRed = bp14->r * bp08 + bp10->r * bp0c;
		fFloat2Int(dwTemp, fRed);
		bp18->c.r = dwTemp;
	}
	//-- green --
	{
		float fGreen = bp14->g * bp08;
		fFloat2Int(dwTemp, fGreen);
		bp18->c.g = dwTemp;
	}
	//-- blue --
	{
		float fBlue = bp14->b * bp08;
		fFloat2Int(dwTemp, fBlue);
		bp18->c.b = dwTemp;
	}
}

//blend:a * color_1 + b * color_2
void C_0068F079(float bp08, float bp0c, struct fBGRA *bp10, struct fBGRA *bp14, tBGRA *bp18) {
	int dwTemp;//local_1

	//-- red --
	{
		float fRed = bp14->r * bp08 + bp10->r * bp0c;
		fFloat2Int(dwTemp, fRed);
		bp18->c.r = dwTemp;
	}
	//-- green --
	{
		float fGreen = bp14->g * bp08 + bp10->g * bp0c;
		fFloat2Int(dwTemp, fGreen);
		bp18->c.g = dwTemp;
	}
	//-- blue --
	{
		float fBlue = bp14->b * bp08 + bp10->b * bp0c;
		fFloat2Int(dwTemp, fBlue);
		bp18->c.b = dwTemp;
	}
}

//vertex buffer:scale colors?
void C_0068F0F8(float fAlpha/*bp08*/, int dwBufferIndex/*bp0c*/, struct tPolygonInfo *bp10) {
	struct {
		int i;//local_5
		struct t_dx_rend_vertex_20 *local_4;
		struct t_light_18_bis *local_3;
		struct t_g_drv_LockedVertexBuffer *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.local_2 = C_00670196(dwBufferIndex, bp10, lolo.local_1)) {//dx_sfx:lock vertex buffer
		lolo.local_3 = lolo.local_2->f_18;
		if(lolo.local_3) {
			lolo.local_4 = (struct t_dx_rend_vertex_20 *)lolo.local_2->f_08;
			for(lolo.i = 0; lolo.i < lolo.local_2->dwVertexCount; lolo.i ++) {
				C_0068EFCE(fAlpha, &(lolo.local_3->color), &(lolo.local_4->color));//scale color?
				lolo.local_3 ++;
				lolo.local_4 ++;
			}//end for
		}
		C_00670144(dwBufferIndex, bp10, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

//vertex buffer:blend colors?
void C_0068F19E(float fAlpha/*bp08*/, float bp0c, struct fBGRA *bp10, int dwBufferIndex/*bp14*/, struct tPolygonInfo *bp18) {
	struct {
		int i;//local_5
		struct t_dx_rend_vertex_20 *local_4;
		struct t_light_18_bis *local_3;
		struct t_g_drv_LockedVertexBuffer *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.local_2 = C_00670196(dwBufferIndex, bp18, lolo.local_1)) {//dx_sfx:lock vertex buffer
		lolo.local_3 = lolo.local_2->f_18;
		if(lolo.local_3) {
			lolo.local_4 = (struct t_dx_rend_vertex_20 *)lolo.local_2->f_08;
			for(lolo.i = 0; lolo.i < lolo.local_2->dwVertexCount; lolo.i ++) {
				C_0068F079(fAlpha, bp0c, bp10, &(lolo.local_3->color), &(lolo.local_4->color));//blend:a * color_1 + b * color_2
				lolo.local_3 ++;
				lolo.local_4 ++;
			}//end for
		}
		C_00670144(dwBufferIndex, bp18, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

void __0068F24C(float fAlpha/*bp08*/, struct tPolygonInfo *bp0c) {
	int i;

	if(bp0c) {
		for(i = 0; i < bp0c->dwGroupCount; i ++)
			C_0068F0F8(fAlpha, i, bp0c);//vertex buffer:scale colors?
	}
}

void __0068F28D(float fAlpha/*bp08*/, float bp0c, struct fBGRA *bp10, struct tPolygonInfo *bp14) {
	int i;

	if(bp14) {
		for(i = 0; i < bp14->dwGroupCount; i ++)
			C_0068F19E(fAlpha, bp0c, bp10, i, bp14);//vertex buffer:blend colors?
	}
}

//vertex buffer:...
void C_0068F2D6(float fAlpha/*bp08*/, unsigned bp0c, int dwBufferIndex/*bp10*/, struct tPolygonInfo *bp14) {
	struct {
		int i;//local_7
		struct t_dx_rend_vertex_20 *local_6;
		struct t_light_18_bis *local_5;
		struct tPalette *local_4;
		int local_3;
		struct t_g_drv_LockedVertexBuffer *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.local_2 = C_00670196(dwBufferIndex, bp14, lolo.local_1)) {//dx_sfx:lock vertex buffer
		if(lolo.local_2->f_20 && lolo.local_2->f_20->f_8c) {//else 0068F398
			lolo.local_4 = lolo.local_2->f_20->f_8c;
			lolo.local_3 = bp0c * lolo.local_4->f_10;
			C_006A5BA0(fAlpha, bp0c, lolo.local_2->f_20->f_8c);//palette related 1
			C_00660F12(lolo.local_3, lolo.local_4->f_10, lolo.local_4->f_18, lolo.local_3, lolo.local_4, lolo.local_2->f_20);//G_DRV_58:PaletteSetData
			C_00660F54(bp0c, lolo.local_2->f_20);//G_DRV_54:TextureSetPalette
			//goto 0068F3FB
		} else {
			lolo.local_5 = lolo.local_2->f_18;
			if(lolo.local_5) {
				lolo.local_6 = (struct t_dx_rend_vertex_20 *)lolo.local_2->f_08;
				for(lolo.i = 0; lolo.i < lolo.local_2->dwVertexCount; lolo.i ++) {
					C_0068EFCE(fAlpha, &(lolo.local_5->color), &(lolo.local_6->color));//scale color?
					lolo.local_5 ++;
					lolo.local_6 ++;
				}//end for
			}
		}
		C_00670144(dwBufferIndex, bp14, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

//vertex buffer:...
void C_0068F413(float fAlpha/*bp08*/, float bp0c, struct fBGRA *bp10, unsigned bp14, int dwBufferIndex/*bp18*/, struct tPolygonInfo *bp1c) {
	struct {
		int i;//local_7
		struct t_dx_rend_vertex_20 *local_6;
		struct t_light_18_bis *local_5;
		struct tPalette *local_4;
		int local_3;
		struct t_g_drv_LockedVertexBuffer *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.local_2 = C_00670196(dwBufferIndex, bp1c, lolo.local_1)) {//dx_sfx:lock vertex buffer
		if(lolo.local_2->f_20 && lolo.local_2->f_20->f_8c) {//else 0068F4D4
			lolo.local_4 = lolo.local_2->f_20->f_8c;
			lolo.local_3 = bp14 * lolo.local_4->f_10;
			C_006A5C3B(fAlpha, bp0c, bp10, bp14, lolo.local_4);//palette related 2
			C_00660F12(lolo.local_3, lolo.local_4->f_10, lolo.local_4->f_18, lolo.local_3, lolo.local_4, lolo.local_2->f_20);//G_DRV_58:PaletteSetData
			C_00660F54(bp14, lolo.local_2->f_20);//G_DRV_54:TextureSetPalette
			//goto 0068F53F
		} else {
			lolo.local_5 = lolo.local_2->f_18;
			if(lolo.local_5) {//else 0068F53F
				lolo.local_6 = (struct t_dx_rend_vertex_20 *)lolo.local_2->f_08;
				for(lolo.i = 0; lolo.i < lolo.local_2->dwVertexCount; lolo.i ++) {
					C_0068F079(fAlpha, bp0c, bp10, &(lolo.local_5->color), &(lolo.local_6->color));//blend:a * color_1 + b * color_2
					lolo.local_5 ++;
					lolo.local_6 ++;
				}//end for
			}
		}
		C_00670144(dwBufferIndex, bp1c, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

//vertex buffer:...
void C_0068F557(struct fBGRA *bp08, unsigned bp0c, int dwBufferIndex/*bp10*/, struct tPolygonInfo *bp14) {
	struct {
		int i;//local_7
		struct t_dx_rend_vertex_20 *local_6;
		struct t_light_18_bis *local_5;
		struct tPalette *local_4;
		int local_3;
		struct t_g_drv_LockedVertexBuffer *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.local_2 = C_00670196(dwBufferIndex, bp14, lolo.local_1)) {//dx_sfx:lock vertex buffer
		if(lolo.local_2->f_20 && lolo.local_2->f_20->f_8c) {
			lolo.local_4 = lolo.local_2->f_20->f_8c;
			lolo.local_3 = bp0c * lolo.local_4->f_10;
			C_006A5CE2(bp08, bp0c, lolo.local_4);//palette related 3
			C_00660F12(lolo.local_3, lolo.local_4->f_10, lolo.local_4->f_18, lolo.local_3, lolo.local_4, lolo.local_2->f_20);//G_DRV_58:PaletteSetData
			C_00660F54(bp0c, lolo.local_2->f_20);//G_DRV_54:TextureSetPalette
			//goto 0068F66F
		} else {
			lolo.local_5 = lolo.local_2->f_18;
			if(lolo.local_5) {
				lolo.local_6 = (struct t_dx_rend_vertex_20 *)lolo.local_2->f_08;
				for(lolo.i = 0; lolo.i < lolo.local_2->dwVertexCount; lolo.i ++) {
					C_0068D8CE(bp08, &(lolo.local_5->color), &(lolo.local_6->color));//[local]color_1 * color_2[1]
					lolo.local_5 ++;
					lolo.local_6 ++;
				}//end for
			}
		}
		C_00670144(dwBufferIndex, bp14, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

////////////////////////////////////////

//[local]
void C_0068F687(int bp08, int dwBufferIndex/*bp0c*/, struct tPolygonInfo *bp10) {
	struct {
		int i;//local_8
		float local_7;
		int local_6;
		struct t_dx_rend_vertex_20 *local_5;
		int local_4;
		struct t_light_18_bis *local_3;
		struct t_g_drv_LockedVertexBuffer *local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_1 = C_00676578();
	if(lolo.local_2 = C_00670196(dwBufferIndex, bp10, lolo.local_1)) {//dx_sfx:lock vertex buffer
		lolo.local_6 = bp08 >> 8;
		lolo.local_3 = lolo.local_2->f_18;
		if(lolo.local_3) {
			lolo.local_5 = (struct t_dx_rend_vertex_20 *)lolo.local_2->f_08;
			for(lolo.i = 0; lolo.i < lolo.local_2->dwVertexCount; lolo.i ++) {
				lolo.local_4 = lolo.local_3->f_14.c.b & lolo.local_6;
				lolo.local_7 = (float)lolo.local_4;
				lolo.local_3->f_14.c.g = lolo.local_4;
				lolo.local_3->f_14.c.r = lolo.local_4;
				lolo.local_3->color.r = lolo.local_7;
				lolo.local_3->color.g = lolo.local_7;
				lolo.local_3 ++;
				lolo.local_5 ++;
			}//end for
		}
		C_00670144(dwBufferIndex, bp10, lolo.local_1);//dx_sfx:unlock vertex buffer
	}
}

//(callback)[battle]Ultima Weapon glow
void C_0068F758(void *bp08, struct tPolygonInfo *bp0c) {
	int i;

	if(bp0c) {
		for(i = 0; i < 1; i ++)
			C_0068F687((int)bp08, i, bp0c);//[local]
	}
}
