/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" -- 

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
//offsetof(t_aa0::f_79c.pPixels)
#define APPLICATION_GRAPHICS_PITCH_OFFSET         0x7a4
//offsetof(t_aa0::f_79c.pPixels)
#define APPLICATION_GRAPHICS_PIXEL_ADDRESS_OFFSET 0x7a8
////////////////////////////////////////
//get rendering buffer at x y?
//(used by debug stuff only:fast lines)
void *C_0067F5F0(int dwX/*bp08*/, int dwY/*bp0c*/, struct t_aa0 *bp10) {
	unsigned char *local_1;

	if(bp10->f_930->f_00000.f_10) {
		local_1 = (unsigned char *)bp10->f_930->f_0002c;
		//local_1 += y * 0x1000 + x * 2;
		__asm {
			MOV EAX,dwY
			MOV EBX,dwX

			MOV EDI,local_1;
			SHL EAX,0x0C
			LEA EAX,[EBX*2+EAX]
			ADD EDI,EAX
			MOV local_1,EDI
		}
	} else {
		//local_1 = (unsigned char *)bp10->f_79c.f_0c + y * bp10->f_79c.f_08 + x;
		__asm {
			MOV ESI,bp10
			MOV EAX,dwY
			MOV EBX,dwX

			MOV EDX,APPLICATION_GRAPHICS_PITCH_OFFSET[ESI]
			MOV EDI,APPLICATION_GRAPHICS_PIXEL_ADDRESS_OFFSET[ESI]
			IMUL EDX
			LEA EAX,[EBX*2+EAX]
			ADD EDI,EAX
			MOV local_1,EDI
		}
	}

	return local_1;
}

//[local]put pixel[unused stuff]
void C_0067F654(int dwX/*bp08*/, int dwY/*bp0c*/, int dwColor/*bp10*/, struct t_aa0 *bp14) {
	__asm {
		MOV EAX,dwY
		MOV EBX,dwX
		MOV ESI,bp14
		MOV ECX,dwColor

		MOV EDX,APPLICATION_GRAPHICS_PITCH_OFFSET[ESI]
		MOV EDI,APPLICATION_GRAPHICS_PIXEL_ADDRESS_OFFSET[ESI]
		SHL EBX,1
		IMUL EDX
		ADD EDI,EBX
		MOV WORD PTR [EDI+EAX],CX
	}
}

//draw triangle(points only)[debug]
void __0067F681(int dwColor/*bp08*/, struct t_SW_Triangle *bp0c, struct t_aa0 *bp10) {
	struct {
		struct t_SW_Vertex *pVert_0;//local_3
		struct t_SW_Vertex *pVert_1;//local_2
		struct t_SW_Vertex *pVert_2;//local_1
	}lolo;

	lolo.pVert_0 = bp0c->screen_coordinates[0];
	lolo.pVert_1 = bp0c->screen_coordinates[1];
	lolo.pVert_2 = bp0c->screen_coordinates[2];
	if(0) {
		C_0067F654(lolo.pVert_0->pixel_x.integer, lolo.pVert_0->pixel_y.integer, dwColor, bp10);//put pixel
		C_0067F654(lolo.pVert_1->pixel_x.integer, lolo.pVert_1->pixel_y.integer, dwColor, bp10);//put pixel
		C_0067F654(lolo.pVert_2->pixel_x.integer, lolo.pVert_2->pixel_y.integer, dwColor, bp10);//put pixel
	}
}

