/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\polygon\\polygon.cpp"

#include "../ff7.h"

//polygon:free lists
void C_00699470(struct tPolygonData *bp08) {
	if(bp08 && bp08->f_7c) {
		C_0069B131(&(bp08->f_7c[POLYGONLIST_0]));//list:free list[3]?
		C_0069B131(&(bp08->f_7c[POLYGONLIST_1]));//list:free list[3]?
		C_0069B131(&(bp08->f_7c[POLYGONLIST_2]));//list:free list[3]?
		C_0069B131(&(bp08->f_7c[POLYGONLIST_3]));//list:free list[3]?
		C_0069B131(&(bp08->f_7c[POLYGONLIST_4]));//list:free list[3]?
		C_0069B131(&(bp08->f_7c[POLYGONLIST_5]));//list:free list[3]?
		C_0069B131(&(bp08->f_7c[POLYGONLIST_6]));//list:free list[3]?
		C_0069B131(&(bp08->f_7c[POLYGONLIST_7]));//list:free list[3]?
		C_0069B131(&(bp08->f_7c[POLYGONLIST_8]));//list:free list[3]?
		mem_free(bp08->f_7c, __FF7FILE__, 0x1f);
		bp08->f_7c = 0;
	}
}

//polygon:release data
void C_0069954B(int dwReleaseLists/*bp08*/, struct tPolygonData *bp0c) {
	if(bp0c) {
		if(bp0c->pVertex) {
			mem_free(bp0c->pVertex, __FF7FILE__, 0x2b);
			bp0c->pVertex = 0;
		}
		if(bp0c->pNormal) {
			mem_free(bp0c->pNormal, __FF7FILE__, 0x30);
			bp0c->pNormal = 0;
		}
		if(bp0c->f_48) {
			mem_free(bp0c->f_48, __FF7FILE__, 0x35);
			bp0c->f_48 = 0;
		}
		if(bp0c->f_4c) {
			mem_free(bp0c->f_4c, __FF7FILE__, 0x3a);
			bp0c->f_4c = 0;
		}
		if(bp0c->pColorVertex) {
			mem_free(bp0c->pColorVertex, __FF7FILE__, 0x3f);
			bp0c->pColorVertex = 0;
		}
		if(bp0c->pColorTriangle) {
			mem_free(bp0c->pColorTriangle, __FF7FILE__, 0x44);
			bp0c->pColorTriangle = 0;
		}
		if(bp0c->pEdge) {
			mem_free(bp0c->pEdge, __FF7FILE__, 0x4a);
			bp0c->pEdge = 0;
		}
		if(bp0c->pTriangleInfo) {
			mem_free(bp0c->pTriangleInfo, __FF7FILE__, 0x50);
			bp0c->pTriangleInfo = 0;
		}
		if(bp0c->f_68) {
			mem_free(bp0c->f_68, __FF7FILE__, 0x55);
			bp0c->f_68 = 0;
		}
		if(bp0c->pGroupInfo) {
			mem_free(bp0c->pGroupInfo, __FF7FILE__, 0x5a);
			bp0c->pGroupInfo = 0;
		}
		if(bp0c->f_60) {
			mem_free(bp0c->f_60, __FF7FILE__, 0x60);
			bp0c->f_60 = 0;
		}
		if(bp0c->f_64) {
			free(bp0c->f_64);
			bp0c->f_64 = 0;
		}
		if(bp0c->pBoundingBox) {
			mem_free(bp0c->pBoundingBox, __FF7FILE__, 0x6a);
			bp0c->pBoundingBox = 0;
		}
		if(bp0c->f_74) {
			mem_free(bp0c->f_74, __FF7FILE__, 0x70);
			bp0c->f_74 = 0;
		}
		if(dwReleaseLists) {
			C_00699470(bp0c);//polygon:free lists
			mem_free(bp0c, __FF7FILE__, 0x78);
		}
	}
}

//polygon:release data(+lists)
void C_006997B6(struct tPolygonData *bp08) {
	C_0069954B(1, bp08);//polygon:release data
}

//polygon:create lists
/*<moved>*/static void C_00699838(struct tPolygonData *bp08) {
	if(bp08) {
		bp08->f_7c = (struct t_list_List **)mem_calloc(1, 9 * sizeof(struct t_list_List *), __FF7FILE__, 0x86);
		if(bp08->f_7c) {
			bp08->f_7c[POLYGONLIST_0] = C_0069B0B0(C_0069B3B0);//list:create list[2]?
			bp08->f_7c[POLYGONLIST_1] = C_0069B0B0(C_0069B3B0);//list:create list[2]?
			bp08->f_7c[POLYGONLIST_2] = C_0069B0B0(C_0069B3B0);//list:create list[2]?
			bp08->f_7c[POLYGONLIST_3] = C_0069B0B0(C_0069B3B0);//list:create list[2]?
			bp08->f_7c[POLYGONLIST_4] = C_0069B0B0(0);//list:create list[2]?
			bp08->f_7c[POLYGONLIST_5] = C_0069B0B0(C_0069B3B0);//list:create list[2]?
			bp08->f_7c[POLYGONLIST_6] = C_0069B0B0(C_0069B3B0);//list:create list[2]?
			bp08->f_7c[POLYGONLIST_7] = C_0069B0B0(C_0069B3B0);//list:create list[2]?
			bp08->f_7c[POLYGONLIST_8] = C_0069B0B0(0);//list:create list[2]?
		}
	}
}

