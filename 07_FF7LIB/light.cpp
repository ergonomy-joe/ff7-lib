/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\light.cpp"

#include "../ff7.h"

//light:tBGRA to fBGRA?
void C_0069BF90(tBGRA bp08, struct fBGRA *bp0c) {
	bp0c->r = bp08.c.r;
	bp0c->g = bp08.c.g;
	bp0c->b = bp08.c.b;
	bp0c->a = bp08.c.a;
}

//light:fBGRA to tBGRA?
void __0069BFEB(tBGRA *bp08, struct fBGRA *bp0c) {
	bp08->c.r = (unsigned char)(bp0c->r);
	bp08->c.g = (unsigned char)(bp0c->g);
	bp08->c.b = (unsigned char)(bp0c->b);
	bp08->c.a = (unsigned char)(bp0c->a);
}

//light:normalized fBGRA to tBGRA?
void C_0069C032(tBGRA *bp08, struct fBGRA *bp0c) {
	bp08->c.r = (unsigned char)(bp0c->r * 255.0f);
	bp08->c.g = (unsigned char)(bp0c->g * 255.0f);
	bp08->c.b = (unsigned char)(bp0c->b * 255.0f);
	bp08->c.a = (unsigned char)(bp0c->a * 255.0f);
}

//light:tBGRA to fBGRA[no alpha]?
void __0069C091(tBGRA bp08, struct fBGRA *bp0c) {
	bp0c->r = bp08.c.r;
	bp0c->g = bp08.c.g;
	bp0c->b = bp08.c.b;
	bp0c->a = 255.0f;
}

//light:fBGRA tBGRA[no alpha]?
void __0069C0E2(tBGRA *bp08, struct fBGRA *bp0c) {
	bp08->c.r = (unsigned char)(bp0c->r);
	bp08->c.g = (unsigned char)(bp0c->g);
	bp08->c.b = (unsigned char)(bp0c->b);
	bp08->c.a = 255;
}

//light:normalize fBGRA[no copy]?
void C_0069C11F(struct fBGRA *bp08) {
	bp08->r *= (1.0f / 255.0f);
	bp08->g *= (1.0f / 255.0f);
	bp08->b *= (1.0f / 255.0f);
	bp08->a *= (1.0f / 255.0f);
}

//light:normalize fBGRA?
void C_0069C16A(struct fBGRA *bp08, struct fBGRA *bp0c) {
	bp0c->r = bp08->r * (1.0f / 255.0f);
	bp0c->g = bp08->g * (1.0f / 255.0f);
	bp0c->b = bp08->b * (1.0f / 255.0f);
	bp0c->a = bp08->a * (1.0f / 255.0f);
}

//light:release light
void C_0069C1B5(struct t_light_24 *bp08) {
	if(bp08)
		mem_free(bp08, __FF7FILE__, 0x49);
}

//light:allocate light
struct t_light_24 *C_0069C1D3() {
	struct t_light_24 *local_1;
	
	local_1 = (struct t_light_24 *)mem_calloc(1, sizeof(struct t_light_24), __FF7FILE__, 0x51);

	return local_1;
}

//light:create light
struct t_light_24 *C_0069C1F4(tBGRA col_light/*bp08*/, LPD3DVECTOR pDirLight/*bp0c*/) {
	struct t_light_24 *local_1;
		
	local_1 = C_0069C1D3();//light:allocate light
	if(local_1) {
		local_1->f_00 = 0;
		local_1->color = col_light;
		local_1->sDir = *pDirLight;
		C_0069BF90(col_light, &(local_1->color_norm));//light:tBGRA to fBGRA?
		C_0069C11F(&(local_1->color_norm));//light:normalize fBGRA[no copy]?
	}

	return local_1;
}

/*
	+--------+--------+--------+--------+
	|light0.x|light0.y|light0.z|  ___   |
	+--------+--------+--------+--------+
	|light1.x|light1.y|light1.z|  ___   |
	+--------+--------+--------+--------+
	|light2.x|light2.y|light2.z|  ___   |
	+--------+--------+--------+--------+
	|___     |___     |___     |  ___   |
	+--------+--------+--------+--------+
*/
//[local]light:make "light matrix"?
void C_0069C25A(struct t_light_24 *pLight0/*bp08*/, struct t_light_24 *pLight1/*bp0c*/, struct t_light_24 *pLight2/*bp10*/, LPD3DMATRIX bp14) {
	fast_MatrixSetIdentity(bp14);
	if(pLight0) {
		bp14->_11 = pLight0->sDir.x;
		bp14->_12 = pLight0->sDir.y;
		bp14->_13 = pLight0->sDir.z;
	}
	if(pLight1) {
		bp14->_21 = pLight1->sDir.x;
		bp14->_22 = pLight1->sDir.y;
		bp14->_23 = pLight1->sDir.z;
	}
	if(pLight2) {
		bp14->_31 = pLight2->sDir.x;
		bp14->_32 = pLight2->sDir.y;
		bp14->_33 = pLight2->sDir.z;
	}
}

