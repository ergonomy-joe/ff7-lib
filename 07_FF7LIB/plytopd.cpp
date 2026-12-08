/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\polygon\\plytopd.cpp"

#include "../ff7.h"
////////////////////////////////////////
//some unused animation structure?
struct t_local_plytopd_0c {//size 0xc
	/*00*/int f_00;//current index in f_08
	/*04*/int dwCount;//# of elements in f_08
	/*08*/struct t_local_plytopd_24 **f_08;
};

struct t_plytopd_local_unknown {
	LPD3DMATRIX f_00;
	struct tPolygonData *f_04;
	//...???
};
////////////////////////////////////////
int D_00910B90[][3] = {
	{0, 1, 2},//first triangle
	{1, 3, 2}//second triangle(for quad)
};
/*const */char *D_00910BA8[] = {
	/*00DB2CD8*/"",
	/*00910E6C*/":HEADER_BLOCK",
	/*00910E7C*/":SCRIPT",
	/*00910E84*/":SKELETON",
	/*00910E90*/":FRAMES",
	/*00910E98*/":CHANNELS",
	/*00910EA4*/":ROTATION_ORDER",
	/*00910EB4*/":ROTATE_RESOLUTION",
	/*00910EC8*/":BONES",
	/*00910ED0*/"root_coordinate",
	/*00910EE0*/":TX",
	/*00910EE4*/":TY",
	/*00910EE8*/":TZ",
	/*00910EEC*/":RX",
	/*00910EF0*/":RY",
	/*00910EF4*/":RZ"
};
char D_00910BE8[] = "root";
char D_00910BF0[] = "A";
char D_00910BF4[] = "P";
char D_00910BF8[] = "RSD";
char D_00910BFC[] = "TEX";
//00910c00	"TIM X %d > U %.3f  \n"
//00910c18	"TIM Y %d > V %.3f \n"
//00910c2c	__FF7FILE__
//...
//00910E4C	__FF7FILE__
//00910E6C	":HEADER_BLOCK"
//...
//00910EF4	":RZ"
//00910EFC	"%d %s \n"
//00910F00	"INVALID ANIMATION DEGREE RESOLUTION \n"
//00910F28	"ERROR: COULD NOT LOAD ANIMATION FILE %s\n"
//00910F54	__FF7FILE__
//...
//00911670	__FF7FILE__
//00911690	"%s\\*.%s"
//00911698	__FF7FILE__
//009116B8	"%c %03d %03d %02d %d %s  ANM: %s"
////////////////////////////////////////
char D_00DB2C10[200];
//00DB2CD8:""
//00DB2CDC:""
////////////////////////////////////////
//plytopd:is power of 2?
int C_00690240(int dwValue/*bp08*/) {
	int local_2;
	int local_1;

	local_1 = 0;
	local_2 = C_00685DA0(dwValue);//dx_graph:count bits set in dword?
	if(local_2 == 1)
		local_1 = 1;

	return local_1;
}

//plytopd:next power of 2?
int C_00690270(int dwValue/*bp08*/) {
	struct {
		unsigned local_3;
		int i;//local_2
		int local_1;
	}lolo;

	lolo.local_1 = 1;
	if(dwValue > 0) {
		lolo.local_3 = 0x80000000;
		for(lolo.i = 0; lolo.i < 0x20; lolo.i ++) {
			if(dwValue & lolo.local_3) {
				lolo.local_1 = lolo.local_3 << 1;
				break;
			}
			lolo.local_3 >>= 1;
		}//end for
	}

	return lolo.local_1;
}

//(callback)
void C_006902C7(int bp08, char *bp0c) {
	int bp_08;
	char bp_04;

	bp_04 = '#';
	bp_08 = 0;
	while(bp_08 < bp08) {
		if(bp0c[bp_08] == bp_04) {//else 00690360
			while(bp_08 < bp08) {
				if(isspace(bp0c[bp_08])) {//else 0069034A
					if(
						bp0c[bp_08] == '\r' ||
						bp0c[bp_08] == '\n' ||
						bp0c[bp_08] == '\n'
					) break;
					bp_08 ++;
				} else {
					bp0c[bp_08] = 0;
					bp_08 ++;
				}
			}//end while
		} else {
			bp_08 ++;
		}
	}//end while
}

//[local]parse RGB
int C_00690372(tBGRA *bp08, int dwTokenIndex/*bp0c*/, char **ppToken/*bp10*/) {
	char *pbToken;

	pbToken = ppToken[dwTokenIndex];
	bp08->c.r = C_006B375C(pbToken);//token:calls "atoi"?
	dwTokenIndex ++;
	pbToken = ppToken[dwTokenIndex];
	bp08->c.g = C_006B375C(pbToken);//token:calls "atoi"?
	dwTokenIndex ++;
	pbToken = ppToken[dwTokenIndex];
	bp08->c.b = C_006B375C(pbToken);//token:calls "atoi"?
	dwTokenIndex ++;
	pbToken = ppToken[dwTokenIndex];
	bp08->c.a = 0xff;

	return dwTokenIndex;
}

//[local]parse UV(FLOAT)
int C_00690404(float *bp08, int dwTokenIndex/*bp0c*/, char **ppToken/*bp10*/) {
	char *pbToken;
	
	//-- U --
	pbToken = ppToken[dwTokenIndex];
	bp08[0] = (float)(atof(pbToken) / 256.0);
	dwTokenIndex ++;
	//-- V --
	pbToken = ppToken[dwTokenIndex];
	bp08[1] = (float)(atof(pbToken) / 256.0);
	dwTokenIndex ++;
	//-- --

	return dwTokenIndex;
}

//[local]parse UV(INT)
int C_00690468(int dwIgnoredFlag/*_p08*/, struct t_g_drv_FTexCoord *pTexCoord/*bp0c*/, int dwTokenIndex/*bp10*/, char **ppToken/*bp14*/, int dwTIMX/*bp18*/, int dwTIMY/*bp1c*/, int dwTIMWidth/*bp20*/, int dwTIMHeight/*bp24*/) {
	struct {
		int local_56;
		char *pbToken;//local_55
		float fTexY;//local_54
		float fTexX;//local_53
		int dwTexY;//local_52
		char local_51[200];
		int dwTexX;//local_1
	}lolo;

	lolo.local_56 = 0;
	//-- U --
	lolo.pbToken = ppToken[dwTokenIndex];
	lolo.dwTexX = atoi(lolo.pbToken);
	if(lolo.dwTexX >= 0) {
		if(lolo.dwTexX == 0)
			lolo.dwTexX = 1;
		if(lolo.dwTexX == 0xff)
			lolo.dwTexX = 0xfe;
	}
	lolo.fTexX = (float)lolo.dwTexX;
	if(dwTIMX > lolo.fTexX && lolo.local_56) {
		sprintf(lolo.local_51, /*00910c00*/"TIM X %d > U %.3f  \n", dwTIMX, lolo.fTexX);
		dx_dbg_puts(lolo.local_51);
	}
	pTexCoord->fU = lolo.fTexX / dwTIMWidth;
	dwTokenIndex ++;
	//-- V --
	lolo.pbToken = ppToken[dwTokenIndex];
	lolo.dwTexY = atoi(lolo.pbToken);
	if(lolo.dwTexY >= 0) {
		if(lolo.dwTexY == 0)
			lolo.dwTexY = 1;
		if(lolo.dwTexY == 0xff)
			lolo.dwTexY = 0xfe;
	}
	lolo.fTexY = (float)lolo.dwTexY;
	if(dwTIMY > lolo.fTexY && lolo.local_56) {
		sprintf(lolo.local_51, /*00910c18*/"TIM Y %d > V %.3f \n", dwTIMY, lolo.fTexY);
		dx_dbg_puts(lolo.local_51);
	}
	pTexCoord->fV = lolo.fTexY / dwTIMHeight;
	dwTokenIndex ++;
	//-- --

	return dwTokenIndex;
}

//[local]add to list #0 #1 #3 #4 #5 #8
void C_006905F8(int dwBaseIndex/*bp08*/, int dwExtraTriangle/*bp0c*/, LPD3DVECTOR pVertex/*bp10*/, LPD3DVECTOR pNormal/*_p14*/, struct t_plytopd_MaterialDescriptor *pMaterialDescriptor/*bp18*/, struct t_plytopd_PolygonDescriptor *pPolygonDescriptor/*bp1c*/, struct tPolygonData *bp20) {
	struct {
		LPD3DVECTOR pCurNormal;//bp_50
		int i;//bp_4c
		tBGRA bp_48;
		int dwSomeIndex;//bp_44
		LPD3DVECTOR pCurVertex;//bp_40
		int dwVertexIndice;//bp_3c
		struct t_g_drv_FTexCoord bp_38;
		tBGRA *pColor;//bp_30
		struct t_polygon_TriangleInfo *pTriangleInfo;//bp_2c
		struct t_g_drv_FTexCoord *pTexCoord;//bp_28
		D3DVECTOR bp_24;
		struct t_polygon_TriangleInfo bp_18;
	}lolo;

	lolo.pCurVertex = &lolo.bp_24;
	lolo.pCurNormal = 0;
	for(lolo.i = 0; lolo.i < 3; lolo.i ++) {
		lolo.pTexCoord = 0;
		lolo.pColor = 0;
		switch(pMaterialDescriptor->dwMaterialType) {
			case 0://no texture(colored polygons/lines)
				lolo.pColor = &lolo.bp_48;
				*lolo.pColor = pMaterialDescriptor->f_14[D_00910B90[dwExtraTriangle][0]];
			break;
			case 1://no texture(Gouraud-colored polygons/lines)
				lolo.pColor = &lolo.bp_48;
				*lolo.pColor = pMaterialDescriptor->f_14[D_00910B90[dwExtraTriangle][lolo.i]];
			break;
			case 2://Textured polygons/sprites
				lolo.pColor = &lolo.bp_48;
				lolo.pColor->bgra = 0xffffffff;
				lolo.pTexCoord = &lolo.bp_38;
				*lolo.pTexCoord = pMaterialDescriptor->f_2c[D_00910B90[dwExtraTriangle][lolo.i]];
			break;
			case 3://Polygons with colored textured
				lolo.pColor = &lolo.bp_48;
				*lolo.pColor = pMaterialDescriptor->f_14[D_00910B90[dwExtraTriangle][0]];
				lolo.pTexCoord = &lolo.bp_38;
				*lolo.pTexCoord = pMaterialDescriptor->f_2c[D_00910B90[dwExtraTriangle][lolo.i]];
			break;
			case 4://Polygons with gradation textures
				lolo.pColor = &lolo.bp_48;
				*lolo.pColor = pMaterialDescriptor->f_14[D_00910B90[dwExtraTriangle][lolo.i]];
				lolo.pTexCoord = &lolo.bp_38;
				*lolo.pTexCoord = pMaterialDescriptor->f_2c[D_00910B90[dwExtraTriangle][lolo.i]];
			break;
		}//end switch
		lolo.dwSomeIndex = pPolygonDescriptor->f_18[D_00910B90[dwExtraTriangle][lolo.i]];
		*lolo.pCurVertex = pVertex[lolo.dwSomeIndex];
		C_00699972(lolo.dwSomeIndex, lolo.pColor, lolo.pTexCoord, lolo.pCurNormal, lolo.pCurVertex, bp20);//polygon:add "index", "color", "normal", "vertex", "uv "to list #8 #4 #3 #1 #0
	}//end for
	//-- --
	lolo.dwVertexIndice = dwBaseIndex * 3;
	lolo.pTriangleInfo = &lolo.bp_18;
	lolo.pTriangleInfo->f_00 = 0;
	//-- set vertex indices --
	lolo.pTriangleInfo->f_02[0] = lolo.dwVertexIndice;
	lolo.pTriangleInfo->f_02[1] = lolo.dwVertexIndice + 1;
	lolo.pTriangleInfo->f_02[2] = lolo.dwVertexIndice + 2;
	//-- set normal indices --
	lolo.pTriangleInfo->f_08[0] = pPolygonDescriptor->f_28[D_00910B90[dwExtraTriangle][0]];
	lolo.pTriangleInfo->f_08[1] = pPolygonDescriptor->f_28[D_00910B90[dwExtraTriangle][1]];
	lolo.pTriangleInfo->f_08[2] = pPolygonDescriptor->f_28[D_00910B90[dwExtraTriangle][2]];
	//-- --
	C_00699A7A(lolo.pTriangleInfo, bp20);//polygon:add "struct t_polygon_TriangleInfo" to list #5
}