//polygon:alloc something?
struct tPolygonData *C_006997C9(int dwCreateWithLists/*bp08*/, int dwVertexType/*bp0c*/) {
	struct tPolygonData *local_1;
	
	local_1 = (struct tPolygonData *)mem_calloc(1, sizeof(struct tPolygonData), __FF7FILE__, 0x9a);
	if(local_1) {
		local_1->dwVersion = 1;
		local_1->f_04 = 1;
		local_1->dwVertexType = dwVertexType;
		local_1->f_3c = 1;
		local_1->f_78 = 0;
		if(dwCreateWithLists)
			C_00699838(local_1);//polygon:create lists
	}

	return local_1;
}

//<moved>:void C_00699838(struct tPolygonData *);//polygon:create lists

//[local]polygon:memdup?
void *C_0069992F(int bp08, void *bp0c, const char *bp10, int bp14) {
	void *local_1;

	local_1 = mem_malloc(bp08, bp10, bp14);
	if(local_1)
		memcpy(local_1, bp0c, bp08);

	return local_1;
}

//polygon:add "index", "color", "normal", "vertex", "uv "to list #8 #4 #3 #1 #0
void C_00699972(int dwSomeIndex/*bp08*/, tBGRA *pColor/*bp0c*/, struct t_g_drv_FTexCoord *pTexCoord/*bp10*/, LPD3DVECTOR pNormal/*bp14*/, LPD3DVECTOR pVector/*bp18*/, struct tPolygonData *bp1c) {
	struct {
		void *local_5;
		void *local_4;
		void *local_3;
		struct t_list_List **local_2;
		void *local_1;
	}lolo;

	if(bp1c && bp1c->f_7c) {
		lolo.local_2 = bp1c->f_7c;
		//-- x,y,z -- #0
		if(pVector) {
			lolo.local_3 = C_0069992F(sizeof(D3DVECTOR), pVector, __FF7FILE__, 0xca);//polygon:memdup?
			C_0069B1CF(lolo.local_3, lolo.local_2[POLYGONLIST_0]);//list:add element(2)(add to tail)?
		}
		//-- normal -- #1
		if(pNormal) {
			lolo.local_4 = C_0069992F(sizeof(D3DVECTOR), pNormal, __FF7FILE__, 0xce);//polygon:memdup?
			C_0069B1CF(lolo.local_4, lolo.local_2[POLYGONLIST_1]);//list:add element(2)(add to tail)?
		}
		//-- u,v -- #3
		if(pTexCoord) {
			lolo.local_5 = C_0069992F(sizeof(struct t_g_drv_FTexCoord), pTexCoord, __FF7FILE__, 0xd2);//polygon:memdup?
			C_0069B1CF(lolo.local_5, lolo.local_2[POLYGONLIST_3]);//list:add element(2)(add to tail)?
		}
		//-- color -- #4
		if(pColor) {
			lolo.local_1 = (void *)pColor->bgra;
			C_0069B1CF(lolo.local_1, lolo.local_2[POLYGONLIST_4]);//list:add element(2)(add to tail)?
		}
		//-- some index -- #8
		if(bp1c->f_3c) {
			lolo.local_1 = (void *)dwSomeIndex;
			C_0069B1CF(lolo.local_1, lolo.local_2[POLYGONLIST_8]);//list:add element(2)(add to tail)?
		}
		//-- --
	}
}

//polygon:add "struct t_polygon_TriangleInfo" to list #5
void C_00699A7A(struct t_polygon_TriangleInfo *bp08, struct tPolygonData *bp0c) {
	void *local_2;
	struct t_list_List **local_1;

	if(bp0c) {
		local_1 = bp0c->f_7c;
		if(local_1 && bp08) {
			local_2 = C_0069992F(sizeof(struct t_polygon_TriangleInfo), bp08, __FF7FILE__, 0xeb);//polygon:memdup?
			C_0069B1CF(local_2, local_1[POLYGONLIST_5]);//list:add element(2)(add to tail)?
		}
	}
}

