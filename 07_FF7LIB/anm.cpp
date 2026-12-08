/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\polygon\\anm.cpp"

#include <stddef.h>

#include "../ff7.h"
////////////////////////////////////////
/*
BIT(0)       1: rotation
BIT(1)       2: x_rotate inverse
BIT(2)       4: y_rotate inverse
BIT(3)       8: z_rotate inverse
BIT(4)    0x10: translations
BIT(5)    0x20: x_translate inverse
BIT(6)    0x40: y_translate inverse
BIT(7)    0x80: z_translate inverse

BIT(10)  0x400:

BIT(14) 0x4000:
BIT(15) 0x8000:
*/
int D_0090F964 = 0x8000|0x40|0x20|0x10|8|2|1;//0x807B

D3DVECTOR D_00DB2BD8;//TODO:check
D3DVECTOR D_00DB2BE8;//TODO:check
////////////////////////////////////////
//anm:get some default flags?
void C_006833D0(int *bp08) {
	*bp08 = 0x8000|0x40|0x20|0x10|8|2|1;
}

//anm:set some flags?
void C_006833DE(int *bp08) {
	D_0090F964 = *bp08;
}

int *__006833EE() {
	return &D_0090F964;
}

//[local]transform callback_1
void C_006833F8(LPD3DMATRIX bp08, struct t_plytopd_8 *bp0c, struct t_animationHeader *pAnimInfo/*bp10*/, struct tSkeleton *bp14) {
	struct {
		//
		int i;//bp_110
		D3DMATRIX bp_10c;
		int dwRotCount;//bp_cc
		//
		//
		//
		LPD3DMATRIX bp_c8;
		D3DMATRIX bp_c4[3];
		float *bp_04;
	}lolo;

	if(pAnimInfo->f_18) {
		*bp08 = *(pAnimInfo->f_20);

		return;
	}
	//
	//-- rotations --
	lolo.dwRotCount = 0;
	if(D_0090F964 & BIT(0)) {//else 00683615
		lolo.bp_c8 = &(lolo.bp_c4[0]);
		for(lolo.i = 0; lolo.i < 3; lolo.i ++) {
			switch(((char *)&(pAnimInfo->f_0c))[lolo.i]) {
				case 0:
					//
					if(bp0c->f_00->f_RX != 0.0f) {//else 0068351D
						if(D_0090F964 & BIT(1))//else 006834E8
							C_0067BE13(-bp0c->f_00->f_RX, lolo.bp_c8);//dx_mat:x_rotate(1)
						else
							C_0067BE13(bp0c->f_00->f_RX, lolo.bp_c8);//dx_mat:x_rotate(1)
						lolo.dwRotCount ++;
						lolo.bp_c8 ++;
					}
				break;
				case 1:
					//
					if(bp0c->f_00->f_RY != 0.0f) {//else 00683598
						if(D_0090F964 & BIT(2))//else 00683562
							C_0067BE71(-bp0c->f_00->f_RY, lolo.bp_c8);//dx_mat:y_rotate(1)
						else
							C_0067BE71(bp0c->f_00->f_RY, lolo.bp_c8);//dx_mat:y_rotate(1)
						lolo.dwRotCount ++;
						lolo.bp_c8 ++;
					}
				break;
				case 2:
					//
					if(bp0c->f_00->f_RZ != 0.0f) {//else 00683610
						if(D_0090F964 & BIT(3))//else 00683562
							C_0067BECE(-bp0c->f_00->f_RZ, lolo.bp_c8);//dx_mat:z_rotate(1)
						else
							C_0067BECE(bp0c->f_00->f_RZ, lolo.bp_c8);//dx_mat:z_rotate(1)
						lolo.dwRotCount ++;
						lolo.bp_c8 ++;
					}
				break;
			}//end switch
		}//end for
	}
	switch(lolo.dwRotCount) {
		case 0:
			fast_MatrixSetIdentity(bp08);
		break;
		case 1:
			*bp08 = lolo.bp_c4[0];
		break;
		case 2:
			fast_MatrixMultiplication3x3(&(lolo.bp_c4[1]), &(lolo.bp_c4[0]), bp08);
		break;
		case 3:
			fast_MatrixMultiplication3x3(&(lolo.bp_c4[1]), &(lolo.bp_c4[0]), &lolo.bp_10c);
			fast_MatrixMultiplication3x3(&(lolo.bp_c4[2]), &lolo.bp_10c, bp08);
		break;
	}//end switch
	//-- translations --
	if(D_0090F964 & BIT(4)) {//else 0068373F
		lolo.bp_04 = &(bp0c->f_00->f_TX);
		if(D_0090F964 & BIT(5))
			bp08->_41 = -lolo.bp_04[0];
		else
			bp08->_41 = lolo.bp_04[0];
		if(D_0090F964 & BIT(6))
			bp08->_42 = -lolo.bp_04[1];
		else
			bp08->_42 = lolo.bp_04[1];
		if(D_0090F964 & BIT(7))
			bp08->_43 = -lolo.bp_04[2];
		else
			bp08->_43 = lolo.bp_04[2];
	}
	//-- --
}

