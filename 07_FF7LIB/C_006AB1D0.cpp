/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
//"Software Renderer" -- 

#include "../ff7.h"
#include "sw.h"
////////////////////////////////////////
//-- sw_vert.cpp --
//-- visible_vertex_conversion_function --
extern void C_006AC62F(struct t_SW_Vertex *, struct t_SW_Data *);//visible_vertex_conversion_function[0/2:depth test on]
extern void C_006AC675(struct t_SW_Vertex *, struct t_SW_Data *);//visible_vertex_conversion_function[5/7:depth test off]
extern void C_006AC6B2(struct t_SW_Vertex *, struct t_SW_Data *);//visible_vertex_conversion_function[4:depth test on]
extern void C_006AC704(struct t_SW_Vertex *, struct t_SW_Data *);//visible_vertex_conversion_function[9:depth test off]
extern void C_006AC7A1(struct t_SW_Vertex *, struct t_SW_Data *);//visible_vertex_conversion_function[1/3:depth test on]
extern void C_006AC804(struct t_SW_Vertex *, struct t_SW_Data *);//visible_vertex_conversion_function[6/8:depth test off]
//-- C_006AD110.cpp --
extern void C_006AD110(int, int, struct t_SW_Triangle *, struct t_SW_Data *);//sw:construct triangle's edges?
//-- initialize_function --
extern void C_006AD6B4(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Triangle *);//initialize_function[5:depth test off]
extern void C_006AD6D6(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Triangle *);//initialize_function[0:depth test on]
extern void C_006AD795(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Triangle *);//initialize_function[0][SWRENDERFLAG_14]
extern void C_006AD86F(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Triangle *);//initialize_function[7:depth test off]
extern void C_006AD930(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Triangle *);//initialize_function[2:depth test on]
extern void C_006ADA71(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Triangle *);//initialize_function[9:depth test off]
extern void C_006ADB92(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Triangle *);//initialize_function[4:depth test on]
extern void C_006ADEC4(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Triangle *);//initialize_function[6/8:depth test off]
extern void C_006AE041(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Triangle *);//initialize_function[1/3:depth test on]
//-- setup_function && setup_function2 --
extern int C_006AE226(struct t_SW_2DTriangle *, struct t_SW_Triangle *, struct t_SW_Gradient *);//setup_function[5/7:depth test off]
extern void C_006AE322(int, struct t_SW_2DTriangle *, struct t_SW_Triangle *, struct t_SW_Gradient *);//setup_function2[5/7:depth test off]
extern int C_006AE3F0(struct t_SW_2DTriangle *, struct t_SW_Triangle *, struct t_SW_Gradient *);//setup_function[8/6:depth test off]
extern void C_006AE546(int, struct t_SW_2DTriangle *, struct t_SW_Triangle *, struct t_SW_Gradient *);//setup_function2[8/6:depth test off]
extern int C_006AE690(struct t_SW_2DTriangle *, struct t_SW_Triangle *, struct t_SW_Gradient *);//setup_function[9:depth test off]
extern void C_006AE7C8(int, struct t_SW_2DTriangle *, struct t_SW_Triangle *, struct t_SW_Gradient *);//setup_function2[9:depth test off]
extern int C_006AE8D6(struct t_SW_2DTriangle *, struct t_SW_Triangle *, struct t_SW_Gradient *);//setup_function[0/2:depth test on]
extern void C_006AE9F0(int, struct t_SW_2DTriangle *, struct t_SW_Triangle *, struct t_SW_Gradient *);//setup_function2[0/2:depth test on]
extern int C_006AEADC(struct t_SW_2DTriangle *, struct t_SW_Triangle *, struct t_SW_Gradient *);//setup_function[1/3:depth test on]
extern void C_006AEC50(int, struct t_SW_2DTriangle *, struct t_SW_Triangle *, struct t_SW_Gradient *);//setup_function2[1/3:depth test on]
extern int C_006AED9A(struct t_SW_2DTriangle *, struct t_SW_Triangle *, struct t_SW_Gradient *);//setup_function[4:depth test on]
extern void C_006AEEF0(int, struct t_SW_2DTriangle *, struct t_SW_Triangle *, struct t_SW_Gradient *);//setup_function2[4:depth test on]
//-- C_006B77F0.cpp --
//-- clip_vertex_function --
extern void C_006B7B15(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Data *);//clip_vertex_function[0:depth test on]
extern void C_006B7BF3(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Data *);//clip_vertex_function[5:depth test off]
extern void C_006B7C8A(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Data *);//clip_vertex_function[2:depth test on]
extern void C_006B7D9A(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Data *);//clip_vertex_function[7:depth test off]
extern void C_006B7E84(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Data *);//clip_vertex_function[:depth test on]
extern void C_006B7F88(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Data *);//clip_vertex_function[:depth test off]
extern void C_006B8066(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Data *);//clip_vertex_function[4:depth test on][SWRENDERFLAG_16]
extern void C_006B81A7(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Data *);//clip_vertex_function[9:depth test off][SWRENDERFLAG_16]
extern void C_006B82C2(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Data *);//clip_vertex_function[:depth test on][SWRENDERFLAG_15]
extern void C_006B8404(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Data *);//clip_vertex_function[:depth test off][SWRENDERFLAG_15]
extern void C_006B8520(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Data *);//clip_vertex_function[1/3:depth test on]
extern void C_006B8624(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Data *);//clip_vertex_function[6/8:depth test off]
//-- vertex_conversion_function --
extern void C_006B87C9(struct t_SW_Vertex *, struct t_SW_Data *);//vertex_conversion_function[0/2:depth test on]
extern void C_006B8821(struct t_SW_Vertex *, struct t_SW_Data *);//vertex_conversion_function[5/7:depth test off]
extern void C_006B8867(struct t_SW_Vertex *, struct t_SW_Data *);//vertex_conversion_function[4:depth test on]
extern void C_006B88E3(struct t_SW_Vertex *, struct t_SW_Data *);//vertex_conversion_function[9:depth test off]
extern void C_006B894D(struct t_SW_Vertex *, struct t_SW_Data *);//vertex_conversion_function[1/3:depth test on]
extern void C_006B89F0(struct t_SW_Vertex *, struct t_SW_Data *);//vertex_conversion_function[6/8:depth test off]
//-- C_006B9200.cpp --
//-- draw_function --
/*006B9200*/extern void Dummy_Draw(struct t_SW_2DTriangle *);//<empty>
extern void C_006B9205(struct t_SW_2DTriangle *);//NON_TEXTURED:depth test off D_00917B08[5/7]
extern void C_006B929B(struct t_SW_2DTriangle *);//NON_TEXTURED:depth test on D_00917B08[0/2]
extern void C_006B9377(struct t_SW_2DTriangle *);//NON_TEXTURED:depth test on D_00917B30[0/2] D_00917B58[2]
extern void C_006B946F(struct t_SW_2DTriangle *);//NON_TEXTURED:depth test on D_00917B80[0/2]
extern void C_006B9571(struct t_SW_2DTriangle *);//NON_TEXTURED:depth test on D_00917B08[3]
extern void C_006B96F8(struct t_SW_2DTriangle *);//NON_TEXTURED:depth test on D_00917B08[1]
extern void C_006B992E(struct t_SW_2DTriangle *);//NON_TEXTURED:depth test on D_00917B30[1] D_00917B58[1]
extern void C_006B9B76(struct t_SW_2DTriangle *);//NON_TEXTURED:depth test on D_00917B80[1]
extern void C_006B9DC8(struct t_SW_2DTriangle *);//TEXTURED:depth test off/color_key on/palette on D_00917A68[4] __00917A88[4]
extern void C_006B9F4B(struct t_SW_2DTriangle *);//TEXTURED:depth test on/color_key on/palette on D_00917A68[0] __00917A88[0]
extern void C_006BA114(struct t_SW_2DTriangle *);//TEXTURED:depth test on/color_key off/palette on D_00917A68[1]
extern void C_006BA2D8(struct t_SW_2DTriangle *);//TEXTURED:depth test off/color_key off/palette on D_00917A68[5] __00917A88[5]
extern void C_006BA452(struct t_SW_2DTriangle *);//TEXTURED:depth test on/color_key off/palette on __00917A88[1]
extern void C_006BA60A(struct t_SW_2DTriangle *);//TEXTURED:depth test on/color_key on/palette on D_00917AE8[0]
extern void C_006BA7EF(struct t_SW_2DTriangle *);//TEXTURED:depth test on/color_key off/palette on D_00917AE8[1]
extern void C_006BA9CF(struct t_SW_2DTriangle *);//TEXTURED:depth test on/color_key on/palette off D_00917A68[2]
extern void C_006BAB93(struct t_SW_2DTriangle *);//TEXTURED:depth test on/color_key off/palette off D_00917A68[3]
extern void C_006BAD4E(struct t_SW_2DTriangle *);//TEXTURED:depth test on/color_key on/palette on D_00917AA8[0]
extern void C_006BAF29(struct t_SW_2DTriangle *);//TEXTURED:depth test on/color_key off/palette on D_00917AA8[1]
extern void C_006BB0FF(struct t_SW_2DTriangle *);//TEXTURED:depth test on/color_key on/palette off D_00917AA8[2]
extern void C_006BB2D7(struct t_SW_2DTriangle *);//TEXTURED:depth test on/color_key off/palette off D_00917AA8[3]
extern void C_006BB4A6(struct t_SW_2DTriangle *);//TEXTURED:depth test on/color_key on/palette off D_00917AE8[2]
extern void C_006BB688(struct t_SW_2DTriangle *);//TEXTURED:depth test on/color_key off/palette off D_00917AE8[3]
extern void C_006BB861(struct t_SW_2DTriangle *);//NON_TEXTURED:depth test on D_00917B58[0]
extern void C_006BB9F1(struct t_SW_2DTriangle *);//TEXTURED:depth test on/color_key on/palette off D_00917AC8[2]
////////////////////////////////////////
//-------------------------
//-- initialize_function --
//-------------------------
void (*D_009179F0[10])(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Triangle *) = {
	//-- depth test on --
	C_006AD6D6,C_006AE041,C_006AD930,C_006AE041,C_006ADB92,
	//-- depth test off --
	C_006AD6B4,C_006ADEC4,C_006AD86F,C_006ADEC4,C_006ADA71
};
//--------------------
//-- setup_function --
//--------------------
int (*D_00917A18[10])(struct t_SW_2DTriangle *, struct t_SW_Triangle *, struct t_SW_Gradient *) = {
	//-- depth test on --
	C_006AE8D6,C_006AEADC,C_006AE8D6,C_006AEADC,C_006AED9A,
	//-- depth test off --
	C_006AE226,C_006AE3F0,C_006AE226,C_006AE3F0,C_006AE690
};
//---------------------
//-- setup_function2 --
//---------------------
void (*D_00917A40[10])(int, struct t_SW_2DTriangle *, struct t_SW_Triangle *, struct t_SW_Gradient *) = {
	//-- depth test on --
	C_006AE9F0,C_006AEC50,C_006AE9F0,C_006AEC50,C_006AEEF0,
	//-- depth test off --
	C_006AE322,C_006AE546,C_006AE322,C_006AE546,C_006AE7C8
};
//-------------------
//-- draw_function --
//-------------------
//-- textured --
//blend mode 4
void (*D_00917A68[8])(struct t_SW_2DTriangle *) = {
	//-- depth test on --
	//-- palette on --
	C_006B9F4B,C_006BA114,
	//-- palette off --
	C_006BA9CF,C_006BAB93,
	//-- depth test off --
	//-- palette on --
	C_006B9DC8,C_006BA2D8,
	//-- palette off --
	Dummy_Draw,Dummy_Draw
};
//<unused>
void (*__00917A88[8])(struct t_SW_2DTriangle *) = {
	//-- depth test on --
	//-- palette on --
	C_006B9F4B,C_006BA452,
	//-- palette off --
	Dummy_Draw,Dummy_Draw,
	//-- depth test off --
	//-- palette on --
	C_006B9DC8,C_006BA2D8,
	//-- palette off --
	Dummy_Draw,Dummy_Draw
};
//blend mode 0
void (*D_00917AA8[8])(struct t_SW_2DTriangle *) = {
	//-- depth test on --
	//-- palette on --
	C_006BAD4E,C_006BAF29,
	//-- palette off --
	C_006BB0FF,C_006BB2D7,
	//-- depth test off --
	//-- palette on --
	Dummy_Draw,Dummy_Draw,
	//-- palette off --
	Dummy_Draw,Dummy_Draw
};
//blend mode 0[SWRENDERFLAG_20]
void  (*D_00917AC8[8])(struct t_SW_2DTriangle *) = {
	//-- depth test on --
	//-- palette on --
	Dummy_Draw,Dummy_Draw,
	//-- palette off --
	C_006BB9F1,Dummy_Draw,
	//-- depth test off --
	//-- palette on --
	Dummy_Draw,Dummy_Draw,
	//-- palette off --
	Dummy_Draw,Dummy_Draw
};
//blend mode 1,2,3
void (*D_00917AE8[8])(struct t_SW_2DTriangle *) = {
	//-- depth test on --
	//-- palette on --
	C_006BA60A,C_006BA7EF,
	//-- palette off --
	C_006BB4A6,C_006BB688,
	//-- depth test off --
	//-- palette on --
	Dummy_Draw,Dummy_Draw,
	//-- palette off --
	Dummy_Draw,Dummy_Draw
};
//-- non textured --
//blend mode 4
void (*D_00917B08[10])(struct t_SW_2DTriangle *) = {
	//-- depth test on --
	C_006B929B,C_006B96F8,C_006B929B,C_006B9571,Dummy_Draw,
	//-- depth test off --
	C_006B9205,Dummy_Draw,C_006B9205,Dummy_Draw,Dummy_Draw
};
//blend mode 0
void  (*D_00917B30[10])(struct t_SW_2DTriangle *) = {
	//-- depth test on --
	C_006B9377,C_006B992E,C_006B9377,Dummy_Draw,Dummy_Draw,
	//-- depth test off --
	Dummy_Draw,Dummy_Draw,Dummy_Draw,Dummy_Draw,Dummy_Draw
};
//blend mode 0[SWRENDERFLAG_14]
void (*D_00917B58[10])(struct t_SW_2DTriangle *) = {
	//-- depth test on --
	C_006BB861,C_006B992E,C_006B9377,Dummy_Draw,Dummy_Draw,
	//-- depth test off --
	Dummy_Draw,Dummy_Draw,Dummy_Draw,Dummy_Draw,Dummy_Draw
};
//blend mode 1,2,3
void  (*D_00917B80[10])(struct t_SW_2DTriangle *) = {
	//-- depth test on --
	C_006B946F,C_006B9B76,C_006B946F,Dummy_Draw,Dummy_Draw,
	//-- depth test off --
	Dummy_Draw,Dummy_Draw,Dummy_Draw,Dummy_Draw,Dummy_Draw
};
//----------------------------------------
//-- visible_vertex_conversion_function --
//----------------------------------------
void (*D_00917BA8[])(struct t_SW_Vertex *, struct t_SW_Data *) = {
	//-- depth test on --
	C_006AC62F,C_006AC7A1,C_006AC62F,C_006AC7A1,C_006AC6B2,
	//-- depth test off --
	C_006AC675,C_006AC804,C_006AC675,C_006AC804,C_006AC704
};
//--------------------------------
//-- vertex_conversion_function --
//--------------------------------
void (*D_00917BD0[])(struct t_SW_Vertex *, struct t_SW_Data *) = {
	//-- depth test on --
	C_006B87C9,C_006B894D,C_006B87C9,C_006B894D,C_006B8867,
	//-- depth test off --
	C_006B8821,C_006B89F0,C_006B8821,C_006B89F0,C_006B88E3
};
//--------------------------
//-- clip_vertex_function --
//--------------------------
void (*D_00917BF8[])(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Data *) = {
	//-- depth test on --
	C_006B7B15,C_006B8520,C_006B7C8A,C_006B8520,C_006B8066,
	//-- depth test off --
	C_006B7BF3,C_006B8624,C_006B7D9A,C_006B8624,C_006B81A7
};
////////////////////////////////////////
//set state[sw]?
void C_006AB1D0(unsigned dwSWRenderFlags/*bp08*/, struct t_dx_rendi_e4 *bp0c, struct t_SW_TriangleTypeData *bp10) {
	struct {
		struct tTextureObj *bp_0c;
		int dwRenderType;//bp_08
		int dwDepthTestIndex;//bp_04
	}lolo;

	lolo.bp_0c = bp0c->f_28;
	if(lolo.bp_0c) {
		//-- has textureSet --
		bp10->type = 4;
		if(bp0c->f_00[G_DRV_STATE_0F]) {
			//depthtest on
			lolo.dwDepthTestIndex = 0;
			lolo.dwRenderType = 0;
			if(dwSWRenderFlags & SWRENDERFLAG_15)
				bp10->clip_vertex_function = C_006B82C2;
			else if(dwSWRenderFlags & SWRENDERFLAG_16)
				bp10->clip_vertex_function = C_006B8066;
			else
				bp10->clip_vertex_function = C_006B7E84;
		} else {
			//depthtest off
			lolo.dwDepthTestIndex = 5;
			lolo.dwRenderType = 4;
			if(dwSWRenderFlags & SWRENDERFLAG_15)
				bp10->clip_vertex_function = C_006B8404;
			else if(dwSWRenderFlags & SWRENDERFLAG_16)
				bp10->clip_vertex_function = C_006B81A7;
			else
				bp10->clip_vertex_function = C_006B7F88;
		}
		//-- --
		if(bp0c->f_00[G_DRV_STATE_08]) {
			bp10->color_key = 1;
		} else {
			bp10->color_key = 0;
			lolo.dwRenderType ++;
		}
		//-- --
		if(lolo.bp_0c->f_80->dwUsePalette) {
			bp10->palette = 1;
		} else {
			bp10->palette = 0;
			lolo.dwRenderType += 2;
		}
		//-- --
		bp10->initialize_function = D_009179F0[bp10->type + lolo.dwDepthTestIndex];
		bp10->setup_function = D_00917A18[bp10->type + lolo.dwDepthTestIndex];
		bp10->setup_function_2 = D_00917A40[bp10->type + lolo.dwDepthTestIndex];
		switch(bp0c->dwBlendMode) {
			case BLEND_MODE_0:
				if(dwSWRenderFlags & SWRENDERFLAG_20)
					bp10->draw_function = D_00917AC8[lolo.dwRenderType];
				else
					bp10->draw_function = D_00917AA8[lolo.dwRenderType];
			break;
			case BLEND_MODE_1: bp10->draw_function = D_00917AE8[lolo.dwRenderType]; break;
			case BLEND_MODE_2: bp10->draw_function = D_00917AE8[lolo.dwRenderType]; break;
			case BLEND_MODE_3: bp10->draw_function = D_00917AE8[lolo.dwRenderType]; break;
			case BLEND_MODE_4: bp10->draw_function = D_00917A68[lolo.dwRenderType]; break;
		}//end switch
	} else {
		//-- no textureSet --
		bp10->type = bp0c->dwGouraud;
		if(bp0c->dwGouraud == 1) {
			if(dwSWRenderFlags & SWRENDERFLAG_00)
				bp10->type = 2;
			if(dwSWRenderFlags & SWRENDERFLAG_01)
				bp10->type = 3;
		}
		//-- depthtest
		if(bp0c->f_00[G_DRV_STATE_0F])
			lolo.dwDepthTestIndex = 0;
		else
			lolo.dwDepthTestIndex = 5;
		//--
		lolo.dwRenderType = bp10->type;
		bp10->initialize_function = D_009179F0[bp10->type + lolo.dwDepthTestIndex];
		bp10->setup_function = D_00917A18[bp10->type + lolo.dwDepthTestIndex];
		bp10->setup_function_2 = D_00917A40[bp10->type + lolo.dwDepthTestIndex];
		switch(bp0c->dwBlendMode) {
			case BLEND_MODE_0:
				if(dwSWRenderFlags & SWRENDERFLAG_14) {
					bp10->draw_function = D_00917B58[lolo.dwRenderType + lolo.dwDepthTestIndex];
					if(bp10->type == 0)
						bp10->initialize_function = C_006AD795;
				} else {
					bp10->draw_function = D_00917B30[lolo.dwRenderType + lolo.dwDepthTestIndex];
				}
			break;
			case BLEND_MODE_1: bp10->draw_function = D_00917B80[lolo.dwRenderType + lolo.dwDepthTestIndex]; break;
			case BLEND_MODE_2: bp10->draw_function = D_00917B80[lolo.dwRenderType + lolo.dwDepthTestIndex]; break;
			case BLEND_MODE_3: bp10->draw_function = D_00917B80[lolo.dwRenderType + lolo.dwDepthTestIndex]; break;
			case BLEND_MODE_4: bp10->draw_function = D_00917B08[lolo.dwRenderType + lolo.dwDepthTestIndex]; break;
		}//end switch
		bp10->clip_vertex_function = D_00917BF8[bp10->type + lolo.dwDepthTestIndex];
	}
	//-- --
	bp10->visible_vertex_conversion_function = D_00917BA8[bp10->type + lolo.dwDepthTestIndex];
	bp10->vertex_conversion_function = D_00917BD0[bp10->type + lolo.dwDepthTestIndex];
}