//polygon: add "?" and "struct t_polygon_TriangleInfo" to list #2 #5
void __00699ACD(void *bp08, struct t_polygon_TriangleInfo *bp0c, struct tPolygonData *bp10) {
	struct {
		void *local_3;
		void *local_2;
		struct t_list_List **local_1;
	}lolo;

	if(bp10) {
		lolo.local_1 = bp10->f_7c;
		if(lolo.local_1 && bp0c) {
			//-- ? -- #2
			if(bp08) {
				lolo.local_2 = C_0069992F(0xc, bp08, __FF7FILE__, 0xfb);//polygon:memdup?
				C_0069B1CF(lolo.local_2, lolo.local_1[POLYGONLIST_2]);//list:add element(2)(add to tail)?
			}
			//-- struct t_polygon_TriangleInfo -- #5
			lolo.local_3 = C_0069992F(sizeof(struct t_polygon_TriangleInfo), bp0c, __FF7FILE__, 0xfe);//polygon:memdup?
			C_0069B1CF(lolo.local_3, lolo.local_1[POLYGONLIST_5]);//list:add element(2)(add to tail)?
			//-- --
		}
	}
}

//polygon:add "normal" to list #1
void C_00699B54(LPD3DVECTOR bp08, struct tPolygonData *bp0c) {
	struct {
		void *local_2;
		struct t_list_List **local_1;
	}lolo;

	if(bp0c && bp0c->f_7c) {
		lolo.local_1 = bp0c->f_7c;
		//-- normal -- #1
		if(bp08) {
			lolo.local_2 = C_0069992F(sizeof(D3DVECTOR), bp08, __FF7FILE__, 0x10c);//polygon:memdup?
			C_0069B1CF(lolo.local_2, lolo.local_1[POLYGONLIST_1]);//list:add element(2)(add to tail)?
		}
		//-- --
	}
}

//polygon:add "struct tRenderState" to list #6
void C_00699BAA(struct tRenderState *bp08, struct tPolygonData *bp0c) {
	struct {
		void *local_2;
		struct t_list_List **local_1;
	}lolo;

	if(bp0c && bp0c->f_7c && bp08) {
		lolo.local_1 = bp0c->f_7c;
		lolo.local_2 = C_0069992F(sizeof(struct tRenderState), bp08, __FF7FILE__, 0x119);//polygon:memdup?
		C_0069B1CF(lolo.local_2, lolo.local_1[POLYGONLIST_6]);//list:add element(2)(add to tail)?
	}
}

//polygon:add "struct t_g_drv_GroupInfo" to list #7
void C_00699C00(struct t_g_drv_GroupInfo *bp08, struct tPolygonData *bp0c) {
	struct {
		void *local_2;
		struct t_list_List **local_1;
	}lolo;

	if(bp0c && bp0c->f_7c && bp08) {
		lolo.local_1 = bp0c->f_7c;
		lolo.local_2 = C_0069992F(sizeof(struct t_g_drv_GroupInfo), bp08, __FF7FILE__, 0x125);//polygon:memdup?
		C_0069B1CF(lolo.local_2, lolo.local_1[POLYGONLIST_7]);//list:add element(2)(add to tail)?
	}
}

//polygon:serialize data?
void C_00699C56(struct tPolygonData *bp08) {
	struct t_list_List **local_1;

	if(bp08 && bp08->f_7c) {
		C_0069954B(0, bp08);//polygon:release data
		local_1 = bp08->f_7c;
		bp08->dwVertexCount = C_0069B14D(local_1[POLYGONLIST_0]);//list:# of elements
		bp08->dwNormalCount = C_0069B14D(local_1[POLYGONLIST_1]);//list:# of elements
		bp08->f_14 = C_0069B14D(local_1[POLYGONLIST_2]);//list:# of elements
		bp08->f_18 = C_0069B14D(local_1[POLYGONLIST_3]);//list:# of elements
		bp08->dwColorVertexCount = C_0069B14D(local_1[POLYGONLIST_4]);//list:# of elements
		bp08->dwTriangleCount = C_0069B14D(local_1[POLYGONLIST_5]);//list:# of elements
		bp08->f_28 = 0;
		bp08->f_2c = 0;
		bp08->f_30 = C_0069B14D(local_1[POLYGONLIST_6]);//list:# of elements
		bp08->dwGroupCount = C_0069B14D(local_1[POLYGONLIST_7]);//list:# of elements
		bp08->dwBoundingBoxCount = 0;
		//-- --
		bp08->pVertex = (LPD3DVECTOR)C_0069B3CB(1, sizeof(D3DVECTOR), local_1[POLYGONLIST_0]);//list:serialize?
		bp08->pNormal = (LPD3DVECTOR)C_0069B3CB(1, sizeof(D3DVECTOR), local_1[POLYGONLIST_1]);//list:serialize?
		bp08->f_48 = C_0069B3CB(1, 0xc, local_1[POLYGONLIST_2]);//list:serialize?
		bp08->f_4c = (struct t_g_drv_FTexCoord *)C_0069B3CB(1, sizeof(struct t_g_drv_FTexCoord), local_1[POLYGONLIST_3]);//list:serialize?
		bp08->pColorVertex = (tBGRA *)C_0069B3CB(0, sizeof(tBGRA), local_1[POLYGONLIST_4]);//list:serialize?
		bp08->pTriangleInfo = (struct t_polygon_TriangleInfo *)C_0069B3CB(1, sizeof(struct t_polygon_TriangleInfo), local_1[POLYGONLIST_5]);//list:serialize?
		bp08->f_68 = (struct tRenderState *)C_0069B3CB(1, sizeof(struct tRenderState), local_1[POLYGONLIST_6]);//list:serialize?
		bp08->pGroupInfo = (struct t_g_drv_GroupInfo *)C_0069B3CB(1, sizeof(struct t_g_drv_GroupInfo), local_1[POLYGONLIST_7]);//list:serialize?
		if(bp08->f_3c)
			bp08->f_74 = (int *)C_0069B3CB(0, sizeof(int), local_1[POLYGONLIST_8]);//list:serialize?
	}
}