//[local]transform callback_1[extra]
void C_00683755(LPD3DMATRIX bp08, struct t_plytopd_8 *bp0c, struct t_animationHeader *pAnimInfo/*bp10*/, struct tSkeleton *bp14) {
	struct {
		struct t_plytopd_dunno *bp_120;
		int i;//bp_11c
		D3DMATRIX bp_118;
		int dwRotCount;//bp_d8
		float bp_d4;
		float bp_d0;
		float bp_cc;
		LPD3DMATRIX bp_c8;
		D3DMATRIX bp_c4[3];
		float *bp_04;
	}lolo;

	if(pAnimInfo->f_18) {
		*bp08 = *(pAnimInfo->f_20);

		return;
	}
	lolo.bp_120 = bp14->f_a4;
	//-- rotations --
	lolo.dwRotCount = 0;
	if(D_0090F964 & BIT(0)) {//else 006839B9
		lolo.bp_c8 = &(lolo.bp_c4[0]);
		for(lolo.i = 0; lolo.i < 3; lolo.i ++) {
			switch(((char *)&(pAnimInfo->f_0c))[lolo.i]) {
				case 0:
					lolo.bp_cc = bp0c->f_00->f_RX + lolo.bp_120->f_04.f_RX;//+extra rotation?
					if(lolo.bp_cc != 0.0f) {
						if(D_0090F964 & BIT(1))
							C_0067BE13(-lolo.bp_cc, lolo.bp_c8);//dx_mat:x_rotate(1)
						else
							C_0067BE13(lolo.bp_cc, lolo.bp_c8);//dx_mat:x_rotate(1)
						lolo.dwRotCount ++;
						lolo.bp_c8 ++;
					}
				break;
				case 1:
					lolo.bp_d0 = bp0c->f_00->f_RY + lolo.bp_120->f_04.f_RY;//+extra rotation?
					if(lolo.bp_d0 != 0.0f) {
						if(D_0090F964 & BIT(2))
							C_0067BE71(-lolo.bp_d0, lolo.bp_c8);//dx_mat:y_rotate(1)
						else
							C_0067BE71(lolo.bp_d0, lolo.bp_c8);//dx_mat:y_rotate(1)
						lolo.dwRotCount ++;
						lolo.bp_c8 ++;
					}
				break;
				case 2:
					lolo.bp_d4 = bp0c->f_00->f_RZ + lolo.bp_120->f_04.f_RZ;//+extra rotation?
					if(lolo.bp_d4 != 0.0f) {
						if(D_0090F964 & BIT(3))
							C_0067BECE(-lolo.bp_d4, lolo.bp_c8);//dx_mat:z_rotate(1)
						else
							C_0067BECE(lolo.bp_d4, lolo.bp_c8);//dx_mat:z_rotate(1)
						lolo.dwRotCount ++;
						lolo.bp_c8 ++;
					}
				break;
			}//end switch
		}//end for
	}
	switch(lolo.dwRotCount) {
		case 0:
			fast_MatrixSetIdentity(bp08);
		break;
		case 1:
			*bp08 = lolo.bp_c4[0];
		break;
		case 2:
			fast_MatrixMultiplication3x3(&(lolo.bp_c4[1]), &(lolo.bp_c4[0]), bp08);
		break;
		case 3:
			fast_MatrixMultiplication3x3(&(lolo.bp_c4[1]), &(lolo.bp_c4[0]), &lolo.bp_118);
			fast_MatrixMultiplication3x3(&(lolo.bp_c4[2]), &lolo.bp_118, bp08);
		break;
	}//end switch
	//-- translations --
	if(D_0090F964 & BIT(4)) {//else 00683ADE
		lolo.bp_04 = &(bp0c->f_00->f_TX);
		if(D_0090F964 & BIT(5))
			bp08->_41 = -lolo.bp_04[0];
		else
			bp08->_41 = lolo.bp_04[0];
		if(D_0090F964 & BIT(6))
			bp08->_42 = -lolo.bp_04[1];
		else
			bp08->_42 = lolo.bp_04[1];
		if(D_0090F964 & BIT(7))
			bp08->_43 = -lolo.bp_04[2];
		else
			bp08->_43 = lolo.bp_04[2];
	}
	//-- extra translation? --
	//NOTE: need the parenthesis for correct code generation
	bp08->_41 += (lolo.bp_120->f_04.f_TX);
	bp08->_42 += (lolo.bp_120->f_04.f_TY);
	bp08->_43 += (lolo.bp_120->f_04.f_TZ);
}