/*
sample PLY file
---------------
@PLY970401
# Number of Items
8 12 12
# Vertex
0 0 0
0 0 100
0 100 0
0 100 100
100 0 0
100 0 100
100 100 0
100 100 100
# Normal
0.000000E+00 0.000000E+00 -1.000000E+00
0.000000E+00 0.000000E+00 -1.000000E+00
1.000000E+00 0.000000E+00 -0.000000E+00
1.000000E+00 0.000000E+00 0.000000E+00
0.000000E+00 0.000000E+00 1.000000E+00
0.000000E+00 0.000000E+00 1.000000E+00
-1.000000E+00 -0.000000E+00 -0.000000E+00
-1.000000E+00 0.000000E+00 0.000000E+00
-0.000000E+00 1.000000E+00 0.000000E+00
0.000000E+00 1.000000E+00 0.000000E+00
0.000000E+00 -1.000000E+00 0.000000E+00
0.000000E+00 -1.000000E+00 0.000000E+00
# Polygon
0 6 2 0 0 0 0 0 0
0 6 0 4 0 1 1 1 0
0 7 6 4 0 2 2 2 0
0 7 4 5 0 3 3 3 0
0 3 7 5 0 4 4 4 0
0 3 5 1 0 5 5 5 0
0 2 3 1 0 6 6 6 0
0 2 1 0 0 7 7 7 0
0 7 3 2 0 8 8 8 0
0 7 2 6 0 9 9 9 0
0 4 0 1 0 10 10 10 0
0 4 1 5 0 11 11 11 0

sample MAT file
---------------
@MAT970401
# Number of Items
10
# Materials
0-5 0 F C 255 255 255
6 0 G T 1 10 0 25 71 40 25 0 0
7 0 G T 1 10 30 20 75 40 25 0 0
8 0 G T 1 18 73 30 79 40 25 0 0
9 0 G T 1 12 23 29 77 40 25 0 0
10 0 F T 1 18 13 75 72 40 25 0 0
11 0 F T 0 22 10 24 74 40 25 0 0
12 0 F T 0 30 39 41 79 40 25 0 0
13 1 F D 0 116 47 118 77 69 46 69 77 30 187 187
14 1 F H 0 69 46 69 77 17 45 15 77 101 210 138 52 211 188 101 210
*/
//[local]parse text PLY/MAT?
void C_0069087E(int dwIgnoredFlag/*bp08*/, int bp0c, float fScale/*bp10*/, struct t_plytopd_RSD *bp14, struct tPolygonData *bp18, struct t_token_14 *pToken_PLY/*bp1c*/, struct t_token_14 *pToken_MAT/*bp20*/) {
	struct {
		LPD3DVECTOR bp_b8;
		int k;//bp_b4
		int dwTIMY_3;//bp_b0
		int dwTIMX_3;//bp_ac
		int dwTIMWidth_3;//bp_a8
		struct t_tim_info *bp_a4;
		int dwTIMHeight_3;//bp_a0
		int dwTIMY_2;//bp_9c
		int dwTIMX_2;//bp_98
		int dwTIMWidth_2;//bp_94
		struct t_tim_info *bp_90;
		int dwTIMHeight_2;//bp_8c
		int dwTIMY_1;//bp_88
		int dwTIMX_1;//bp_84
		int dwTIMWidth_1;//bp_80
		struct t_tim_info *bp_7c;
		int dwTIMHeight_1;//bp_78
		int dwSemiTransparencyRate;//bp_74
		int dwMatFlag;//bp_70
		int bp_6c;
		int bp_68;
		int bp_64;
		int bp_60;
		int bp_5c;
		int dwMatPolygonCount;//bp_58
		int bp_54;
		int bp_50;
		int *pMatPolygonNo;//bp_4c
		int j;//bp_48
		int bp_44;
		int poly_flag;//bp_40
		int dwTokenIndex;//bp_3c
		LPD3DVECTOR pVertex;//bp_38
		LPD3DVECTOR bp_34;
		struct t_plytopd_MaterialDescriptor *bp_30;
		int i;//bp_2c
		LPD3DVECTOR pNormal;//bp_28
		LPD3DVECTOR bp_24;
		char *pbToken;//bp_20
		int dwPolygonCount;//bp_1c
		struct t_plytopd_PolygonDescriptor *bp_18;
		int dwVertexCount;//bp_14
		int dwMaterialCount;//bp_10
		struct t_plytopd_MaterialDescriptor *pMaterialDescriptor;//bp_0c
		int dwNormalCount;//bp_08
		struct t_plytopd_PolygonDescriptor *pPolygonDescriptor;//bp_04
	}lolo;

	dwIgnoredFlag = 1;
	//====---- parse PLY ----====
	lolo.dwTokenIndex = 1;
	lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.dwVertexCount = atoi(lolo.pbToken);
	lolo.dwTokenIndex = 2;
	lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.dwNormalCount = atoi(lolo.pbToken);
	lolo.dwTokenIndex = 3;
	lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.dwPolygonCount = atoi(lolo.pbToken);
	lolo.dwTokenIndex = 4;
	//-- parse vertices --
	lolo.pVertex = 0;
	if(lolo.dwVertexCount > 0) {//else 006909F5
		lolo.pVertex = (LPD3DVECTOR)mem_malloc(lolo.dwVertexCount * sizeof(D3DVECTOR), /*00910C2C*/__FF7FILE__, 0x1c4);
		lolo.bp_24 = lolo.pVertex;
		if(lolo.pVertex) {//else 006909F5
			for(lolo.i = 0; lolo.i < lolo.dwVertexCount; lolo.i ++) {
				lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_24->x = C_006B3745(lolo.pbToken) * fScale;//token:calls "atof"?
				lolo.dwTokenIndex ++;
				lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_24->y = C_006B3745(lolo.pbToken) * fScale;//token:calls "atof"?
				lolo.dwTokenIndex ++;
				lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_24->z = C_006B3745(lolo.pbToken) * fScale;//token:calls "atof"?
				lolo.dwTokenIndex ++;
				lolo.bp_24 ++;
			}//end for
		}
	}
	//-- parse normals --
	lolo.pNormal = 0;
	if(lolo.dwNormalCount > 0) {//else 00690ADB
		lolo.pNormal = (LPD3DVECTOR)mem_malloc(lolo.dwNormalCount * sizeof(D3DVECTOR), /*00910C4C*/__FF7FILE__, 0x1e0);
		lolo.bp_34 = lolo.pNormal;
		if(lolo.pNormal) {//else 00690ADB
			for(lolo.i = 0; lolo.i < lolo.dwNormalCount; lolo.i ++) {
				lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_34->x = C_006B3745(lolo.pbToken);//token:calls "atof"?
				lolo.dwTokenIndex ++;
				lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_34->y = C_006B3745(lolo.pbToken);//token:calls "atof"?
				lolo.dwTokenIndex ++;
				lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_34->z = C_006B3745(lolo.pbToken);//token:calls "atof"?
				lolo.dwTokenIndex ++;
				lolo.bp_34 ++;
			}//end for
		}
	}
	//-- parse polygons --
	lolo.pPolygonDescriptor = 0;
	if(lolo.dwPolygonCount > 0) {//else 00690EF1
		lolo.pPolygonDescriptor = (struct t_plytopd_PolygonDescriptor *)mem_calloc(lolo.dwPolygonCount, sizeof(struct t_plytopd_PolygonDescriptor), /*00910C6C*/__FF7FILE__, 0x1fc);
		lolo.bp_18 = lolo.pPolygonDescriptor;
		if(lolo.pPolygonDescriptor) {//else 00690EF1
			for(lolo.i = 0; lolo.i < lolo.dwPolygonCount; lolo.i ++) {
				lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.poly_flag = atoi(lolo.pbToken);//polygon type?
				lolo.dwTokenIndex ++;
				lolo.bp_18->dwIsQuad = 0;
				switch(lolo.poly_flag) {
					case 1://polygon(quad)?
						lolo.bp_18->dwIsQuad = 1;
					//break;
					case 0://polygon(triangle)?
						lolo.bp_18->dwIsPolygon = 1;
						//vertices
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_18->f_18[0] = atoi(lolo.pbToken);
						lolo.dwTokenIndex ++;
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_18->f_18[1] = atoi(lolo.pbToken);
						lolo.dwTokenIndex ++;
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_18->f_18[2] = atoi(lolo.pbToken);
						lolo.dwTokenIndex ++;
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_18->f_18[3] = atoi(lolo.pbToken);
						lolo.dwTokenIndex ++;
						//normals
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_18->f_28[0] = atoi(lolo.pbToken);
						lolo.dwTokenIndex ++;
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_18->f_28[1] = atoi(lolo.pbToken);
						lolo.dwTokenIndex ++;
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_18->f_28[2] = atoi(lolo.pbToken);
						lolo.dwTokenIndex ++;
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_18->f_28[3] = atoi(lolo.pbToken);
						lolo.dwTokenIndex ++;
					break;
					case 2://straight line?
						lolo.bp_18->dwIsLine = 1;
						//vertices
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_18->f_18[0] = atoi(lolo.pbToken);
						lolo.dwTokenIndex ++;
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_18->f_18[1] = atoi(lolo.pbToken);
						lolo.dwTokenIndex ++;
						//
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex];
						lolo.dwTokenIndex ++;
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex];
						lolo.dwTokenIndex ++;
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex];
						lolo.dwTokenIndex ++;
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex];
						lolo.dwTokenIndex ++;
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex];
						lolo.dwTokenIndex ++;
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex];
						lolo.dwTokenIndex ++;
					break;
					case 3://sprite?
						lolo.bp_18->dwIsSprite = 1;
						//vertex
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_18->f_18[0] = atoi(lolo.pbToken);
						lolo.dwTokenIndex ++;
						//width height
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_18->dwWidth = atoi(lolo.pbToken);
						lolo.dwTokenIndex ++;
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex]; lolo.bp_18->dwHeight = atoi(lolo.pbToken);
						lolo.dwTokenIndex ++;
						//
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex];
						lolo.dwTokenIndex ++;
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex];
						lolo.dwTokenIndex ++;
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex];
						lolo.dwTokenIndex ++;
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex];
						lolo.dwTokenIndex ++;
						lolo.pbToken = pToken_PLY->ppToken[lolo.dwTokenIndex];
						lolo.dwTokenIndex ++;
					break;
				}//end switch
				lolo.bp_18 ++;
			}//end for
		}
	}
	//====---- parse MAT ----====
	lolo.dwTokenIndex = 1;
	lolo.pbToken = pToken_MAT->ppToken[lolo.dwTokenIndex]; lolo.dwMaterialCount = atoi(lolo.pbToken);//# of materials
	lolo.dwTokenIndex = 2;
	lolo.pMaterialDescriptor = 0;
	if(lolo.dwMaterialCount > 0) {//else 00691C4E
		if(lolo.dwPolygonCount > lolo.dwMaterialCount)
			lolo.bp_44 = lolo.dwPolygonCount;
		else
			lolo.bp_44 = lolo.dwMaterialCount;
		lolo.pMaterialDescriptor = (struct t_plytopd_MaterialDescriptor *)mem_calloc(lolo.bp_44, sizeof(struct t_plytopd_MaterialDescriptor), /*00910C8C*/__FF7FILE__, 0x297);
		lolo.bp_30 = lolo.pMaterialDescriptor;
		if(lolo.pMaterialDescriptor) {//else 00691C4E
			for(lolo.j = 0; lolo.j < lolo.dwMaterialCount; lolo.j ++) {
				lolo.pbToken = pToken_MAT->ppToken[lolo.dwTokenIndex];
				lolo.dwTokenIndex ++;
				if((lolo.bp_54 = C_006B35D0(',', lolo.pbToken)) > 0) {//token:count char in string
					lolo.bp_5c = 0;//list
					lolo.dwMatPolygonCount = lolo.bp_54 + 1;
					//goto 00691057
				} else if((lolo.bp_54 = C_006B35D0('-', lolo.pbToken)) > 0) {//token:count char in string
					lolo.bp_5c = 1;//range
					lolo.dwMatPolygonCount = 0;
					lolo.bp_64 = C_006B362E('-', lolo.pbToken);//token:first char in string?
					if(lolo.bp_64 >= 0) {//else 00691047
						lolo.pbToken[lolo.bp_64] = 0;
						lolo.bp_50 = atoi(lolo.pbToken);
						lolo.bp_60 = atoi(lolo.pbToken + lolo.bp_64 + 1);
						lolo.dwMatPolygonCount = lolo.bp_60 - lolo.bp_50 + 1;
					}
					//goto 00691057
				} else {
					lolo.bp_5c = 2;//singleton
					lolo.dwMatPolygonCount = 1;
				}
//00691057
				lolo.pMatPolygonNo = (int *)mem_calloc(lolo.dwMatPolygonCount, sizeof(int), /*00910CAC*/__FF7FILE__, 0x2cb);
				if(lolo.pMatPolygonNo) {//else 00691C49
					switch(lolo.bp_5c) {
						case 0://list
							lolo.bp_6c = 0;
							for(lolo.i = 0; lolo.i < lolo.dwMatPolygonCount - 1; lolo.i ++) {
								lolo.bp_68 = C_006B362E(',', lolo.pbToken + lolo.bp_6c);//token:first char in string?
								lolo.pbToken[lolo.bp_68] = 0;
								lolo.pMatPolygonNo[lolo.i] = atoi(lolo.pbToken + lolo.bp_6c);
								lolo.bp_6c = lolo.bp_68 + 1;
							}//end for
							lolo.pMatPolygonNo[lolo.i] = atoi(lolo.pbToken + lolo.bp_6c);
						break;
						case 1://range
							for(lolo.i = 0; lolo.i < lolo.dwMatPolygonCount; lolo.i ++)
								lolo.pMatPolygonNo[lolo.i] = lolo.bp_50 + lolo.i;
						break;
						case 2://singleton
							lolo.pMatPolygonNo[0] = atoi(lolo.pbToken);
						break;
					}//end switch
					lolo.bp_30 = &(lolo.pMaterialDescriptor[lolo.pMatPolygonNo[0]]);
					//-- flag --
					lolo.pbToken = pToken_MAT->ppToken[lolo.dwTokenIndex];
					lolo.dwMatFlag = C_006B368B(0, lolo.pbToken);//token:read HEX?
					lolo.bp_30->dwFlag = lolo.dwMatFlag;
					lolo.dwTokenIndex ++;
					//-- skip  shading info? --
					lolo.pbToken = pToken_MAT->ppToken[lolo.dwTokenIndex];
					lolo.dwTokenIndex ++;
					//-- material information --
					lolo.pbToken = pToken_MAT->ppToken[lolo.dwTokenIndex];
					lolo.dwTokenIndex ++;
					//-- semi-transparency --
					lolo.dwSemiTransparencyRate = 4;
					if(lolo.bp_30->dwFlag & 4)//semi-transparency:ON
						lolo.dwSemiTransparencyRate = (lolo.bp_30->dwFlag & 0x38) >> 3;//semi-transparency rate
					lolo.bp_30->dwSemiTransparencyRate = lolo.dwSemiTransparencyRate;
					//-- --
					switch(lolo.pbToken[0]) {
						case 'C': case 'c'://no texture(colored polygons/lines)
							lolo.bp_30->dwMaterialType = 0;
							lolo.bp_30->f_0c = 1;
							lolo.bp_30->f_10 = 0;
							lolo.bp_30->dwTextured = 0;
							//parse same RGB 4 times
							C_00690372(&(lolo.bp_30->f_14[0]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse RGB
							C_00690372(&(lolo.bp_30->f_14[1]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse RGB
							C_00690372(&(lolo.bp_30->f_14[2]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse RGB
							lolo.dwTokenIndex = C_00690372(&(lolo.bp_30->f_14[3]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse RGB
						break;
						case 'G': case 'g'://no texture(Gouraud-colored polygons/lines)
							lolo.bp_30->dwMaterialType = 1;
							lolo.bp_30->f_0c = 0;
							lolo.bp_30->f_10 = 1;
							lolo.bp_30->dwTextured = 0;
							//parse R0G0B0~R3G3B3
							lolo.dwTokenIndex = C_00690372(&(lolo.bp_30->f_14[0]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse RGB
							lolo.dwTokenIndex = C_00690372(&(lolo.bp_30->f_14[1]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse RGB
							lolo.dwTokenIndex = C_00690372(&(lolo.bp_30->f_14[2]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse RGB
							lolo.dwTokenIndex = C_00690372(&(lolo.bp_30->f_14[3]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse RGB
						break;
						case 'T': case 't'://Textured polygons/sprites
							lolo.bp_30->dwMaterialType = 2;
							lolo.bp_30->f_0c = 0;
							lolo.bp_30->f_10 = 0;
							lolo.bp_30->dwTextured = 1;
							lolo.pbToken = pToken_MAT->ppToken[lolo.dwTokenIndex]; lolo.bp_30->dwTextureIndex = atoi(lolo.pbToken);//TIM number
							lolo.dwTokenIndex ++;
							if(bp0c && bp14 && lolo.bp_30->dwTextured && lolo.bp_30->dwTextureIndex >= 0 && lolo.bp_30->dwTextureIndex < bp14->dw_NTEX) {//else 00691564
								lolo.bp_7c = bp14->f_14[lolo.bp_30->dwTextureIndex];
								lolo.dwTIMX_1 = lolo.bp_7c->dwTexX;
								lolo.dwTIMY_1 = lolo.bp_7c->dwTexY;
								lolo.dwTIMWidth_1 = lolo.bp_7c->dwTexWidth;
								lolo.dwTIMHeight_1 = lolo.bp_7c->dwTexHeight;
								if(C_00690240(lolo.dwTIMWidth_1) == 0)//plytopd:is power of 2?
									lolo.dwTIMWidth_1 = C_00690270(lolo.dwTIMWidth_1);//plytopd:next power of 2?
								if(C_00690240(lolo.dwTIMHeight_1) == 0)//plytopd:is power of 2?
									lolo.dwTIMHeight_1 = C_00690270(lolo.dwTIMHeight_1);//plytopd:next power of 2?
								lolo.dwTokenIndex = C_00690468(dwIgnoredFlag, &(lolo.bp_30->f_2c[0]), lolo.dwTokenIndex, pToken_MAT->ppToken, lolo.dwTIMX_1, lolo.dwTIMY_1, lolo.dwTIMWidth_1, lolo.dwTIMHeight_1);//[local]parse UV(INT)
								lolo.dwTokenIndex = C_00690468(dwIgnoredFlag, &(lolo.bp_30->f_2c[1]), lolo.dwTokenIndex, pToken_MAT->ppToken, lolo.dwTIMX_1, lolo.dwTIMY_1, lolo.dwTIMWidth_1, lolo.dwTIMHeight_1);//[local]parse UV(INT)
								lolo.dwTokenIndex = C_00690468(dwIgnoredFlag, &(lolo.bp_30->f_2c[2]), lolo.dwTokenIndex, pToken_MAT->ppToken, lolo.dwTIMX_1, lolo.dwTIMY_1, lolo.dwTIMWidth_1, lolo.dwTIMHeight_1);//[local]parse UV(INT)
								lolo.dwTokenIndex = C_00690468(dwIgnoredFlag, &(lolo.bp_30->f_2c[3]), lolo.dwTokenIndex, pToken_MAT->ppToken, lolo.dwTIMX_1, lolo.dwTIMY_1, lolo.dwTIMWidth_1, lolo.dwTIMHeight_1);//[local]parse UV(INT)
							} else {
								lolo.dwTokenIndex = C_00690404((float *)&(lolo.bp_30->f_2c[0]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse UV(FLOAT)
								lolo.dwTokenIndex = C_00690404((float *)&(lolo.bp_30->f_2c[1]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse UV(FLOAT)
								lolo.dwTokenIndex = C_00690404((float *)&(lolo.bp_30->f_2c[2]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse UV(FLOAT)
								lolo.dwTokenIndex = C_00690404((float *)&(lolo.bp_30->f_2c[3]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse UV(FLOAT)
							}
						break;
						case 'D': case 'd'://Polygons with colored textured
							lolo.bp_30->dwMaterialType = 3;
							lolo.bp_30->f_0c = 1;
							lolo.bp_30->f_10 = 0;
							lolo.bp_30->dwTextured = 1;
							lolo.pbToken = pToken_MAT->ppToken[lolo.dwTokenIndex]; lolo.bp_30->dwTextureIndex = atoi(lolo.pbToken);
							lolo.dwTokenIndex ++;
							if(bp0c && bp14 && lolo.bp_30->dwTextured && lolo.bp_30->dwTextureIndex >= 0 && lolo.bp_30->dwTextureIndex < bp14->dw_NTEX) {//else 00691805
								lolo.bp_90 = bp14->f_14[lolo.bp_30->dwTextureIndex];
								lolo.dwTIMX_2 = lolo.bp_90->dwTexX;
								lolo.dwTIMY_2 = lolo.bp_90->dwTexY;
								lolo.dwTIMWidth_2 = lolo.bp_90->dwTexWidth;
								lolo.dwTIMHeight_2 = lolo.bp_90->dwTexHeight;
								if(C_00690240(lolo.dwTIMWidth_2) == 0)//plytopd:is power of 2?
									lolo.dwTIMWidth_2 = C_00690270(lolo.dwTIMWidth_2);//plytopd:next power of 2?
								if(C_00690240(lolo.dwTIMHeight_2) == 0)//plytopd:is power of 2?
									lolo.dwTIMHeight_2 = C_00690270(lolo.dwTIMHeight_2);//plytopd:next power of 2?
								lolo.dwTokenIndex = C_00690468(dwIgnoredFlag, &(lolo.bp_30->f_2c[0]), lolo.dwTokenIndex, pToken_MAT->ppToken, lolo.dwTIMX_2, lolo.dwTIMY_2, lolo.dwTIMWidth_2, lolo.dwTIMHeight_2);//[local]parse UV(INT)
								lolo.dwTokenIndex = C_00690468(dwIgnoredFlag, &(lolo.bp_30->f_2c[1]), lolo.dwTokenIndex, pToken_MAT->ppToken, lolo.dwTIMX_2, lolo.dwTIMY_2, lolo.dwTIMWidth_2, lolo.dwTIMHeight_2);//[local]parse UV(INT)
								lolo.dwTokenIndex = C_00690468(dwIgnoredFlag, &(lolo.bp_30->f_2c[2]), lolo.dwTokenIndex, pToken_MAT->ppToken, lolo.dwTIMX_2, lolo.dwTIMY_2, lolo.dwTIMWidth_2, lolo.dwTIMHeight_2);//[local]parse UV(INT)
								lolo.dwTokenIndex = C_00690468(dwIgnoredFlag, &(lolo.bp_30->f_2c[3]), lolo.dwTokenIndex, pToken_MAT->ppToken, lolo.dwTIMX_2, lolo.dwTIMY_2, lolo.dwTIMWidth_2, lolo.dwTIMHeight_2);//[local]parse UV(INT)
							} else {
								lolo.dwTokenIndex = C_00690404((float *)&(lolo.bp_30->f_2c[0]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse UV(FLOAT)
								lolo.dwTokenIndex = C_00690404((float *)&(lolo.bp_30->f_2c[1]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse UV(FLOAT)
								lolo.dwTokenIndex = C_00690404((float *)&(lolo.bp_30->f_2c[2]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse UV(FLOAT)
								lolo.dwTokenIndex = C_00690404((float *)&(lolo.bp_30->f_2c[3]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse UV(FLOAT)
							}
							//parse same RGB 4 times
							C_00690372(&(lolo.bp_30->f_14[0]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse RGB
							C_00690372(&(lolo.bp_30->f_14[1]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse RGB
							C_00690372(&(lolo.bp_30->f_14[2]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse RGB
							lolo.dwTokenIndex = C_00690372(&(lolo.bp_30->f_14[3]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse RGB
						break;
						case 'H': case 'h'://Polygons with gradation textures
							lolo.bp_30->dwMaterialType = 4;
							lolo.bp_30->f_0c = 0;
							lolo.bp_30->f_10 = 1;
							lolo.bp_30->dwTextured = 1;
							lolo.pbToken = pToken_MAT->ppToken[lolo.dwTokenIndex]; lolo.bp_30->dwTextureIndex = atoi(lolo.pbToken);
							lolo.dwTokenIndex ++;
							if(bp0c && bp14 && lolo.bp_30->dwTextured && lolo.bp_30->dwTextureIndex >= 0 && lolo.bp_30->dwTextureIndex < bp14->dw_NTEX) {//else 00691B11
								lolo.bp_a4 = bp14->f_14[lolo.bp_30->dwTextureIndex];
								lolo.dwTIMX_3 = lolo.bp_a4->dwTexX;
								lolo.dwTIMY_3 = lolo.bp_a4->dwTexY;
								lolo.dwTIMWidth_3 = lolo.bp_a4->dwTexWidth;
								lolo.dwTIMHeight_3 = lolo.bp_a4->dwTexHeight;
								if(C_00690240(lolo.dwTIMWidth_3) == 0)//plytopd:is power of 2?
									lolo.dwTIMWidth_3 = C_00690270(lolo.dwTIMWidth_3);//plytopd:next power of 2?
								if(C_00690240(lolo.dwTIMHeight_3) == 0)//plytopd:is power of 2?
									lolo.dwTIMHeight_3 = C_00690270(lolo.dwTIMHeight_3);//plytopd:next power of 2?
								lolo.dwTokenIndex = C_00690468(dwIgnoredFlag, &(lolo.bp_30->f_2c[0]), lolo.dwTokenIndex, pToken_MAT->ppToken, lolo.dwTIMX_3, lolo.dwTIMY_3, lolo.dwTIMWidth_3, lolo.dwTIMHeight_3);//[local]parse UV(INT)
								lolo.dwTokenIndex = C_00690468(dwIgnoredFlag, &(lolo.bp_30->f_2c[1]), lolo.dwTokenIndex, pToken_MAT->ppToken, lolo.dwTIMX_3, lolo.dwTIMY_3, lolo.dwTIMWidth_3, lolo.dwTIMHeight_3);//[local]parse UV(INT)
								lolo.dwTokenIndex = C_00690468(dwIgnoredFlag, &(lolo.bp_30->f_2c[2]), lolo.dwTokenIndex, pToken_MAT->ppToken, lolo.dwTIMX_3, lolo.dwTIMY_3, lolo.dwTIMWidth_3, lolo.dwTIMHeight_3);//[local]parse UV(INT)
								lolo.dwTokenIndex = C_00690468(dwIgnoredFlag, &(lolo.bp_30->f_2c[3]), lolo.dwTokenIndex, pToken_MAT->ppToken, lolo.dwTIMX_3, lolo.dwTIMY_3, lolo.dwTIMWidth_3, lolo.dwTIMHeight_3);//[local]parse UV(INT)
							} else {
								lolo.dwTokenIndex = C_00690404((float *)&(lolo.bp_30->f_2c[0]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse UV(FLOAT)
								lolo.dwTokenIndex = C_00690404((float *)&(lolo.bp_30->f_2c[1]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse UV(FLOAT)
								lolo.dwTokenIndex = C_00690404((float *)&(lolo.bp_30->f_2c[2]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse UV(FLOAT)
								lolo.dwTokenIndex = C_00690404((float *)&(lolo.bp_30->f_2c[3]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse UV(FLOAT)
							}
							//parse R0G0B0~R3G3B3
							lolo.dwTokenIndex = C_00690372(&(lolo.bp_30->f_14[0]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse RGB
							lolo.dwTokenIndex = C_00690372(&(lolo.bp_30->f_14[1]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse RGB
							lolo.dwTokenIndex = C_00690372(&(lolo.bp_30->f_14[2]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse RGB
							lolo.dwTokenIndex = C_00690372(&(lolo.bp_30->f_14[3]), lolo.dwTokenIndex, pToken_MAT->ppToken);//[local]parse RGB
						break;
					}//end switch
					for(lolo.i = 1; lolo.i < lolo.dwMatPolygonCount - 1; lolo.i ++)
						lolo.pMaterialDescriptor[lolo.pMatPolygonNo[lolo.i]] = *lolo.bp_30;
					mem_free(lolo.pMatPolygonNo, /*00910CCC*/__FF7FILE__, 0x410);
				}
			}//end for
		}
	}
//00691C4E
	//====---- convert to lists ----====
	C_00695047(1, lolo.pVertex, lolo.pNormal, lolo.dwPolygonCount, lolo.pPolygonDescriptor, lolo.dwMaterialCount, lolo.pMaterialDescriptor, bp18);//plytopd:convert all to lists in "struct tPolygonData"?
	if(bp18) {
		lolo.bp_b8 = lolo.pNormal;
		for(lolo.k = 0; lolo.k < lolo.dwNormalCount; lolo.k ++) {
			C_00699B54(lolo.bp_b8, bp18);//polygon:add "normal" to list #1
			lolo.bp_b8 ++;
		}//end for
	}
	//====---- ----====
	mem_free(lolo.pMaterialDescriptor, /*00910CEC*/__FF7FILE__, 0x42a);
	mem_free(lolo.pPolygonDescriptor, /*00910D0C*/__FF7FILE__, 0x42b);
	mem_free(lolo.pNormal, /*00910D2C*/__FF7FILE__, 0x42c);
	mem_free(lolo.pVertex, /*00910D4C*/__FF7FILE__, 0x42d);
}

//[local]load "POLYGON FILE"[text]
struct tPolygonData *C_00691D99(
	int dwIgnoredFlag/*bp08*/,
	float fScale/*bp0c*/,
	struct t_plytopd_RSD *bp10,
	int dwVertexType/*bp14*/,
	const char *pPath_MAT/*bp18*/,
	const char *pPath_PLY/*bp1c*/,
	const char *pPath_P/*bp20*/
) {
	struct {
		struct t_token_14 *pToken_MAT;//local_3
		struct tPolygonData *local_2;
		struct t_token_14 *pToken_PLY;//local_1
	}lolo;

	lolo.local_2 = 0;
	lolo.pToken_PLY = C_006B39CE(C_006902C7, pPath_PLY);//token:alloc(2)?
	if(lolo.pToken_PLY) {
		lolo.pToken_MAT = C_006B39CE(C_006902C7, pPath_MAT);//token:alloc(2)?
		if(lolo.pToken_MAT) {
			lolo.local_2 = C_006997C9(1, dwVertexType);//polygon:alloc something?
			if(lolo.local_2) {
				C_0069087E(dwIgnoredFlag, 1, fScale, bp10, lolo.local_2, lolo.pToken_PLY, lolo.pToken_MAT);//[local]parse text PLY/MAT?
				C_00699C56(lolo.local_2);//polygon:serialize data?
				C_0069A611(pPath_P, lolo.local_2);//polygon:write "POLYGON FILE"
				C_00699470(lolo.local_2);//polygon:free lists
			}
			C_006B376D(lolo.pToken_MAT);//token:release?
		}
		C_006B376D(lolo.pToken_PLY);//token:release?
	}

	return lolo.local_2;
}

//[local]".A" file content's size
int C_00691E5E(struct t_animationHeader *bp08) {
	int dwContentSize;

	dwContentSize = 0;
	if(bp08)
		dwContentSize = bp08->dwFrameCount * (bp08->dwChannelCount * sizeof(D3DVECTOR) + sizeof(struct t_plytopd_18));

	return dwContentSize;
}

//plytopd:".A":release?
void C_00691E8E(struct t_animationHeader *bp08) {
	if(bp08) {
		if(bp08->f_18)
			mem_free(bp08->f_1c, /*00910D6C*/__FF7FILE__, 0x46f);
		mem_free(bp08->f_14, /*00910D8C*/__FF7FILE__, 0x472);
		mem_free(bp08->f_10, /*00910DAC*/__FF7FILE__, 0x473);
		mem_free(bp08, /*00910DCC*/__FF7FILE__, 0x474);
	}
}

//plytopd:create ".A" object?
struct t_animationHeader *C_00691F03(int dwFrameCount/*bp08*/, int dwChannelCount/*bp0c*/, int dwRotOrder/*bp10*/) {
	struct {
		int local_5;
		struct t_plytopd_8 *local_4;
		unsigned char *local_3;
		int local_2;
		struct t_animationHeader *local_1;
	}lolo;

	lolo.local_1 = (struct t_animationHeader *)mem_calloc(1, sizeof(struct t_animationHeader), /*00910DEC*/__FF7FILE__, 0x47c);
	if(lolo.local_1) {
		lolo.local_1->dwVersion = 1;
		lolo.local_1->dwFrameCount = dwFrameCount;
		lolo.local_1->dwChannelCount = dwChannelCount;
		lolo.local_1->f_0c = dwRotOrder;
		lolo.local_2 = C_00691E5E(lolo.local_1);//[local]".A" file content's size
		lolo.local_1->f_10 = mem_calloc(1, lolo.local_2, /*00910E0C*/__FF7FILE__, 0x488);
		if(lolo.local_1->f_10) {
			lolo.local_1->f_14 = (struct t_plytopd_8 *)mem_calloc(lolo.local_1->dwFrameCount, sizeof(struct t_plytopd_8), /*00910E2C*/__FF7FILE__, 0x48c);
			if(lolo.local_1->f_14) {
				lolo.local_3 = (unsigned char *)lolo.local_1->f_10;
				lolo.local_4 = lolo.local_1->f_14;
				for(lolo.local_5 = 0; lolo.local_5 < lolo.local_1->dwFrameCount; lolo.local_5 ++) {
					lolo.local_4->f_00 = (struct t_plytopd_18 *)lolo.local_3;
					lolo.local_3 += sizeof(struct t_plytopd_18);
					lolo.local_4->f_04 = (LPD3DVECTOR)lolo.local_3;
					lolo.local_3 += lolo.local_1->dwChannelCount * sizeof(D3DVECTOR);
					lolo.local_4 ++;
				}//end for
			}
		}
	}

	return lolo.local_1;
}

//plytopd:".A": set "root_coordinate"?
void C_00692020(int bp08, int dwFrame/*bp0c*/, struct t_plytopd_18 *bp10, struct t_animationHeader *bp14) {
	if(bp14) {
		switch(bp08) {
			case 0: bp14->f_14[dwFrame].f_00->f_TX = bp10->f_TX; break;//TX
			case 1: bp14->f_14[dwFrame].f_00->f_TY = bp10->f_TY; break;//TY
			case 2: bp14->f_14[dwFrame].f_00->f_TZ = bp10->f_TZ; break;//TZ
			case 3: bp14->f_14[dwFrame].f_00->f_RX = bp10->f_RX; break;//RX
			case 4: bp14->f_14[dwFrame].f_00->f_RY = bp10->f_RY; break;//RY
			case 5: bp14->f_14[dwFrame].f_00->f_RZ = bp10->f_RZ; break;//RZ
			case 6: *bp14->f_14[dwFrame].f_00 = *bp10; break;
		}//end switch
	}
}

//plytopd:".A": set channel RX,RY,RZ?
void C_0069210D(int bp08, int dwFrame/*bp0c*/, int dwChannel/*bp10*/, LPD3DVECTOR bp14, struct t_animationHeader *bp18) {
	if(bp18) {
		switch(bp08) {
			case 0: bp18->f_14[dwFrame].f_04[dwChannel].x = bp14->x; break;
			case 1: bp18->f_14[dwFrame].f_04[dwChannel].y = bp14->y; break;
			case 2: bp18->f_14[dwFrame].f_04[dwChannel].z = bp14->z; break;
			case 3: bp18->f_14[dwFrame].f_04[dwChannel] = *bp14; break;
		}//end switch
	}
}

//plytopd:load ".A" file?
struct t_animationHeader *C_006921CE(struct t_file_10 *pLocator/*bp08*/, const char *bp0c) {
	struct {
		int i;//local_7
		struct t_plytopd_8 *local_6;
		unsigned char *local_5;
		struct t_file_18 *local_4;
		int dwSuccess;//local_3
		struct t_animationHeader *local_2;
		int dwContentSize;//local_1
	}lolo;

	lolo.dwSuccess = 0;
	lolo.local_2 = 0;
	lolo.local_4 = file_open0(pLocator, bp0c);
	if(lolo.local_4) {//else 00692326
		lolo.local_2 = (struct t_animationHeader *)file_allocRead(sizeof(struct t_animationHeader), 1, lolo.local_4);
		if(lolo.local_2 && lolo.local_2->dwVersion == 1) {//else 0069231A
			lolo.local_2->f_18 = 0;
			lolo.local_2->f_1c = 0;
			lolo.local_2->f_20 = 0;
			lolo.dwContentSize = C_00691E5E(lolo.local_2);//[local]".A" file content's size
			if(lolo.dwContentSize > 0) {//else 0069231A
				lolo.local_2->f_10 = file_allocRead(lolo.dwContentSize, 1, lolo.local_4);
				if(lolo.local_2->f_10) {//else 0069231A
					lolo.local_2->f_14 = (struct t_plytopd_8 *)mem_calloc(lolo.local_2->dwFrameCount, sizeof(struct t_plytopd_8), /*00910E4C*/__FF7FILE__, 0x4fb);
					if(lolo.local_2->f_14) {//else 0069231A
						lolo.local_5 = (unsigned char *)lolo.local_2->f_10;
						lolo.local_6 = lolo.local_2->f_14;
						for(lolo.i = 0; lolo.i < lolo.local_2->dwFrameCount; lolo.i ++) {
							lolo.local_6->f_00 = (struct t_plytopd_18 *)lolo.local_5;
							lolo.local_5 += sizeof(struct t_plytopd_18);
							lolo.local_6->f_04 = (LPD3DVECTOR)lolo.local_5;
							lolo.local_5 += lolo.local_2->dwChannelCount * sizeof(D3DVECTOR);
							lolo.local_6 ++;
						}//end for
						lolo.dwSuccess = 1;
					}
				}
			}
		}
		file_close(lolo.local_4);
	}
	if(lolo.dwSuccess == 0) {
		C_00691E8E(lolo.local_2);//plytopd:".A":release?
		lolo.local_2 = 0;
	}

	return lolo.local_2;
}

//plytopd:load ".A" file(2)?
struct t_animationHeader *C_00692346(const char *bp08) {
	struct t_file_10 sLocator;

	file_initLocator(0/*READ*/, &sLocator);

	return C_006921CE(&sLocator, bp08);//plytopd:load ".A" file?
}

//plytopd:".A": write file?
int C_0069236E(struct t_animationHeader *bp08, const char *bp0c) {
	struct t_file_18 *local_2;
	int local_1;

	if(C_00674530()) {//rsd:get "use PSX resources" flag
		local_1 = 0;
		if(bp08 && C_00691E5E(bp08) > 0) {//[local]".A" file content's size//else 00692402
			local_2 = file_open(3/*CREATE*/, bp0c);
			if(local_2) {//else 00692402
				if(
					file_write(sizeof(struct t_animationHeader), bp08, local_2) &&
					file_write(C_00691E5E(bp08), bp08->f_10, local_2)//[local]".A" file content's size
				) local_1 = 1;
				file_close(local_2);
			}
		}
	} else {
		local_1 = 1;
	}

	return local_1;
}

//plytopd:scale TX,TY,TZ?
void C_00692412(float fScale/*bp08*/, struct t_animationHeader *bp0c) {
	int i;

	if(bp0c) {
		for(i = 0; i < bp0c->dwFrameCount; i ++) {
			bp0c->f_14[i].f_00->f_TX *= fScale;
			bp0c->f_14[i].f_00->f_TY *= fScale;
			bp0c->f_14[i].f_00->f_TZ *= fScale;
		}//end for
	}
}

//[local]get token index?
int C_006924A6(int bp08, struct t_token_14 *bp0c) {
	int local_2;
	int local_1;

	local_1 = 0;
	for(local_2 = 1; local_2 < 0x10; local_2 ++) {
		if(strcmp(D_00910BA8[local_2], bp0c->ppToken[bp08]) == 0) {
			local_1 = local_2;
			break;
		}
	}//end for

	return local_1;
}

//plytopd:convert ".anm"[TEXT] to ".A"[BIN]
int C_0069254C(const char *szAnmFile/*bp08*/, const char *szAFile/*bp0c*/) {
	struct {
		char bp_204[200];
		float bp_13c;
		char bp_138[200];
		int bp_70;
		int bp_6c;
		int bp_68;
		int bp_64;
		int bp_60;//some debug flag
		int bp_5c;
		unsigned char dwRotOrder[4];//bp_58
		struct t_token_14 *bp_54;
		D3DVECTOR bp_50;
		int dwChannel;//bp_44
		int i;//bp_40
		int dwTokenType;//bp_3c
		int dwFrame;//bp_38
		float fRotResolution;//bp_34
		char *bp_30;
		int dwChannelCount;//bp_2c
		int dwResult;//bp_28
		struct t_animationHeader *bp_24;
		struct t_plytopd_18 bp_20;
		int dwBlockCount;//bp_08
		int dwFrameCount;//bp_04
	}lolo;

	lolo.bp_60 = 0;
	if(C_00674530()) {//rsd:get "use PSX resources" flag//else 00692BEC
		lolo.dwResult = 0;
		lolo.dwFrameCount = 0;
		lolo.fRotResolution = 256.0f;
		lolo.bp_54 = C_006B39CE(0, szAnmFile);//token:alloc(2)?
		if(lolo.bp_54) {//else 00692BC3
			lolo.bp_5c = 0;
			lolo.dwBlockCount = 0;
			//-- look for first ":HEADER_BLOCK" --
			while(lolo.bp_5c < lolo.bp_54->dwTokenCount) {
				lolo.dwTokenType = C_006924A6(lolo.bp_5c, lolo.bp_54);//[local]get token index?
				lolo.bp_5c ++;
				if(lolo.dwTokenType == 1) {//":HEADER_BLOCK"
					lolo.dwBlockCount = C_006B39FA(lolo.bp_5c, lolo.bp_54);//token:get integer?
					lolo.bp_5c ++;
					break;
				}
			}//end while
			//-- --
			if(lolo.dwBlockCount > 0) {//else 00692BB5
				for(lolo.i = 0; lolo.i < lolo.dwBlockCount; lolo.i ++) {
					lolo.dwTokenType = C_006924A6(lolo.bp_5c, lolo.bp_54);//[local]get token index?
					lolo.bp_5c ++;
					switch(lolo.dwTokenType) {
						case 1/*":HEADER_BLOCK"*/: lolo.dwBlockCount = C_006B39FA(lolo.bp_5c, lolo.bp_54); break;//token:get integer?
						case 4/*":FRAMES"*/: lolo.dwFrameCount = C_006B39FA(lolo.bp_5c, lolo.bp_54); break;//token:get integer?
						case 5/*":CHANNELS"*/: lolo.dwChannelCount = C_006B39FA(lolo.bp_5c, lolo.bp_54); break;//token:get integer?
						case 6/*":ROTATION_ORDER"*/:
							lolo.bp_30 = lolo.bp_54->ppToken[lolo.bp_5c];
							*(int *)lolo.dwRotOrder = 0;//!!! can do better
							for(lolo.bp_64 = 0; lolo.bp_64 < 3; lolo.bp_64 ++) {
								switch(lolo.bp_30[lolo.bp_64]) {
									case 'X': case 'x': lolo.dwRotOrder[lolo.bp_64] = 0; break;
									case 'Y': case 'y': lolo.dwRotOrder[lolo.bp_64] = 1; break;
									case 'Z': case 'z': lolo.dwRotOrder[lolo.bp_64] = 2; break;
								}//end switch
							}
						break;
						case 7/*":ROTATE_RESOLUTION"*/: lolo.fRotResolution = C_006B3A3A(lolo.bp_5c, lolo.bp_54); break;//token:get float?
					}//end switch
					lolo.bp_5c ++;
				}//end for
				if(lolo.dwFrameCount  > 0 && lolo.dwChannelCount >= 0 && lolo.fRotResolution > 0.0f) {//else 00692B98
					lolo.bp_24 = C_00691F03(lolo.dwFrameCount, lolo.dwChannelCount, *(int *)lolo.dwRotOrder);//plytopd:create ".A" object?
					if(lolo.bp_24) {//else 00692B96
						//-- try parse "root_coordinate" --
						lolo.bp_6c = 1;
						lolo.dwTokenType = C_006924A6(lolo.bp_5c, lolo.bp_54);//[local]get token index?
						if(lolo.dwTokenType == 9)/*"root_coordinate"*/
							lolo.bp_5c ++;
						else
							lolo.bp_6c = 0;
						while(lolo.bp_6c && lolo.bp_5c < lolo.bp_54->dwTokenCount) {
							lolo.dwTokenType = C_006924A6(lolo.bp_5c, lolo.bp_54);//[local]get token index?
							lolo.bp_5c ++;
							switch(lolo.dwTokenType) {
								case 0xa/*":TX"*/: lolo.bp_68 = 0; break;
								case 0xb/*":TY"*/: lolo.bp_68 = 1; break;
								case 0xc/*":TZ"*/: lolo.bp_68 = 2; break;
								case 0xd/*":RX"*/: lolo.bp_68 = 3; break;
								case 0xe/*":RY"*/: lolo.bp_68 = 4; break;
								case 0xf/*":RZ"*/: lolo.bp_68 = 5; break;
								default:
									lolo.bp_6c = 0;
									lolo.bp_5c --;
							}//end switch
							if(lolo.bp_6c) {//else 00692993
								for(lolo.dwFrame = 0; lolo.dwFrame < lolo.dwFrameCount; lolo.dwFrame ++) {
									switch(lolo.bp_68) {
										case 0://TX
											lolo.bp_20.f_TX = C_006B3A3A(lolo.bp_5c, lolo.bp_54);//token:get float?
										break;
										case 1://TY
											lolo.bp_20.f_TY = C_006B3A3A(lolo.bp_5c, lolo.bp_54);//token:get float?
										break;
										case 2://TZ
											lolo.bp_20.f_TZ = C_006B3A3A(lolo.bp_5c, lolo.bp_54);//token:get float?
										break;
										case 3://RX
											lolo.bp_20.f_RX = C_006B3A3A(lolo.bp_5c, lolo.bp_54);//token:get float?
											lolo.bp_20.f_RX = (lolo.bp_20.f_RX / lolo.fRotResolution) * 360.0f;
										break;
										case 4://RY
											lolo.bp_20.f_RY = C_006B3A3A(lolo.bp_5c, lolo.bp_54);//token:get float?
											lolo.bp_20.f_RY = (lolo.bp_20.f_RY / lolo.fRotResolution) * 360.0f;
										break;
										case 5://RZ
											lolo.bp_20.f_RZ = C_006B3A3A(lolo.bp_5c, lolo.bp_54);//token:get float?
											lolo.bp_20.f_RZ = (lolo.bp_20.f_RZ / lolo.fRotResolution) * 360.0f;
										break;
									}//end switch
									C_00692020(lolo.bp_68, lolo.dwFrame, &lolo.bp_20, lolo.bp_24);//plytopd:".A": set "root_coordinate"?
									lolo.bp_5c ++;
								}//end for
							}
						}//end while
						//-- --
						for(lolo.dwChannel = 0; lolo.dwChannel < lolo.dwChannelCount; lolo.dwChannel ++) {
							//-- --
							if(lolo.bp_60) {
								sprintf(lolo.bp_138, /*00910EFC*/"%d %s \n", lolo.dwChannel, lolo.bp_54->ppToken[lolo.bp_5c]);
								OutputDebugString(lolo.bp_138);
							}
							//-- --
							lolo.bp_5c ++;
							lolo.bp_70 = 1;
							while(lolo.bp_70 && lolo.bp_5c < lolo.bp_54->dwTokenCount) {
								lolo.dwTokenType = C_006924A6(lolo.bp_5c, lolo.bp_54);//[local]get token index?
								lolo.bp_5c ++;
								switch(lolo.dwTokenType) {
									case 0xd/*":RX"*/: lolo.bp_68 = 0; break;
									case 0xe/*":RY"*/: lolo.bp_68 = 1; break;
									case 0xf/*":RZ"*/: lolo.bp_68 = 2; break;
									default:
										lolo.bp_70 = 0;
										lolo.bp_5c --;
								}//end switch
								if(lolo.bp_70) {//else 00692B65
									for(lolo.dwFrame = 0; lolo.dwFrame < lolo.dwFrameCount; lolo.dwFrame ++) {
										switch(lolo.bp_68) {
											case 0://RX
												lolo.bp_13c = C_006B3A3A(lolo.bp_5c, lolo.bp_54);//token:get float?
												lolo.bp_50.x = (lolo.bp_13c / lolo.fRotResolution) * 360.0f;
											break;
											case 1://RY
												lolo.bp_13c = C_006B3A3A(lolo.bp_5c, lolo.bp_54);//token:get float?
												lolo.bp_50.y = (lolo.bp_13c / lolo.fRotResolution) * 360.0f;
											break;
											case 2://RZ
												lolo.bp_13c = C_006B3A3A(lolo.bp_5c, lolo.bp_54);//token:get float?
												lolo.bp_50.z = (lolo.bp_13c / lolo.fRotResolution) * 360.0f;
											break;
										}//end switch
										C_0069210D(lolo.bp_68, lolo.dwFrame, lolo.dwChannel, &lolo.bp_50, lolo.bp_24);//plytopd:".A": set channel RX,RY,RZ?
										lolo.bp_5c ++;
									}//end for
								}
							}//end while
						}//end for
						//-- save as ".A" file --
						if(C_0069236E(lolo.bp_24, szAFile))//plytopd:".A": write file?
							lolo.dwResult = 1;
						//-- --
						C_00691E8E(lolo.bp_24);//plytopd:".A":release?
					}
				} else if(lolo.fRotResolution <= 0.0f) {
					dx_dbg_puts(/*00910F00*/"INVALID ANIMATION DEGREE RESOLUTION \n");
				}
			}
			C_006B376D(lolo.bp_54);//token:release?
		} else {
			sprintf(lolo.bp_204, /*00910F28*/"ERROR: COULD NOT LOAD ANIMATION FILE %s\n", szAnmFile);
			dx_dbg_puts(lolo.bp_204);
		}
	} else {
		lolo.dwResult = 1;
	}

	return lolo.dwResult;
}

//[local]release elements name
void C_00692C85(int dwCount/*bp08*/, char **bp0c) {
	int i;

	if(bp0c) {
		for(i = 0; i < dwCount; i ++) {
			mem_free(bp0c[i], /*00910F54*/__FF7FILE__, 0x6ed);
			bp0c[i] = 0;
		}//end for
		mem_free(bp0c, /*00910F74*/__FF7FILE__, 0x6f1);
	}
}

//plytopd:release skeleton
void C_00692CEE(struct tSkeleton *bp08) {
	struct {
		struct t_plytopd_08_bis *local_4;
		int j;//local_3
		int i;//local_2
		struct tBone *local_1;
	}lolo;

	if(bp08) {
		C_0069B131(&(bp08->f_1c));//list:free list[3]?
		lolo.local_1 = bp08->pBone;
		if(bp08->pBone) {//else 00692E2E
			for(lolo.i = 0; lolo.i < bp08->dwBoneCount; lolo.i ++) {
				if(lolo.local_1->f_18) {//else 00692DC0
					lolo.local_4 = lolo.local_1->f_18;
					for(lolo.j = 0; lolo.j < lolo.local_1->dwRSDCount; lolo.j ++) {
						if(bp08->f_20) {
							C_0067466D(lolo.local_4->f_04, bp08->f_20);//rsd:release some object
							lolo.local_4->f_04 = 0;
						}
						lolo.local_4 ++;
					}//end for
					mem_free(lolo.local_1->f_18, /*00910F94*/__FF7FILE__, 0x717);
				}
				C_00692C85(lolo.local_1->dwRSDCount, lolo.local_1->ppbRSDName);//[local]release elements name
				mem_free(lolo.local_1->pbParentName, /*00910FB4*/__FF7FILE__, 0x71b);
				mem_free(lolo.local_1->pbName, /*00910FD4*/__FF7FILE__, 0x71c);
				lolo.local_1 ++;
			}//end for
			mem_free(bp08->pBone, /*00910FF4*/__FF7FILE__, 0x721);
		}
		mem_free(bp08, /*00911014*/__FF7FILE__, 0x724);
	}
}

//plytopd:allocate skeleton
struct tSkeleton *C_00692E48(int dwBoneCount/*bp08*/) {
	struct {
		int dwError;//local_2
		struct tSkeleton *pSkeleton;//local_1
	}lolo;

	lolo.dwError = 1;
	lolo.pSkeleton = (struct tSkeleton *)mem_calloc(1, sizeof(struct tSkeleton), /*00911034*/__FF7FILE__, 0x72e);
	if(lolo.pSkeleton) {
		lolo.pSkeleton->f_00 = 1;
		lolo.pSkeleton->f_04 = 1;
		lolo.pSkeleton->dwBoneCount = dwBoneCount;
		lolo.pSkeleton->pBone = (struct tBone *)mem_calloc(dwBoneCount, sizeof(struct tBone), /*00911054*/__FF7FILE__, 0x737);
		if(lolo.pSkeleton->pBone)
			lolo.dwError = 0;
	}
	if(lolo.dwError) {
		C_00692CEE(lolo.pSkeleton);//plytopd:release skeleton
		lolo.pSkeleton = 0;
	}

	return lolo.pSkeleton;
}

//plytopd:load ".HRC" file?
struct tSkeleton *C_00692EE1(struct t_file_10 *pLocator/*bp08*/, const char *szDir/*bp0c*/, const char *szFileName/*bp10*/) {
	struct {
		struct tBone *bp_fc;
		int j_1;//bp_f8
		int j_0;//bp_f4
		struct tBone *pBone;//bp_f0
		int dwTokenIndex;//bp_ec
		int dwHasError;//bp_e8
		char bp_e4[200];
		struct t_token_14 *bp_1c;
		int i;//bp_18
		int bp_14;
		struct tSkeleton *pSkeleton;//bp_10
		int bp_0c;
		int dwBoneCount;//bp_08
		int dwBlockCount;//bp_04
	}lolo;

	lolo.pSkeleton = 0;
	//-- --
	lolo.bp_0c = 0;
	if(szDir)
		lolo.bp_0c = C_006901DD(pLocator, szDir, lolo.bp_e4);//direct:set some current path?
	//-- --
	lolo.dwHasError = 1;
	lolo.bp_1c = C_006B37B7(C_006902C7, pLocator, szFileName);//token:alloc?
	if(lolo.bp_1c) {//else 006934B1
		lolo.dwTokenIndex = 0;
		lolo.dwBlockCount = 0;
		//-- look for first ":HEADER_BLOCK" --
		while(lolo.dwTokenIndex < lolo.bp_1c->dwTokenCount) {
			lolo.bp_14 = C_006924A6(lolo.dwTokenIndex, lolo.bp_1c);//[local]get token index?
			lolo.dwTokenIndex ++;
			if(lolo.bp_14 == 1) {//":HEADER_BLOCK"
				lolo.dwBlockCount = C_006B39FA(lolo.dwTokenIndex, lolo.bp_1c);//token:get integer?
				lolo.dwTokenIndex ++;
				break;
			}
		}//end while
		//-- --
		if(lolo.dwBlockCount > 0) {//else 006934A5
			for(lolo.i = 0; lolo.i < lolo.dwBlockCount; lolo.i ++) {
				lolo.bp_14 = C_006924A6(lolo.dwTokenIndex, lolo.bp_1c);//[local]get token index?
				lolo.dwTokenIndex ++;
				switch(lolo.bp_14) {
					case 1/*":HEADER_BLOCK"*/: lolo.dwBlockCount = C_006B39FA(lolo.dwTokenIndex, lolo.bp_1c); break;//token:get integer?
					case 5/*":CHANNELS"*/:
						 lolo.dwBoneCount = C_006B39FA(lolo.dwTokenIndex, lolo.bp_1c);//token:get integer?
						 if(lolo.dwBoneCount == 0)
							 lolo.dwBoneCount = 1;
					break;
					case 8/*":BONES"*/:
						 lolo.dwBoneCount = C_006B39FA(lolo.dwTokenIndex, lolo.bp_1c);//token:get integer?
						 if(lolo.dwBoneCount == 0)
							 lolo.dwBoneCount = 1;
					break;
				}//end switch
				lolo.dwTokenIndex ++;
			}//end for 
			if(lolo.dwBoneCount > 0) {//else 006934A5
				lolo.pSkeleton = C_00692E48(lolo.dwBoneCount);//plytopd:allocate skeleton
				if(lolo.pSkeleton) {//else 006934A5
					lolo.dwHasError = 0;
					lolo.pBone = lolo.pSkeleton->pBone;
					for(lolo.i = 0; lolo.i < lolo.dwBoneCount; lolo.i ++) {
						//-- name --
						lolo.pBone->pbName = mem_strdup(C_006B3A7A(lolo.dwTokenIndex, lolo.bp_1c));//token:get token?
						lolo.dwTokenIndex ++;
						//-- parent's name --
						lolo.pBone->pbParentName = mem_strdup(C_006B3A7A(lolo.dwTokenIndex, lolo.bp_1c));//token:get token?
						lolo.dwTokenIndex ++;
						//-- length --
						lolo.pBone->fLength = C_006B3A3A(lolo.dwTokenIndex, lolo.bp_1c);//token:get float?
						lolo.pBone->fLength = -lolo.pBone->fLength;
						lolo.dwTokenIndex ++;
						//-- --
						lolo.pBone->dwRSDCount = C_006B39FA(lolo.dwTokenIndex, lolo.bp_1c);//token:get integer?
						lolo.dwTokenIndex ++;
						if(lolo.pBone->dwRSDCount > 0) {//else 006932B4
							lolo.pBone->f_18 = (struct t_plytopd_08_bis *)mem_calloc(lolo.pBone->dwRSDCount, sizeof(struct t_plytopd_08_bis), /*00911074*/__FF7FILE__, 0x7bc);
							lolo.pBone->ppbRSDName = (char **)mem_calloc(lolo.pBone->dwRSDCount, sizeof(char *), /*00911094*/__FF7FILE__, 0x7bd);
							if(lolo.pBone->f_18 && lolo.pBone->ppbRSDName) {//else 006932A8
								for(lolo.j_0 = 0; lolo.j_0 < lolo.pBone->dwRSDCount; lolo.j_0 ++) {
									lolo.pBone->ppbRSDName[lolo.j_0] = mem_strdup(C_006B3A7A(lolo.dwTokenIndex, lolo.bp_1c));//token:get token?
									lolo.dwTokenIndex ++;
								}//end for
								//goto 006932B4
							} else {
								lolo.dwHasError = 1;
								break;
							}
						}
						lolo.pBone ++;
					}//end for
					//-- set parent's index --
					lolo.pBone = lolo.pSkeleton->pBone;
					for(lolo.i = 0; lolo.i < lolo.dwBoneCount; lolo.i ++) {
						if(strcmp(lolo.pBone->pbParentName, D_00910BE8) == 0) {
							lolo.pBone->dwParentIndex = -1;//means "root"
							//goto 00693491
						} else {
							lolo.bp_fc = lolo.pSkeleton->pBone;
							for(lolo.j_1 = 0; lolo.j_1 < lolo.dwBoneCount; lolo.j_1 ++) {
								if(strcmp(lolo.pBone->pbParentName, lolo.bp_fc->pbName) == 0) {
									lolo.pBone->dwParentIndex = lolo.j_1;
									break;
								}
								lolo.bp_fc ++;
							}//end for
						}
						lolo.pBone ++;
					}//end for
					//-- --
				}
			}
		}
		C_006B376D(lolo.bp_1c);//token:release?
	}
	if(lolo.dwHasError) {
		C_00692CEE(lolo.pSkeleton);//plytopd:release skeleton
		lolo.pSkeleton = 0;
	}
	//-- --
	if(szDir && lolo.bp_0c)
		C_006901DD(pLocator, lolo.bp_e4, 0);//direct:set some current path?
	//-- --

	return lolo.pSkeleton;
}

//plytopd:load ".HRC" file(2)?
struct tSkeleton *C_006934F5(const char *szDir/*bp08*/, const char *szFileName/*bp0c*/) {
	struct t_file_10 sLocator;

	file_initLocator(0/*READ*/, &sLocator);

	return C_00692EE1(&sLocator, szDir, szFileName);//plytopd:load ".HRC" file?
}

//[local][recursive]
int C_00693521(int bp08, struct tSkeleton *bp0c) {
	struct {
		int local_7;
		struct tBone *local_6;
		short local_5[2];
		int i;//local_4
		struct tBone *local_3;
		void *local_2;
		int local_1;
	}lolo;

	lolo.local_1 = 0;
	if(bp0c) {//else 00693717
		lolo.local_3 = bp0c->pBone;
		lolo.local_6 = &(bp0c->pBone[bp08]);
		for(lolo.i = 0; lolo.i < bp0c->dwBoneCount; lolo.i ++) {
			lolo.local_7 = 0;
			if(lolo.local_3->pbParentName && lolo.local_6->pbName) {//else 006935F6
				if(strcmp(lolo.local_3->pbParentName, lolo.local_6->pbName) == 0)
					lolo.local_7 = 1;
			} else if(lolo.local_3->dwParentIndex == bp08) {
				lolo.local_7 = 1;
			}
			if(lolo.local_7) {//else 00693709
				//-- debug info --
				if(bp0c->dwDebugMode) {//else 00693678
					OutputDebugString("PUSH \n");
					if(lolo.local_3->pbName) {
						sprintf(D_00DB2C10, "CHILD: %d %s \n", lolo.i, lolo.local_3->pbName);
						OutputDebugString(D_00DB2C10);
					} else {
						sprintf(D_00DB2C10, "CHILD: %d \n", lolo.i);
						OutputDebugString(D_00DB2C10);
					}
				}
				//-- "PUSH" --
				lolo.local_5[0] = 1;
				lolo.local_5[1] = lolo.i;
				lolo.local_2 = *(void **)lolo.local_5;
				C_0069B1CF(lolo.local_2, bp0c->f_1c);//list:add element(2)?
				//-- debug info --
				if(C_00693521(lolo.i, bp0c) == 0 && bp0c->dwDebugMode)//[local][recursive]
					OutputDebugString("END \n");
				if(bp0c->dwDebugMode)
					OutputDebugString("POP \n");
				//-- "POP" --
				lolo.local_5[0] = 2;
				lolo.local_5[1] = lolo.i;
				lolo.local_2 = *(void **)lolo.local_5;
				C_0069B1CF(lolo.local_2, bp0c->f_1c);//list:add element(2)?
				//-- --
				lolo.local_1 = 1;
			}
			lolo.local_3 ++;
		}//end for
	}

	return lolo.local_1;
}

//[local]apply scale factor to skeleton
void C_0069371E(float fScaling/*bp08*/, struct tSkeleton *bp0c) {
	int i;

	if(bp0c) {
		for(i = 0; i < bp0c->dwBoneCount; i ++)
			bp0c->pBone[i].fLength *= fScaling;
	}
}

//[local]
void C_0069376E(struct tPolygonData *bp08) {
	struct {
		struct tRenderState *local_2;
		int i;//local_1
	}lolo;

	if(bp08) {
		for(lolo.i = 0; lolo.i < bp08->f_30; lolo.i ++) {
			lolo.local_2 = &(bp08->f_68[lolo.i]);
			if(lolo.local_2) {
				C_00687AB1(lolo.local_2->f_14);//dx_graph:registry.clean "struct tTextureObj *"
				lolo.local_2->f_14 = 0;
			}
		}//end for
	}
}

//plytopd:init blend modes(2)?
void C_006937CD(struct t_rsd_08 *bp08, struct tPolygonData *bp0c, struct t_aa0 *_p10) {
	struct {
		struct tRenderState *local_2;
		int i;//local_1
	}lolo;

	if(bp08 && bp0c) {
		for(lolo.i = 0; lolo.i < bp0c->f_30; lolo.i ++) {
			lolo.local_2 = &(bp0c->f_68[lolo.i]);
			if(lolo.local_2)
				C_00694C80(1, bp08->dwBlendMode, lolo.local_2);//plytopd:init blend mode?
		}//end for
	}
}

//plytopd:set alpha related info?
void C_0069382E(struct tTexHeader *bp08, struct tRenderState *bp0c) {
	if(bp08 && bp0c) {
		bp08->f_c4 = bp0c->dwBlendAlpha;
		bp08->dwBlendMode = bp0c->dwBlendMode;
	}
}

//plytopd:texture related?
void C_0069385D(struct t_rsd_74 *bp08, int dwTextureCount/*bp0c*/, struct tTexHeader **bp10, struct tPolygonData *bp14, struct t_aa0 *bp18) {
	struct {
		struct tTexHeader *local_3;
		struct tRenderState *local_2;
		int i;//local_1
	}lolo;

	if(bp14 && bp10) {
		for(lolo.i = 0; lolo.i < bp14->f_30; lolo.i ++) {
			lolo.local_2 = &(bp14->f_68[lolo.i]);
			if(
				lolo.local_2 &&
				(lolo.local_2->f_08 & BIT(G_DRV_STATE_01)) &&
				lolo.local_2->dwTextureIndex < dwTextureCount
			) {
				lolo.local_3 = bp10[lolo.local_2->dwTextureIndex];
				C_0069382E(lolo.local_3, lolo.local_2);//plytopd:set alpha related info?
				lolo.local_2->f_14 = C_00688AA9(bp08, lolo.local_3, bp18);//dx_graph:allocate "struct tTextureObj"(2)
			}
		}//end for
	}
}

//plytopd:load ".RSD" files?
void C_00693902(const char *szDir/*bp08*/, struct tSkeleton *bp0c, struct t_rsd_74 *bp10, struct t_aa0 *bp14) {
	struct {
		struct t_rsd_0c *local_189;
		struct t_plytopd_08_bis *local_188;
		int j;//local_187
		char local_186[200];
		short local_136[2];
		void *local_135;
		char local_134[200];
		int dwIsRootChild;//local_84
		char local_83[200];
		int i;//local_33
		struct tBone *pBone;//local_32
		int local_31;
		int dwRootChildCount;//local_30
		struct t_rsd_74 local_29;
	}lolo;

	//-- --
	if(bp10 == 0) {
		C_0067455E(&lolo.local_29);//rsd:init with blend mode 4?
		bp10 = &lolo.local_29;
	}
	//-- --
	if(bp0c) {
		//-- --
		lolo.local_31 = 0;
		if(szDir)
			lolo.local_31 = C_006901DD(&(bp10->f_40), szDir, lolo.local_83);//direct:set some current path?
		//-- --
		bp0c->f_20 = bp14;
		bp0c->dwRSDFlags = bp10->dwRSDFlags;
		//-- count root children --
		lolo.dwRootChildCount = 0;
		lolo.pBone = bp0c->pBone;
		for(lolo.i = 0; lolo.i < bp0c->dwBoneCount; lolo.i ++) {
			if(lolo.pBone->pbParentName) {
				if(strcmp(lolo.pBone->pbParentName, D_00910BE8) == 0)
					lolo.dwRootChildCount ++;
			} else if(lolo.pBone->dwParentIndex == -1) {
				lolo.dwRootChildCount ++;
			}
			lolo.pBone ++;
		}//end for
		bp0c->dwRootChildCount = lolo.dwRootChildCount;
		//-- --
		C_0069371E(bp10->fScaling, bp0c);//[local]apply scale factor to skeleton
		//-- --
		if(bp0c->dwRootChildCount > 0) {//else 00693DE5
			bp0c->f_1c = C_0069B0B0(0);//list:create list[2]?
			if(bp0c->f_1c) {//else 00693DE5
				//-- make some list with children --
				lolo.dwRootChildCount = 0;
				lolo.pBone = bp0c->pBone;
				for(lolo.i = 0; lolo.i < bp0c->dwBoneCount; lolo.i ++) {
					lolo.dwIsRootChild = 0;
					if(lolo.pBone->pbParentName) {
						if(strcmp(lolo.pBone->pbParentName, D_00910BE8) == 0)
							lolo.dwIsRootChild = 1;
					} else if(lolo.pBone->dwParentIndex == -1) {
						lolo.dwIsRootChild = 1;
					}
					if(lolo.dwIsRootChild) {//else 00693CC5
						//-- debug info --
						if(bp0c->dwDebugMode) {//else 00693C37
							if(lolo.pBone->pbName) {
								sprintf(lolo.local_134, "ROOT CHILD: %d %s \n", lolo.i, lolo.pBone->pbName);
								OutputDebugString(lolo.local_134);
							} else {
								sprintf(lolo.local_134, "ROOT CHILD: %d \n", lolo.i);
								OutputDebugString(lolo.local_134);
							}
						}
						//-- "PUSH" --
						lolo.local_136[0] = 1;
						lolo.local_136[1] = lolo.i;
						lolo.local_135 = *(void **)lolo.local_136;
						C_0069B1CF(lolo.local_135, bp0c->f_1c);//list:add element(2)?
						//-- --
						C_00693521(lolo.i, bp0c);//[local][recursive]
						//-- "POP" --
						lolo.local_136[0] = 2;
						lolo.local_136[1] = lolo.i;
						lolo.local_135 = *(void **)lolo.local_136;
						C_0069B1CF(lolo.local_135, bp0c->f_1c);//list:add element(2)?
						//-- --
						lolo.dwRootChildCount ++;
					}
					lolo.pBone ++;
				}//end for
				//-- load RSD files --
				lolo.pBone = bp0c->pBone;
				for(lolo.i = 0; lolo.i < bp0c->dwBoneCount; lolo.i ++) {
					for(lolo.j = 0; lolo.j < lolo.pBone->dwRSDCount; lolo.j ++) {
						if(lolo.pBone->f_18) {//else 00693DD2
							lolo.local_188 = &(lolo.pBone->f_18[lolo.j]);
							if(lolo.pBone->ppbRSDName) {//else 00693DD2
								sprintf(lolo.local_186, "%s.%s", lolo.pBone->ppbRSDName[lolo.j], /*"RSD"*/D_00910BF8);
								lolo.local_189 = 0;
								if(bp10->f_3c)
									lolo.local_189 = C_00674A0A(bp10, lolo.local_186, bp14);//rsd:load rsd data(2)?
								if(lolo.local_189)
									lolo.local_188->f_04 = lolo.local_189;
							}
						}
					}//end for
					lolo.pBone ++;
				}//end for
				//-- --
			}
		}
		//-- --
		if(szDir && lolo.local_31)
			C_006901DD(&(bp10->f_40), lolo.local_83, 0);//direct:set some current path?
		//-- --
	}
}

//plytopd:set skeleton "active"?
void C_00693E0D(int dwActive/*bp08*/, struct tSkeleton *bp0c) {
	struct {
		int j;//local_4
		struct t_plytopd_08_bis *local_3;
		int i;//local_2
		struct tBone *pBone;//local_1
	}lolo;

	if(bp0c) {
		lolo.pBone = bp0c->pBone;
		for(lolo.i = 0; lolo.i < bp0c->dwBoneCount; lolo.i ++) {
			if(lolo.pBone->dwRSDCount > 0 && lolo.pBone->f_18) {//else 00693EA9
				lolo.local_3 = lolo.pBone->f_18;
				for(lolo.j = 0; lolo.j < lolo.pBone->dwRSDCount; lolo.j ++) {
					if(lolo.local_3->f_04 && lolo.local_3->f_04->f_04)
						lolo.local_3->f_04->f_04->dwActive = dwActive;
					lolo.local_3 ++;
				}//end for
			}
			lolo.pBone ++;
		}//end for
	}
}

int __00693EBB(int bp08, struct tSkeleton *bp0c, struct t_plytopd_local_unknown *bp10) {
	struct {
		struct t_plytopd_08_bis *local_3;
		struct tBone *pBone;//local_2
		int dwSuccess;//local_1
	}lolo;

	lolo.dwSuccess = 0;
	if(bp0c && bp08 < bp0c->dwBoneCount) {
		lolo.pBone = &(bp0c->pBone[bp08]);
		if(lolo.pBone->dwRSDCount > 0) {
			lolo.local_3 = lolo.pBone->f_18;
			if(lolo.local_3 && lolo.local_3->f_04) {
				bp10->f_00 = C_0067C9BE(0/*world?*/, lolo.local_3->f_04->f_04->f_40);//dx_mat:get "global" matrix
				bp10->f_04 = lolo.local_3->f_04->f_04->f_30;
				lolo.dwSuccess = 1;
			}
		}
	}

	return lolo.dwSuccess;
}

//[local]release TIM info from "struct t_plytopd_RSD *"
void C_00693F47(struct t_plytopd_RSD *bp08) {
	int i;

	if(bp08) {
		if(bp08->f_14) {//else 00693FA7
			for(i = 0; i < bp08->dw_NTEX; i ++)
				C_00696FBA(bp08->f_14[i]);//polygon.tim:release "struct t_tim_info"
			mem_free(bp08->f_14, /*00911118*/__FF7FILE__, 0x9cf);
		}
		bp08->f_14 = 0;
	}
}

//plytopd:clean object
void C_00693FB5(struct t_plytopd_RSD *bp08) {
	struct {
		int local_2;
		int local_1;
	}lolo;

	if(bp08) {
		if(bp08->f_20) {//else 00694030
			for(lolo.local_2 = 0; lolo.local_2 < bp08->f_1c; lolo.local_2 ++) {
				C_0069376E(bp08->f_20[lolo.local_2]);//[local]
				C_006997B6(bp08->f_20[lolo.local_2]);//polygon:release data(+lists)
			}//end for
			mem_free(bp08->f_20, /*00911138*/__FF7FILE__, 0x9e5);
		}
		if(bp08->f_18) {//00694086
			for(lolo.local_1 = 0; lolo.local_1 < bp08->dw_NTEX; lolo.local_1 ++)
				C_00688B95(bp08->f_18[lolo.local_1]);//dx_graph:registry.clean "struct tTexHeader *"
			mem_free(bp08->f_18, /*00911158*/__FF7FILE__, 0x9ef);
		}
		C_00693F47(bp08);//[local]release TIM info from "struct t_plytopd_RSD *"
		if(bp08->ppb_TEX) {//else 006940F2
			for(lolo.local_1 = 0; lolo.local_1 < bp08->dw_NTEX; lolo.local_1 ++)
				mem_free(bp08->ppb_TEX[lolo.local_1], /*00911178*/__FF7FILE__, 0x9f8);
			mem_free(bp08->ppb_TEX, /*00911198*/__FF7FILE__, 0x9fb);
		}
		mem_free(bp08->p_GRP, /*009111B8*/__FF7FILE__, 0x9fe);
		mem_free(bp08->p_MAT, /*009111D8*/__FF7FILE__, 0x9ff);
		mem_free(bp08->p_PLY, /*009111F8*/__FF7FILE__, 0xa00);
		mem_free(bp08, /*00911218*/__FF7FILE__, 0xa02);
	}
}

//plytopd:parse "RSD" file?
struct t_plytopd_RSD *C_00694156(struct t_file_10 *pLocator/*bp08*/, char const *bp0c) {
	struct {
		char *local_59;
		int local_58;
		int dwTokenIndex;//local_57
		struct t_token_14 *local_56;
		int local_55;
		int i;//local_54
		char *local_53;
		int dwFailed;//local_52
		struct t_plytopd_RSD *local_51;
		char local_50[200];
	}lolo;

	lolo.dwFailed = 1;
	lolo.local_51 = (struct t_plytopd_RSD *)mem_calloc(1, sizeof(struct t_plytopd_RSD), /*00911238*/__FF7FILE__, 0xa0d);
	if(lolo.local_51) {//else 00694697
		lolo.dwFailed = 0;
		lolo.dwTokenIndex = 0;
		lolo.local_56 = C_006B37B7(C_006902C7, pLocator, bp0c);//token:alloc?
		if(lolo.local_56) {//else 0069468D
			//ID "@RSD940102"[ignored]
			lolo.dwTokenIndex ++;
			//PLY file name
			lolo.local_53 = C_006B3A7A(lolo.dwTokenIndex, lolo.local_56);//token:get token?
			if(lolo.local_53[0]) {//else 00694247
				lolo.local_55 = C_006B362E('=', lolo.local_53);//token:first char in string?
				if(lolo.local_55 >= 0)//else 00694247
					lolo.local_51->p_PLY = mem_strdup(lolo.local_53 + 1 + lolo.local_55);
			}
			lolo.dwTokenIndex ++;
			//MAT file name
			lolo.local_53 = C_006B3A7A(lolo.dwTokenIndex, lolo.local_56);//token:get token?
			if(lolo.local_53[0]) {//else 006942C1
				lolo.local_55 = C_006B362E('=', lolo.local_53);//token:first char in string?
				if(lolo.local_55 >= 0)//else 006942C1
					lolo.local_51->p_MAT = mem_strdup(lolo.local_53 + 1 + lolo.local_55);
			}
			lolo.dwTokenIndex ++;
			//GRP file name
			lolo.local_53 = C_006B3A7A(lolo.dwTokenIndex, lolo.local_56);//token:get token?
			if(lolo.local_53[0]) {//else 0069433B
				lolo.local_55 = C_006B362E('=', lolo.local_53);//token:first char in string?
				if(lolo.local_55 >= 0)//else 0069433B
					lolo.local_51->p_GRP = mem_strdup(lolo.local_53 + 1 + lolo.local_55);
			}
			lolo.dwTokenIndex ++;
			//# of textures
			lolo.local_53 = C_006B3A7A(lolo.dwTokenIndex, lolo.local_56);//token:get token?
			if(lolo.local_53[0]) {//else 006943B5
				lolo.local_55 = C_006B362E('=', lolo.local_53);//token:first char in string?
				if(lolo.local_55 >= 0) {//else 006943B5
					lolo.local_51->dw_NTEX = atoi(lolo.local_53 + 1 + lolo.local_55);
				}
			}
			lolo.dwTokenIndex ++;
			//TIM files names
			if(lolo.local_51->dw_NTEX > 0) {//else 00694648
				lolo.local_51->ppb_TEX = (char **)mem_calloc(lolo.local_51->dw_NTEX, sizeof(char *), /*00911258*/__FF7FILE__, 0xa53);
				lolo.local_51->f_14 = (struct t_tim_info **)mem_calloc(lolo.local_51->dw_NTEX, sizeof(struct t_tim_info *), /*00911278*/__FF7FILE__, 0xa54);
				lolo.local_51->f_18 = (struct tTexHeader **)mem_calloc(lolo.local_51->dw_NTEX, sizeof(struct tTexHeader *), /*00911298*/__FF7FILE__, 0xa55);
				if(lolo.local_51->ppb_TEX && lolo.local_51->f_14 && lolo.local_51->f_18) {//else 00694648
					for(lolo.i = 0; lolo.i < lolo.local_51->dw_NTEX; lolo.i ++) {
						lolo.local_53 = C_006B3A7A(lolo.dwTokenIndex, lolo.local_56);//token:get token?
						if(lolo.local_53[0]) {//else 00694601
							lolo.local_55 = C_006B362E('=', lolo.local_53);//token:first char in string?
							if(lolo.local_55 >= 0) {//else 006945FF
								lolo.local_59 = lolo.local_53 + 1 + lolo.local_55;
								lolo.local_55 = C_006B362E(']', lolo.local_53);
								if(lolo.local_55 >= 0)
									lolo.local_53[lolo.local_55] = 0;
								lolo.local_58 = 0;
								lolo.local_55 = C_006B362E('[', lolo.local_53);
								if(lolo.local_55 >= 0)
									lolo.local_58 = atoi(lolo.local_53 + 1 + lolo.local_55);
								if(lolo.local_58 >= 0 && lolo.local_58 < lolo.local_51->dw_NTEX) {//else 006945C5
									lolo.local_51->ppb_TEX[lolo.local_58] = mem_strdup(lolo.local_59);
									//goto 006945FF
								} else {
									sprintf(lolo.local_50, "ERROR: ILLEGAL TEXTURE NUMBER %d IN FILE %s \n", lolo.local_58, bp0c);
									dx_dbg_puts(lolo.local_50);
									lolo.dwFailed = 1;
									break;
								}
							}
//006945FF	goto 00694634
						} else {
							sprintf(lolo.local_50, "ERROR: MISSING TIM FILE NAME IN FILE %s \n", bp0c);
							dx_dbg_puts(lolo.local_50);
							lolo.dwFailed = 1;
							break;
						}
						lolo.dwTokenIndex ++;
					}//end for
				}
			}
//00694648
			//-- --
			lolo.local_51->f_1c = 1;
			lolo.local_51->f_20 = (struct tPolygonData **)mem_calloc(lolo.local_51->f_1c, sizeof(struct tPolygonData *), /*00911314*/__FF7FILE__, 0xa95);
			C_006B376D(lolo.local_56);//token:release?
			//goto 00694697
		} else {
			lolo.dwFailed = 1;
		}
	}
//00694697
	if(lolo.dwFailed) {
		mem_free(lolo.local_51, /*00911334*/__FF7FILE__, 0xaa1);
		lolo.local_51 = 0;
	}

	return lolo.local_51;
}

//plytopd:reset "struct t_plytopd_0c"
void C_006946CD(struct t_plytopd_0c *bp08) {
	if(bp08) {
		C_00696FBA(bp08->f_04);//polygon.tim:release "struct t_tim_info"
		C_00688B95(bp08->f_08);//dx_graph:registry.clean "struct tTexHeader *"
		C_006600F2(sizeof(struct t_plytopd_0c), bp08);//mem:ZeroMem
	}
}

//plytopd:load TIM/TEX file?
struct t_plytopd_0c C_00694704(struct t_rsd_74 *bp0c, const char *szTIMFile/*bp10*/) {
	struct {
		char local_157[200];
		struct t_tim_info *local_107;
		int dwFailed;//local_106
		struct t_plytopd_0c local_105;
		struct tTexHeader *local_102;
		char local_101[200];
		char local_51[200];
		const char *szTEXFile;//local_1
	}lolo;

	//-- --
	if(bp0c->dwRSDFlags & RSD_09) {
		lolo.szTEXFile = szTIMFile;
	} else {
		lolo.szTEXFile = lolo.local_51;
		file_extRemove(szTIMFile, lolo.local_101);
		sprintf(lolo.local_51, "%s.%s", lolo.local_101, /*"TEX"*/D_00910BFC);
	}
	//-- --
	C_006600F2(sizeof(struct t_plytopd_0c), &lolo.local_105);//mem:ZeroMem
	lolo.dwFailed = 0;
	if(bp0c->dwUsePSXResources) {//else 006948AC
		//-- TIM file --
		lolo.local_102 = 0;
		lolo.local_107 = C_00697558(szTIMFile);//tim:load TIM?
		if(lolo.local_107) {//else 00694894
			lolo.local_107->f_34 = 1;
			if(bp0c->dwRSDFlags & RSD_04)
				lolo.local_107->f_34 = 0;
			lolo.local_107->f_30 = bp0c->f_50;
			lolo.local_107->f_40 = bp0c->f_54;
			//-- --
			lolo.local_102 = C_00698E80(lolo.local_107, szTIMFile);//tim:create TEX from TIM(0)?
			if(bp0c->dwRSDFlags & RSD_05)
				lolo.local_102->f_cc = 1;//alpha related flag
			if(C_00688FA4(lolo.szTEXFile, lolo.local_102) == 0)//dx_graph:save texture data to file
				lolo.dwFailed = 1;
			C_00688B95(lolo.local_102);//dx_graph:registry.clean "struct tTexHeader *"
			lolo.local_102 = 0;
			//-- --
			lolo.local_102 = C_00688E19(&(bp0c->f_40), lolo.szTEXFile);//dx_graph:load TEX?
			lolo.local_105.f_04 = lolo.local_107;
			lolo.local_105.f_08 = lolo.local_102;
			//goto 0069489E
		} else {
			lolo.dwFailed = 1;
		}
		lolo.local_105.dwFailed = lolo.dwFailed;
		//goto 006948EE
	} else {
		//-- TEX file --
		lolo.local_105.f_04 = 0;
		lolo.local_105.f_08 = C_00688E19(&(bp0c->f_40), lolo.szTEXFile);//dx_graph:load TEX?
		if(lolo.local_105.f_08)
			lolo.local_105.dwFailed = 0;
		else
			lolo.local_105.dwFailed = 1;
	}
	if(lolo.local_105.dwFailed) {//else 0069491E
		sprintf(lolo.local_157, "ERROR: COULD NOT LOAD TEXTURE DATA FILE %s\n", szTIMFile);
		dx_dbg_puts(lolo.local_157);
	}

	return lolo.local_105;
}

//plytopd:load TIM & PLY
int C_00694942(struct t_rsd_74 *bp08, float fScaling/*bp0c*/, struct t_plytopd_RSD *bp10) {
	struct {
		int dwIgnoredFlag;//local_108
		struct tPolygonData *local_107;
		struct t_plytopd_0c local_106;
		int dwFailed;//local_103
		int i;//local_102
		char local_101[200];
		char local_51[200];
		const char *local_1;
	}lolo;

	lolo.dwFailed = 1;
	if(bp10) {//else 00694B4E
		lolo.dwFailed = 0;
		lolo.local_1 = lolo.local_51;
		//-- texture related --
		if(lolo.dwFailed == 0) {//else 00694A51
			for(lolo.i = 0; lolo.i < bp10->dw_NTEX; lolo.i ++) {
				lolo.local_106 = C_00694704(bp08, bp10->ppb_TEX[lolo.i]);//plytopd:load TIM/TEX file?
				if(lolo.local_106.dwFailed) {
					lolo.dwFailed = 1;
					break;
				}
				bp10->f_14[lolo.i] = lolo.local_106.f_04;
				bp10->f_18[lolo.i] = lolo.local_106.f_08;
			}//end for
		}
		//-- ".PLY" file (renamed to ".P") --
		if(lolo.dwFailed == 0) {//else 00694B4E
			//-- chang extension --
			file_extRemove(bp10->p_PLY, lolo.local_101);
			sprintf(lolo.local_51, "%s.%s", lolo.local_101, /*"P"*/D_00910BF4);
			//-- --
			lolo.dwIgnoredFlag = 0;
			if(bp08->dwRSDFlags & RSD_17)
				lolo.dwIgnoredFlag = 1;
			if(bp08->dwUsePSXResources)
				lolo.local_107 = C_00691D99(lolo.dwIgnoredFlag, 1.0f, bp10, 1, bp10->p_MAT, bp10->p_PLY, lolo.local_1);//[local]load "POLYGON FILE"[text]
			else
				lolo.local_107 = C_0069A028(&(bp08->f_40), 0, lolo.local_1);//polygon:load "POLYGON FILE"
			C_00693F47(bp10);//[local]release TIM info from "struct t_plytopd_RSD *"
			C_0069AF4F(fScaling, lolo.local_107);//polygon:scale vertices
			if(lolo.local_107)
				bp10->f_20[0] = lolo.local_107;
			else
				lolo.dwFailed = 1;
		}
		//-- --
	}

	return lolo.dwFailed == 0;
}

void __00694B5E(int dwX/*bp08*/, int dwY/*bp0c*/, struct tTexHeader *bp10, struct tTextureInfo *bp14) {
	struct {
		unsigned char *pSrc;//local_10
		int wSrcColor;//local_9
		int dwWidth;//local_8
		int i;//local_7
		int dwSrcIndex;//local_6
		int j;//local_5
		short *pDst_line;//local_4
		short *pDst;//local_3
		tBGRA local_2;
		struct t_aa0 *local_1;
	}lolo;

	if(bp10 && bp10->f_3c.dwBytesPerPixel == 1 && bp14) {//else 00694C7C
		lolo.local_1 = C_00676578();
		lolo.dwWidth = bp14->dwPitch / 2;
		lolo.pSrc = bp10->f_d4;
		lolo.pDst = (short *)bp14->pPixels;
		lolo.pDst += dwY * lolo.dwWidth + dwX;
		for(lolo.i = 0; lolo.i < bp10->f_3c.dwHeight; lolo.i ++) {
			lolo.pDst_line = lolo.pDst;
			for(lolo.j = 0; lolo.j < bp10->f_3c.dwWidth; lolo.j ++) {
				lolo.dwSrcIndex = *lolo.pSrc;
				lolo.pSrc ++;
				lolo.local_2 = /*lolo.local_11 = */C_00686514(lolo.dwSrcIndex, &(bp10->f_3c));//dx_graph:[16bpp,24bpp,32bpp]
				if(lolo.local_2.c.a) {
					lolo.wSrcColor = C_00686351(lolo.local_2, lolo.local_1);//dx_graph:BGRA to "system" palette?
					*lolo.pDst_line = lolo.wSrcColor;
				}
				lolo.pDst_line ++;
			}//end for
			lolo.pDst += lolo.dwWidth;
		}//end for
	}
}

//plytopd:init blend mode?
void C_00694C80(int dwUseDriverInfo/*bp08*/, int dwBlendMode/*bp0c*/, struct tRenderState *bp10) {
	struct tBlendModeInfo *bp_04;

	if(bp10) {
		//-- --
		if(dwBlendMode != BLEND_MODE_6)
			bp10->dwBlendMode = dwBlendMode;
		else
			dwBlendMode = bp10->dwBlendMode;
		//-- --
		bp10->f_0c |= BIT(G_DRV_STATE_0A);
		bp10->f_08 |= BIT(G_DRV_STATE_0A);
		switch(dwBlendMode) {
			case BLEND_MODE_0://50% back + 50% polygon?
				bp10->dwBlendAlpha = 0x80;
				bp10->dwSrcBlend = D3DBLEND_SRCALPHA;
				bp10->dwDstBlend = D3DBLEND_SRCALPHA;//?!?
				bp10->dwDstBlend = D3DBLEND_INVSRCALPHA;
			break;
			case BLEND_MODE_1://100% back + 100% polygon?
				bp10->dwBlendAlpha = 0x80;
				bp10->dwSrcBlend = D3DBLEND_SRCALPHA;
				bp10->dwDstBlend = D3DBLEND_ONE;
			break;
			case BLEND_MODE_2://100% back - 100% polygon?
				bp10->dwBlendAlpha = 0xff;
				bp10->dwSrcBlend = D3DBLEND_INVSRCCOLOR;
				bp10->dwDstBlend = D3DBLEND_ONE;
			break;
			case BLEND_MODE_3://100% back + 25% polygon?
				bp10->dwBlendAlpha = 0x40;
				bp10->dwSrcBlend = D3DBLEND_SRCALPHA;
				bp10->dwDstBlend = D3DBLEND_ONE;
			break;
			default:
				bp10->f_0c &= ~BIT(G_DRV_STATE_0A);
				bp10->f_08 &= ~BIT(G_DRV_STATE_0A);
				bp10->dwBlendAlpha = 0xff;
				bp10->dwSrcBlend = D3DBLEND_ONE;
				bp10->dwDstBlend = D3DBLEND_ZERO;
		}//end switch
		//-- --
		if(dwUseDriverInfo && dwBlendMode != BLEND_MODE_4) {
			bp_04 = C_006B3CE7(dwBlendMode, C_00676578());//get "struct tBlendModeInfo *"[g driver_5c]
			if(bp_04)
				C_006B3CA0(bp_04, bp10);//convert "struct tBlendModeInfo *"? to "struct tRenderState *"
			else
				dx_dbg_puts("BLEND MODE NOT FOUND \n");
		}
		//-- --
	}
}

//[local]create render state?
struct tRenderState *C_00694E05(struct t_plytopd_MaterialDescriptor *bp08) {
	struct {
		unsigned dwBlendMode;//bp_0c
		unsigned bp_08;
		struct tRenderState *bp_04;
	}lolo;

	lolo.bp_04 = 0;
	if(bp08) {
		lolo.bp_04 = C_0067A1D4();//dx_mat:alloc/init "struct tRenderState"
		if(lolo.bp_04) {
			lolo.bp_08 = BIT(G_DRV_STATE_11)|BIT(G_DRV_STATE_01);
			lolo.bp_04->f_0c = lolo.bp_08;
			lolo.bp_04->f_08 = 0;
			//-- --
			lolo.dwBlendMode = BLEND_MODE_4;
			if(bp08->dwFlag & 4)//semi-transparency:ON
				lolo.dwBlendMode = (bp08->dwFlag & 0x38) >> 3;//semi-transparency rate
			C_00694C80(0, lolo.dwBlendMode, lolo.bp_04);//plytopd:init blend mode?
			//-- --
			switch(bp08->dwMaterialType) {
				case 0://no texture(colored polygons/lines)
					lolo.bp_04->f_08 |= BIT(G_DRV_STATE_11);
					lolo.bp_04->dwD3DShadeMode = D3DSHADE_FLAT;
				break;
				case 1://no texture(Gouraud-colored polygons/lines)
					lolo.bp_04->f_08 |= BIT(G_DRV_STATE_11);
					lolo.bp_04->dwD3DShadeMode = D3DSHADE_GOURAUD;
				break;
				case 2://Textured polygons/sprites
					lolo.bp_04->f_08 |= BIT(G_DRV_STATE_11);
					lolo.bp_04->dwD3DShadeMode = D3DSHADE_FLAT;
				break;
				case 3://Polygons with colored textured
					lolo.bp_04->f_08 |= BIT(G_DRV_STATE_11);
					lolo.bp_04->dwD3DShadeMode = D3DSHADE_FLAT;
				break;
				case 4://Polygons with gradation textures
					lolo.bp_04->f_08 |= BIT(G_DRV_STATE_11);
					lolo.bp_04->dwD3DShadeMode = D3DSHADE_GOURAUD;
				break;
			}//end switch
			switch(bp08->dwMaterialType) {
				//-- non textured --
				case 0:
				case 1:
				break;
				//-- textured --
				case 2:
				case 3:
				case 4:
					lolo.bp_04->f_08 |= BIT(G_DRV_STATE_01);
					lolo.bp_04->dwTextureIndex = bp08->dwTextureIndex;
					lolo.bp_04->f_14 = 0;
					lolo.bp_04->f_18 = bp08->f_4c;
					lolo.bp_04->dwTpage = bp08->dwTpage;
					lolo.bp_04->dwClut = bp08->dwClut;
					if(0);
					if(0);
					lolo.bp_04->f_08 |= BIT(G_DRV_STATE_02);//!!!
					if(0);
					if(0);
					if(0);
					lolo.bp_04->f_08 |= BIT(G_DRV_STATE_03);//!!!
				break;
			}//end switch
			lolo.bp_04->f_2c = 0;
			lolo.bp_04->f_30 = 0;
			if(0);
			if(0);
			lolo.bp_04->f_08 |= BIT(G_DRV_STATE_09);
			lolo.bp_04->f_08 |= BIT(G_DRV_STATE_0F);
			lolo.bp_04->f_08 |= BIT(G_DRV_STATE_10);
			if(bp08->dwFlag & 2)//back face:double-faced polygon
				lolo.bp_04->f_08 |= BIT(G_DRV_STATE_0E);
			lolo.bp_04->f_28 = 0xffffffff;
		}
	}

	return lolo.bp_04;
}

int __00695035(int bp08, int bp0c) {
	return bp08 == bp0c;
}

//plytopd:convert all to lists in "struct tPolygonData"?
void C_00695047(
	int _p08,
	LPD3DVECTOR pVertex/*bp0c*/,
	LPD3DVECTOR pNormal/*bp10*/,
	int dwPolygonCount/*bp14*/, struct t_plytopd_PolygonDescriptor *pPolygonDescriptor/*bp18*/,
	int dwMaterialCount/*_p1c*/, struct t_plytopd_MaterialDescriptor *pMaterialDescriptor/*bp20*/,
	struct tPolygonData *bp24
) {
	struct {
		struct t_plytopd_PolygonDescriptor *bp_100;
		int bp_fc;
		int dwBaseIndex;//bp_f8
		struct t_plytopd_PolygonDescriptor *bp_f4;
		struct t_g_drv_GroupInfo *bp_f0;
		int bp_ec;
		int bp_e8;
		struct t_g_drv_GroupInfo bp_e4;
		int bp_ac;
		struct tRenderState *bp_a8;
		int dwTextureCount;//bp_a4
		int bp_a0;
		int *bp_9c;
		int *bp_98;
		int **bp_94;
		int *bp_90;
		int bp_8c;
		void *bp_88;
		int dwMaterialType;//bp_84
		struct t_plytopd_MaterialDescriptor *bp_80;
		int bp_7c;//???
		int dwPolygonIndex;//bp_78
		struct t_list_List *bp_74[5][5];
		void *bp_10;//???
		int dwSemiTrans;//bp_0c
		struct t_list_List *bp_08;
		struct t_list_List *bp_04;//???
	}lolo;

	lolo.bp_7c = 0;
	lolo.bp_04 = C_0069B0B0(0);//list:create list[2]?
	lolo.bp_10 = 0;
	for(lolo.dwMaterialType = 0; lolo.dwMaterialType < 5; lolo.dwMaterialType ++) {
		for(lolo.dwSemiTrans = 0; lolo.dwSemiTrans < 5; lolo.dwSemiTrans ++) {
			lolo.bp_08 = C_0069B0B0(0);//list:create list[2]?
			lolo.bp_74[lolo.dwMaterialType][lolo.dwSemiTrans] = lolo.bp_08;
		}//end for
	}//end for
	//-- --
	lolo.bp_80 = &(pMaterialDescriptor[0]);
	for(lolo.dwPolygonIndex = 0; lolo.dwPolygonIndex < dwPolygonCount; lolo.dwPolygonIndex ++) {
		lolo.bp_88 = (void *)lolo.dwPolygonIndex;
		lolo.dwMaterialType = lolo.bp_80->dwMaterialType;
		lolo.dwSemiTrans = lolo.bp_80->dwSemiTransparencyRate;
		lolo.bp_08 = lolo.bp_74[lolo.dwMaterialType][lolo.dwSemiTrans];
		C_0069B1CF(lolo.bp_88, lolo.bp_08);//list:add element(2)?
		lolo.bp_80 ++;
	}//end for
	//-- --
	for(lolo.dwMaterialType = 0; lolo.dwMaterialType < 5; lolo.dwMaterialType ++) {
		for(lolo.dwSemiTrans = 0; lolo.dwSemiTrans < 5; lolo.dwSemiTrans ++) {
			if(
				(lolo.bp_08 = lolo.bp_74[lolo.dwMaterialType][lolo.dwSemiTrans]) &&
				(lolo.bp_8c = C_0069B14D(lolo.bp_08)) > 0 &&//list:# of elements?
				(lolo.bp_90 = (int *)C_0069B3CB(0, 4, lolo.bp_08))//list:serialize?
			) {//else 006958B2
				lolo.bp_a0 = 0;
				lolo.dwPolygonIndex = lolo.bp_90[lolo.bp_a0];
				lolo.bp_80 = &(pMaterialDescriptor[lolo.dwPolygonIndex]);
				if(lolo.bp_80->dwTextured) {//else 0069547C
					lolo.dwTextureCount = 0;
					for(lolo.bp_a0 = 0; lolo.bp_a0 < lolo.bp_8c; lolo.bp_a0 ++) {
						lolo.bp_80 = &(pMaterialDescriptor[lolo.bp_90[lolo.bp_a0]]);
						if(lolo.bp_80->dwTextureIndex > lolo.dwTextureCount)
							lolo.dwTextureCount = lolo.bp_80->dwTextureIndex;
					}//end for
					lolo.dwTextureCount ++;
					lolo.bp_9c = (int *)mem_calloc(lolo.dwTextureCount, sizeof(int), /*009113A8*/__FF7FILE__, 0xd3b);
					lolo.bp_94 = (int **)mem_calloc(lolo.dwTextureCount, sizeof(int *), /*009113C8*/__FF7FILE__, 0xd3c);
					if(lolo.bp_9c && lolo.bp_94) {//else 00695461
						for(lolo.bp_a0 = 0; lolo.bp_a0 < lolo.bp_8c; lolo.bp_a0 ++) {
							lolo.dwPolygonIndex = lolo.bp_90[lolo.bp_a0];
							lolo.bp_80 = &(pMaterialDescriptor[lolo.dwPolygonIndex]);
							lolo.bp_9c[lolo.bp_80->dwTextureIndex] ++;
						}//end for
						for(lolo.bp_a0 = 0; lolo.bp_a0 < lolo.dwTextureCount; lolo.bp_a0 ++) {
							lolo.bp_94[lolo.bp_a0] = (int *)mem_calloc(lolo.bp_9c[lolo.bp_a0], sizeof(int), /*009113E8*/__FF7FILE__, 0xd4c);
							lolo.bp_9c[lolo.bp_a0] = 0;
						}//end for
						for(lolo.bp_a0 = 0; lolo.bp_a0 < lolo.bp_8c; lolo.bp_a0 ++) {
							lolo.dwPolygonIndex = lolo.bp_90[lolo.bp_a0];
							lolo.bp_80 = &(pMaterialDescriptor[lolo.dwPolygonIndex]);
							lolo.bp_94[lolo.bp_80->dwTextureIndex][lolo.bp_9c[lolo.bp_80->dwTextureIndex]] = lolo.dwPolygonIndex;
							lolo.bp_9c[lolo.bp_80->dwTextureIndex] ++;
						}//end for
					}
					mem_free(lolo.bp_90, /*00911408*/__FF7FILE__, 0xd5c);
					//goto 006954F6
				} else {
					lolo.dwTextureCount = 1;
					lolo.bp_9c = (int *)mem_calloc(lolo.dwTextureCount, sizeof(int), /*00911428*/__FF7FILE__, 0xd62);
					lolo.bp_94 = (int **)mem_calloc(lolo.dwTextureCount, sizeof(int *), /*00911448*/__FF7FILE__, 0xd63);
					if(lolo.bp_9c && lolo.bp_94) {//else 006954F6
						lolo.bp_9c[0] = lolo.bp_8c;
						lolo.bp_94[0] = lolo.bp_90;
					}
				}
				if(lolo.bp_9c && lolo.bp_94) {//else 0069582A
					for(lolo.bp_a0 = 0; lolo.bp_a0 < lolo.dwTextureCount; lolo.bp_a0 ++) {
						lolo.bp_ac = lolo.bp_9c[lolo.bp_a0];
						lolo.bp_98 = lolo.bp_94[lolo.bp_a0];
						if(lolo.bp_ac > 0 && lolo.bp_98) {//else 00695825
							lolo.dwPolygonIndex = lolo.bp_98[0];
							lolo.bp_80 = &(pMaterialDescriptor[lolo.dwPolygonIndex]);
							lolo.bp_ec = 0;
							for(lolo.bp_e8 = 0; lolo.bp_e8 < lolo.bp_ac; lolo.bp_e8 ++) {
								lolo.dwPolygonIndex = lolo.bp_98[lolo.bp_e8];
								lolo.bp_f4 = &(pPolygonDescriptor[lolo.dwPolygonIndex]);
								if(lolo.bp_f4->dwIsPolygon) {//else 00695627
									if(lolo.bp_f4->dwIsQuad)
										lolo.bp_ec += 2;
									else
										lolo.bp_ec += 1;
								}
							}//end for
							//-- #7 --
							lolo.bp_f0 = &lolo.bp_e4;
							memset(lolo.bp_f0, 0, sizeof(struct t_g_drv_GroupInfo));
							if(bp24->f_7c) {//else 006956F2
								lolo.bp_f0->dwMaterialType = lolo.dwMaterialType;
								lolo.bp_f0->f_04 = bp24->f_7c[POLYGONLIST_5]->dwCount;
								lolo.bp_f0->f_08 = lolo.bp_ec;
								lolo.bp_f0->f_0c = bp24->f_7c[POLYGONLIST_0]->dwCount;
								lolo.bp_f0->f_10 = lolo.bp_f0->f_08 * 3;
								lolo.bp_f0->f_2c = bp24->f_7c[POLYGONLIST_3]->dwCount;
								lolo.bp_f0->f_30 = lolo.bp_80->dwTextured;
								lolo.bp_f0->dwTextureIndex = lolo.bp_80->dwTextureIndex;
								C_00699C00(lolo.bp_f0, bp24);//polygon:add "struct t_g_drv_GroupInfo" to list #7
							}
							//-- #0 #1 #3 #4 #5 #6 #8 --
							lolo.bp_a8 = C_00694E05(lolo.bp_80);//[local]create render state?
							if(lolo.bp_a8) {//else 00695825
								C_00699BAA(lolo.bp_a8, bp24);//polygon:add "struct tRenderState" to list #6
								lolo.dwBaseIndex = 0;
								for(lolo.bp_fc = 0; lolo.bp_fc < lolo.bp_ac; lolo.bp_fc ++) {
									lolo.dwPolygonIndex = lolo.bp_98[lolo.bp_fc];
									lolo.bp_80 = &(pMaterialDescriptor[lolo.dwPolygonIndex]);
									lolo.bp_100 = &(pPolygonDescriptor[lolo.dwPolygonIndex]);
									if(lolo.bp_100->dwIsPolygon) {//else 00695811
										C_006905F8(lolo.dwBaseIndex, 0, pVertex, pNormal, lolo.bp_80, lolo.bp_100, bp24);//[local]add to list #0 #1 #3 #4 #5 #8
										lolo.dwBaseIndex ++;
										if(lolo.bp_100->dwIsQuad) {//else 00695811
											C_006905F8(lolo.dwBaseIndex, 1, pVertex, pNormal, lolo.bp_80, lolo.bp_100, bp24);//[local]add to list #0 #1 #3 #4 #5 #8
											lolo.dwBaseIndex ++;
										}
									}
								}//end for
								C_0067A1B6(lolo.bp_a8);//dx_mat:release "struct tRenderState"
							}
							//-- --
						}
					}//end for
				}
//0069582A
				//-- cleaning --
				if(lolo.bp_94) {//else 00695880
					for(lolo.bp_a0 = 0; lolo.bp_a0 < lolo.dwTextureCount; lolo.bp_a0 ++)
						mem_free(lolo.bp_94[lolo.bp_a0], /*00911468*/__FF7FILE__, 0xde1);
				}
				mem_free(lolo.bp_9c, /*00911488*/__FF7FILE__, 0xde5);
				mem_free(lolo.bp_94, /*009114A8*/__FF7FILE__, 0xde6);
				//-- --
			}
//006958B2
		}//end for
	}//end for
	//-- cleaning --
	for(lolo.dwMaterialType = 0; lolo.dwMaterialType < 5; lolo.dwMaterialType ++) {
		for(lolo.dwSemiTrans = 0; lolo.dwSemiTrans < 5; lolo.dwSemiTrans ++) {
			lolo.bp_08 = lolo.bp_74[lolo.dwMaterialType][lolo.dwSemiTrans];
			C_0069B0EA(lolo.bp_08);//list:free list[2]?
		}//end for
	}//end for
	C_0069B0EA(lolo.bp_04);//list:free list[2]?
	mem_free(lolo.bp_10, /*009114C8*/__FF7FILE__, 0xdf8);
}

//plytopd:reset struct
void C_00695945(struct t_plytopd_74 *bp08) {
	C_006600F2(sizeof(struct t_plytopd_74), bp08);
	bp08->f_00 = 0;
	bp08->sPos.x = 0;
	bp08->sPos.y = 0;
	bp08->sPos.z = 0;
	bp08->sRot.x = 0;
	bp08->sRot.y = 0;
	bp08->sRot.z = 0;
	bp08->sScale.x = 1.0f;
	bp08->sScale.y = 1.0f;
	bp08->sScale.z = 1.0f;
	bp08->fScale = 1.0f;
	fast_MatrixSetIdentity(&(bp08->f_2c));
}

//plytopd:clean some object
void C_006959D4(struct t_plytopd_e4 *bp08) {
	if(bp08) {
		if(bp08->f_34)
			C_00691E8E(bp08->f_34);//plytopd:".A":release?
		if(bp08->f_b4)
			C_00692CEE(bp08->f_b4);//plytopd:release skeleton
		mem_free(bp08, /*009114E8*/__FF7FILE__, 0xe21);
	}
}

//plytopd:...
struct t_plytopd_e4 *C_00695A2B(int dwFPS/*bp08*/, struct t_local_plytopd_24 *bp0c, struct tSkeleton *bp10, struct t_aa0 *bp14) {
	struct t_plytopd_e4 *local_1;

	local_1 = (struct t_plytopd_e4 *)mem_calloc(1, sizeof(struct t_plytopd_e4), /*00911508*/__FF7FILE__, 0xe29);
	if(local_1) {
		local_1->f_00 = 1;
		local_1->f_04 = 0;
		local_1->f_08 = 0;
		local_1->f_0c = 1;
		local_1->f_28 = 1;
		local_1->f_10 = 1;
		local_1->f_14 = 1;
		local_1->f_1c = 1;
		if(dwFPS <= 0)
			dwFPS = 1;
		local_1->f_2c = dwFPS;
		local_1->f_30 = 1.0f;
		local_1->f_34 = 0;
		C_00695945(&(local_1->f_38));//plytopd:reset struct
		local_1->f_b0 = bp0c;
		local_1->f_b4 = bp10;
		local_1->f_b8 = bp14;

		TS_doubleToTimestamp(bp14->f_030 / (float)local_1->f_2c, &(local_1->f_bc));
		//-- next frame --
		TS_getCPUTimeStamp(&(local_1->f_c4));
		TS_add(&(local_1->f_bc), &(local_1->f_c4));
		//-- --
		file_initLocator(0/*READ*/, &(local_1->f_d4));
	}

	return local_1;
}

////////////////////////////////////////
//unused stuff
////////////////////////////////////////

//[local]
void C_00695B6D(struct t_plytopd_e4 *bp08) {
	if(bp08) {
		bp08->f_20 = bp08->f_04;
		bp08->f_14 = bp08->f_1c;
	}
}

//[local][only called by unused functions]
void C_00695B90(PLARGE_INTEGER bp08, struct t_plytopd_e4 *bp0c) {
#pragma pack(1)
	struct {
		double local_11;
		LARGE_INTEGER local_9;
		LARGE_INTEGER local_7;
		int local_5;
		LARGE_INTEGER local_4;
		PLARGE_INTEGER local_2;
		int local_1;
	}lolo;
#pragma pack()

	lolo.local_1 = 0;
	if(bp0c && bp0c->f_00) {//else 00695E66
		if(bp08) {
			lolo.local_2 = bp08;
		} else {
			lolo.local_2 = &lolo.local_4;
			TS_getCPUTimeStamp(lolo.local_2);
		}
		if(TS_compare(lolo.local_2, &(bp0c->f_c4)) >= 0) {//else 00695E28
			TS_add(&(bp0c->f_bc), &(bp0c->f_c4));
			if(bp0c->f_28) {//else 00695D10
				lolo.local_5 = 1;
				if(bp0c->f_24 == 0)
					bp0c->f_20 += bp0c->f_0c;
				TS_diff(lolo.local_2, &(bp0c->f_c4), &lolo.local_7);
				lolo.local_9.LowPart = lolo.local_7.LowPart;
				lolo.local_9.HighPart = 0;
				lolo.local_11 = (double)lolo.local_9.QuadPart;
				if(lolo.local_11 > C_00676578()->f_030) {
					lolo.local_5 = 0;
					bp0c->f_c4 = *bp08;//size 8
					TS_add(&(bp0c->f_bc), &(bp0c->f_c4));
				}
				if(lolo.local_5) {//else 00695D0E
					while(TS_compare(lolo.local_2, &(bp0c->f_c4)) >= 0) {
						TS_add(&(bp0c->f_bc), &(bp0c->f_c4));
						if(bp0c->f_24 == 0) {
							bp0c->f_20 += bp0c->f_0c;
						} else {
							break;
						}
					}//end while
				}
				//goto 00695D76
			} else {
				if(TS_compare(lolo.local_2, &(bp0c->f_c4)) >= 0) {
					bp0c->f_c4 = *bp08;
					TS_add(&(bp0c->f_bc), &(bp0c->f_c4));
				}
				if(bp0c->f_24 == 0)
					bp0c->f_20 += bp0c->f_0c;
			}
			if(bp0c->f_20 >= bp0c->f_08) {//else 00695E1F
				if(bp0c->f_18) {
					bp0c->f_20 = bp0c->f_08 - 1;
					lolo.local_1 = 1;
					//goto 00695E1D
				} else {
					bp0c->f_20 = bp0c->f_04;
					if(bp0c->f_10) {
						lolo.local_1 = 1;
						//goto 00695E1D
					} else if(bp0c->f_14 > 0) {
						bp0c->f_14 --;
						lolo.local_1 = 1;
						//goto 00695E1D
					} else if(bp0c->f_d0) {
						lolo.local_1 = bp0c->f_d0(bp0c);
						//goto 00695E1D
					} else {
						C_00693E0D(0, bp0c->f_b4);//plytopd:set skeleton "active"?
					}
				}
//00695E1D	goto 00695E26
			} else {
				lolo.local_1 = 1;
			}
//00695E26	goto 00695E2F
		} else {
			lolo.local_1 = 1;
		}
		if(lolo.local_1)
			C_006840DA(bp0c->f_20, bp0c->f_34, &(bp0c->f_38), bp0c->f_b4, bp0c->f_b8);//anm:...
	}
}

////////////////////////////////////////
//
////////////////////////////////////////

//plytopd:...
void C_00695E6A(int _p08, struct t_animationHeader *bp0c, struct t_plytopd_e4 *bp10) {
	if(bp0c && bp10) {
		bp10->f_34 = bp0c;
		bp10->f_04 = 0;
		bp10->f_08 = bp0c->dwFrameCount;
		bp10->f_10 = 1;
		bp10->f_14 = 1;
		bp10->f_1c = 1;
	}
}

////////////////////////////////////////
//unused stuff
////////////////////////////////////////

//plytopd:...[only called by unused functions]
void C_00695EB8(int dwAnimIndex/*bp08*/, int bp0c, int bp10, struct t_plytopd_e4 *bp14) {
	struct {
		char local_154[200];
		int local_104;
		char local_103[200];
		struct t_animationHeader *local_53;
		char local_52[200];
		const char *szAnmFile;//local_2
		struct t_local_plytopd_24 *local_1;
	}lolo;

	if(bp14) {//else 00696106
		lolo.local_1 = bp14->f_b0;
		if(lolo.local_1) {//else 00696106
			//-- --
			if(bp0c) {//else 00695F4B
				bp14->f_ac += bp0c;
				if(bp14->f_ac < 0)
					bp14->f_ac += lolo.local_1->f_14;
				if(bp14->f_ac >= lolo.local_1->f_14)
					bp14->f_ac -= lolo.local_1->f_14;
			} else {
				bp14->f_ac = dwAnimIndex;
				if(bp14->f_ac < 0)
					bp14->f_ac = 0;
				if(bp14->f_ac >= lolo.local_1->f_14)
					bp14->f_ac = 0;
			}
			//-- --
			if(bp14->f_b0->f_18) {//else 00696106
				lolo.szAnmFile = lolo.local_1->f_18[bp14->f_ac]->__00;
				if(lolo.szAnmFile) {//else 00696106
					//-- release previous --
					if(bp14->f_34) {
						C_00691E8E(bp14->f_34);//plytopd:".A":release?
						bp14->f_34 = 0;
					}
					//-- --
					lolo.local_104 = 0;
					if(lolo.local_1->szDir)
						lolo.local_104 = C_006900FC(lolo.local_1->szDir, lolo.local_154);//direct:change directory?
					//-- --
					file_extRemove(lolo.szAnmFile, lolo.local_52);
					sprintf(lolo.local_103, "%s.%s", lolo.local_52, /*"A"*/D_00910BF0);
					if(C_0069254C(lolo.szAnmFile, lolo.local_103)) {//plytopd:convert ".anm"[TEXT] to ".A"[BIN]
						lolo.local_53 = C_006921CE(&(bp14->f_d4), lolo.local_103);//plytopd:load ".A" file?
						if(lolo.local_53) {//else 006960E3
							bp14->f_34 = lolo.local_53;
							bp14->f_08 = lolo.local_53->dwFrameCount;
							C_00695B6D(bp14);//[local]
							C_00692412(bp14->f_30, lolo.local_53);//plytopd:scale TX,TY,TZ?
							if(bp10)
								C_00684C32(bp14->f_34, bp14->f_b4);//anm:...
						}
					}
					//-- --
					if(lolo.local_1->szDir && lolo.local_104)
						C_006900FC(lolo.local_154, 0);//direct:change directory?
					//-- --
				}
			}
			//-- --
		}
	}
}

//[local]translate pos?
void C_0069610A(LPD3DVECTOR bp08, struct t_plytopd_e4 *bp0c) {
	if(bp0c) {
		bp0c->f_38.sPos.x += bp08->x;
		bp0c->f_38.sPos.y += bp08->y;
		bp0c->f_38.sPos.z += bp08->z;
	}
}

//[local]get rotX?
float C_0069614A(struct t_plytopd_e4 *bp08) {
	float local_1;

	local_1 = 0;
	if(bp08)
		local_1 = bp08->f_38.sRot.x;

	return local_1;
}

//[local]get rotY?
float C_0069616B(struct t_plytopd_e4 *bp08) {
	float local_1;

	local_1 = 0;
	if(bp08)
		local_1 = bp08->f_38.sRot.y;

	return local_1;
}

//[local]get rotZ?
float C_0069618C(struct t_plytopd_e4 *bp08) {
	float local_1;

	local_1 = 0;
	if(bp08)
		local_1 = bp08->f_38.sRot.z;

	return local_1;
}

//[local]get rot_?
float C_006961AD(int bp08, struct t_plytopd_e4 *bp0c) {
	float local_1;

	local_1 = 0;
	if(bp0c) {
		switch(bp08) {
			case 0: local_1 = bp0c->f_38.sRot.x; break;
			case 1: local_1 = bp0c->f_38.sRot.y; break;
			case 2: local_1 = bp0c->f_38.sRot.z; break;
		}//end switch
	}

	return local_1;
}

//set rotX?
void C_00696200(float bp08, struct t_plytopd_e4 *bp0c) {
	if(bp0c)
		bp0c->f_38.sRot.x = bp08;
}

//plytopd:set rotY?
void C_00696214(float bp08, struct t_plytopd_e4 *bp0c) {
	if(bp0c)
		bp0c->f_38.sRot.y = bp08;
}

//[local]set rotZ?
void C_00696228(float bp08, struct t_plytopd_e4 *bp0c) {
	if(bp0c)
		bp0c->f_38.sRot.z = bp08;
}

//[local]set rot_?
void C_0069623C(int bp08, float bp0c, struct t_plytopd_e4 *bp10) {
	if(bp10) {
		switch(bp08) {
			case 0: bp10->f_38.sRot.x = bp0c; break;
			case 1: bp10->f_38.sRot.y = bp0c; break;
			case 2: bp10->f_38.sRot.z = bp0c; break;
		}//end switch
	}
}

//[local]get scale factor?
float C_00696283(struct t_plytopd_e4 *bp08) {
	float local_1;

	local_1 = 1.0f;
	if(bp08)
		local_1 = bp08->f_38.fScale;

	return local_1;
}

//plytopd:set scale factor?
void C_006962A4(float bp08, struct t_plytopd_e4 *bp0c) {
	if(bp0c) {
		bp0c->f_38.fScale = bp08;
		if(bp08 == 1.0f)
			bp0c->f_38.f_00 &= ~0x40;
		else
			bp0c->f_38.f_00 |= 0x40;
	}
}

//[local]
struct tSkeleton *C_006962DF(struct t_local_plytopd_24 *bp08, struct t_rsd_74 *bp0c, struct t_aa0 *bp10) {
	struct {
		const char *local_2;
		struct tSkeleton *local_1;
	}lolo;

	lolo.local_2 = 0;
	lolo.local_1 = C_00692EE1(&(bp0c->f_40), lolo.local_2, bp08->p_HRC);//plytopd:load ".HRC" file?
	if(lolo.local_1) {
		C_00693902(bp08->szRSD_Dir, lolo.local_1, bp0c, bp10);//plytopd:load ".RSD" files?
		C_00693E0D(1, lolo.local_1);//plytopd:set skeleton "active"?
	}

	return lolo.local_1;
}

////////////////////////////////////////
//unused stuff
////////////////////////////////////////

//[local]release "struct t_local_plytopd_24"
void C_0069633E(struct t_local_plytopd_24 *bp08) {
	if(bp08) {
		C_006959D4(bp08->f_20);//plytopd:clean some object
		mem_free(bp08->p_HRC, /*00911530*/__FF7FILE__, 0x1001);
		mem_free(bp08->szRSD_Dir, /*00911550*/__FF7FILE__, 0x1002);
		mem_free(bp08->szDir, /*00911570*/__FF7FILE__, 0x1003);
		mem_free(bp08->szExt, /*00911590*/__FF7FILE__, 0x1004);
		mem_free(bp08->f_18, /*009115B0*/__FF7FILE__, 0x1005);
		C_0068F9AA(bp08->f_1c);//direct:release "struct t_direct_FileList"
		mem_free(bp08, /*009115D0*/__FF7FILE__, 0x1008);
	}
}

//[local]alloc "struct t_local_plytopd_24"
struct t_local_plytopd_24 *C_006963FD() {
	struct t_local_plytopd_24 *local_1;

	local_1 = (struct t_local_plytopd_24 *)mem_calloc(1, sizeof(struct t_local_plytopd_24), /*009115F0*/__FF7FILE__, 0x1010);

	return local_1;
}

//release "struct t_local_plytopd_0c"
void __00696421(struct t_local_plytopd_0c *bp08) {
	int i;

	if(bp08) {
		if(bp08->f_08) {
			for(i = 0; i < bp08->dwCount; i ++)
				C_0069633E(bp08->f_08[i]);//[local]release "struct t_local_plytopd_24"
			mem_free(bp08->f_08, /*00911610*/__FF7FILE__, 0x1028);
		}
		mem_free(bp08, /*00911630*/__FF7FILE__, 0x102b);
	}
}

//allocate "struct t_local_plytopd_0c"
struct t_local_plytopd_0c *__0069649B(const char *szFileName/*bp08*/) {
	struct {
		struct t_direct_FileList *local_56;
		char local_55[200];
		struct t_local_plytopd_24 *local_5;
		int i;//local_4
		int dwTokenIndex;//local_3
		struct t_token_14 *local_2;
		struct t_local_plytopd_0c *local_1;
	}lolo;

	lolo.local_1 = 0;
	lolo.local_2 = C_006B39CE(0, szFileName);//token:alloc(2)?
	if(lolo.local_2) {
		lolo.dwTokenIndex = 0;
		lolo.local_1 = (struct t_local_plytopd_0c *)mem_calloc(1, sizeof(struct t_local_plytopd_0c), /*00911650*/__FF7FILE__, 0x103c);
		if(lolo.local_1) {//else 0069670C
			lolo.local_1->dwCount = lolo.local_2->dwTokenCount / 5;//5 tokens per entry?
			if(lolo.local_1->dwCount > 0) {//else 0069670C
				lolo.local_1->f_08 = (struct t_local_plytopd_24 **)mem_calloc(lolo.local_1->dwCount, sizeof(struct t_local_plytopd_24 *), /*00911670*/__FF7FILE__, 0x1042);
				if(lolo.local_1->f_08) {//else 0069670C
					for(lolo.i = 0; lolo.i < lolo.local_1->dwCount; lolo.i ++) {
						lolo.local_5 = C_006963FD();//[local]alloc "struct t_local_plytopd_24"
						if(lolo.local_5) {//else 00696707
							lolo.local_1->f_08[lolo.i] = lolo.local_5;
							lolo.local_5->p_HRC = mem_strdup(C_006B3A7A(lolo.dwTokenIndex, lolo.local_2));//token:get token?
							lolo.dwTokenIndex ++;
							lolo.local_5->szRSD_Dir = mem_strdup(C_006B3A7A(lolo.dwTokenIndex, lolo.local_2));//token:get token?
							lolo.dwTokenIndex ++;
							lolo.local_5->szDir = mem_strdup(C_006B3A7A(lolo.dwTokenIndex, lolo.local_2));//token:get token?
							lolo.dwTokenIndex ++;
							lolo.local_5->szExt = mem_strdup(C_006B3A7A(lolo.dwTokenIndex, lolo.local_2));//token:get token?
							lolo.dwTokenIndex ++;
							lolo.local_5->dwFPS = atoi(C_006B3A7A(lolo.dwTokenIndex, lolo.local_2));//token:get token?
							lolo.dwTokenIndex ++;
							//-- --
							sprintf(lolo.local_55, /*00911690*/"%s\\*.%s", lolo.local_5->szDir, lolo.local_5->szExt);
							lolo.local_56 = C_0068FBDC(0/*current dir*/, lolo.local_55);//direct:get folder content?
							if(lolo.local_56) {//else 00696707
								if(lolo.local_56->dwCount > 0) {//else 006966F8
									lolo.local_5->f_14 = lolo.local_56->dwCount;
									lolo.local_5->f_18 = (struct t_direct_20 **)mem_calloc(lolo.local_56->dwCount, sizeof(struct t_direct_20 *), /*00911698*/__FF7FILE__, 0x1066);
									lolo.local_5->f_1c = lolo.local_56;
									C_0068FF7B(lolo.local_56);//direct:qsort
									C_0068FE4E(lolo.local_5->f_18, lolo.local_56);//direct:get file list content[no alloc]
									//goto 00696707
								} else {
									C_0068F9AA(lolo.local_56);//direct:release "struct t_direct_FileList"
								}
							}
							//-- --
						}
					}//end for
				}
			}
		}
		C_006B376D(lolo.local_2);//token:release?
	}

	return lolo.local_1;
}

void __0069671F(int bp08, struct t_local_plytopd_0c *bp0c) {
	if(bp0c) {
		bp0c->f_00 += bp08;
		if(bp0c->f_00 < 0)
			bp0c->f_00 += bp0c->dwCount;
		if(bp0c->f_00 >= bp0c->dwCount)
			bp0c->f_00 -= bp0c->dwCount;
	}
}

void __0069676C(int bp08, /*maybe?*/int bp0c, int /*maybe?*/bp10, int /*maybe?*/bp14, void (*bp18)(int, int, const char *, int), struct t_local_plytopd_0c *bp1c) {
	struct {
		int local_58;
		int local_57;
		DECL_char(local_56);
		char *local_55;
		char local_54[200];
		int local_4;
		struct t_local_plytopd_24 *local_3;
		struct t_plytopd_e4 *local_2;
		int local_1;
	}lolo;

	if(bp1c) {
		lolo.local_1 = bp1c->f_00;
		if(lolo.local_1 >= 0 && lolo.local_1 < bp1c->dwCount) {
			lolo.local_3 = bp1c->f_08[lolo.local_1];
			if(lolo.local_3) {
				lolo.local_2 = lolo.local_3->f_20;
				if(bp18) {
					lolo.local_4 = 0;
					lolo.local_58 = 0;
					lolo.local_57 = 0;
					lolo.local_55 = "";//00DB2CDC
					if(lolo.local_2) {
						lolo.local_4 = lolo.local_2->f_08;
						lolo.local_58 = lolo.local_2->f_20;
						lolo.local_57 = lolo.local_2->f_2c;
						lolo.local_55 = (char *)lolo.local_3->f_18[lolo.local_2->f_ac];
					}
					if(bp08)
						lolo.local_56 = 'C';
					else
						lolo.local_56 = 'O';
					sprintf(lolo.local_54, "%c %03d %03d %02d %d %s  ANM: %s", lolo.local_56, lolo.local_58, lolo.local_4, lolo.local_57, lolo.local_1, lolo.local_3->p_HRC, lolo.local_55);
					bp18(bp0c, bp10, lolo.local_54, bp14);
				}
			}
		}
	}
}

//[local]get current animation frame?[only called by unused functions]
struct t_local_plytopd_24 *C_006968A2(struct t_local_plytopd_0c *bp08) {
	struct t_local_plytopd_24 *local_1;

	if(bp08)
		local_1 = bp08->f_08[bp08->f_00];

	return local_1;
}

//plytopd:...[only called by unused functions]
struct t_plytopd_e4 *C_006968C4(int dwFPS/*bp08*/, int dwAnimIndex/*bp0c*/, struct t_local_plytopd_24 *bp10, struct t_rsd_74 *bp14, struct t_aa0 *bp18) {
	struct {
		struct tSkeleton *local_2;
		struct t_plytopd_e4 *local_1;
	}lolo;

	lolo.local_1 = 0;
	lolo.local_2 = C_006962DF(bp10, bp14, bp18);//[local]
	if(lolo.local_2) {
		lolo.local_1 = C_00695A2B(dwFPS, bp10, lolo.local_2, bp18);//plytopd:...
		if(lolo.local_1) {
			lolo.local_1->f_30 = bp14->fScaling;
			C_00695EB8(dwAnimIndex, 0, 0, lolo.local_1);//plytopd:...
		}
	}

	return lolo.local_1;
}

void __00696936(struct t_local_plytopd_0c *bp08) {
#pragma pack(1)
	struct {
		struct t_local_plytopd_24 *local_5;
		struct t_plytopd_e4 *local_4;
		LARGE_INTEGER local_3;
		int i;//local_1
	}lolo;
#pragma pack()

	if(bp08) {
		TS_getCPUTimeStamp(&lolo.local_3);//get CPU's time stamp counter
		for(lolo.i = 0; lolo.i < bp08->dwCount; lolo.i ++) {
			lolo.local_5 = bp08->f_08[lolo.i];
			if(lolo.local_5) {
				lolo.local_4 = lolo.local_5->f_20;
				if(lolo.local_4 && lolo.local_4->f_00)
					C_00695B90(&lolo.local_3, lolo.local_4);//[local]
			}
		}//end for
	}
}

void __006969AD(struct t_local_plytopd_0c *bp08) {
	struct t_local_plytopd_24 *local_2;
	struct t_plytopd_e4 *local_1;

	local_2 = C_006968A2(bp08);//[local]get current animation frame?
	if(local_2) {
		local_1 = local_2->f_20;
		if(local_1)
			local_1->f_24 ^= 1;
	}
}

void __006969EA(LPD3DVECTOR bp08, struct t_local_plytopd_0c *bp0c) {
	struct t_local_plytopd_24 *local_1;

	local_1 = C_006968A2(bp0c);//[local]get current animation frame?
	if(local_1)
		C_0069610A(bp08, local_1->f_20);//[local]translate pos?
}

//cur anim:get rotX?
float __00696A1A(struct t_local_plytopd_0c *bp08) {
	float local_2;
	struct t_local_plytopd_24 *local_1;

	local_2 = 0;
	local_1 = C_006968A2(bp08);//[local]get current animation frame?
	if(local_1)
		local_2 = C_0069614A(local_1->f_20);//[local]get rotX?

	return local_2;
}

//cur anim:get rotY?
float __00696A55(struct t_local_plytopd_0c *bp08) {
	float local_2;
	struct t_local_plytopd_24 *local_1;

	local_2 = 0;
	local_1 = C_006968A2(bp08);//[local]get current animation frame?
	if(local_1)
		local_2 = C_0069616B(local_1->f_20);//[local]get rotY?

	return local_2;
}

//cur anim:get rotZ?
float __00696A90(struct t_local_plytopd_0c *bp08) {
	float local_2;
	struct t_local_plytopd_24 *local_1;

	local_2 = 0;
	local_1 = C_006968A2(bp08);//[local]get current animation frame?
	if(local_1)
		local_2 = C_0069618C(local_1->f_20);//[local]get rotZ?

	return local_2;
}

//cur anim:get rot_?
float __00696ACB(int bp08, struct t_local_plytopd_0c *bp0c) {
	float local_2;
	struct t_local_plytopd_24 *local_1;

	local_2 = 0;
	local_1 = C_006968A2(bp0c);//[local]get current animation frame?
	if(local_1)
		local_2 = C_006961AD(bp08, local_1->f_20);//[local]get rot_?

	return local_2;
}

//cur anim:set rotX?
void __00696B0A(float bp08, struct t_local_plytopd_0c *bp0c) {
	struct t_local_plytopd_24 *local_1;

	local_1 = C_006968A2(bp0c);//[local]get current animation frame?
	if(local_1)
		C_00696200(bp08, local_1->f_20);//set rotX?
}

//cur anim:set rotY?
void __00696B3A(float bp08, struct t_local_plytopd_0c *bp0c) {
	struct t_local_plytopd_24 *local_1;

	local_1 = C_006968A2(bp0c);//[local]get current animation frame?
	if(local_1)
		C_00696214(bp08, local_1->f_20);//set rotY?
}

//cur anim:set rotZ?
void __00696B6A(float bp08, struct t_local_plytopd_0c *bp0c) {
	struct t_local_plytopd_24 *local_1;

	local_1 = C_006968A2(bp0c);//[local]get current animation frame?
	if(local_1)
		C_00696228(bp08, local_1->f_20);//[local]set rotZ?
}

//cur anim:set rot_?
void __00696B9A(int bp08, float bp0c, struct t_local_plytopd_0c *bp10) {
	struct t_local_plytopd_24 *local_1;

	local_1 = C_006968A2(bp10);//[local]get current animation frame?
	if(local_1)
		C_0069623C(bp08, bp0c, local_1->f_20);//[local]set rot_?
}

//cur anim:get scale factor?
float __00696BCE(struct t_local_plytopd_0c *bp08) {
	float local_2;
	struct t_local_plytopd_24 *local_1;

	local_2 = 1.0f;
	local_1 = C_006968A2(bp08);//[local]get current animation frame?
	if(local_1)
		local_2 = C_00696283(local_1->f_20);//[local]get scale factor?

	return local_2;
}

//cur anim:set scale factor?
void __00696C09(float bp08, struct t_local_plytopd_0c *bp0c) {
	struct t_local_plytopd_24 *local_1;

	local_1 = C_006968A2(bp0c);//[local]get current animation frame?
	if(local_1)
		C_006962A4(bp08, local_1->f_20);//plytopd:set scale factor?
}

void __00696C39(struct t_local_plytopd_0c *bp08) {
	struct {
		struct t_local_plytopd_24 *local_3;
		struct t_plytopd_e4 *local_2;
		int i;//local_1
	}lolo;

	if(bp08) {
		for(lolo.i = 0; lolo.i < bp08->dwCount; lolo.i ++) {
			lolo.local_3 = bp08->f_08[lolo.i];
			if(lolo.local_3) {
				lolo.local_2 = lolo.local_3->f_20;
				if(lolo.local_2)
					lolo.local_2->f_20 = 0;
			}
		}//end for
	}
}

////////////////////////////////////////
//
////////////////////////////////////////

//plytopd:init blend modes?
void C_00696C96(struct tPolygonData *bp08) {
	struct {
		int i;//local_2
		struct tRenderState *local_1;
	}lolo;

	if(bp08) {
		lolo.local_1 = bp08->f_68;
		if(lolo.local_1) {
			for(lolo.i = 0; lolo.i < bp08->f_30; lolo.i ++) {
				C_00694C80(1, lolo.local_1->dwBlendMode, lolo.local_1);//plytopd:init blend mode?
				lolo.local_1 ++;
			}//end for
		}
	}
}