//polygon:empty
void C_00699E3A(struct tPolygonData *_p08) {
}

//polygon:create colors by averaging?
void C_00699E3F(struct tPolygonData *bp08) {
	struct {
		int local_16;
		float fAvgR;//local_15
		float fAvgA;//local_14
		int dwAvgB;//local_13
		float fAvgG;//local_12
		int dwAvgG;//local_11
		int dwAvgR;//local_10
		float fAvgB;//local_9
		tBGRA tDstBGRA;//local_8
		tBGRA tSrcBGRA;//local_7
		int dwAvgA;//local_6
		int k;//local_5
		int j;//local_4
		struct t_polygon_TriangleInfo *local_3;
		struct t_g_drv_GroupInfo *local_2;
		int i;//local_1
	}lolo;

	if(bp08) {
		bp08->pColorTriangle = (tBGRA *)mem_calloc(bp08->dwTriangleCount, sizeof(tBGRA), __FF7FILE__, 0x162);
		if(bp08->pColorTriangle) {
			lolo.local_2 = bp08->pGroupInfo;
			for(lolo.i = 0; lolo.i < bp08->dwGroupCount; lolo.i ++) {
				lolo.local_3 = &(bp08->pTriangleInfo[lolo.local_2->f_04]);
				for(lolo.j = 0; lolo.j < lolo.local_2->f_08; lolo.j ++) {
					lolo.fAvgR = 0.0f;
					lolo.fAvgG = 0.0f;
					lolo.fAvgB = 0.0f;
					lolo.fAvgA = 0.0f;
					for(lolo.k = 0; lolo.k < 3; lolo.k ++) {
						lolo.local_16 = lolo.local_3->f_02[lolo.k];
						lolo.tSrcBGRA = bp08->pColorVertex[lolo.local_2->f_0c + lolo.local_16];
						lolo.fAvgR += lolo.tSrcBGRA.c.r;
						lolo.fAvgG += lolo.tSrcBGRA.c.g;
						lolo.fAvgB += lolo.tSrcBGRA.c.b;
						lolo.fAvgA += lolo.tSrcBGRA.c.a;
					}//end for
					lolo.fAvgR *= 1.0f / 3.0f;
					lolo.fAvgG *= 1.0f / 3.0f;
					lolo.fAvgB *= 1.0f / 3.0f;
					lolo.fAvgA *= 1.0f / 3.0f;
					fFloat2Int(lolo.dwAvgR, lolo.fAvgR);
					fFloat2Int(lolo.dwAvgG, lolo.fAvgG);
					fFloat2Int(lolo.dwAvgB, lolo.fAvgB);
					fFloat2Int(lolo.dwAvgA, lolo.fAvgA);
					lolo.tDstBGRA.c.r = lolo.dwAvgR;
					lolo.tDstBGRA.c.g = lolo.dwAvgG;
					lolo.tDstBGRA.c.b = lolo.dwAvgB;
					lolo.tDstBGRA.c.a = lolo.dwAvgA;
					bp08->pColorTriangle[lolo.local_2->f_04 + lolo.j] = lolo.tDstBGRA;
					lolo.local_3 ++;
				}//end for
				lolo.local_2 ++;
			}//end for
		}
	}
}

//polygon:load "POLYGON FILE"
struct tPolygonData *C_0069A028(struct t_file_10 *pLocator/*bp08*/, int dwCreateWithLists/*bp0c*/, const char *bp10) {
	struct {
		struct t_file_18 *local_53;
		int dwFailed;//local_52
		struct tPolygonData *local_51;
		char local_50[200];
	}lolo;