//[local]transform callback_2
LPD3DMATRIX C_00683B33(int bp08, LPD3DMATRIX bp0c, LPD3DVECTOR bp10, struct t_plytopd_8 *_p14, struct t_animationHeader *pAnimInfo/*bp18*/, struct tBone *bp1c, struct tSkeleton *bp20) {
	struct {
		int dwRotType;//bp_114
		//
		int i;//bp_110
		D3DMATRIX bp_10c;
		LPD3DVECTOR bp_cc;
		int dwRotcount;//bp_c8
		//
		//
		//
		LPD3DMATRIX bp_c4;
		D3DMATRIX bp_c0[3];
	}lolo;

	if(pAnimInfo->f_18) {
		bp0c = &(pAnimInfo->f_20[bp08 + 1]);
	} else {
		//
		//-- rotations --
		lolo.bp_cc = bp10;
		lolo.dwRotcount = 0;
		lolo.bp_c4 = &(lolo.bp_c0[0]);
		for(lolo.i = 0; lolo.i < 3; lolo.i ++) {
			switch(lolo.dwRotType = ((char *)&(pAnimInfo->f_0c))[lolo.i]) {
				case 0:
					//
					if(lolo.bp_cc->x != 0.0f) {
						C_0067BE13(lolo.bp_cc->x, lolo.bp_c4);//dx_mat:x_rotate(1)
						lolo.dwRotcount ++;
						lolo.bp_c4 ++;
					}
				break;
				case 1:
					//
					if(lolo.bp_cc->y != 0.0f) {
						C_0067BE71(lolo.bp_cc->y, lolo.bp_c4);//dx_mat:y_rotate(1)
						lolo.dwRotcount ++;
						lolo.bp_c4 ++;
					}
				break;
				case 2:
					//
					if(lolo.bp_cc->z != 0.0f) {
						C_0067BECE(lolo.bp_cc->z, lolo.bp_c4);//dx_mat:z_rotate(1)
						lolo.dwRotcount ++;
						lolo.bp_c4 ++;
					}
				break;
			}//end switch
		}//end for
		switch(lolo.dwRotcount) {
			case 0:
				fast_MatrixSetIdentity(bp0c);
			break;
			case 1:
				*bp0c = lolo.bp_c0[0];
			break;
			case 2:
				fast_MatrixResetTrans(bp0c);
				fast_MatrixMultiplication3x3(&(lolo.bp_c0[1]), &(lolo.bp_c0[0]), bp0c);
			break;
			case 3:
				fast_MatrixResetTrans(bp0c);
				fast_MatrixMultiplication3x3(&(lolo.bp_c0[1]), &(lolo.bp_c0[0]), &lolo.bp_10c);
				fast_MatrixMultiplication3x3(&(lolo.bp_c0[2]), &lolo.bp_10c, bp0c);
			break;
		}//end switch
		//-- translations --
		if(bp1c->dwParentIndex >= 0) {
			//NOTE: need the parenthesis for correct code generation
			bp0c->_43 += (bp20->pBone[bp1c->dwParentIndex].fLength);
			//
			//
			//
			//
		}
		//-- --
	}

	return bp0c;
}