/*
	+--------+--------+--------+--------+
	|light0.r|light1.r|light2.r|  ___   |
	+--------+--------+--------+--------+
	|light0.g|light1.g|light2.g|  ___   |
	+--------+--------+--------+--------+
	|light0.b|light1.b|light2.b|  ___   |
	+--------+--------+--------+--------+
	|  ___   |  ___   |  ___   |  ___   |
	+--------+--------+--------+--------+
*/
//[local]light:make "color matrix"?
void C_0069C2E8(struct t_light_24 *pLight0/*bp08*/, struct t_light_24 *pLight1/*bp0c*/, struct t_light_24 *pLight2/*bp10*/, LPD3DMATRIX bp14) {
	fast_MatrixSetIdentity(bp14);
	if(pLight0) {
		bp14->_11 = pLight0->color_norm.r;
		bp14->_21 = pLight0->color_norm.g;
		bp14->_31 = pLight0->color_norm.b;
	}
	if(pLight1) {
		bp14->_12 = pLight1->color_norm.r;
		bp14->_22 = pLight1->color_norm.g;
		bp14->_32 = pLight1->color_norm.b;
	}
	if(pLight2) {
		bp14->_13 = pLight2->color_norm.r;
		bp14->_23 = pLight2->color_norm.g;
		bp14->_33 = pLight2->color_norm.b;
	}
}

//[local]light:make "product matrix"?
void C_0069C376(LPD3DMATRIX bp08, LPD3DMATRIX bp0c, LPD3DMATRIX bp10) {
	fast_MatrixMultiplication3x3(bp08, bp0c, bp10);
}

/*
	+---+---+---+---+
	|           | r |
	+bp08       +---+
	|    x      | g |
	+      bp0c +---+
	|           | b |
	+---+---+---+---+
	| 0 | 0 | 0 | 1 |
	+---+---+---+---+
*/
void C_0069C38F(LPD3DMATRIX bp08, LPD3DMATRIX bp0c, struct fBGRA *bp10, LPD3DMATRIX bp14) {
	fast_MatrixMultiplication3x3(bp08, bp0c, bp14);
	C_0067BC2E(bp14);//dx_mat:last line to {0,0,0,1}
	bp14->_14 = bp10->r;
	bp14->_24 = bp10->g;
	bp14->_34 = bp10->b;
}

/*
	+---+---+---+---+
	|           | r |
	+bp08       +---+
	|    x      | g |
	+    t(bp0c)+---+
	|           | b |
	+---+---+---+---+
	| 0 | 0 | 0 | 1 |
	+---+---+---+---+
*/
//[local]
void C_0069C3D7(LPD3DMATRIX bp08, LPD3DMATRIX bp0c, struct fBGRA *bp10, LPD3DMATRIX bp14) {
	dx_mat_MatrixMultiplication3x3_transpose(bp08, bp0c, bp14);
	C_0067BC2E(bp14);//dx_mat:last line to {0,0,0,1}
	bp14->_14 = bp10->r;
	bp14->_24 = bp10->g;
	bp14->_34 = bp10->b;
}

//light:create "struct t_light_18_bis"
struct t_light_18_bis *C_0069C41F(struct t_g_drv_GroupInfo *bp08, struct tPolygonData *bp0c) {
	struct {
		LPD3DVECTOR pNormal;//local_13
		int curNInd;//local_12
		int i;//local_11
		int vertColor;//local_10
		struct t_light_18_bis *local_9;
		int curInd;//local_8
		struct t_polygon_TriangleInfo *local_7;
		int j;//local_6
		int dwVerticeCount;//local_5
		int firstVert;//local_4
		int dwTriangleCount;//local_3
		int firstInd;//local_2
		struct t_light_18_bis *local_1;
	}lolo;