	lolo.dwFailed = 1;
	lolo.local_51 = C_006997C9(0, 0);//polygon:alloc something?
	if(lolo.local_51) {//else 0069A3DC
		lolo.local_53 = file_open0(pLocator, bp10);
		if(lolo.local_53) {//else 0069A3DC
			if(file_read(sizeof(struct tPolygonData), lolo.local_51, lolo.local_53)) {//else 0069A3CD
				lolo.local_51->pVertex = 0;
				lolo.local_51->pNormal = 0;
				lolo.local_51->f_48 = 0;
				lolo.local_51->f_4c = 0;
				lolo.local_51->pColorVertex = 0;
				lolo.local_51->pColorTriangle = 0;
				lolo.local_51->pEdge = 0;
				lolo.local_51->pTriangleInfo = 0;
				lolo.local_51->f_60 = 0;
				lolo.local_51->f_64 = 0;
				lolo.local_51->f_68 = 0;
				lolo.local_51->pGroupInfo = 0;
				lolo.local_51->f_7c = 0;
				lolo.local_51->pBoundingBox = 0;
				lolo.local_51->f_74 = 0;
				if(lolo.local_51->dwVersion == 1) {//else 0069A3A6
					lolo.local_51->pVertex = (LPD3DVECTOR)file_allocRead(sizeof(D3DVECTOR), lolo.local_51->dwVertexCount, lolo.local_53);
					lolo.local_51->pNormal = (LPD3DVECTOR)file_allocRead(sizeof(D3DVECTOR), lolo.local_51->dwNormalCount, lolo.local_53);
					lolo.local_51->f_48 = file_allocRead(0xc, lolo.local_51->f_14, lolo.local_53);
					lolo.local_51->f_4c = (struct t_g_drv_FTexCoord *)file_allocRead(sizeof(struct t_g_drv_FTexCoord), lolo.local_51->f_18, lolo.local_53);
					lolo.local_51->pColorVertex = (tBGRA *)file_allocRead(sizeof(tBGRA), lolo.local_51->dwColorVertexCount, lolo.local_53);
					lolo.local_51->pColorTriangle = (tBGRA *)file_allocRead(sizeof(tBGRA), lolo.local_51->dwTriangleCount, lolo.local_53);
					lolo.local_51->pEdge = (struct tEdge *)file_allocRead(sizeof(struct tEdge), lolo.local_51->dwEdgeCount, lolo.local_53);
					lolo.local_51->pTriangleInfo = (struct t_polygon_TriangleInfo *)file_allocRead(sizeof(struct t_polygon_TriangleInfo), lolo.local_51->dwTriangleCount, lolo.local_53);
					lolo.local_51->f_60 = file_allocRead(0x18, lolo.local_51->f_28, lolo.local_53);
					lolo.local_51->f_64 = file_allocRead(3, lolo.local_51->f_2c, lolo.local_53);
					lolo.local_51->f_68 = (struct tRenderState *)file_allocRead(sizeof(struct tRenderState), lolo.local_51->f_30, lolo.local_53);
					lolo.local_51->pGroupInfo = (struct t_g_drv_GroupInfo *)file_allocRead(sizeof(struct t_g_drv_GroupInfo), lolo.local_51->dwGroupCount, lolo.local_53);
					lolo.local_51->pBoundingBox = (struct tBoundingBox *)file_allocRead(sizeof(struct tBoundingBox), lolo.local_51->dwBoundingBoxCount, lolo.local_53);
					if(lolo.local_51->f_3c)
						//note[issue 2]: because of [issue 1] we lack data in the file
						//and get a read error here
						lolo.local_51->f_74 = (int *)file_allocRead(sizeof(int), lolo.local_51->dwVertexCount, lolo.local_53);
					if(dwCreateWithLists) {
						C_00699838(lolo.local_51);//polygon:create lists
						C_00699E3A(lolo.local_51);//polygon:empty
					}
					lolo.dwFailed = 0;
					//goto 0069A3CD
				} else {
					sprintf(lolo.local_50, "ERROR: INVALID VERSION IN POLYGON FILE %s \n", bp10);
					dx_dbg_puts(lolo.local_50);
				}
			}
//0069A3CD
			file_close(lolo.local_53);
		}
	}
//0069A3DC
	if(lolo.dwFailed) {
		C_006997B6(lolo.local_51);//polygon:release data(+lists)
		lolo.local_51 = 0;
	}

	return lolo.local_51;
}

void C_0069A6CD(struct tPolygonData *);//polygon:"factorize" data?