//[local]transform callback_2[extra]
LPD3DMATRIX C_00683DC4(int bp08, LPD3DMATRIX bp0c, LPD3DVECTOR bp10, struct t_plytopd_8 *_p14, struct t_animationHeader *pAnimInfo/*bp18*/, struct tBone *bp1c, struct tSkeleton *bp20) {
	struct {
		int dwRotType;//bp_124
		struct t_plytopd_dunno *bp_120;
		int i;//bp_11c
		D3DMATRIX bp_118;
		LPD3DVECTOR bp_d8;
		int dwRotcount;//bp_d4
		float bp_d0;
		float bp_cc;
		float bp_c8;
		LPD3DMATRIX bp_c4;
		D3DMATRIX bp_c0[3];
	}lolo;

	if(pAnimInfo->f_18) {
		bp0c = &(pAnimInfo->f_20[bp08 + 1]);
	} else {
		lolo.bp_120 = bp20->f_a4;
		//-- rotations --
		lolo.bp_d8 = bp10;
		lolo.dwRotcount = 0;
		lolo.bp_c4 = &(lolo.bp_c0[0]);
		for(lolo.i = 0; lolo.i < 3; lolo.i ++) {
			switch(lolo.dwRotType = ((char *)&(pAnimInfo->f_0c))[lolo.i]) {
				case 0:
					lolo.bp_c8 = lolo.bp_d8->x + lolo.bp_120->f_04.f_RX;//+extra rotation?
					if(lolo.bp_c8 != 0.0f) {
						C_0067BE13(lolo.bp_c8, lolo.bp_c4);//dx_mat:x_rotate(1)
						lolo.dwRotcount ++;
						lolo.bp_c4 ++;
					}
				break;
				case 1:
					lolo.bp_cc = lolo.bp_d8->y + lolo.bp_120->f_04.f_RY;//+extra rotation?
					if(lolo.bp_cc != 0.0f) {
						C_0067BE71(lolo.bp_cc, lolo.bp_c4);//dx_mat:y_rotate(1)
						lolo.dwRotcount ++;
						lolo.bp_c4 ++;
					}
				break;
				case 2:
					lolo.bp_d0 = lolo.bp_d8->z + lolo.bp_120->f_04.f_RZ;//+extra rotation?
					if(lolo.bp_d0 != 0.0f) {
						C_0067BECE(lolo.bp_d0, lolo.bp_c4);//dx_mat:z_rotate(1)
						lolo.dwRotcount ++;
						lolo.bp_c4 ++;
					}
				break;
			}//end switch
		}//end for
		switch(lolo.dwRotcount) {
			case 0:
				fast_MatrixSetIdentity(bp0c);
			break;
			case 1:
				*bp0c = lolo.bp_c0[0];
			break;
			case 2:
				fast_MatrixResetTrans(bp0c);
				fast_MatrixMultiplication3x3(&(lolo.bp_c0[1]), &(lolo.bp_c0[0]), bp0c);
			break;
			case 3:
				fast_MatrixResetTrans(bp0c);
				fast_MatrixMultiplication3x3(&(lolo.bp_c0[1]), &(lolo.bp_c0[0]), &lolo.bp_118);
				fast_MatrixMultiplication3x3(&(lolo.bp_c0[2]), &lolo.bp_118, bp0c);
			break;
		}//end switch
		//-- translations --
		if(bp1c->dwParentIndex >= 0) {
			//NOTE: need the parenthesis for correct code generation
			bp0c->_43 += (bp20->pBone[bp1c->dwParentIndex].fLength);
			//extra translation
			bp0c->_41 += (lolo.bp_120->f_04.f_TX);
			bp0c->_42 += (lolo.bp_120->f_04.f_TY);
			bp0c->_43 += (lolo.bp_120->f_04.f_TZ);
		}
		//-- --
	}

	return bp0c;
}