//(callback)draw_triangle_function[default]
void C_006AB584(struct t_SW_Vertex *pVert_0/*bp08*/, struct t_SW_Vertex *pVert_1/*bp0c*/, struct t_SW_Vertex *pVert_2/*bp10*/, struct t_SW_TriangleTypeData *bp14, struct t_SW_Data *bp18) {
	struct {
		//
		struct t_SW_2DTriangle *local_12;
		int top_index;//local_11
		struct t_SW_Triangle *local_10;
		int y_bottom;//local_9
		int x_right;//local_8
		//
		int local_7;
		//
		int delta_x;//local_6
		int y_top;//local_5
		int delta_y;//local_4
		int x_left;//local_3
		int bottom_index;//local_2
		struct t_SW_Gradient *local_1;
	}lolo;

	//-- --
	//
	//-- --
	lolo.local_1 = &(bp18->gradient);
	lolo.local_10 = &(bp18->sw_triangle);
	//
	//-- --
	lolo.local_12 = bp18->f_00188;
	lolo.local_10->screen_coordinates[0] = pVert_0;
	lolo.local_10->screen_coordinates[1] = pVert_1;
	lolo.local_10->screen_coordinates[2] = pVert_2;
	//-- --
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//-- sort vertex --
	lolo.x_left = pVert_0->pixel_x.integer;
	lolo.y_top = pVert_0->pixel_y.integer;
	lolo.x_right = pVert_0->pixel_x.integer;
	lolo.y_bottom = pVert_0->pixel_y.integer;
	lolo.top_index = 0;
	lolo.bottom_index = 0;
	if(pVert_1->pixel_x.integer < lolo.x_left)
		lolo.x_left = pVert_1->pixel_x.integer;
	if(pVert_1->pixel_x.integer > lolo.x_right)
		lolo.x_right = pVert_1->pixel_x.integer;
	if(pVert_2->pixel_x.integer < lolo.x_left)
		lolo.x_left = pVert_2->pixel_x.integer;
	if(pVert_2->pixel_x.integer > lolo.x_right)
		lolo.x_right = pVert_2->pixel_x.integer;
	if(pVert_1->pixel_y.integer < lolo.y_top) {
		lolo.y_top = pVert_1->pixel_y.integer;
		lolo.top_index = 1;
	}
	if(pVert_1->pixel_y.integer > lolo.y_bottom) {
		lolo.y_bottom = pVert_1->pixel_y.integer;
		lolo.bottom_index = 1;
	}
	if(pVert_2->pixel_y.integer < lolo.y_top) {
		lolo.y_top = pVert_2->pixel_y.integer;
		lolo.top_index = 2;
	}
	if(pVert_2->pixel_y.integer > lolo.y_bottom) {
		lolo.y_bottom = pVert_2->pixel_y.integer;
		lolo.bottom_index = 2;
	}
	//-- --
	if((lolo.delta_x = lolo.x_right - lolo.x_left) > 0 && (lolo.delta_y = lolo.y_bottom - lolo.y_top) > 0) {
		lolo.local_10->maximum_scan_width = lolo.delta_x;
		bp14->initialize_function(lolo.local_1, lolo.local_12, lolo.local_10);
		C_006AD110(lolo.top_index, lolo.bottom_index, lolo.local_10, bp18);//sw:construct triangle's edges?
		if(lolo.local_10->total_left_edges > 0) {
			lolo.local_7 = bp14->setup_function(lolo.local_12, lolo.local_10, lolo.local_1);
			bp14->draw_function(lolo.local_12);
			if(lolo.local_7) {
				bp14->setup_function_2(lolo.local_7, lolo.local_12, lolo.local_10, lolo.local_1);
				bp14->draw_function(lolo.local_12);
			}
		}
	}
}