//draw triangle[debug]
void C_0067F705(int dwColor/*bp08*/, struct t_SW_Triangle *bp0c, struct t_aa0 *bp10) {
	struct {
		struct t_SW_Vertex *pVert_0;//local_3
		struct t_SW_Vertex *pVert_1;//local_2
		struct t_SW_Vertex *pVert_2;//local_1
	}lolo;

	lolo.pVert_0 = bp0c->screen_coordinates[0];
	lolo.pVert_1 = bp0c->screen_coordinates[1];
	lolo.pVert_2 = bp0c->screen_coordinates[2];
	//-- edge 0 1--
	if(lolo.pVert_0->visible && lolo.pVert_1->visible && 0)
		C_006AAD17(lolo.pVert_0->pixel_x.integer, lolo.pVert_0->pixel_y.integer, lolo.pVert_1->pixel_x.integer, lolo.pVert_1->pixel_y.integer, dwColor, bp10);//fast line[debug]
	else
		C_006AAA86(lolo.pVert_0->pixel_x.integer, lolo.pVert_0->pixel_y.integer, lolo.pVert_1->pixel_x.integer, lolo.pVert_1->pixel_y.integer, dwColor, bp10);//fast line clipped[debug]
	//-- edge 1 2 --
	if(lolo.pVert_1->visible && lolo.pVert_2->visible && 0)
		C_006AAD17(lolo.pVert_1->pixel_x.integer, lolo.pVert_1->pixel_y.integer, lolo.pVert_2->pixel_x.integer, lolo.pVert_2->pixel_y.integer, dwColor, bp10);//fast line[debug]
	else
		C_006AAA86(lolo.pVert_1->pixel_x.integer, lolo.pVert_1->pixel_y.integer, lolo.pVert_2->pixel_x.integer, lolo.pVert_2->pixel_y.integer, dwColor, bp10);//fast line clipped[debug]
	//-- edge 0 2 --
	if(lolo.pVert_0->visible && lolo.pVert_2->visible && 0)
		C_006AAD17(lolo.pVert_0->pixel_x.integer, lolo.pVert_0->pixel_y.integer, lolo.pVert_2->pixel_x.integer, lolo.pVert_2->pixel_y.integer, dwColor, bp10);//fast line[debug]
	else
		C_006AAA86(lolo.pVert_0->pixel_x.integer, lolo.pVert_0->pixel_y.integer, lolo.pVert_2->pixel_x.integer, lolo.pVert_2->pixel_y.integer, dwColor, bp10);//fast line clipped[debug]
}

int D_0090F480[] = {0x0000,0xffff,0xf800,0x3800};

//draw triangle edges[unused]
void __0067F87F(struct t_SW_Triangle *bp08, struct t_aa0 *bp0c) {
	struct {
		int i;//local_3
		struct t_SW_Vertex *pVBottom;//local_2
		struct t_SW_Vertex *pVTop;//local_1
	}lolo;

	//-- left edges --
	for(lolo.i = 0; lolo.i < bp08->total_left_edges; lolo.i ++) {
		struct {
			int dwTopIndex;//local_5
			int dwBottomndex;//local_4
		}lolo2;

		lolo2.dwTopIndex = bp08->left_edges[lolo.i].top_index;
		lolo2.dwBottomndex = bp08->left_edges[lolo.i].bottom_index;
		lolo.pVTop = bp08->screen_coordinates[lolo2.dwTopIndex];
		lolo.pVBottom = bp08->screen_coordinates[lolo2.dwBottomndex];
		C_006AAA86(lolo.pVTop->pixel_x.integer, lolo.pVTop->pixel_y.integer, lolo.pVBottom->pixel_x.integer, lolo.pVBottom->pixel_y.integer, D_0090F480[lolo.i], bp0c);//fast line clipped[debug]
	}//end for
	//-- right edges --
	for(lolo.i = 0; lolo.i < bp08->total_right_edges; lolo.i ++) {
		struct {
			int dwTopIndex;//local_7
			int dwBottomndex;//local_6
		}lolo2;

		lolo2.dwTopIndex = bp08->right_edges[lolo.i].top_index;
		lolo2.dwBottomndex = bp08->right_edges[lolo.i].bottom_index;
		lolo.pVTop = bp08->screen_coordinates[lolo2.dwTopIndex];
		lolo.pVBottom = bp08->screen_coordinates[lolo2.dwBottomndex];
		C_006AAA86(lolo.pVTop->pixel_x.integer, lolo.pVTop->pixel_y.integer, lolo.pVBottom->pixel_x.integer, lolo.pVBottom->pixel_y.integer, D_0090F480[lolo.i], bp0c);//fast line clipped[debug]
	}//end for
}