//anm:...(a big one)
void C_006840DA(int dwCurFrame/*bp08*/, struct t_animationHeader *pAnimInfo/*bp0c*/, struct t_plytopd_74 *bp10, struct tSkeleton *bp14, struct t_aa0 *bp18) {
	struct {
		void *local_140;
		void *local_139;
		void *local_138;
		void *local_137;
		void *local_136;
		D3DMATRIX local_135;
		struct t_light_5ac *local_119;
		struct tPolygonInfo *local_118;
		int local_117;
		struct t_plytopd_08_bis *local_116;
		LPD3DVECTOR local_115;
		LPD3DMATRIX local_114;
		D3DMATRIX local_113;
		struct t_list_Node *local_97;
		short local_96[2];
		int local_95;
		struct tBone *local_94;
		D3DVECTOR local_93;
		D3DMATRIX local_90;
		D3DMATRIX local_74;
		D3DMATRIX local_58;
		LPD3DMATRIX local_42;
		LPD3DMATRIX local_41;
		LPD3DMATRIX local_40;
		void (*local_39)(LPD3DMATRIX, struct t_plytopd_8 *, struct t_animationHeader *, struct tSkeleton *);
		D3DMATRIX local_38;
		float local_22;
		D3DMATRIX local_21;
		struct t_plytopd_8 *local_5;
		struct tStack *local_4;
		LPD3DMATRIX local_3;
		LPD3DMATRIX (*local_2)(int, LPD3DMATRIX, LPD3DVECTOR, struct t_plytopd_8 *, struct t_animationHeader *, struct tBone *, struct tSkeleton *);
		int local_1;
	}lolo;

	if(pAnimInfo && bp14 && dwCurFrame >= 0 && dwCurFrame < pAnimInfo->dwFrameCount) {//else 00684A0A
		lolo.local_1 = 0;
		lolo.local_22 = 1.0f;
		lolo.local_5 = &(pAnimInfo->f_14[dwCurFrame]);
		if(pAnimInfo->f_18)
			pAnimInfo->f_20 = &(pAnimInfo->f_1c[dwCurFrame * (pAnimInfo->dwChannelCount + 1)]);
		lolo.local_4 = bp18->f_2f4;
		//-- "PUSH" --
		C_006A29E4(lolo.local_4);//stack:push
		lolo.local_42 = (LPD3DMATRIX)(lolo.local_136 = C_006A2A73(lolo.local_4));//stack:peek
		if(bp14->f_a4 && bp14->f_a4->dwActive) {
			lolo.local_39 = C_00683755;
			lolo.local_2 = C_00683DC4;
		} else {
			lolo.local_39 = C_006833F8;
			lolo.local_2 = C_00683B33;
		}
		lolo.local_39(lolo.local_42, lolo.local_5, pAnimInfo, bp14);
		if(bp14->dwRSDFlags & RSD_10)
			bp14->f_24 = *lolo.local_42;
		if(bp10) {//else 0068450C
			if(bp10->fScale != 1.0f) {
				lolo.local_22 = bp10->fScale;
				lolo.local_42->_41 *= lolo.local_22;
				lolo.local_42->_42 *= lolo.local_22;
				lolo.local_42->_43 *= lolo.local_22;
				lolo.local_1 = 1;
			}
			if(lolo.local_1) {
				lolo.local_58 = *lolo.local_42;
				C_0067BCD3(lolo.local_22, &lolo.local_21);//dx_mat:set _11,_22,_33
				fast_MatrixMultiplicationRotTrans(&lolo.local_21, &lolo.local_58, lolo.local_42);
			}
			if(bp10->sScale.x != 1.0f || bp10->sScale.y != 1.0f || bp10->sScale.z != 1.0f) {
				lolo.local_74 = *lolo.local_42;
				C_0067BCFE(&(bp10->sScale), &lolo.local_21);//dx_mat:set _11,_22,_33(2)
				fast_MatrixMultiplicationRotTrans(&lolo.local_21, &lolo.local_74, lolo.local_42);
				lolo.local_42->_41 *= bp10->sScale.x;
				lolo.local_42->_42 *= bp10->sScale.y;
				lolo.local_42->_43 *= bp10->sScale.z;
			}
			//-- --
			if(D_0090F964 & BIT(14))
				dx_mat_MatrixMultiplication4x4_noCopy(&(bp10->f_2c), lolo.local_42);
			//-- y rotation --
			if(bp10->sRot.y != 0.0f) {
				C_0067BE71(bp10->sRot.y, &lolo.local_90);//dx_mat:y_rotate(1)
				C_0067C17F(1, bp10->sRot.y, lolo.local_42);//dx_mat:rotate
			} else {
				fast_MatrixSetIdentity(&lolo.local_90);
			}
			//-- x rotation --
			if(bp10->sRot.x != 0.0f)
				C_0067C17F(0, bp10->sRot.x, lolo.local_42);//dx_mat:rotate
			//-- z rotation --
			if(bp10->sRot.z != 0.0f)
				C_0067C17F(2, bp10->sRot.z, lolo.local_42);//dx_mat:rotate
			//-- --
			if(D_0090F964 & BIT(10)) {
				fast_multVectorByRot(&lolo.local_90, &(bp10->sPos), &lolo.local_93);
				lolo.local_42->_41 += lolo.local_93.x;
				lolo.local_42->_42 += lolo.local_93.y;
				lolo.local_42->_43 += lolo.local_93.z;
			} else {
				lolo.local_42->_41 += bp10->sPos.x;
				lolo.local_42->_42 += bp10->sPos.y;
				lolo.local_42->_43 += bp10->sPos.z;
			}
		}
//0068450C
		if(bp14->dwRSDFlags & RSD_11)
			bp14->f_64 = *lolo.local_42;
		//-- --
		if((bp14->dwRSDFlags & RSD_13) && bp10->f_6c) {
			bp10->f_6c[0].x = lolo.local_42->_41;
			bp10->f_6c[0].y = lolo.local_42->_42;
			bp10->f_6c[0].z = lolo.local_42->_43;
		}
		//-- --
		if(bp14->f_1c) {//else 006849F8
			lolo.local_97 = bp14->f_1c->pHead;
			while(lolo.local_97) {
				*(void **)lolo.local_96 = lolo.local_97->pData;
				switch(lolo.local_96[0]) {
					case 0: break;
					case 1://"PUSH"
						lolo.local_95 = lolo.local_96[1];
						lolo.local_94 = &(bp14->pBone[lolo.local_95]);
						lolo.local_40 = (LPD3DMATRIX)(lolo.local_137 = C_006A2A73(lolo.local_4));//stack:peek
						C_006A29E4(lolo.local_4);//stack:push
						lolo.local_41 = (LPD3DMATRIX)(lolo.local_138 = C_006A2A73(lolo.local_4));//stack:peek
						if(pAnimInfo->dwChannelCount > 0)
							lolo.local_115 = &(lolo.local_5->f_04[lolo.local_95]);
						else
							lolo.local_115 = &D_00DB2BD8;
						//-- --
						lolo.local_114 = lolo.local_2(lolo.local_95, &lolo.local_113, lolo.local_115, lolo.local_5, pAnimInfo, lolo.local_94, bp14);
						fast_MatrixMultiplicationRotTrans(lolo.local_114, lolo.local_40, lolo.local_41);
						if(D_0090F964 & BIT(15)) {//else 0068481A
							if((bp14->dwRSDFlags & RSD_14) && bp10->f_70) {//else 0068475E
								lolo.local_3 = &(bp10->f_70[lolo.local_95 + 1]);
								fast_MatrixMultiplicationRotTrans(lolo.local_41, bp18->f_2fc, lolo.local_3);
								lolo.local_3->_14 = 0;
								lolo.local_3->_24 = 0;
								lolo.local_3->_34 = 0;
								lolo.local_3->_44 = 1.0f;
							} else {
								lolo.local_38._14 = 0;
								lolo.local_38._24 = 0;
								lolo.local_38._34 = 0;
								lolo.local_38._44 = 1.0f;
								lolo.local_3 = &lolo.local_38;
								fast_MatrixMultiplicationRotTrans(lolo.local_41, bp18->f_2fc, lolo.local_3);
							}
							//-- --
							if((bp14->dwRSDFlags & RSD_13) && bp10->f_6c) {//else 00684818
								bp10->f_6c[lolo.local_95 + 1].x = lolo.local_41->_41;
								bp10->f_6c[lolo.local_95 + 1].y = lolo.local_41->_42;
								bp10->f_6c[lolo.local_95 + 1].z = lolo.local_41->_43;
							}
							//-- --
						} else {
							lolo.local_3 = lolo.local_41;
						}
						if(lolo.local_94->dwRSDCount > 0 && lolo.local_94->f_18) {//else 006849D1
							lolo.local_116 = lolo.local_94->f_18;
							for(lolo.local_117 = 0; lolo.local_117 < lolo.local_94->dwRSDCount; lolo.local_117 ++) {
								if(lolo.local_116->f_04) {//else 006849BD
									lolo.local_118 = lolo.local_116->f_04->f_04;
									if(lolo.local_118) {//else 006849BD
										C_00660BE3(0/*world?*/, lolo.local_3, lolo.local_118->f_40, bp18);//G_DRV_48:SetMatrix
										//-- light related? --
										if(bp14->dwRSDFlags & RSD_25) {//else 00684992
											lolo.local_119 = lolo.local_118->f_44;
											if(lolo.local_119) {//else 00684992
												lolo.local_119->f_19c = C_0067C9BE(0/*world?*/, lolo.local_118->f_40);//dx_mat:get "global" matrix
												if(lolo.local_119->f_138) {
													fast_MatrixMultiplication3x3(lolo.local_41, &(lolo.local_119->f_13c), &lolo.local_135);
													C_0069C69F(&lolo.local_135, lolo.local_119);//light:compute "result matrix"?
												} else {
													C_0069C69F(lolo.local_41, lolo.local_119);//light:compute "result matrix"?
												}
												C_00660FBF(lolo.local_118, lolo.local_119);//G_DRV_60:PolyApplyLight
											}
										}
										//-- --
										if(bp14->f_04 && (bp14->dwRSDFlags & RSD_20)) {
											C_00660D6E(lolo.local_118, bp18);//G_DRV_78:render "struct tPolygonInfo *"?
										}
									}
								}
								lolo.local_116 ++;
							}//end for
						}
					break;
					case 2://"POP"
						lolo.local_139 = C_006A2A22(lolo.local_4);//stack:pop
					break;
				}//end switch
				lolo.local_97 = lolo.local_97->pNext;
			}//end while
		}
		//-- "POP" --
		lolo.local_140 = C_006A2A22(lolo.local_4);//stack:pop
	}
}