	lolo.local_1 = 0;
	if(bp0c) {
		if(bp08) {
			lolo.firstVert = bp08->f_0c;
			lolo.firstInd = bp08->f_04;
			lolo.dwVerticeCount = bp08->f_10;
			lolo.dwTriangleCount = bp08->f_08;
		} else {
			lolo.firstVert = 0;
			lolo.firstInd = 0;
			lolo.dwVerticeCount = bp0c->dwVertexCount;
			lolo.dwTriangleCount = bp0c->dwTriangleCount;
		}
		lolo.local_1 = (struct t_light_18_bis *)mem_calloc(lolo.dwVerticeCount, sizeof(struct t_light_18_bis), __FF7FILE__, 0xf1);
		if(lolo.local_1) {
			for(lolo.i = 0; lolo.i < lolo.dwTriangleCount; lolo.i ++) {
				lolo.local_7 = &(bp0c->pTriangleInfo[lolo.firstInd + lolo.i]);
				for(lolo.j = 0; lolo.j < 3; lolo.j ++) {
					lolo.curInd = lolo.local_7->f_02[lolo.j];
					lolo.local_9 = &(lolo.local_1[lolo.curInd]);
					//-- --
					if(bp0c->pNormal) {//else 0069C5A3
						//-- has normal info --
						lolo.curNInd = lolo.local_7->f_08[lolo.j];
						lolo.pNormal = &(bp0c->pNormal[lolo.curNInd]);
						//check for conflict(note:the buffer should be zeroed after allocation)
						if(lolo.local_9->pNormal == 0) {//else 0069C584
							lolo.local_9->pNormal = lolo.pNormal;
							lolo.vertColor = bp0c->pColorVertex[lolo.firstVert + lolo.curInd].bgra;
							lolo.local_9->f_14.bgra = lolo.vertColor;
							C_0069BF90(lolo.local_9->f_14, &(lolo.local_9->color));//light:tBGRA to fBGRA?
							//goto 0069C5A1
						} else {
							if(lolo.pNormal != lolo.local_9->pNormal) {//else 0069C5A1
								if(0)
									dx_dbg_puts("VERTEX NORMAL CONFLICT \n");
							}
						}
//0069C5A1	goto 0069C5DD
					} else {
						//-- no normal info --
						lolo.local_9->pNormal = 0;
						lolo.vertColor = bp0c->pColorVertex[lolo.firstVert + lolo.curInd].bgra;
						lolo.local_9->f_14.bgra = lolo.vertColor;
						C_0069BF90(lolo.local_9->f_14, &(lolo.local_9->color));//light:tBGRA to fBGRA?
					}
				}//end for
			}//end for
		}
	}

	return lolo.local_1;
}

//light:reset
void C_0069C5EE(struct t_light_5ac *bp08) {
	struct {
		struct t_light_24 *pLight2;//local_3
		struct t_light_24 *pLight0;//local_2
		struct t_light_24 *pLight1;//local_1
	}lolo;

	if(bp08) {
		lolo.pLight0 = bp08->f_008[0];
		lolo.pLight1 = bp08->f_008[1];
		lolo.pLight2 = bp08->f_008[2];
		C_0069C25A(lolo.pLight0, lolo.pLight1, lolo.pLight2, &(bp08->f_038));//light:make "light matrix"?
		C_0069C2E8(lolo.pLight0, lolo.pLight1, lolo.pLight2, &(bp08->f_078));//light:make "color matrix"?
		C_0069C376(&(bp08->f_078), &(bp08->f_038), &(bp08->f_0b8));//light:make "product matrix"?
	}
}

void __0069C66F(LPD3DMATRIX bp08, struct t_light_5ac *bp0c) {
	if(bp0c)
		C_0069C38F(&(bp0c->f_0b8), bp08, &(bp0c->f_024), &(bp0c->f_0f8));
}

//light:compute "result matrix"?
void C_0069C69F(LPD3DMATRIX bp08, struct t_light_5ac *bp0c) {
	if(bp0c)
		C_0069C3D7(&(bp0c->f_0b8), bp08, &(bp0c->f_024), &(bp0c->f_0f8));
}

//light:release light system
void C_0069C6CF(int bp08, struct t_light_5ac *bp0c) {
	int i;

	if(bp0c) {
		if(bp08) {
			for(i = 0; i < bp0c->dwLightCount; i ++)
				C_0069C1B5(bp0c->f_008[i]);//light:release light
		}
		mem_free(bp0c, __FF7FILE__, 0x164);
	}
}

