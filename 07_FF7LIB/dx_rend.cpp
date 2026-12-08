/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\dx_rend.cpp"

#include "../ff7.h"
////////////////////////////////////////
struct t_dx_rend_24_info {
	/*00*/int dwBufferSize;
	/*04*/void *lpData;
	/*08*/int dwVertexOffset;
	/*0c*/int dwVertexCount;
	/*10*/int dwInstructionOffset;
	/*14*/int dwInstructionLength;
	/*18*/int dwHVertexOffset;
	/*1c*/int dwRenderStateCount;
	/*20*/int dwLightStateCount;
};
////////////////////////////////////////
D3DMATRIX D_00912288 = {
	1.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 1.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 1.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 1.0f
};
////////////////////////////////////////
//[local]alpha blend related?
void C_0069FCA0(tBGRA *bp08, struct tRenderState *bp0c) {
	tBGRA local_1;

	if(bp0c && (bp0c->f_08 & BIT(G_DRV_STATE_0A))) {
		local_1 = *bp08;
		local_1.c.a = (unsigned char)bp0c->dwBlendAlpha;
		*bp08 = local_1;
	}
}

//dx_rend:release "struct tPolygonInfo"?
void C_0069FCD7(struct tPolygonInfo *bp08) {
	int i;

	if(bp08) {
		mem_free(bp08->f_58, __FF7FILE__, 0x4bf);
		C_006700E0(bp08->dwGroupCount, bp08->f_5c);//dx_sfx:release some memory?
		mem_free(bp08->f_3c, __FF7FILE__, 0x4c3);
		if(bp08->f_50) {
			for(i = 0; i < bp08->dwGroupCount; i ++)
				C_006A34C8(bp08->f_50[i]);//dx_rend5:release "struct tIndexedPrimitives"
			mem_free(bp08->f_50, __FF7FILE__, 0x4cc);
		}
		if(bp08->f_48) {
			for(i = 0; i < bp08->dwGroupCount; i ++)
				RELEASE(bp08->f_48[i]);
			mem_free(bp08->f_48, __FF7FILE__, 0x4da);
		}
		if(bp08->f_4c) {
			for(i = 0; i < bp08->dwGroupCount; i ++)
				RELEASE(bp08->f_4c[i]);
			mem_free(bp08->f_4c, __FF7FILE__, 0x4e8);
		}
		mem_free(bp08->f_ac, __FF7FILE__, 0x4eb);
		mem_free(bp08, __FF7FILE__, 0x4ed);
	}
}

//dx_rend:allocate "struct tPolygonInfo"?
struct tPolygonInfo *C_0069FEB5() {
	struct tPolygonInfo *local_1;
	
	local_1 = (struct tPolygonInfo *)mem_calloc(1, sizeof(struct tPolygonInfo), __FF7FILE__, 0x4f5);
	if(local_1) {
		local_1->dwActive = 1;
		local_1->dwClipped = 1;
		local_1->f_2c = 1;
	}

	return local_1;
}

//[D3D]GRAPHIC_0_40:PolyAllocMemory
int C_0069FEFF(struct tPolygonInfo *bp08) {
	int dwSuccess;
	
	dwSuccess = 0;
	if(bp08) {
		bp08->f_48 = (LPUNKNOWN *)mem_calloc(bp08->dwGroupCount, sizeof(LPUNKNOWN), __FF7FILE__, 0x508);
		bp08->f_4c = (LPDIRECT3DEXECUTEBUFFER *)mem_calloc(bp08->dwGroupCount, sizeof(LPDIRECT3DEXECUTEBUFFER), __FF7FILE__, 0x509);
		if(bp08->f_48 && bp08->f_4c)
			dwSuccess = 1;
	}

	return dwSuccess;
}

void C_006A037D(struct t_dx_rend_24_info *);//[local]clean "struct t_dx_rend_24_info *"
int C_006A0390(int, struct tMatrixInfo *, struct tRenderState *, struct t_g_drv_GroupInfo *, struct tPolygonData *, struct t_dx_rend_24_info *, struct tPolygonInfo *);//[local]compile/execute buffer

//[D3D]GRAPHIC_0_44:PolyLoad(1)
int C_0069FF72(int dwIndex/*bp08*/, struct tMatrixInfo *bp0c, struct tRenderState *bp10, struct t_g_drv_GroupInfo *bp14, struct tPolygonData *bp18, struct tPolygonInfo *bp1c, struct t_aa0 *bp20) {
	struct {
		D3DEXECUTEDATA local_89;
		LPD3DEXECUTEBUFFERDESC local_77;
		struct t_dx_rend_24_info local_76;
		LPD3DEXECUTEBUFFERDESC local_67;
		struct t_dx_rend_24_info local_66;
		char local_57[200];
		D3DEXECUTEBUFFERDESC local_7;
		int dwSuccess;//local_2
		int local_1;
	}lolo;

	lolo.dwSuccess = 0;
	lolo.local_67 = &lolo.local_7;
	lolo.local_1 = C_00666BCC(bp20);//get "struct t_aa0:f_838"
	C_00666BF0(0, bp20);//set "struct t_aa0:f_838/f_834"
	C_006A037D(&lolo.local_76);//[local]clean "struct t_dx_rend_24_info *"
	C_006A037D(&lolo.local_66);//[local]clean "struct t_dx_rend_24_info *"
	lolo.dwSuccess = 0;
	if(bp1c && C_006A0390(0, bp0c, bp10, bp14, bp18, &lolo.local_76, bp1c)) {//[local]compile/execute buffer//else 006A0365
		memset(lolo.local_67, 0, sizeof(D3DEXECUTEBUFFERDESC));//0x14
		lolo.local_67->dwSize = sizeof(D3DEXECUTEBUFFERDESC);
		lolo.local_67->dwFlags = D3DDEB_BUFSIZE;//1
		lolo.local_67->dwBufferSize = lolo.local_76.dwBufferSize;
		//-- --
		sprintf(lolo.local_57, "EXECUTE BUFFER COMPILE SIZE %d. \n", lolo.local_76.dwBufferSize);
		dx_dbg_puts(lolo.local_57);
		sprintf(lolo.local_57, "RENDER STATES %d. \n", lolo.local_76.dwRenderStateCount);
		dx_dbg_puts(lolo.local_57);
		sprintf(lolo.local_57, "LIGHT STATES  %d. \n", lolo.local_76.dwLightStateCount);
		dx_dbg_puts(lolo.local_57);
		//-- --
		if(dx_dbg_Try(bp20->lpD3DDevice->CreateExecuteBuffer(lolo.local_67, &(bp1c->f_4c[dwIndex]), 0), __FF7FILE__, 0x53e)) {//else 006A0365
			//-- --
			sprintf(lolo.local_57, "EXECUTE BUFFER OBJECT %p \n", bp1c->f_4c[dwIndex]);
			dx_dbg_puts(lolo.local_57);
			//-- --
			lolo.local_77 = lolo.local_67;
			if(dx_dbg_Try(bp1c->f_4c[dwIndex]->Lock(lolo.local_77), __FF7FILE__, 0x557)) {//else 006A0365
				//-- --
				sprintf(lolo.local_57, "EXECUTE BUFFER POINTER %p  SIZE %d. \n", lolo.local_77->lpData, lolo.local_77->dwBufferSize);
				dx_dbg_puts(lolo.local_57);
				//-- --
				if(lolo.local_77->lpData) {//else 006A0327
					lolo.local_66.dwBufferSize = lolo.local_76.dwBufferSize;
					lolo.local_66.lpData = lolo.local_77->lpData;
					lolo.local_66.dwLightStateCount = lolo.local_76.dwLightStateCount;
					lolo.local_66.dwRenderStateCount = lolo.local_76.dwRenderStateCount;
					if(C_006A0390(1, bp0c, bp10, bp14, bp18, &lolo.local_66, bp1c)) {//[local]compile/execute buffer//else 006A0325
						dx_dbg_puts("AFTER DATA COMPILE \n");
						if(dx_dbg_Try(bp1c->f_4c[dwIndex]->Unlock(), __FF7FILE__, 0x575)) {//else 006A0325
							dx_dbg_puts("AFTER UNLOCK \n");
							//-- --
							memset(&lolo.local_89, 0, sizeof(D3DEXECUTEDATA));//0x30
							lolo.local_89.dwSize = sizeof(D3DEXECUTEDATA);
							lolo.local_89.dwVertexOffset = lolo.local_66.dwVertexOffset;
							lolo.local_89.dwVertexCount = lolo.local_66.dwVertexCount;
							lolo.local_89.dwInstructionOffset = lolo.local_66.dwInstructionOffset;
							lolo.local_89.dwInstructionLength = lolo.local_66.dwInstructionLength;
							lolo.local_89.dwHVertexOffset = lolo.local_66.dwHVertexOffset;
							if(dx_dbg_Try(bp1c->f_4c[dwIndex]->SetExecuteData(&lolo.local_89), __FF7FILE__, 0x58d)) {//else 006A0325
								dx_dbg_puts("EXECUTE BUFFER CREATED AND SET \n");
								lolo.dwSuccess = 1;
							}
							//-- --
						}
					}
//006A0325	goto 006A0365
				} else {
					dx_dbg_puts("ERROR: INVALID EXECUTION BUFFER DATA POINTER. \n");
					dx_dbg_Try(bp1c->f_4c[dwIndex]->Unlock(), __FF7FILE__, 0x59e);
				}
			}
		}
	}
//006A0365
	C_00666BF0(lolo.local_1, bp20);//set "struct t_aa0:f_838/f_834"

	return lolo.dwSuccess;
}