//[local]a more simple animation?
void C_00684A10(int bp08, struct t_animationHeader *bp0c, struct tSkeleton *bp10) {
	struct {
		void *local_32;
		void *local_31;
		void *local_30;
		void *local_29;
		void *local_28;
		LPD3DVECTOR local_27;
		LPD3DMATRIX local_26;
		D3DMATRIX local_25;
		struct t_list_Node *local_9;
		short local_8[2];
		int local_7;
		struct tBone *local_6;
		LPD3DMATRIX local_5;
		LPD3DMATRIX local_4;
		LPD3DMATRIX local_3;
		struct t_plytopd_8 *local_2;
		struct tStack *local_1;
	}lolo;

	if(bp0c && bp10 && bp08 >= 0 && bp08 < bp0c->dwFrameCount) {
		lolo.local_2 = &(bp0c->f_14[bp08]);
		bp0c->f_20 = &(bp0c->f_1c[bp08 * (bp0c->dwChannelCount + 1)]);
		lolo.local_1 = C_00676578()->f_2f4;
		//-- "PUSH" --
		C_006A29E4(lolo.local_1);//stack:push
		lolo.local_5 = (LPD3DMATRIX)(lolo.local_28 = C_006A2A73(lolo.local_1));//stack:peek
		//
		//
		//
		//
		//
		//
		//
		C_006833F8(lolo.local_5, lolo.local_2, bp0c, bp10);//[local]transform callback_1_1
		if(bp10->dwRSDFlags & RSD_10)
			bp10->f_24 = *lolo.local_5;
		*bp0c->f_20 = *lolo.local_5;
		if(bp10->f_1c) {//else00684C1D
			lolo.local_9 = bp10->f_1c->pHead;
			while(lolo.local_9) {
				*(void **)lolo.local_8 = lolo.local_9->pData;
				switch(lolo.local_8[0]) {
					case 0: break;
					case 1://"PUSH"
						lolo.local_7 = lolo.local_8[1];
						lolo.local_6 = &(bp10->pBone[lolo.local_7]);
						lolo.local_3 = (LPD3DMATRIX)(lolo.local_29 = C_006A2A73(lolo.local_1));//stack:peek
						C_006A29E4(lolo.local_1);//stack:push
						lolo.local_4 = (LPD3DMATRIX)(lolo.local_30 = C_006A2A73(lolo.local_1));//stack:peek
						if(bp0c->dwChannelCount > 0)
							lolo.local_27 = &(lolo.local_2->f_04[lolo.local_7]);
						else
							lolo.local_27 = &D_00DB2BE8;
						//-- --
						lolo.local_26 = C_00683B33(lolo.local_7, &lolo.local_25, lolo.local_27, lolo.local_2, bp0c, lolo.local_6, bp10);//[local]transform callback_2_1
						bp0c->f_20[lolo.local_7 + 1] = *lolo.local_26;
					break;
					case 2://"POP"
						lolo.local_31 = C_006A2A22(lolo.local_1);//stack:pop
					break;
				}//end switch
				lolo.local_9 = lolo.local_9->pNext;
			}//end while
		}
		//-- "POP" --
		lolo.local_32 = C_006A2A22(lolo.local_1);//stack:pop
	}
}