//polygon:create "POLYGON FILE"
void C_0069A408(int bp08, const char *bp0c, struct tPolygonData *bp10) {
	//flag bp08 is always 0
	struct t_file_18 *local_1;

	if(bp10) {
		//-- --
		if(bp08) {
			//
		} else {
			C_0069A6CD(bp10);//polygon:"factorize" data?
		}
		//-- --
		local_1 = file_open(3/*CREATE*/, bp0c);
		if(local_1) {
			if(file_write(sizeof(struct tPolygonData), bp10, local_1)) {//else 0069A601
				file_write(bp10->dwVertexCount * sizeof(D3DVECTOR), bp10->pVertex, local_1);
				file_write(bp10->dwNormalCount * sizeof(D3DVECTOR), bp10->pNormal, local_1);
				file_write(bp10->f_14 * 0xc, bp10->f_48, local_1);
				file_write(bp10->f_18 * sizeof(struct t_g_drv_FTexCoord), bp10->f_4c, local_1);
				file_write(bp10->dwColorVertexCount * sizeof(tBGRA), bp10->pColorVertex, local_1);
				//note[issue1]: sometimes bp10->f_24 is not null while bp10->f_54 is
				//which leads to error[bug fixed in "file.cpp"]
				file_write(bp10->dwTriangleCount * sizeof(tBGRA), bp10->pColorTriangle, local_1);
				file_write(bp10->dwEdgeCount * sizeof(struct tEdge), bp10->pEdge, local_1);
				file_write(bp10->dwTriangleCount * sizeof(struct t_polygon_TriangleInfo), bp10->pTriangleInfo, local_1);
				file_write(bp10->f_28 * 0x18, bp10->f_60, local_1);
				file_write(bp10->f_2c * 3, bp10->f_64, local_1);
				file_write(bp10->f_30 * sizeof(struct tRenderState), bp10->f_68, local_1);
				file_write(bp10->dwGroupCount * sizeof(struct t_g_drv_GroupInfo), bp10->pGroupInfo, local_1);
				file_write(bp10->dwBoundingBoxCount * sizeof(struct tBoundingBox), bp10->pBoundingBox, local_1);
				if(bp10->f_3c)
					file_write(bp10->dwVertexCount * 4, bp10->f_74, local_1);
			}
			file_close(local_1);
		}
	}
}

//polygon:write "POLYGON FILE"
void C_0069A611(const char *bp08, struct tPolygonData *bp0c) {
	C_0069A408(0, bp08, bp0c);//polygon:create "POLYGON FILE"
}

//polygon:compare {u,v}?
int C_0069A628(struct t_g_drv_FTexCoord *pTexCoord_1/*bp08*/, struct t_g_drv_FTexCoord *pTexCoord_2/*bp0c*/) {
	int dwEquals;
	
	dwEquals = 0;
	if(
		pTexCoord_1 && pTexCoord_2 &&
		pTexCoord_1->fU == pTexCoord_2->fU &&
		pTexCoord_1->fV == pTexCoord_2->fV
	) dwEquals = 1;

	return dwEquals;
}

//polygon:compare {x,y,z} and colors?
int C_0069A671(LPD3DVECTOR bp08, LPD3DVECTOR bp0c, tBGRA *bp10, tBGRA *bp14) {
	int dwEquals;
	
	dwEquals = 0;
	if(
		bp08->x == bp0c->x &&
		bp08->y == bp0c->y &&
		bp08->z == bp0c->z &&
		bp10->bgra == bp14->bgra
	) dwEquals = 1;

	return dwEquals;
}