//[local]clean "struct t_dx_rend_24_info *"
void C_006A037D(struct t_dx_rend_24_info *bp08) {
	memset(bp08, 0, sizeof(struct t_dx_rend_24_info));
}

unsigned char *C_006A08B6(D3DOPCODE, int, int, int *, unsigned char *);//[local]
unsigned char *C_006A0905(D3DTRANSFORMSTATETYPE, int, int *, int *, unsigned char *);//[local]
void *C_006A0956(void *, struct tRenderState *, struct t_g_drv_GroupInfo *, struct tPolygonData *, struct tPolygonInfo *);//[local]make vertices stream

int C_006A0E4D(struct tPolygonData *);//[local]get polygon's vertex's size
unsigned char *C_006A0E99(int, int, int *, unsigned char*, struct tRenderState *, struct t_dx_rend_24_info *);//[local]make instuctions stream?
unsigned char *C_006A0E1B(int, int *, unsigned char *);
unsigned char *C_006A1935(int, int *, unsigned char *, struct t_g_drv_GroupInfo *, struct tPolygonData *);//[local]

//[local]compile/execute buffer
int C_006A0390(int bp08/*0:compute size,1=make buffer*/, struct tMatrixInfo *bp0c, struct tRenderState *bp10, struct t_g_drv_GroupInfo *bp14, struct tPolygonData *bp18, struct t_dx_rend_24_info *bp1c, struct tPolygonInfo *bp20) {
	struct {
		int local_63;
		int local_62;
		LPD3DPROCESSVERTICES local_61;
		int local_60;
		int local_59;
		int local_58;
		int local_57;
		int dwVertexCount;//local_56
		int local_55;
		int local_54;
		int dwBufferSize;//local_53
		unsigned char *local_52;
		int success;//local_51
		char local_50[200];
	}lolo;

	lolo.local_52 = 0;
	lolo.success = 0;

	if(bp14)
		lolo.dwVertexCount = bp14->f_10;
	else if(bp18)
		lolo.dwVertexCount = bp18->dwVertexCount;
	else
		lolo.dwVertexCount = 0;

	if(bp08 == 0) {
		bp1c->dwBufferSize = 0;
		bp1c->lpData = 0;
	} else {
		lolo.local_52 = (unsigned char *)bp1c->lpData;
	}
	//====---- VERTEX LIST ----====
	lolo.local_54 = 0;
	lolo.local_55 = 0;
	if(bp18) {
		lolo.local_54 = C_006A0E4D(bp18);//[local]get polygon's vertex's size
		lolo.local_55 = lolo.dwVertexCount * lolo.local_54;
		if(bp08 == 1)
			lolo.local_52 = (unsigned char *)C_006A0956(lolo.local_52, bp10, bp14, bp18, bp20);//[local]make vertices stream
	}
	dx_dbg_puts("AFTER VERTEX LIST \n");
	//====---- INSTRUCTION LIST ----====
	lolo.dwBufferSize = 0;
	if(bp10) {
		lolo.local_52 = C_006A0E99(lolo.local_55, bp08, &lolo.local_57, lolo.local_52, bp10, bp1c);//[local]make instuctions stream?
		lolo.dwBufferSize += lolo.local_57;
	}
	dx_dbg_puts("AFTER INSTRUCTION LIST \n");
	//====---- TRANSFORM ----====
	if(bp0c) {//else 006A0610
		lolo.local_59 = 0;
		lolo.local_58 = 0;
		if(bp0c->f_20) {
			lolo.local_52 = C_006A08B6(D3DOP_STATETRANSFORM, sizeof(D3DSTATE), 1, &lolo.local_59, lolo.local_52);//[local]
			lolo.local_52 = C_006A0905(D3DTRANSFORMSTATE_WORLD/*1*/, bp0c->f_20, &lolo.local_58, &lolo.local_59, lolo.local_52);//[local]
		}
		if(bp0c->f_24) {
			lolo.local_52 = C_006A08B6(D3DOP_STATETRANSFORM, sizeof(D3DSTATE), 1, &lolo.local_59, lolo.local_52);//[local]
			lolo.local_52 = C_006A0905(D3DTRANSFORMSTATE_VIEW/*2*/, bp0c->f_24, &lolo.local_58, &lolo.local_59, lolo.local_52);//[local]
		}
		if(bp0c->f_28) {
			lolo.local_52 = C_006A08B6(D3DOP_STATETRANSFORM, sizeof(D3DSTATE), 1, &lolo.local_59, lolo.local_52);//[local]
			lolo.local_52 = C_006A0905(D3DTRANSFORMSTATE_PROJECTION/*3*/, bp0c->f_28, &lolo.local_58, &lolo.local_59, lolo.local_52);//[local]
		}
		lolo.dwBufferSize += lolo.local_59;
	}
	dx_dbg_puts("AFTER TRANSFORM \n");
	//====---- PROCESS VERTICES ----====
	if(bp18) {//else 006A0741
		dx_dbg_puts("STARTING PROCESS VERTICES \n");
		switch(bp18->dwVertexType) {
			case 0: lolo.local_60 = D3DPROCESSVERTICES_TRANSFORMLIGHT/*0*/; break;
			case 1: lolo.local_60 = D3DPROCESSVERTICES_TRANSFORM/*1*/; break;
			case 2: lolo.local_60 = D3DPROCESSVERTICES_COPY/*2*/; break;
			default:
				lolo.local_60 = D3DPROCESSVERTICES_TRANSFORMLIGHT/*0*/;
		}
		lolo.local_52 = C_006A08B6(D3DOP_PROCESSVERTICES, sizeof(D3DPROCESSVERTICES), 1, &lolo.dwBufferSize, lolo.local_52);//[local]
		if(lolo.local_52) {
			lolo.local_61 = (LPD3DPROCESSVERTICES)lolo.local_52;
			memset(lolo.local_61, 0, sizeof(D3DPROCESSVERTICES));
			lolo.local_61->dwFlags = lolo.local_60;
			lolo.local_61->wStart = 0;
			lolo.local_61->wDest = 0;
			lolo.local_61->dwCount = lolo.dwVertexCount;
			lolo.local_61->dwReserved = 0;
			lolo.local_61 ++;
			lolo.local_52 = (unsigned char *)lolo.local_61;
		}
		lolo.dwBufferSize += sizeof(D3DPROCESSVERTICES);
	}
	dx_dbg_puts("AFTER PROCESS VERTICES \n");
	//====---- TRIANGLE LIST ----====
	lolo.local_52 = C_006A0E1B(8, &lolo.dwBufferSize, lolo.local_52);//[local]
	lolo.local_52 = C_006A1935(bp08, &lolo.local_62, lolo.local_52, bp14, bp18);//[local]
	lolo.dwBufferSize += lolo.local_62;
	dx_dbg_puts("AFTER TRIANGLE LIST \n");
	//====---- D3DOP_EXIT ----====
	lolo.local_52 = C_006A08B6(D3DOP_EXIT, 0, 0, &lolo.dwBufferSize, lolo.local_52);//[local]
	dx_dbg_puts("AFTER D3DOP_EXIT \n");
	//====---- ----====
	if(bp08 == 1) {//else 006A0891
		lolo.local_63 = (unsigned)(lolo.local_52 - (unsigned char *)bp1c->lpData);
		if(lolo.local_63 == bp1c->dwBufferSize) {//else 006A085F
			bp1c->dwVertexOffset = 0;
			bp1c->dwVertexCount = 0;
			if(bp18)
				bp1c->dwVertexCount = lolo.dwVertexCount;
			bp1c->dwInstructionOffset = lolo.local_55;
			bp1c->dwInstructionLength = lolo.dwBufferSize;
			bp1c->dwHVertexOffset = 0;
			lolo.success = 1;
		} else {
			sprintf(lolo.local_50, "ERROR: EXECUTION BUFFER COMPILE SIZE %d != COMPILE DATA SIZE %d \n", bp1c->dwBufferSize, lolo.local_63);
			dx_dbg_puts(lolo.local_50);
		}
	} else {
		bp1c->dwBufferSize = lolo.local_55 + lolo.dwBufferSize;
		lolo.success = 1;
	}

	return lolo.success;
}