//anm:...
void C_00684C32(struct t_animationHeader *bp08, struct tSkeleton *bp0c) {
	int i;

	if(bp08 && bp0c && bp08->f_18 == 0) {
		bp08->f_1c = (LPD3DMATRIX)mem_calloc(bp08->dwFrameCount * (bp08->dwChannelCount + 1), sizeof(D3DMATRIX), __FF7FILE__, 0x404);
		if(bp08->f_1c) {
			for(i = 0; i < bp08->dwFrameCount; i ++)
				C_00684A10(i, bp08, bp0c);//[local]a more simple animation?
			bp08->f_18 = 1;
		}
	}
}

//anm:render through "G_DRV_78"?
//[used by battle]
void C_00684CC6(struct tSkeleton *pSkeleton/*bp08*/, struct t_aa0 *bp0c) {
	struct {
		struct tPolygonInfo *local_5;
		int j;//local_4
		struct t_plytopd_08_bis *local_3;
		int i;//local_2
		struct tBone *pBone;//local_1
		//
	}lolo;

	if(pSkeleton) {
		//
		lolo.pBone = pSkeleton->pBone;
		for(lolo.i = 0; lolo.i < pSkeleton->dwBoneCount; lolo.i ++) {
			if(lolo.pBone->dwRSDCount > 0) {
				if(lolo.local_3 = lolo.pBone->f_18) {
					for(lolo.j = 0; lolo.j < lolo.pBone->dwRSDCount; lolo.j ++) {
						if(lolo.local_3->f_04) {
							lolo.local_5 = lolo.local_3->f_04->f_04;
							C_00660D6E(lolo.local_5, bp0c);//G_DRV_78:render "struct tPolygonInfo *"?
						}
						lolo.local_3 ++;
					}//end for
				}
			}
			lolo.pBone ++;
		}//end for
	}
}

//[unused]anm: apply multiply by color[1] to skeleton?
void __00684D73(tBGRA bp08, struct tSkeleton *pSkeleton/*bp0c*/) {
	struct {
		struct tPolygonInfo *local_5;
		int j;//local_4
		struct t_plytopd_08_bis *local_3;
		int i;//local_2
		struct tBone *pBone;//local_1
		//
	}lolo;

	if(pSkeleton) {
		//
		lolo.pBone = pSkeleton->pBone;
		for(lolo.i = 0; lolo.i < pSkeleton->dwBoneCount; lolo.i ++) {
			if(lolo.pBone->dwRSDCount > 0) {
				if(lolo.local_3 = lolo.pBone->f_18) {
					for(lolo.j = 0; lolo.j < lolo.pBone->dwRSDCount; lolo.j ++) {
						if(lolo.local_3->f_04) {
							lolo.local_5 = lolo.local_3->f_04->f_04;
							C_0068E565(bp08, lolo.local_5);//polygon/vertex buffer:multiply by color[1]?
						}
						lolo.local_3 ++;
					}//end for
				}
			}
			lolo.pBone ++;
		}//end for
	}
}