//(callback)draw_triangle_function
void C_006AB76F(struct t_SW_Vertex *pVert_0/*bp08*/, struct t_SW_Vertex *pVert_1/*bp0c*/, struct t_SW_Vertex *pVert_2/*bp10*/, struct t_SW_TriangleTypeData *bp14, struct t_SW_Data *bp18) {
	struct {
		float fSomeZ;//local_15
		struct t_SW_2DTriangle *local_14;
		int top_index;//local_13
		struct t_SW_Triangle *local_12;
		int y_bottom;//local_11
		int x_right;//local_10
		struct t_SW_VertexRenderData *local_9;
		int local_8;
		struct t_ComplexBlendInfo *local_7;
		int delta_x;//local_6
		int y_top;//local_5
		int delta_y;//local_4
		int x_left;//local_3
		int bottom_index;//local_2
		struct t_SW_Gradient *local_1;
	}lolo;

	//-- --
	lolo.local_7 = bp14->dynamic_polygon_data;
	//-- --
	lolo.local_1 = &(bp18->gradient);
	lolo.local_12 = &(bp18->sw_triangle);
	lolo.local_9 = bp18->vertex_render_data;
	//-- --
	lolo.local_14 = bp18->f_00188;
	lolo.local_12->screen_coordinates[0] = pVert_0;
	lolo.local_12->screen_coordinates[1] = pVert_1;
	lolo.local_12->screen_coordinates[2] = pVert_2;
	//--  --
	switch(lolo.local_7->f_00[7]) {
		case 0: break;
		case 2:
			lolo.fSomeZ = lolo.local_7->f_20;
			lolo.fSomeZ *= lolo.local_9->z_resolution;
			pVert_0->z = lolo.fSomeZ;
			pVert_1->z = lolo.fSomeZ;
			pVert_2->z = lolo.fSomeZ;
		break;
	}//end switch
	//-- sort vertex --
	lolo.x_left = pVert_0->pixel_x.integer;
	lolo.y_top = pVert_0->pixel_y.integer;
	lolo.x_right = pVert_0->pixel_x.integer;
	lolo.y_bottom = pVert_0->pixel_y.integer;
	lolo.top_index = 0;
	lolo.bottom_index = 0;
	if(pVert_1->pixel_x.integer < lolo.x_left)
		lolo.x_left = pVert_1->pixel_x.integer;
	if(pVert_1->pixel_x.integer > lolo.x_right)
		lolo.x_right = pVert_1->pixel_x.integer;
	if(pVert_2->pixel_x.integer < lolo.x_left)
		lolo.x_left = pVert_2->pixel_x.integer;
	if(pVert_2->pixel_x.integer > lolo.x_right)
		lolo.x_right = pVert_2->pixel_x.integer;
	if(pVert_1->pixel_y.integer < lolo.y_top) {
		lolo.y_top = pVert_1->pixel_y.integer;
		lolo.top_index = 1;
	}
	if(pVert_1->pixel_y.integer > lolo.y_bottom) {
		lolo.y_bottom = pVert_1->pixel_y.integer;
		lolo.bottom_index = 1;
	}
	if(pVert_2->pixel_y.integer < lolo.y_top) {
		lolo.y_top = pVert_2->pixel_y.integer;
		lolo.top_index = 2;
	}
	if(pVert_2->pixel_y.integer > lolo.y_bottom) {
		lolo.y_bottom = pVert_2->pixel_y.integer;
		lolo.bottom_index = 2;
	}
	//-- --
	if((lolo.delta_x = lolo.x_right - lolo.x_left) > 0 && (lolo.delta_y = lolo.y_bottom - lolo.y_top) > 0) {
		lolo.local_12->maximum_scan_width = lolo.delta_x;
		bp14->initialize_function(lolo.local_1, lolo.local_14, lolo.local_12);
		C_006AD110(lolo.top_index, lolo.bottom_index, lolo.local_12, bp18);//sw:construct triangle's edges?
		if(lolo.local_12->total_left_edges > 0) {
			lolo.local_8 = bp14->setup_function(lolo.local_14, lolo.local_12, lolo.local_1);
			bp14->draw_function(lolo.local_14);
			if(lolo.local_8) {
				bp14->setup_function_2(lolo.local_8, lolo.local_14, lolo.local_12, lolo.local_1);
				bp14->draw_function(lolo.local_14);
			}
		}
	}
}