//[local]
unsigned char *C_006A08B6(D3DOPCODE bp08, int dwSize/*bp0c*/, int bp10, int *pdwBufferSize/*bp14*/, unsigned char *bp18) {
	LPD3DINSTRUCTION local_1;

	*pdwBufferSize += sizeof(D3DINSTRUCTION);
	if(bp18) {
		local_1 = (LPD3DINSTRUCTION)bp18;
		local_1->bOpcode = bp08;
		local_1->bSize = dwSize;
		local_1->wCount = bp10;
		local_1 ++;
		bp18 = (unsigned char *)local_1;
	}

	return bp18;
}

//[local]
unsigned char *C_006A0905(D3DTRANSFORMSTATETYPE bp08, int bp0c, int *bp10, int *pdwBufferSize/*bp14*/, unsigned char *bp18) {
	LPD3DSTATE local_1;

	*pdwBufferSize += sizeof(D3DSTATE);
	*bp10 += 1;
	if(bp18) {
		local_1 = (LPD3DSTATE)bp18;
		local_1->dtstTransformStateType = bp08;
		local_1->dwArg[0] = bp0c;
		local_1 ++;
		bp18 = (unsigned char *)local_1;
	}

	return bp18;
}

//[local]make vertices stream
void *C_006A0956(void *bp08, struct tRenderState *bp0c, struct t_g_drv_GroupInfo *bp10, struct tPolygonData *bp14, struct tPolygonInfo *bp18) {
	struct {
		LPD3DTLVERTEX local_13;
		float local_12;
		LPD3DLVERTEX local_11;
		LPD3DLVERTEX local_10;
		void *local_9;
		void *local_8;
		LPD3DVERTEX local_7;
		int local_6;
		int i;//local_5
		int dwVertexCount;//local_4
		int local_3;
		int local_2;
		int local_1;
	}lolo;

	lolo.local_6 = 0;
	if(bp10) {
		lolo.dwVertexCount = bp10->f_10;//# vertices
		lolo.local_3 = bp10->f_0c;//start vertex
		lolo.local_2 = lolo.local_1 = bp10->f_2c;//start [u,v]
		lolo.local_6 = bp10->f_30;//has [u,v]?
	} else {
		lolo.dwVertexCount = bp14->dwVertexCount;
		lolo.local_3 = 0;//start vertex
		lolo.local_2 = lolo.local_1 = 0;//start [u,v]
		lolo.local_6 = (bp14->f_18 > 0);//has [u,v]?
	}
	switch(bp14->dwVertexType) {
		case 0:
			lolo.local_7 = (LPD3DVERTEX)bp08;
			for(lolo.i = lolo.local_3; lolo.i < lolo.local_3 + lolo.dwVertexCount; lolo.i ++) {
				lolo.local_7->x = bp14->pVertex[lolo.i].x;
				lolo.local_7->y = bp14->pVertex[lolo.i].y;
				lolo.local_7->z = bp14->pVertex[lolo.i].z;
				if(bp14->dwNormalCount > 0) {
					lolo.local_7->nx = bp14->pNormal[lolo.i].x;
					lolo.local_7->ny = bp14->pNormal[lolo.i].y;
					lolo.local_7->nz = bp14->pNormal[lolo.i].z;
				} else {
					lolo.local_7->nx = 1.0f;
					lolo.local_7->ny = 0;
					lolo.local_7->nz = 0;
				}
				if(lolo.local_6 && lolo.local_2 < bp14->f_18) {
					lolo.local_7->tu = bp14->f_4c[lolo.local_2].fU;
					lolo.local_7->tv = bp14->f_4c[lolo.local_2].fV;
				} else {
					lolo.local_7->tu = 0;
					lolo.local_7->tv = 0;
				}
				lolo.local_7 ++;
				lolo.local_2 ++;
			}
			bp08 = lolo.local_7;
		break;
		case 1:
			//-- --
			if(bp14->f_78) {
				lolo.local_11 = (LPD3DLVERTEX)mem_calloc(1, lolo.dwVertexCount * sizeof(D3DLVERTEX), __FF7FILE__, 0x11c);
				lolo.local_9 = mem_calloc(1, lolo.dwVertexCount * 0x20, __FF7FILE__, 0x11d);
				lolo.local_8 = mem_calloc(1, lolo.dwVertexCount * 0x10, __FF7FILE__, 0x11e);
				bp18->f_60 = 0x34;
				bp18->f_64 = lolo.local_11;
				bp18->f_68 = 0x20;
				bp18->f_6c = lolo.local_9;
				bp18->f_70 = 0x20;
				bp18->f_74 = lolo.local_8;
				bp18->f_78 = 0x3f;
			}
			//-- --
			lolo.local_10 = (LPD3DLVERTEX)bp08;
			for(lolo.i = lolo.local_3; lolo.i < lolo.local_3 + lolo.dwVertexCount; lolo.i ++) {
				lolo.local_10->x = bp14->pVertex[lolo.i].x;
				lolo.local_10->y = bp14->pVertex[lolo.i].y;
				lolo.local_10->z = bp14->pVertex[lolo.i].z;
				lolo.local_10->dwReserved = 0;
				lolo.local_10->color = bp14->pColorVertex[lolo.i].bgra;
				C_0069FCA0((tBGRA *)&(lolo.local_10->color), bp0c);//[local]alpha blend related?
				lolo.local_10->specular = 0xff000000;
				if(lolo.local_6 > 0 && lolo.local_2 < bp14->f_18) {
					lolo.local_10->tu = bp14->f_4c[lolo.local_2].fU;
					lolo.local_10->tv = bp14->f_4c[lolo.local_2].fV;
				} else {
					lolo.local_10->tu = 0;
					lolo.local_10->tv = 0;
				}
				//-- --
				if(bp14->f_78)
					lolo.local_11[lolo.i] = *lolo.local_10;
				//-- --
				lolo.local_10 ++;
				lolo.local_2 ++;
			}
			bp08 = lolo.local_10;
		break;
		case 2:
			lolo.local_13 = (LPD3DTLVERTEX)bp08;
			for(lolo.i = lolo.local_3; lolo.i < lolo.local_3 + lolo.dwVertexCount; lolo.i ++) {
				lolo.local_13->sx = bp14->pVertex[lolo.i].x;
				lolo.local_13->sy = bp14->pVertex[lolo.i].y;
				lolo.local_13->sz = bp14->pVertex[lolo.i].z;
				lolo.local_12 = 1.0f;
				lolo.local_13->rhw = /*D_007B7B80*/1.0f / lolo.local_12;
				lolo.local_13->color = bp14->pColorVertex[lolo.i].bgra;
				C_0069FCA0((tBGRA *)&(lolo.local_13->color), bp0c);//[local]alpha blend related?
				lolo.local_13->specular = 0xff000000;
				if(lolo.local_6 > 0 && lolo.local_2 < bp14->f_18) {
					lolo.local_13->tu = bp14->f_4c[lolo.local_2].fU;
					lolo.local_13->tv = bp14->f_4c[lolo.local_2].fV;
				} else {
					lolo.local_13->tu = 0;
					lolo.local_13->tv = 0;
				}
				lolo.local_13 ++;
				lolo.local_2 ++;
			}
			bp08 = lolo.local_13;
		break;
	}//end switch

	return bp08;
}