//anm:apply add color to skeleton?
void C_00684E20(struct fBGRA *bp08, struct tSkeleton *pSkeleton/*bp0c*/, struct t_aa0 *_p10) {
	struct {
		struct tPolygonInfo *local_5;
		int j;//local_4
		struct t_plytopd_08_bis *local_3;
		int i;//local_2
		struct tBone *pBone;//local_1
		//
	}lolo;

	if(pSkeleton) {
		//
		lolo.pBone = pSkeleton->pBone;
		for(lolo.i = 0; lolo.i < pSkeleton->dwBoneCount; lolo.i ++) {
			if(lolo.pBone->dwRSDCount > 0) {
				if(lolo.local_3 = lolo.pBone->f_18) {
					for(lolo.j = 0; lolo.j < lolo.pBone->dwRSDCount; lolo.j ++) {
						if(lolo.local_3->f_04) {
							lolo.local_5 = lolo.local_3->f_04->f_04;
							C_0068E65B(bp08, lolo.local_5);//polygon/vertex buffer:add color?
						}
						lolo.local_3 ++;
					}//end for
				}
			}
			lolo.pBone ++;
		}//end for
	}
}

//anm:apply restore color to skeleton?
void C_00684ECD(struct tSkeleton *pSkeleton/*bp08*/, struct t_aa0 *_p0c) {
	struct {
		struct tPolygonInfo *local_5;
		int j;//local_4
		struct t_plytopd_08_bis *local_3;
		int i;//local_2
		struct tBone *pBone;//local_1
		//
	}lolo;

	if(pSkeleton) {
		//
		lolo.pBone = pSkeleton->pBone;
		for(lolo.i = 0; lolo.i < pSkeleton->dwBoneCount; lolo.i ++) {
			if(lolo.pBone->dwRSDCount > 0) {
				if(lolo.local_3 = lolo.pBone->f_18) {
					for(lolo.j = 0; lolo.j < lolo.pBone->dwRSDCount; lolo.j ++) {
						if(lolo.local_3->f_04) {
							lolo.local_5 = lolo.local_3->f_04->f_04;
							C_0068E735(lolo.local_5);//polygon/vertex buffer:apply restore color
						}
						lolo.local_3 ++;
					}//end for
				}
			}
			lolo.pBone ++;
		}//end for
	}
}

//anm:apply complex blend to skeleton?
void C_00684F73(struct t_ComplexBlendInfo *bp08, struct tSkeleton *pSkeleton/*bp0c*/) {
	struct {
		struct tPolygonInfo *local_6;
		int j;//local_5
		struct t_plytopd_08_bis *local_4;
		int i;//local_3
		struct tBone *pBone;//local_2
		struct t_aa0 *local_1;
	}lolo;

	if(pSkeleton) {
		lolo.local_1 = C_00676578();
		lolo.pBone = pSkeleton->pBone;
		for(lolo.i = 0; lolo.i < pSkeleton->dwBoneCount; lolo.i ++) {
			if(lolo.pBone->dwRSDCount > 0) {
				if(lolo.local_4 = lolo.pBone->f_18) {
					for(lolo.j = 0; lolo.j < lolo.pBone->dwRSDCount; lolo.j ++) {
						if(lolo.local_4->f_04) {
							lolo.local_6 = lolo.local_4->f_04->f_04;
							C_0068D68F(bp08, lolo.local_6);//polygon/vertex buffer:complex blend?
						}
						lolo.local_4 ++;
					}//end for
				}
			}
			lolo.pBone ++;
		}//end for
	}
}

//anm:apply function to skeleton?
void C_00685028(void *bp08, void (*bp0c)(void *, struct tPolygonInfo *), struct tSkeleton *pSkeleton/*bp10*/) {
	struct {
		struct tPolygonInfo *local_6;
		int j;//local_5
		struct t_plytopd_08_bis *local_4;
		int i;//local_3
		struct tBone *pBone;//local_2
		struct t_aa0 *local_1;
	}lolo;

	if(pSkeleton) {
		lolo.local_1 = C_00676578();
		lolo.pBone = pSkeleton->pBone;
		for(lolo.i = 0; lolo.i < pSkeleton->dwBoneCount; lolo.i ++) {
			if(lolo.pBone->dwRSDCount > 0) {
				if(lolo.local_4 = lolo.pBone->f_18) {
					for(lolo.j = 0; lolo.j < lolo.pBone->dwRSDCount; lolo.j ++) {
						if(lolo.local_4->f_04) {
							lolo.local_6 = lolo.local_4->f_04->f_04;
							bp0c(bp08, lolo.local_6);
						}
						lolo.local_4 ++;
					}//end for
				}
			}
			lolo.pBone ++;
		}//end for
	}
}

void C_006850FF(void *, struct tPolygonInfo *);//(callback for C_006850DB/C_00685028)

//anm:apply backup color to skeleton?
void C_006850DB(struct tSkeleton *bp08) {
	void *local_1;
	
	local_1 = 0;
	C_00685028(local_1, C_006850FF, bp08);//anm:apply function to skeleton?
}

//(callback for C_006850DB/C_00685028)
void C_006850FF(void *_p08, struct tPolygonInfo *bp0c) {
	C_0068E772(bp0c);//polygon/vertex buffer:apply backup color
}