//[local]
struct t_light_5ac *C_0069C72B(struct t_light_24 *pLight0/*bp08*/, struct t_light_24 *pLight1/*bp0c*/, struct t_light_24 *pLight2/*bp10*/, tBGRA bp14) {
	struct t_light_5ac *local_1;
	
	local_1 = (struct t_light_5ac *)mem_calloc(1, sizeof(struct t_light_5ac), __FF7FILE__, 0x16c);
	if(local_1) {
		local_1->dwFlags = 8|1;//9
		local_1->dwLightCount = 3;
		local_1->f_008[0] = pLight0;
		local_1->f_008[1] = pLight1;
		local_1->f_008[2] = pLight2;
		local_1->f_034 = bp14;
		C_0069BF90(bp14, &(local_1->f_014));//light:tBGRA to fBGRA?
		C_0069C16A(&(local_1->f_014), &(local_1->f_024));//light:normalize fBGRA?
		C_0069C5EE(local_1);//light:reset
		//-- --
		local_1->f_138 = 0;
		fast_MatrixSetIdentity(&(local_1->f_13c));
		//-- --
		local_1->fogColor.bgra = 0xff000000;
	}

	return local_1;
}

//[local]call "PolyApplyLight" for "struct t_rsd_0c *"
void C_0069C7F4(/*maybe*/struct t_rsd_0c *bp08, struct t_light_5ac *bp0c) {
	if(bp08 && bp0c)
		C_00660FBF(bp08->f_04, bp0c);//G_DRV_60:PolyApplyLight
}

//call "PolyApplyLight" for "struct tListOfRSD *"
void __0069C818(/*maybe*/struct tListOfRSD *bp08, struct t_light_5ac *bp0c) {
	int i;

	if(bp08 && bp0c) {
		for(i = 0; i < bp08->dwRSDCount; i ++)
			C_0069C7F4(bp08->f_04[i], bp0c);//[local]call "PolyApplyLight" for "struct t_rsd_0c *"
	}
}

void __0069C863(LPD3DMATRIX bp08, struct t_light_5ac *bp0c) {
	if(bp0c)
		bp0c->f_19c = bp08;
}

//fogtype=0
void C_0069C87A(struct t_light_5ac *bp08) {
	if(bp08) {
		bp08->dwFogType = 0;
		bp08->fogColor.bgra = 0xff000000;
	}
}

//fogtype=1
void __0069C89F(int bp08, struct t_light_5ac *bp0c) {
	if(bp0c) {
		bp0c->dwFogType = 1;
		bp0c->fogColor.bgra = bp08;
	}
}

//(for fogtype 2)
void __0069C8C3(float bp08, struct t_light_5ac *bp0c) {
	if(bp0c) {
		bp0c->fFogCurDistance = bp08;
	}
}

void C_0069C91A(float, float, LPD3DMATRIX, tBGRA, struct t_light_5ac *);//fog related?

//fogtype=2
void __0069C8DA(float fFogCurDistance/*bp08*/, float fFogNear/*bp0c*/, float fFogFar/*bp10*/, LPD3DMATRIX bp14, tBGRA fogColor/*bp18*/, struct t_light_5ac *bp1c) {
	if(bp1c) {
		C_0069C91A(fFogNear, fFogFar, bp14, fogColor, bp1c);//fog related?
		bp1c->dwFogType = 2;
		bp1c->fFogCurDistance = fFogCurDistance;
	}
}

//[local]fog related?
//note:called only by unused stuff
void C_0069C91A(float fFogNear/*bp08*/, float fFogFar/*bp0c*/, LPD3DMATRIX bp10, tBGRA fogColor/*bp14*/, struct t_light_5ac *bp18) {
	struct {
		int i;//local_3
		tBGRA *pBGRA;//local_2
		float fRatio;//local_1
	}lolo;

	if(bp18) {
		bp18->dwFogType = 3;
		bp18->fogColor = fogColor;
		bp18->fFogNear = fFogNear;
		bp18->fFogFar = fFogFar;
		bp18->fFogLength = bp18->fFogFar - bp18->fFogNear;
		bp18->fFogLength_invert = 1.0f / bp18->fFogLength;
		bp18->f_19c = bp10;

		lolo.pBGRA = bp18->aFogPalette;
		for(lolo.i = 0; lolo.i < 0x100; lolo.i ++) {
			lolo.fRatio = lolo.i / 255.0f;
			lolo.pBGRA->c.r = (unsigned char)(fogColor.c.r * lolo.fRatio);
			lolo.pBGRA->c.g = (unsigned char)(fogColor.c.g * lolo.fRatio);
			lolo.pBGRA->c.b = (unsigned char)(fogColor.c.b * lolo.fRatio);
			lolo.pBGRA->c.a = 0xff;
			lolo.pBGRA ++;
		}//end for

		bp18->fFogStep = 255.0f / bp18->fFogLength;
	}
}