//polygon:"factorize" data?
void C_0069A6CD(struct tPolygonData *bp08) {
	struct {
		int bp_210;
		int j_3;//bp_20c
		struct t_polygon_TriangleInfo *bp_208;
		int bp_204;
		char bp_200[200];
		char bp_138[200];
		struct t_g_drv_FTexCoord *pTexCoord_2;//bp_70
		struct t_g_drv_FTexCoord *pTexCoord_1;//bp_6c
		LPD3DVECTOR bp_68;
		tBGRA *bp_64;
		LPD3DVECTOR bp_60;
		tBGRA *bp_5c;
		struct t_g_drv_GroupInfo *bp_58;
		int k_2;//bp_54
		int bp_50;
		int k_1;//bp_4c
		int *bp_48;
		int bp_44;
		int bp_40;
		int i;//bp_3c
		int bp_38;
		int bp_34;
		int bp_30;
		int j_1;//bp_2c
		int *bp_28;
		int j_2;//bp_24
		int bp_20;
		int *bp_1c;
		int bp_18;
		struct t_polygon_TriangleInfo *bp_14;
		int *bp_10;
		int *bp_0c;
		int bp_08;
		int *bp_04;
	}lolo;

	if(bp08) {
		lolo.bp_1c = (int *)mem_calloc(bp08->dwVertexCount, sizeof(int), __FF7FILE__, 0x29e);
		lolo.bp_04 = (int *)mem_calloc(bp08->dwVertexCount, sizeof(int), __FF7FILE__, 0x29f);
		lolo.bp_10 = (int *)mem_calloc(bp08->dwVertexCount, sizeof(int), __FF7FILE__, 0x2a0);
		lolo.bp_0c = (int *)mem_calloc(bp08->dwVertexCount, sizeof(int), __FF7FILE__, 0x2a1);
		lolo.bp_28 = (int *)mem_calloc(bp08->dwVertexCount, sizeof(int), __FF7FILE__, 0x2a2);
		lolo.bp_48 = (int *)mem_calloc(bp08->dwVertexCount, sizeof(int), __FF7FILE__, 0x2a3);
		if(lolo.bp_1c && lolo.bp_04 && lolo.bp_10 && lolo.bp_0c) {//else 0069AEC6
			lolo.bp_58 = bp08->pGroupInfo;
			for(lolo.i = 0; lolo.i < bp08->dwGroupCount; lolo.i ++) {
				lolo.bp_20 = 0;
				lolo.bp_30 = 0;
				for(lolo.j_1 = 0; lolo.j_1 < lolo.bp_58->f_10; lolo.j_1 ++) {
					lolo.bp_1c[lolo.bp_58->f_0c + lolo.j_1] = lolo.j_1;
					//-- is textured --
					if(lolo.bp_58->f_30)
						lolo.bp_0c[lolo.bp_58->f_2c + lolo.j_1] = lolo.j_1;
					//-- --
					lolo.bp_68 = &(bp08->pVertex[lolo.bp_58->f_0c + lolo.j_1]);
					lolo.bp_5c = &(bp08->pColorVertex[lolo.bp_58->f_0c + lolo.j_1]);
					for(lolo.k_1 = 0; lolo.k_1 < lolo.j_1; lolo.k_1 ++) {
						if(lolo.j_1 != lolo.k_1) {//else 0069A983
							lolo.bp_60 = &(bp08->pVertex[lolo.bp_58->f_0c + lolo.k_1]);
							lolo.bp_64 = &(bp08->pColorVertex[lolo.bp_58->f_0c + lolo.k_1]);
							if(C_0069A671(lolo.bp_68, lolo.bp_60, lolo.bp_5c, lolo.bp_64)) {//polygon:compare {x,y,z} and colors?//else 0069A983
								if(lolo.bp_58->f_30) {//else 0069A966
									//textured
									lolo.pTexCoord_1 = &(bp08->f_4c[lolo.bp_58->f_2c + lolo.j_1]);
									lolo.pTexCoord_2 = &(bp08->f_4c[lolo.bp_58->f_2c + lolo.k_1]);
									if(C_0069A628(lolo.pTexCoord_1, lolo.pTexCoord_2)) {//polygon:compare {u,v}?//else 0069A964
										lolo.bp_1c[lolo.bp_58->f_0c + lolo.j_1] = lolo.k_1;
										lolo.bp_0c[lolo.bp_58->f_2c + lolo.j_1] = lolo.k_1;
										lolo.bp_30 ++;
										lolo.bp_20 ++;
										break;
									}
									//goto 0069A983
								} else {
									//non textured
									lolo.bp_1c[lolo.bp_58->f_0c + lolo.j_1] = lolo.k_1;
									lolo.bp_20 ++;
									break;
								}
							}
						}
					}//end for
				}//end for
				//-- --
				if(0) {
					sprintf(lolo.bp_138, "MATCHES: %d OUT OF %d \n", lolo.bp_20, lolo.bp_58->f_10);
					dx_dbg_puts(lolo.bp_138);
				}
				//-- textured --
				if(0) {
					if(lolo.bp_58->f_30) {
						sprintf(lolo.bp_200, "T MATCHES: %d OUT OF %d \n", lolo.bp_30, lolo.bp_58->f_10);
						dx_dbg_puts(lolo.bp_200);
					}
				}
				//-- --
				lolo.bp_58 ++;
			}//end for
			lolo.bp_08 = 0;
			lolo.bp_44 = 0;
			lolo.bp_58 = bp08->pGroupInfo;
			for(lolo.i = 0; lolo.i < bp08->dwGroupCount; lolo.i ++) {
				lolo.bp_14 = &(bp08->pTriangleInfo[lolo.bp_44]);
				for(lolo.j_2 = 0; lolo.j_2 < lolo.bp_58->f_08; lolo.j_2 ++) {
					for(lolo.k_2 = 0; lolo.k_2 < 3; lolo.k_2 ++) {
						lolo.bp_204 = lolo.bp_14->f_02[lolo.k_2];
						lolo.bp_14->f_02[lolo.k_2] = lolo.bp_1c[lolo.bp_08 + lolo.bp_204];
					}
					lolo.bp_14 ++;
				}
				lolo.bp_08 += lolo.bp_58->f_10;
				lolo.bp_44 += lolo.bp_58->f_08;
				lolo.bp_58 ++;
			}
			lolo.bp_38 = 0;
			lolo.bp_08 = 0;
			lolo.bp_40 = 0;
			lolo.bp_34 = 0;
			lolo.bp_58 = bp08->pGroupInfo;
			for(lolo.i = 0; lolo.i < bp08->dwGroupCount; lolo.i ++) {
				lolo.bp_18 = 0;
				lolo.bp_50 = 0;
				for(lolo.j_1 = 0; lolo.j_1 < lolo.bp_58->f_10; lolo.j_1 ++) {
					if(lolo.j_1 != lolo.bp_1c[lolo.bp_08 + lolo.j_1]) {//else 0069ABA3
						lolo.bp_38 ++;
						lolo.bp_18 ++;
						//-- textured --
						if(lolo.bp_58->f_30) {
							lolo.bp_40 ++;
							lolo.bp_50 ++;
						}
						//-- --
						//goto 0069AC55
					} else {
						bp08->pVertex[lolo.bp_08 + lolo.j_1 - lolo.bp_38] = bp08->pVertex[lolo.bp_08 + lolo.j_1];
						bp08->pColorVertex[lolo.bp_08 + lolo.j_1 - lolo.bp_38] = bp08->pColorVertex[lolo.bp_08 + lolo.j_1];
						if(bp08->f_3c)
							bp08->f_74[lolo.bp_08 + lolo.j_1 - lolo.bp_38] = bp08->f_74[lolo.bp_08 + lolo.j_1];
						//-- textured --
						if(lolo.bp_58->f_30)
							bp08->f_4c[lolo.bp_34 + lolo.j_1 - lolo.bp_40] = bp08->f_4c[lolo.bp_34 + lolo.j_1];
						//-- --
					}
					lolo.bp_10[lolo.bp_08 + lolo.j_1] = lolo.bp_18;
					lolo.bp_04[lolo.bp_08 + lolo.j_1] = lolo.bp_38;
					//-- textured --
					if(lolo.bp_58->f_30) {
						lolo.bp_48[lolo.bp_34 + lolo.j_1] = lolo.bp_50;
						lolo.bp_28[lolo.bp_34 + lolo.j_1] = lolo.bp_40;
					}
					//-- --
				}//end for
				lolo.bp_08 += lolo.bp_58->f_10;
				//-- textured --
				if(lolo.bp_58->f_30)
					lolo.bp_34 += lolo.bp_58->f_10;
				//-- --
				lolo.bp_58 ++;
			}//end for
			lolo.bp_08 = 0;
			lolo.bp_44 = 0;
			lolo.bp_58 = bp08->pGroupInfo;
			for(lolo.i = 0; lolo.i < bp08->dwGroupCount; lolo.i ++) {
				lolo.bp_208 = &(bp08->pTriangleInfo[lolo.bp_44]);
				for(lolo.j_3 = 0; lolo.j_3 < lolo.bp_58->f_08; lolo.j_3 ++) {
					for(lolo.k_2 = 0; lolo.k_2 < 3; lolo.k_2 ++) {
						lolo.bp_208->f_02[lolo.k_2] = lolo.bp_208->f_02[lolo.k_2] - lolo.bp_10[lolo.bp_08 + lolo.bp_208->f_02[lolo.k_2]];
					}
					lolo.bp_208 ++;
				}
				lolo.bp_08 += lolo.bp_58->f_10;
				lolo.bp_44 += lolo.bp_58->f_08;
				lolo.bp_58 ++;
			}
			lolo.bp_58 = bp08->pGroupInfo;
			for(lolo.i = 0; lolo.i < bp08->dwGroupCount; lolo.i ++) {
				lolo.bp_210 = (lolo.bp_58->f_0c + lolo.bp_58->f_10 - 1) - lolo.bp_04[lolo.bp_58->f_0c + lolo.bp_58->f_10 - 1];
				lolo.bp_58->f_0c -= lolo.bp_04[lolo.bp_58->f_0c];
				lolo.bp_58->f_10 = lolo.bp_210 - lolo.bp_58->f_0c + 1;
				//-- textured --
				if(lolo.bp_58->f_30)
					lolo.bp_58->f_2c -= lolo.bp_28[lolo.bp_58->f_2c];
				//-- --
				lolo.bp_58 ++;
			}
			bp08->dwVertexCount -= lolo.bp_04[bp08->dwVertexCount - 1];
			bp08->dwColorVertexCount = bp08->dwVertexCount;
			if(bp08->f_18 > 0)
				bp08->f_18 -= lolo.bp_28[bp08->f_18 - 1];
		}
//0069AEC6
		mem_free(lolo.bp_1c, __FF7FILE__, 0x3a2);
		mem_free(lolo.bp_04, __FF7FILE__, 0x3a3);
		mem_free(lolo.bp_10, __FF7FILE__, 0x3a4);
		mem_free(lolo.bp_0c, __FF7FILE__, 0x3a5);
		mem_free(lolo.bp_28, __FF7FILE__, 0x3a6);
		mem_free(lolo.bp_48, __FF7FILE__, 0x3a7);
	}
}


//polygon:scale vertices
void C_0069AF4F(float fScale/*bp08*/, struct tPolygonData *bp0c) {
	struct {
		int i;//local_2
		LPD3DVECTOR local_1;
	}lolo;

	if(bp0c) {
		lolo.local_1 = bp0c->pVertex;
		for(lolo.i = 0; lolo.i < bp0c->dwVertexCount; lolo.i ++) {
			lolo.local_1->x *= fScale;
			lolo.local_1->y *= fScale;
			lolo.local_1->z *= fScale;
			lolo.local_1 ++;
		}//end for
	}
}