//blit_1x[for movie]
void C_0067F9A3(
	int dwWidth/*bp08*/, int dwHeight/*bp0c*/,
	int dwSrcX/*bp10*/, int dwSrcY/*bp14*/, int dwSrcPitch/*bp18*/, void *pSrcBuf/*bp1c*/,
	int pDstX/*bp20*/, int pDstY/*bp24*/, int dwDstPitch/*bp28*/, void *pDstBuf/*bp2c*/
) {
	__asm {
		//-- pSrcBuf += (dwSrcY * dwSrcPitch + dwSrcX) * 2
		MOV EAX,dwSrcY
		MOV EDX,dwSrcPitch
		IMUL EDX
		MOV ESI,pSrcBuf
		ADD ESI,EAX
		MOV EAX,dwSrcX
		LEA ESI,[EAX*2+ESI]
		MOV pSrcBuf,ESI
		//-- pDstY += (pDstY * dwDstPitch + pDstX) * 2
		MOV EAX,pDstY
		MOV EDX,dwDstPitch
		IMUL EDX
		MOV EDI,pDstBuf
		ADD EDI,EAX
		MOV EAX,pDstX
		LEA EDI,[EAX*2+EDI]
		MOV pDstBuf,EDI
		//-- loop on dwHeight
C_0067F9D5:
		MOV ESI,pSrcBuf
		MOV EDI,pDstBuf
		//
		//
		//-- loop on dwWidth/2(i.e two pixels at a time)
		MOV ECX,dwWidth
		SHR ECX,1
C_0067F9E0:
		//-- from src buffer
		MOV EAX,[ESI]
		ADD ESI,4
		//
		//
		//
		//
		//-- to dst buffer
		MOV [EDI],EAX
		ADD EDI,4
		//
		//
		//--
		DEC ECX
		JG SHORT C_0067F9E0
		//-- pSrcBuf += dwSrcPitch
		MOV ESI,pSrcBuf
		ADD ESI,dwSrcPitch
		MOV pSrcBuf,ESI
		//-- pDstBuf += dwDstPitch
		MOV EDI,pDstBuf
		ADD EDI,dwDstPitch
		//
		MOV pDstBuf,EDI
		//--
		DEC dwHeight
		JG C_0067F9D5
	}
}

//blit_2x[for movie]
void C_0067FA09(
	int dwWidth/*bp08*/, int dwHeight/*bp0c*/,
	int dwSrcX/*bp10*/, int dwSrcY/*bp14*/, int dwSrcPitch/*bp18*/, void *pSrcBuf/*bp1c*/,
	int pDstX/*bp20*/, int pDstY/*bp24*/, int dwDstPitch/*bp28*/, void *pDstBuf/*bp2c*/
) {
	__asm {
		//-- pSrcBuf += (dwSrcY * dwSrcPitch + dwSrcX) * 2
		MOV EAX,dwSrcY
		MOV EDX,dwSrcPitch
		IMUL EDX
		MOV ESI,pSrcBuf
		ADD ESI,EAX
		MOV EAX,dwSrcX
		LEA ESI,[EAX*2+ESI]
		MOV pSrcBuf,ESI
		//-- pDstY += (pDstY * dwDstPitch + pDstX) * 2
		MOV EAX,pDstY
		MOV EDX,dwDstPitch
		IMUL EDX
		MOV EDI,pDstBuf
		ADD EDI,EAX
		MOV EAX,pDstX
		LEA EDI,[EAX*2+EDI]
		MOV pDstBuf,EDI
		//-- loop on dwHeight
C_0067FA3B:
		MOV ESI,pSrcBuf
		MOV EDI,pDstBuf
		MOV EDX,EDI
		ADD EDX,dwDstPitch
		//-- loop on dwWidth
		MOV ECX,dwWidth

C_0067FA49:
		//-- from src buffer
		XOR EAX,EAX
		MOV AX,[ESI]
		ADD ESI,2
		MOV EBX,EAX
		ROL EBX,10h
		OR EAX,EBX
		//-- to dst buffer
		MOV [EDI],EAX
		ADD EDI,4
		MOV [EDX],EAX
		ADD EDX,4
		//--
		DEC ECX
		JG SHORT C_0067FA49
		//-- pSrcBuf += dwSrcPitch
		MOV ESI,pSrcBuf
		ADD ESI,dwSrcPitch
		MOV pSrcBuf,ESI
		//-- pDstBuf += dwDstPitch * 2
		MOV EDI,pDstBuf
		ADD EDI,dwDstPitch
		ADD EDI,dwDstPitch
		MOV pDstBuf,EDI
		//--
		DEC dwHeight
		JG C_0067FA3B
	}
}