//light:create light system
struct t_light_5ac *C_0069CA53(LPD3DVECTOR pDir_light0/*bp08*/, LPD3DVECTOR pDir_light1/*bp0c*/, LPD3DVECTOR pDir_light2/*bp10*/, tBGRA col_light0/*bp14*/, tBGRA col_light1/*bp18*/, tBGRA col_light2/*bp1c*/, tBGRA bp20) {
	struct {
		struct t_light_5ac *local_4;
		struct t_light_24 *pLight2;//local_3
		struct t_light_24 *pLight0;//local_2
		struct t_light_24 *pLight1;//local_1
	}lolo;

	lolo.pLight0 = C_0069C1F4(col_light0, pDir_light0);//light:create light
	lolo.pLight1 = C_0069C1F4(col_light1, pDir_light1);//light:create light
	lolo.pLight2 = C_0069C1F4(col_light2, pDir_light2);//light:create light
	lolo.local_4 = C_0069C72B(lolo.pLight0, lolo.pLight1, lolo.pLight2, bp20);
	if(lolo.local_4)
		C_0069C87A(lolo.local_4);

	return lolo.local_4;
}

//some generic/test light system?
struct t_light_5ac *__0069CAC6() {
	struct {
		struct t_aa0 *local_16;
		tBGRA fogColor;//local_15
		D3DVECTOR dir_light1;//local_14
		D3DVECTOR dir_light2;//local_11
		struct t_light_5ac *local_8;
		D3DVECTOR dir_light0;//local_7
		tBGRA col_light0;//local_4
		tBGRA local_3;
		tBGRA col_light2;//local_2
		tBGRA col_light1;//local_1
	}lolo;

	// 0.30322266f 0.33007812f  0.89624023f
	// 0.09375f    0.2746582f  -0.95825195f
	//-0.7211914f -0.35717773f -0.5998535f
	lolo.dir_light0.x =  1242.0f/4096.0f; lolo.dir_light0.y =  1352.0f/4096.0f; lolo.dir_light0.z =  3671.0f/4096.0f;
	lolo.dir_light1.x =   384.0f/4096.0f; lolo.dir_light1.y =  1125.0f/4096.0f; lolo.dir_light1.z = -3925.0f/4096.0f;
	lolo.dir_light2.x = -2954.0f/4096.0f; lolo.dir_light2.y = -1463.0f/4096.0f; lolo.dir_light2.z = -2457.0f/4096.0f;

	lolo.col_light0.bgra = 0xffffffff;
	lolo.col_light1.bgra = 0xffffffff;
	lolo.col_light2.bgra = 0xffffffff;

	lolo.col_light0.c.r = 0xab; lolo.col_light0.c.g = 0x70; lolo.col_light0.c.b = 0x71;
	lolo.col_light1.c.r = 0x6e; lolo.col_light1.c.g = 0x39; lolo.col_light1.c.b = 0x3b;
	lolo.col_light2.c.r = 0x4d; lolo.col_light2.c.g = 0x4d; lolo.col_light2.c.b = 0x4d;

	lolo.local_3.c.r = 0x74; lolo.local_3.c.g = 0x73; lolo.local_3.c.b = 0x72; lolo.local_3.c.a = 0xff;

	lolo.local_8 = C_0069CA53(&lolo.dir_light0, &lolo.dir_light1, &lolo.dir_light2, lolo.col_light0, lolo.col_light1, lolo.col_light2, lolo.local_3);//light:create light system
	if(lolo.local_8) {
		lolo.local_16 = C_00676578();
		lolo.fogColor.bgra = 0xff808080;
		C_0069C91A(lolo.local_16->fNear, lolo.local_16->fFar, lolo.local_16->f_2fc, lolo.fogColor, lolo.local_8);//fog related?
	}

	return lolo.local_8;
}