//[local]
unsigned char *C_006A0E1B(int bp08, int *pdwBufferSize/*bp0c*/, unsigned char *bp10) {
	if(*pdwBufferSize & (bp08 - 1))
		bp10 = C_006A08B6(D3DOP_TRIANGLE, sizeof(D3DTRIANGLE), 0, pdwBufferSize, bp10);//[local]

	return bp10;
}

//[local]get polygon's vertex's size
int C_006A0E4D(struct tPolygonData *bp08) {
	int local_1;

	switch(bp08->dwVertexType) {
		case 0: local_1 = sizeof(D3DVERTEX); break;
		case 1: local_1 = sizeof(D3DLVERTEX); break;
		case 2: local_1 = sizeof(D3DTLVERTEX); break;
		default:
			local_1 = sizeof(D3DVERTEX);
	}//end switch

	return local_1;
}

unsigned char *C_006A1893(D3DRENDERSTATETYPE, int, int *, int *, unsigned char *);//setRenderState?
unsigned char *C_006A18E4(D3DLIGHTSTATETYPE, int, int *, int *, unsigned char *);//setLightState?

//[local]make instuctions stream?
unsigned char *C_006A0E99(int bp08, int bp0c/*0:compute size,1=make buffer*/, int *bp10, unsigned char*bp14, struct tRenderState *bp18, struct t_dx_rend_24_info *bp1c) {
	struct {
		int local_61;
		int dwAlphaRef;//local_60
		struct t_aa0 *local_59;
		int local_58;
		int dwValue;//local_57
		int local_56;
		int local_55;
		int local_54;
		char local_53[200];
		int local_3;
		int local_2;
		int local_1;
	}lolo;

	lolo.local_3 = 0;
	lolo.local_2 = bp18->f_0c;
	lolo.local_1 = 0;
	lolo.local_56 = 0;
	if(bp0c == 0) {
		bp14 = 0;
		lolo.local_58 = 0;
		lolo.local_55 = 0;
	} else {
		lolo.local_58 = bp1c->dwLightStateCount;
		lolo.local_55 = bp1c->dwRenderStateCount;
	}
	if(bp18->f_04) {//else 006A1836
		bp14 = C_006A08B6(D3DOP_STATERENDER, sizeof(D3DSTATE), lolo.local_55, &lolo.local_3, bp14);//[local]
		dx_dbg_puts("AFTER D3DOP_STATERENDER \n");
		//-- debug info --
		if(bp0c == 1)
			sprintf(lolo.local_53, "SIZE %u \n", bp14 - (unsigned char *)bp1c->lpData);
		else
			sprintf(lolo.local_53, "SIZE %u \n", lolo.local_3 + bp08);
		dx_dbg_puts(lolo.local_53);
		//-- --
		//-- WIREFRAME --
		if(lolo.local_2 & BIT(G_DRV_STATE_00)) {
			if(bp18->f_08 & BIT(G_DRV_STATE_00))
				lolo.dwValue = D3DFILL_WIREFRAME;//2
			else
				lolo.dwValue = D3DFILL_SOLID;//3
			bp14 = C_006A1893(D3DRENDERSTATE_FILLMODE, lolo.dwValue, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
		}
		//-- DITHER --
		if(lolo.local_2 & BIT(G_DRV_STATE_09)) {//else 006A102C
			if(bp18->f_08 & BIT(G_DRV_STATE_09))
				lolo.local_54 = TRUE;
			else
				lolo.local_54 = FALSE;
			bp14 = C_006A1893(D3DRENDERSTATE_DITHERENABLE, lolo.local_54, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
		}
		//-- LINEARFILTER --
		if(lolo.local_2 & BIT(G_DRV_STATE_02)) {//else 006A10DE
			if(bp18->f_08 & BIT(G_DRV_STATE_02)) {//else 006A108E
				lolo.local_59 = C_00676578();
				if(lolo.local_59) {
					if(lolo.local_59->f_988)
						//sw[emulation]
						lolo.dwValue = D3DFILTER_NEAREST;//1
					else
						//hw
						lolo.dwValue = D3DFILTER_LINEAR;//2
				} else {
					lolo.dwValue = D3DFILTER_NEAREST;//1
				}
			} else {
				lolo.dwValue = D3DFILTER_NEAREST;//1
			}
			bp14 = C_006A1893(D3DRENDERSTATE_TEXTUREMAG, lolo.dwValue, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
			bp14 = C_006A1893(D3DRENDERSTATE_TEXTUREMIN, lolo.dwValue, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
		}
		//-- PERSPECTIVE --
		if(lolo.local_2 & BIT(G_DRV_STATE_03)) {
			if(bp18->f_08 & BIT(G_DRV_STATE_03))
				lolo.local_54 = TRUE;
			else
				lolo.local_54 = FALSE;
			bp14 = C_006A1893(D3DRENDERSTATE_TEXTUREPERSPECTIVE, lolo.local_54, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
		}
		//-- NOCULL --
		if(lolo.local_2 & BIT(G_DRV_STATE_0E)) {//else 006A11D5
			if(bp18->f_08 & BIT(G_DRV_STATE_0E)) {//else 006A117D
				lolo.dwValue = D3DCULL_NONE;//1
				bp14 = C_006A1893(D3DRENDERSTATE_CULLMODE, lolo.dwValue, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
				//goto 006A11D3
			} else if(lolo.local_2 & BIT(G_DRV_STATE_0D)) {//else 006A11D3
				if(bp18->f_08 & BIT(G_DRV_STATE_0D))
					lolo.dwValue = D3DCULL_CW;//2
				else
					lolo.dwValue = D3DCULL_CCW;//3
				bp14 = C_006A1893(D3DRENDERSTATE_CULLMODE, lolo.dwValue, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
			}
//006A11D3	goto 006A122A
		} else if(lolo.local_2 & BIT(G_DRV_STATE_0D)) {//else 006A122A
			if(bp18->f_08 & BIT(G_DRV_STATE_0D))
				lolo.dwValue = D3DCULL_CW;//2
			else
				lolo.dwValue = D3DCULL_CCW;//3
			bp14 = C_006A1893(D3DRENDERSTATE_CULLMODE, lolo.dwValue, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
		}
		//-- DEPTHTEST --
		if(lolo.local_2 & BIT(G_DRV_STATE_0F)) {
			if(bp18->f_08 & BIT(G_DRV_STATE_0F))
				lolo.local_54 = TRUE;
			else
				lolo.local_54 = FALSE;
			bp14 = C_006A1893(D3DRENDERSTATE_ZENABLE, lolo.local_54, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
			bp14 = C_006A1893(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL/*4*/, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
		}
		dx_dbg_puts("AFTER D3DRENDERSTATE_ZENABLE \n");
		//-- debug info --
		if(bp0c == 1)
			sprintf(lolo.local_53, "SIZE %u \n", bp14 - (unsigned char *)bp1c->lpData);
		else
			sprintf(lolo.local_53, "SIZE %u \n", lolo.local_3 + bp08);
		dx_dbg_puts(lolo.local_53);
		//-- --
		//-- DEPTHMASK --
		if(lolo.local_2 & BIT(G_DRV_STATE_10)) {
			if(bp18->f_08 & BIT(G_DRV_STATE_10))
				lolo.local_54 = TRUE;
			else
				lolo.local_54 = FALSE;
			bp14 = C_006A1893(D3DRENDERSTATE_ZWRITEENABLE, lolo.local_54, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
		}
		//-- ALPHABLEND --
		if(lolo.local_2 & BIT(G_DRV_STATE_0A)) {//else 006A146C
			if(bp18->f_08 & BIT(G_DRV_STATE_0A))
				lolo.local_54 = TRUE;
			else
				lolo.local_54 = FALSE;
			bp14 = C_006A1893(D3DRENDERSTATE_ALPHABLENDENABLE, lolo.local_54, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
			if(lolo.local_54) {//else 006A1412
				lolo.dwValue = bp18->dwSrcBlend;
				bp14 = C_006A1893(D3DRENDERSTATE_SRCBLEND, lolo.dwValue, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
				lolo.dwValue = bp18->dwDstBlend;
				bp14 = C_006A1893(D3DRENDERSTATE_DESTBLEND, lolo.dwValue, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
				//goto 006A146C
			} else {
				lolo.dwValue = D3DBLEND_ONE;//2
				bp14 = C_006A1893(D3DRENDERSTATE_SRCBLEND, lolo.dwValue, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
				lolo.dwValue = D3DBLEND_ZERO;//1
				bp14 = C_006A1893(D3DRENDERSTATE_DESTBLEND, lolo.dwValue, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
			}
		}
		dx_dbg_puts("AFTER D3DRENDERSTATE_BLENDENABLE \n");
		//-- TMAPBLEND --
		if(lolo.local_2 & BIT(G_DRV_STATE_04)) {
			if(bp18->f_08 & BIT(G_DRV_STATE_04))
				lolo.dwValue = D3DTBLEND_MODULATE;//2
			else
				lolo.dwValue = D3DTBLEND_MODULATE;//2
			bp14 = C_006A1893(D3DRENDERSTATE_TEXTUREMAPBLEND, lolo.dwValue, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
		}
		//-- ALPHATEST --
		if(lolo.local_2 & BIT(G_DRV_STATE_0B)) {//else 006A15D9
			if(bp18->f_08 & BIT(G_DRV_STATE_0B))
				lolo.local_54 = TRUE;
			else
				lolo.local_54 = FALSE;
			bp14 = C_006A1893(D3DRENDERSTATE_ALPHATESTENABLE, lolo.local_54, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
			if(lolo.local_54) {//else 006A1589
				lolo.dwValue = D3DCMP_GREATER;//5
				lolo.dwAlphaRef = bp18->dwAlphaRef;
				bp14 = C_006A1893(D3DRENDERSTATE_ALPHAFUNC, lolo.dwValue, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
				bp14 = C_006A1893(D3DRENDERSTATE_ALPHAREF, lolo.dwAlphaRef, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
				//goto 006A15D9
			} else {
				lolo.dwValue = D3DCMP_ALWAYS;//8
				bp14 = C_006A1893(D3DRENDERSTATE_ALPHAFUNC, lolo.dwValue, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
				bp14 = C_006A1893(D3DRENDERSTATE_ALPHAREF, bp18->dwAlphaRef, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
			}
		}
		//-- ANTIALIAS --
		if(lolo.local_2 & BIT(G_DRV_STATE_0C)) {
			if(bp18->f_08 & BIT(G_DRV_STATE_0C))
				lolo.local_54 = D3DANTIALIAS_SORTDEPENDENT;//1
			else
				lolo.local_54 = D3DANTIALIAS_NONE;//0
			bp14 = C_006A1893(D3DRENDERSTATE_ANTIALIAS, lolo.local_54, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
		}
		//-- FOG --
		if(lolo.local_2 & BIT(G_DRV_STATE_14)) {
			if(bp18->f_08 & BIT(G_DRV_STATE_14))
				lolo.local_54 = TRUE;
			else
				lolo.local_54 = FALSE;
			bp14 = C_006A1893(D3DRENDERSTATE_FOGENABLE, lolo.local_54, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
		}
		//-- SPECULAR --
		if(lolo.local_2 & BIT(G_DRV_STATE_12)) {
			if(bp18->f_08 & BIT(G_DRV_STATE_12))
				lolo.local_54 = TRUE;
			else
				lolo.local_54 = FALSE;
			bp14 = C_006A1893(D3DRENDERSTATE_SPECULARENABLE, lolo.local_54, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
		}
		dx_dbg_puts("AFTER D3DRENDERSTATE_SPECULARENABLE \n");
		//-- SHADEMODE --
		if(lolo.local_2 & BIT(G_DRV_STATE_11)) {
			if(bp18->f_08 & BIT(G_DRV_STATE_11))
				lolo.dwValue = bp18->dwD3DShadeMode;
			else
				lolo.dwValue = D3DSHADE_FLAT;
			bp14 = C_006A1893(D3DRENDERSTATE_SHADEMODE, lolo.dwValue, &lolo.local_56, &lolo.local_3, bp14);//setRenderState?
		}
		dx_dbg_puts("AFTER D3DRENDERSTATE_SHADEMODE \n");
		//-- LIGHTSTATE --
		if(lolo.local_2 & BIT(G_DRV_STATE_13)) {//else 006A1836
			lolo.local_61 = bp18->f_28;
			bp14 = C_006A08B6(D3DOP_STATELIGHT, sizeof(D3DSTATE), lolo.local_58, &lolo.local_3, bp14);//[local]
			dx_dbg_puts("AFTER D3DOP_STATELIGHT \n");
			if(bp18->f_30 && (bp18->f_08 & BIT(G_DRV_STATE_13))) {//else 006A17EE
				bp14 = C_006A18E4(D3DLIGHTSTATE_MATERIAL, *(bp18->f_30), &lolo.local_1, &lolo.local_3, bp14);//setLightState?
				bp14 = C_006A18E4(D3DLIGHTSTATE_AMBIENT, lolo.local_61, &lolo.local_1, &lolo.local_3, bp14);//setLightState?
				//goto 006A1829
			} else {
				bp14 = C_006A18E4(D3DLIGHTSTATE_MATERIAL, 0, &lolo.local_1, &lolo.local_3, bp14);//setLightState?
				bp14 = C_006A18E4(D3DLIGHTSTATE_AMBIENT, lolo.local_61, &lolo.local_1, &lolo.local_3, bp14);//setLightState?
			}
			dx_dbg_puts("AFTER D3DLIGHTSTATE_MATERIAL, D3DLIGHTSTATE_AMBIENT\n");
		}
		//--- ---
	}
	bp1c->dwLightStateCount = lolo.local_1;
	bp1c->dwRenderStateCount = lolo.local_56;
	*bp10 = lolo.local_3;
	if(bp0c == 1) {
		if(lolo.local_1 != lolo.local_58)
			dx_dbg_puts("TOTAL LIGHT STATES ERROR \n");
		if(lolo.local_56 != lolo.local_55)
			dx_dbg_puts("TOTAL RENDER STATES ERROR \n");
	}

	return bp14;
}

//setRenderState?
unsigned char *C_006A1893(D3DRENDERSTATETYPE bp08, int bp0c, int *bp10, int *pdwBufferSize/*bp14*/, unsigned char *bp18) {
	LPD3DSTATE local_1;

	*pdwBufferSize += sizeof(D3DSTATE);
	*bp10 += 1;
	if(bp18) {
		local_1 = (LPD3DSTATE)bp18;
		local_1->drstRenderStateType = bp08;
		local_1->dwArg[0] = bp0c;
		local_1 ++;
		bp18 = (unsigned char *)local_1;
	}

	return bp18;
}

//setLightState?
unsigned char *C_006A18E4(D3DLIGHTSTATETYPE bp08, int bp0c, int *bp10, int *pdwBufferSize/*bp14*/, unsigned char *bp18) {
	LPD3DSTATE local_1;

	*pdwBufferSize += sizeof(D3DSTATE);
	*bp10 += 1;
	if(bp18) {
		local_1 = (LPD3DSTATE)bp18;
		local_1->dlstLightStateType = bp08;
		local_1->dwArg[0] = bp0c;
		local_1 ++;
		bp18 = (unsigned char *)local_1;
	}

	return bp18;
}


//[local]
unsigned char *C_006A1935(int bp08/*0:compute size,1=make buffer*/, int *lpdwBufferSize/*bp0c*/, unsigned char *bp10, struct t_g_drv_GroupInfo *bp14, struct tPolygonData *bp18) {
	struct {
		int i;//local_4
		LPD3DTRIANGLE local_3;
		int local_2;
		int local_1;
	}lolo;

	*lpdwBufferSize = 0;
	if(bp18) {//else 006A1A30
		if(bp14) {
			lolo.local_2 = bp14->f_08;
			lolo.local_1 = bp14->f_04;
		} else {
			lolo.local_2 = bp18->dwTriangleCount;
			lolo.local_1 = 0;
		}
		bp10 = C_006A08B6(D3DOP_TRIANGLE, sizeof(D3DTRIANGLE), lolo.local_2, lpdwBufferSize, bp10);//[local]
		*lpdwBufferSize += lolo.local_2 * sizeof(D3DTRIANGLE);
		if(bp08 == 1) {
			lolo.local_3 = (LPD3DTRIANGLE)bp10;
			for(lolo.i = lolo.local_1; lolo.i < lolo.local_1 + lolo.local_2; lolo.i ++) {
				lolo.local_3->wV1 = bp18->pTriangleInfo[lolo.i].f_02[0];
				lolo.local_3->wV2 = bp18->pTriangleInfo[lolo.i].f_02[1];
				lolo.local_3->wV3 = bp18->pTriangleInfo[lolo.i].f_02[2];
				lolo.local_3->wFlags = D3DTRIFLAG_EDGEENABLETRIANGLE;//0x700
				lolo.local_3 ++;
			}
			bp10 = (unsigned char *)lolo.local_3;
		}
	}

	return bp10;
}

//dx_rend:render for "_EC"[d3d]
void C_006A1A37(int dwLayer/*bp08*/, struct t_list_List *bp0c, struct t_aa0 *bp10) {
	struct {
		int dwFlag_2;//local_24
		int dwFlag_1;//local_23
		LPD3DMATRIX local_22;
		int dwFlag_0;//local_21
		LPD3DMATRIX local_20;
		struct t_instance_90 *local_19;
		int local_18;
		struct tTextureObj *local_17;
		int dwRenderNow;//local_16
		struct t_light_5ac *local_15;
		int local_14;
		struct t_g_drv_GroupInfo *local_13;
		int i;//local_12
		struct t_instance_18 *local_11;
		int dwIsSync;//local_10
		struct tRenderState *pRenderState;//local_9
		int dwIsActive;//local_8
		struct tMatrixInfo *local_7;
		struct t_list_Node *local_6;
		LPDIRECT3DVIEWPORT lpD3DViewport;//local_5
		LPDIRECT3DEXECUTEBUFFER lpd3dExecuteBuffer;//local_4
		LPDIRECT3DDEVICE lpD3DDevice;//local_3
		int local_2;
		struct tPolygonInfo *local_1;
	}lolo;

	lolo.local_2 = 0;
	lolo.lpD3DDevice = bp10->lpD3DDevice;
	lolo.lpD3DViewport = bp10->lpD3DViewport;
	if(bp0c && bp10 && lolo.lpD3DDevice && lolo.lpD3DViewport) {//else 006A1EF7
		lolo.local_6 = bp0c->pHead;
		while(lolo.local_6) {
			lolo.local_1 = (struct tPolygonInfo *)lolo.local_6->pData;
			if(lolo.local_1 && lolo.local_1->dwActive) {//else 006A1EEA
				lolo.local_7 = lolo.local_1->f_40;
				lolo.local_11 = &(lolo.local_1->f_14);
				lolo.dwIsActive = 0;
				//-- is sync? --
				if(lolo.local_11->dwActive) {//==was allocated with C_0068F860?
					lolo.dwIsActive = 1;
					if(lolo.local_11->f_14->dwFrameCounter == lolo.local_11->dwFrameCounter)
						lolo.dwIsSync = 1;
					else
						lolo.dwIsSync = 0;
				}
				//-- --
				lolo.pRenderState = lolo.local_1->f_34;
				lolo.local_14 = 0;
				lolo.local_15 = lolo.local_1->f_44;
				if(lolo.local_15 && (lolo.local_15->dwFlags & 2))
					lolo.local_14 = 1;
				g_drv_setRenderState(G_DRV_STATE_12, lolo.local_14, bp10);
				//-- --
				lolo.local_13 = 0;
				if(lolo.local_1->f_30)
					lolo.local_13 = lolo.local_1->f_30->pGroupInfo;
				//-- --
				for(lolo.i = 0; lolo.i < lolo.local_1->dwGroupCount; lolo.i ++) {
					if(lolo.pRenderState) {//else 006A1BC8
						switch(dwLayer) {
							case 0: lolo.dwRenderNow = !(lolo.pRenderState->f_08 & (BIT(G_DRV_STATE_0A)|BIT(G_DRV_STATE_04))); break;
							case 1: lolo.dwRenderNow = (lolo.pRenderState->f_08 & (BIT(G_DRV_STATE_0A)|BIT(G_DRV_STATE_04))); break;
							default:
								lolo.dwRenderNow = 0;
						}//end switch
					} else {
						lolo.dwRenderNow = 1;
					}
					if(lolo.dwRenderNow) {//else 006A1EC7
						//-- try restore surface ? --
						if(lolo.pRenderState && (lolo.local_17 = lolo.pRenderState->f_14) && lolo.local_17->f_08) {//else 006A1C35
							if((lolo.local_18 = lolo.local_17->f_08->IsLost()) == DDERR_SURFACELOST) {//else 006A1C35
								if((lolo.pRenderState->f_14 = C_006888B2(lolo.local_17)) == 0)//dx_graph:restore/reload texture[called after DDERR_SURFACELOST]?
									break;
							}
						}
//006A1C35
						//-- --
						//
						//
						//
						//
						//
						//
						//
						//-- --
						if(lolo.dwIsActive) {//else 006A1E6E
							if(lolo.dwIsSync && (lolo.local_19 = lolo.local_11->f_10)) {//else 006A1E6C
								switch(lolo.local_19->f_04) {
									case 0:
										do {
											switch(lolo.local_11->f_08) {
												case 0: lolo.local_20 = 0; break;//2D?
												case 1: lolo.local_20 = &(lolo.local_19->f_0c); break;//3D?
												case 2:
													fast_MatrixMultiplicationRotTrans(&(lolo.local_19->f_0c), bp10->f_2fc, &D_00912288);
													lolo.local_20 = &D_00912288;
												break;
												default:
													lolo.local_20 = 0;
											}//end switch
											if(lolo.local_20 && lolo.local_7)
												C_00660BE3(0/*world?*/, lolo.local_20, lolo.local_7, bp10);//G_DRV_48:SetMatrix
											lolo.lpd3dExecuteBuffer = lolo.local_1->f_4c[lolo.i];
											if(lolo.lpd3dExecuteBuffer) {//else 006A1D54
												if(lolo.local_1->dwClipped)
													lolo.dwFlag_0 = D3DEXECUTE_CLIPPED;//1
												else
													lolo.dwFlag_0 = D3DEXECUTE_UNCLIPPED;//2
												dx_dbg_Try(lolo.lpD3DDevice->Execute(lolo.lpd3dExecuteBuffer, lolo.lpD3DViewport, lolo.dwFlag_0), __FF7FILE__, 0x69f);
											}
											lolo.local_19 = lolo.local_19->pNext;
										} while(lolo.local_19);
									break;
									case 2:
										do {
											C_00671742(0, lolo.pRenderState, lolo.local_19->f_08);//dx_sfx:convert to vertices?
											switch(lolo.local_11->f_08) {
												case 0: lolo.local_22 = 0; break;//2D?
												case 1: lolo.local_22 = &(lolo.local_19->f_0c); break;//3D?
												case 2:
													fast_MatrixMultiplicationRotTrans(&(lolo.local_19->f_0c), bp10->f_2fc, &D_00912288);
													lolo.local_22 = &D_00912288;
												break;
												default:
													lolo.local_22 = 0;
											}//end switch
											if(lolo.local_22 && lolo.local_7)
												C_00660BE3(0/*world?*/, lolo.local_22, lolo.local_7, bp10);//G_DRV_48:SetMatrix
											lolo.lpd3dExecuteBuffer = lolo.local_1->f_4c[lolo.i];
											if(lolo.lpd3dExecuteBuffer) {//else 006A1E5A
												if(lolo.local_1->dwClipped)
													lolo.dwFlag_1 = D3DEXECUTE_CLIPPED;//1
												else
													lolo.dwFlag_1 = D3DEXECUTE_UNCLIPPED;//2
												dx_dbg_Try(lolo.lpD3DDevice->Execute(lolo.lpd3dExecuteBuffer, lolo.lpD3DViewport, lolo.dwFlag_1), __FF7FILE__, 0x6fa);
											}
											lolo.local_19 = lolo.local_19->pNext;
										} while(lolo.local_19);
									break;
								}//end switch
							}//if(lolo.dwIsSync && ...) ...
//006A1E6C	goto 006A1EC7
						} else {
							lolo.lpd3dExecuteBuffer = lolo.local_1->f_4c[lolo.i];
							if(lolo.lpd3dExecuteBuffer) {//else 006A1EC7
								if(lolo.local_1->dwClipped)
									lolo.dwFlag_2 = D3DEXECUTE_CLIPPED;//1
								else
									lolo.dwFlag_2 = D3DEXECUTE_UNCLIPPED;//2
								dx_dbg_Try(lolo.lpD3DDevice->Execute(lolo.lpd3dExecuteBuffer, lolo.lpD3DViewport, lolo.dwFlag_2), __FF7FILE__, 0x749);
							}
						}//if(lolo.dwIsActive) ...
					}//if(lolo.dwRenderNow) ...
//006A1EC7
					if(lolo.pRenderState)
						lolo.pRenderState ++;
					if(lolo.local_13)
						lolo.local_13 ++;
				}//end for
			}
			lolo.local_6 = lolo.local_6->pNext;
		}//end while
	}
}

//core of "GRAPHIC_0_EC"?
//(note:dwLayer is always 5 - which means layer 0 and layer 1)
void C_006A1EFB(int dwLayer/*bp08*/, struct t_aa0 *bp0c) {
	struct {
		LPDIRECT3DDEVICE lpD3DDevice;//local_3
		LPDIRECT3DDEVICE2 lpD3DDevice2;//local_2
		int dwError;//local_1
	}lolo;

	if(bp0c && bp0c->f_020 == 0 && bp0c->lpD3DDevice) {
		lolo.dwError = 0;
		//-- z-buffer --
		if(bp0c->f_1cc && bp0c->f_1cc->IsLost() == DDERR_SURFACELOST)
			lolo.dwError |= dx_dbg_Try(bp0c->f_1cc->Restore(), __FF7FILE__, 0x77d);
		//-- --
		if(lolo.dwError == 0) {
			if(bp0c->dwUseD3D2) {//else 006A20B9
				//-- Direct3D2 --
				if(C_006A33BA(0, 1, C_006778C8(1), bp0c->lpD3DViewport2, bp0c)) {//dx_rend5:set rendertarget/currentViewport//else 006A20B4
					lolo.lpD3DDevice2 = bp0c->lpD3DDevice2;
					if(lolo.lpD3DDevice2 && dx_dbg_Try(lolo.lpD3DDevice2->BeginScene(), __FF7FILE__, 0x793)) {//else 006A20B4
						//-- render plain polygons --
						if(dwLayer == 0 || dwLayer == 5) {
							bp0c->f_2ec->dwActive = 1;
							bp0c->f_2f0->dwActive = 0;
							C_006A47AE(0, bp0c->f_2e8, bp0c);//dx_rend5:render for "_EC"[d3d2]
						}
						//-- render transparent polygons --
						if(dwLayer == 1 || dwLayer == 5) {
							bp0c->f_2ec->dwActive = 0;
							bp0c->f_2f0->dwActive = 1;
							C_006A47AE(1, bp0c->f_2e8, bp0c);//dx_rend5:render for "_EC"[d3d2]
						}
						//-- --
						dx_dbg_Try(lolo.lpD3DDevice2->EndScene(), __FF7FILE__, 0x7b4);
					}
				}
//006A20B4	goto 006A2199
			} else {
				//-- not Direct3D2 --
				lolo.lpD3DDevice = bp0c->lpD3DDevice;
				if(lolo.lpD3DDevice && dx_dbg_Try(lolo.lpD3DDevice->BeginScene(), __FF7FILE__, 0x7c0)) {//else 006A2199
					//-- render plain polygons --
					if(dwLayer == 0 || dwLayer == 5) {
							bp0c->f_2ec->dwActive = 1;
							bp0c->f_2f0->dwActive = 0;
							C_006A1A37(0, bp0c->f_2e8, bp0c);//dx_rend:render for "_EC"[d3d]
					}
					//-- render transparent polygons --
					if(dwLayer == 1 || dwLayer == 5) {
							bp0c->f_2ec->dwActive = 0;
							bp0c->f_2f0->dwActive = 1;
							C_006A1A37(1, bp0c->f_2e8, bp0c);//dx_rend:render for "_EC"[d3d]
					}
					//-- --
					dx_dbg_Try(lolo.lpD3DDevice->EndScene(), __FF7FILE__, 0x7de);
				}
			}
		}
	}
}

//GRAPHIC_0_EC:"render polygons in list struct t_aa0::f_2e8"?
void C_006A219D(struct t_aa0 *bp08) {
	C_006A1EFB(5, bp08);//core of "GRAPHIC_0_EC"?
}

//(callback)clean list element
void C_006A21B0(void *_p08) {
	//for "struct t_aa0::f_2e8"
	//(struct tPolygonInfo *)_p08
}

//dx_rend:add element?
void C_006A21B5(struct tPolygonInfo *bp08, struct t_aa0 *bp0c) {
	void *local_1;

	if(bp08) {
		local_1 = bp08;
		C_0069B1CF(local_1, bp0c->f_2e8);//list:add element(2)(add to tail)?
	}
}

//dx_rend:remove element
void C_006A21DF(struct tPolygonInfo *bp08, struct t_aa0 *bp0c) {
	void *local_1;

	if(bp08) {
		local_1 = bp08;
		C_0069B240(local_1, bp0c->f_2e8);//list:remove element from content?
	}
}

//dx_rend:create render state for f_2ec[plain?]
struct tRenderState *C_006A2209(struct t_aa0 *bp08) {
	struct tRenderState *local_1;

	local_1 = C_0067A1D4();//dx_mat:alloc/init "struct tRenderState"
	if(local_1) {
		local_1->f_08 = 0;
		if(!bp08->f_988)
			local_1->f_08 |= BIT(G_DRV_STATE_02);
		local_1->f_08 |= BIT(G_DRV_STATE_03);
		local_1->f_08 |= BIT(G_DRV_STATE_09);
		//
		local_1->f_08 |= BIT(G_DRV_STATE_08);
		local_1->f_08 |= BIT(G_DRV_STATE_0F);
		local_1->f_08 |= BIT(G_DRV_STATE_10);
		local_1->f_08 |= BIT(G_DRV_STATE_11);
		local_1->dwD3DShadeMode = D3DSHADE_GOURAUD;
		local_1->f_28 = 0xffffffff;
		local_1->dwSrcBlend = D3DBLEND_ONE;
		//
		local_1->dwDstBlend = D3DBLEND_ZERO;
	}

	return local_1;
}

//dx_rend:create render state for f_2f0[transparent?]
struct tRenderState *C_006A22CF(struct t_aa0 *bp08) {
	struct tRenderState *local_1;

	local_1 = C_0067A1D4();//dx_mat:alloc/init "struct tRenderState"
	if(local_1) {
		local_1->f_08 = 0;
		if(!bp08->f_988)
			local_1->f_08 |= BIT(G_DRV_STATE_02);
		local_1->f_08 |= BIT(G_DRV_STATE_03);
		//
		local_1->f_08 |= BIT(G_DRV_STATE_0A);
		local_1->f_08 |= BIT(G_DRV_STATE_08);
		local_1->f_08 |= BIT(G_DRV_STATE_0F);
		local_1->f_08 &= ~BIT(G_DRV_STATE_10);
		local_1->f_08 |= BIT(G_DRV_STATE_11);
		local_1->dwD3DShadeMode = D3DSHADE_GOURAUD;
		local_1->f_28 = 0xffffffff;
		local_1->dwSrcBlend = D3DBLEND_SRCALPHA;
		local_1->dwDstBlend = D3DBLEND_INVSRCALPHA;//?!?
		local_1->dwDstBlend = D3DBLEND_ONE;
	}

	return local_1;
}

//dx_rend:init some global objects
void C_006A239F(struct t_aa0 *bp08) {
	struct {
		LPD3DMATRIX local_38;
		LPD3DMATRIX local_37;
		LPD3DMATRIX local_36;
		struct tMatrixInfo *local_35;
		struct t_rsd_74 *local_34;
		struct tRenderState *local_33;
		struct tRenderState *local_32;
		struct t_rsd_74 local_31;
		struct tPolygonInfo *local_2;
		struct tPolygonInfo *local_1;
	}lolo;

	if(bp08) {
		lolo.local_34 = &lolo.local_31;
		C_0067455E(lolo.local_34);//rsd:init with blend mode 4?
		lolo.local_35 = 0;
		lolo.local_33 = C_006A2209(bp08);//dx_rend:create render state for f_2ec[plain?]
		lolo.local_32 = C_006A22CF(bp08);//dx_rend:create render state for f_2f0[transparent?]
		if(lolo.local_33 && lolo.local_32) {
			//-- --
			if(lolo.local_35 = C_0067C854()) {//dx_mat:create "struct tMatrixInfo *"(0)//else 006A254D
				if(lolo.local_36 = dx_mat_D3DMATRIX_alloc()) {//else 006A24BF
					C_0067C3AE(C_006605CC(bp08), bp08->fFOV, bp08->fNear, bp08->fFar, bp08->f_9a8, bp08->f_9ac, (float)bp08->dwView_width, (float)bp08->dwView_height, lolo.local_36);//dx_mat:compute projection matrix?
					C_00660BE3(2/*projection?*/, lolo.local_36, lolo.local_35, bp08);//G_DRV_48:SetMatrix
				}
				if(lolo.local_37 = dx_mat_D3DMATRIX_alloc()) {
					C_0067BE71(0, lolo.local_37);//dx_mat:y_rotate(1)
					C_00660BE3(1/*view?*/, lolo.local_37, lolo.local_35, bp08);//G_DRV_48:SetMatrix
				}
				if(lolo.local_38 = dx_mat_D3DMATRIX_alloc()) {
					C_0067BECE(0, lolo.local_38);//dx_mat:z_rotate(1)
					C_00660BE3(0/*world?*/, lolo.local_38, lolo.local_35, bp08);//G_DRV_48:SetMatrix
				}
				C_006A9466(bp08);//dx_view:calls "g_drv_viewport"
			}
			//-- --
			if(lolo.local_2 = C_006607A3(lolo.local_35, lolo.local_33, 0, lolo.local_34, bp08)) {//G_DRV_40/44:PolyAllocMemory/PolyLoad
				C_006A21B5(lolo.local_2, bp08);//dx_rend:add element?
				bp08->f_2ec = lolo.local_2;
			}
			if(lolo.local_1 = C_006607A3(0, lolo.local_32, 0, lolo.local_34, bp08)) {//G_DRV_40/44:PolyAllocMemory/PolyLoad
				C_006A21B5(lolo.local_1, bp08);//dx_rend:add element?
				bp08->f_2f0 = lolo.local_1;
			}
			//-- --
			C_0067CCDE(bp08->fFOV, bp08->fNear, bp08->fFar, bp08->f_9a8, bp08->f_9ac, (float)bp08->dwView_width, (float)bp08->dwView_height, bp08);//dx_mat:projection matrix related?
		}
	}
}

//dx_rend:clean some global objects
void C_006A2631(struct t_aa0 *bp08) {
	if(bp08) {
		C_006A21DF(bp08->f_2f0, bp08);//dx_rend:remove element
		C_006A21DF(bp08->f_2ec, bp08);//dx_rend:remove element
		C_0067C6A6(bp08->f_2ec->f_40);//dx_mat:destroy "struct tMatrixInfo *"
		C_0067A1B6(bp08->f_2f0->f_34);//dx_mat:release "struct tRenderState"
		C_0067A1B6(bp08->f_2ec->f_34);//dx_mat:release "struct tRenderState"
		C_0069FCD7(bp08->f_2f0);//dx_rend:release "struct tPolygonInfo"?
		C_0069FCD7(bp08->f_2ec);//dx_rend:release "struct tPolygonInfo"?
		bp08->f_2ec = 0;
	}
}

////////////////////////////////////////

void __006A26DC(int bp08, struct tPolygonInfo *bp0c) {
	if(bp0c)
		bp0c->f_2c = bp08;
}

struct tRenderState *__006A26F0(int bp08, struct tPolygonInfo *bp0c) {
	struct tRenderState *local_1;

	local_1 = 0;
	if(bp0c && bp0c->f_34)
		local_1 = &(bp0c->f_34[bp08]);

	return local_1;
}

void __006A2722(int bp08, struct tPolygonInfo *bp0c) {
	if(bp0c)
		bp0c->f_38 = bp08;
}

//dx_rend:apply render state[2]
void C_006A2736(struct tPolygonInfo *bp08) {
	int i;

	if(bp08) {
		for(i = 0; i < bp08->dwGroupCount; i ++)
			C_006A2782(i, &(bp08->f_34[i]), bp08);//dx_rend:apply render state[1]
	}
}

//dx_rend:apply render state[1]
void C_006A2782(int dwIndex/*bp08*/, struct tRenderState *bp0c, struct tPolygonInfo *bp10) {
	if(bp10 && bp0c && dwIndex < bp10->dwGroupCount)
		bp10->f_3c[dwIndex] = bp0c;
}

//dx_rend:apply render state[3]
void __006A27AD(struct tRenderState *bp08, struct tPolygonInfo *bp0c) {
	int i;

	if(bp0c && bp08) {
		for(i = 0; i < bp0c->dwGroupCount; i ++)
			C_006A2782(i, bp08, bp0c);//dx_rend:apply render state[1]
	}
}

////////////////////////////////////////
//Transparent/Deferred heap
////////////////////////////////////////

//dx_rend:"transparent" heap clean
void C_006A27F4(struct tTransparentHeap *bp08) {
	if(bp08) {
		C_006A5440(bp08->f_00);//heap:destroy[recursive]
		mem_free(bp08, __FF7FILE__, 0x930);
	}
}

//dx_rend:"transparent" heap init
struct tTransparentHeap *C_006A2823(int bp08) {
	struct tTransparentHeap *local_1;

	local_1 = (struct tTransparentHeap *)mem_calloc(1, sizeof(struct tTransparentHeap), __FF7FILE__, 0x938);
	if(local_1)
		local_1->f_00 = C_006A5659(bp08, sizeof(struct tTransparentElement), 0);//heap:create(calloc style)

	return local_1;
}

//dx_rend:"transparent" heap alloc
struct tTransparentElement *C_006A2865(struct tTransparentHeap *bp08) {
	void *local_2;
	struct tTransparentElement *local_1;

	local_1 = (struct tTransparentElement *)(local_2 = C_006A56F5(bp08->f_00));//heap:new element[recursive]
	if(local_1) {
		local_1->pNext = 0;
		if(bp08->pHead)
			bp08->pTail->pNext = local_1;
		else
			bp08->pHead = local_1;
		bp08->pTail = local_1;
	}

	return local_1;
}

//dx_rend:"transparent" heap reset
void C_006A28C0(struct tTransparentHeap *bp08) {
	if(bp08) {
		bp08->pHead = 0;
		bp08->pTail = 0;
		C_006A5686(bp08->f_00);//heap:reset[recursive]
	}
}
