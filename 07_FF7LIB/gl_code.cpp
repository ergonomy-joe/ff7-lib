/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\gl\\gl_code.cpp"

#include "../ff7.h"

#include <GL/gl.h>

#define USE_VERTEX_ARRAY 0
//TODO should include data from 0x00913318
////////////////////////////////////////
//==tBGRA?
//struct t_gl_Color {//size 4
//	struct {
//		unsigned char b,g,r,a;
//	}c;
//};

//==struct tVECTOR_F4?
//struct t_gl_Coord {//size 0x10
//	/*00*/float f_00;
//	/*0c*/float f_04;
//	/*08*/float f_08;
//	/*0c*/float f_0c;
//};

//struct tgl_TexCoord {//size 8
//	float u,v;
//};

//==D3DLVERTEX or D3DTLVERTEX?struct t_dx_rend_vertex_20?
struct t_gl_Vertex {//size 0x20
	/*00*/float f_00;//x
	/*04*/float f_04;//y
	/*08*/float f_08;//z
	/*0c*/float __0c;//rhw[unused]
	/*10*/tBGRA f_10;
	/*14*/unsigned __14;//specular[unused]
	/*18*/float u;
	/*1c*/float v;
};
////////////////////////////////////////
//NOTE not sure if this data is in this module.
//put it here anyway. Not sure of the type too but ... who cares?
//struct t_gl_Vertex __00913318[500] = {0.0f, 0.0f, 0.0f, 1.0f};
struct tVECTOR_F4 __00913318[1000] = {0.0f, 0.0f, 0.0f, 1.0f};
//-- internalformat --
GLint __00917198[15] = {
	GL_RGBA,
	GL_R3_G3_B2,
	GL_RGB4,
	GL_RGB5,
	GL_RGB8,
	GL_RGB10,
	GL_RGB12,
	GL_RGB16,
	GL_RGBA2,
	GL_RGBA4,
	GL_RGB5_A1,
	GL_RGBA8,
	GL_RGB10_A2,
	GL_RGB12,
	GL_RGBA16
};
//009171D4  00 00 00 00
//-- format --
GLenum __009171D8[8] = {
	GL_RGBA,
	GL_RED,
	GL_GREEN,
	GL_BLUE,
	GL_ALPHA,
	GL_RGB,
	GL_BGR_EXT,
	GL_BGRA_EXT
};
//-- type --
GLenum __009171F8[7] = {
	GL_UNSIGNED_BYTE,
	GL_BYTE,
	GL_UNSIGNED_SHORT,
	GL_SHORT,
	GL_UNSIGNED_INT,
	GL_INT,
	GL_FLOAT
};
////////////////////////////////////////
PFNGLCOLORTABLEEXTPROC D_00DB2D20;
PFNGLGETCOLORTABLEPARAMETERIVEXTPROC D_00DB2D24;

//OpenGL/check error[0]?
void C_006A68F0(const char *bp08) {
	char *local_2;//?
	int local_1;

	local_1 = GetLastError();
	if(local_1) {
		FormatMessage(
			FORMAT_MESSAGE_FROM_SYSTEM|FORMAT_MESSAGE_ALLOCATE_BUFFER,//dwFlags/0x1100
			0,//lpSource
			local_1,//dwMessageId
			LANG_USER_DEFAULT,//dwLanguageId/0x400
			(LPTSTR)&local_2,//lpBuffer
			0,//nSize
			0//Arguments
		);
		dx_dbg_puts("ERROR: "); dx_dbg_puts(bp08); dx_dbg_puts("\n  ");
		dx_dbg_puts(local_2);
		LocalFree(local_2);
		SetLastError(0);
	}
}

//OpenGL/check error[1]?
void C_006A696B(const char *bp08) {
#if 1
	struct {
		char local_51[200];
		GLenum local_1;
	}lolo;

	lolo.local_1 = glGetError();
	if(lolo.local_1 == GL_NO_ERROR) {
		;//
	} else {
		dx_dbg_puts(bp08); dx_dbg_puts("\n");
		sprintf(lolo.local_51, "GL ERROR: %d \n", lolo.local_1);
		dx_dbg_puts(lolo.local_51);
	}
#endif
}

//OpenGL/check error[2]?
void C_006A69C9(const char *bp08, int bp0c) {
#if 1
	struct {
		char local_51[200];
		GLenum local_1;
	}lolo;

	lolo.local_1 = glGetError();
	if(lolo.local_1 == GL_NO_ERROR) {
		;//
	} else {
		dx_dbg_puts(bp08); dx_dbg_puts("\n");
		sprintf(lolo.local_51, "GL ERROR: %d %d \n", lolo.local_1, bp0c);
		dx_dbg_puts(lolo.local_51);
	}
#endif
}

//calls "glGetString"
const char *C_006A6A2B(GLenum bp08) {
	return (const char *)glGetString(bp08);
}

//gl_code:display some GL strings?
void C_006A6A3A() {
	const char *local_1;

	local_1 = C_006A6A2B(GL_VENDOR);
	dx_dbg_puts(local_1); dx_dbg_puts("\n");
	local_1 = C_006A6A2B(GL_RENDERER);
	dx_dbg_puts(local_1); dx_dbg_puts("\n");
	local_1 = C_006A6A2B(GL_VERSION);
	dx_dbg_puts(local_1); dx_dbg_puts("\n");
	local_1 = C_006A6A2B(GL_EXTENSIONS);
	dx_dbg_puts(local_1); dx_dbg_puts("\n");
}

//gl_code:clean some struct(size 0xc)
void C_006A6AE6(struct t_gl_code_0c *bp08) {
	C_006600F2(sizeof(struct t_gl_code_0c), bp08);
	bp08->f_00 = 1;
	bp08->f_04 = 1;
}

void __006A6B0C(GLuint bp08) {
	GLsizei local_1;

	local_1 = 1;
	glDeleteLists(bp08, local_1);
}

GLuint __006A6B29() {
	GLsizei local_2;
	GLuint local_1;

	local_2 = 1;
	local_1 = glGenLists(local_2);
	glNewList(local_1, GL_COMPILE/*0x1300*/);

	return local_1;
}

void __006A6B59() {
	glEndList();
}

void __006A6B64(int bp08) {
	glCallList(bp08);
}

//gl_code:has double buffer?
int C_006A6B73() {
	GLboolean local_1;
	glGetBooleanv(GL_DOUBLEBUFFER, &local_1);

	return (int)local_1;
}

//gl_code:CULL FACE/BACK
void C_006A6B92() {
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
}

//gl_code:CULL FACE/FRONT
void C_006A6BAD() {
	glEnable(GL_CULL_FACE);
	glCullFace(GL_FRONT);
}

//gl_code:CULL FACE/OFF
void C_006A6BC8() {
	glDisable(GL_CULL_FACE);
}

//set texture env mode?
void C_006A6BD8(GLint bp08) {
	glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, bp08);
}

//gl_code:some 0x450 long array?
struct t_gl_code_450 *C_006A6BF1() {
	int local_2;
	struct t_gl_code_450 *local_1;

	local_1 = (struct t_gl_code_450 *)mem_calloc(1, sizeof(struct t_gl_code_450), __FF7FILE__, 0xf3);
	if(local_1) {
		for(local_2 = 0; local_2 < 0x100; local_2 ++)
			local_1->f_044[local_2] = local_2 / 255.0f;
	}

	return local_1;
}

//gl_code:clean?
void C_006A6C50(struct t_gl_code_450 *bp08) {
	if(bp08) {
		if(bp08->f_018) {
			wglMakeCurrent(0, 0);
			wglDeleteContext(bp08->f_018);
			bp08->f_018 = 0;
		}
		mem_free(bp08, __FF7FILE__, 0x10d);
	}
}

void C_006A71CA(void);//polygon mode: GL_FRONT_AND_BACK GL_FILL?

//gl_code:"GL INIT ..."
struct t_gl_code_450 *C_006A6C9B(struct t_gl_code_0c *bp08, struct t_aa0 *bp0c) {
	struct {
		int local_15;
		DWORD local_14;
		HDC hDC;//local_13
		PIXELFORMATDESCRIPTOR local_12;
		int local_2;
		struct t_gl_code_450 *local_1;
	} lolo;

	dx_dbg_puts("GL INIT: 10 \n");
	lolo.local_1 = C_006A6BF1();
	if(lolo.local_1) {
		lolo.local_2 = 1;
		dx_dbg_puts("GL INIT: 20 \n");
		lolo.local_2 = 0;
		if(0);
		lolo.hDC = GetDC(bp0c->hWnd);
		if(lolo.hDC) {//else 006A6EB1
			dx_dbg_puts("GL INIT: 30 \n");
			lolo.local_14 = PFD_SUPPORT_OPENGL | PFD_DRAW_TO_WINDOW;//0x24
			if(bp08->f_04)
				lolo.local_14 |= PFD_DOUBLEBUFFER;//1
			C_006600F2(sizeof(PIXELFORMATDESCRIPTOR), &lolo.local_12);
			lolo.local_12.nSize = sizeof(PIXELFORMATDESCRIPTOR);//0x28
			lolo.local_12.nVersion = 1;
			lolo.local_12.dwFlags = lolo.local_14;
			lolo.local_12.iPixelType = PFD_TYPE_RGBA;
			lolo.local_12.cColorBits = bp0c->dwDisplayBPP;
			lolo.local_12.cDepthBits = 16;
			lolo.local_12.iLayerType = 0;
			dx_dbg_puts("GL INIT: 35 \n");
			lolo.local_15 = ChoosePixelFormat(lolo.hDC, &lolo.local_12);
			if(lolo.local_15) {//else 006A6E84
				dx_dbg_puts("GL INIT: 40 \n");
				if(SetPixelFormat(lolo.hDC, lolo.local_15, &lolo.local_12)) {//else 006A6E75
					dx_dbg_puts("GL INIT: 50 \n");
					lolo.local_15 = GetPixelFormat(lolo.hDC);
					if(lolo.local_15) {//else 006A6E08
						dx_dbg_puts("GL INIT: 60 \n");
						if(DescribePixelFormat(lolo.hDC, lolo.local_15, sizeof(PIXELFORMATDESCRIPTOR)/*0x28*/, &lolo.local_1->f_01c)) {
							dx_dbg_puts("GL INIT: 70 \n");
						} else {
							C_006A68F0("DescribePixelFormat");
						}
					} else {
						C_006A68F0("GetPixelFormat");
					}
					lolo.local_1->f_018 = wglCreateContext(lolo.hDC);
					if(lolo.local_1->f_018) {//else 006A6E66
						dx_dbg_puts("GL INIT: 80 \n");
						if(wglMakeCurrent(lolo.hDC, lolo.local_1->f_018)) {
							dx_dbg_puts("GL INIT: 90 \n");
							lolo.local_2 = 1;
						}
					} else {
						C_006A68F0("wglCreateContext");
					}
				} else {
					C_006A68F0("SetPixelFormat");
				}
			} else {
				C_006A68F0("ChoosePixelFormat");
			}
			ReleaseDC(bp0c->hWnd, lolo.hDC);
			dx_dbg_puts("GL INIT: 100 \n");
		} else {
			C_006A68F0("GetDC");
		}
		if(lolo.local_2) {//else 006A6F21
			D_00DB2D20 = (PFNGLCOLORTABLEEXTPROC)wglGetProcAddress("glColorTableEXT");
			if(D_00DB2D20) {
				lolo.local_1->f_444 = 1;
			} else {
				C_006A68F0("wglGetProcAddress of glColorTableEXT");
			}
			D_00DB2D24 = (PFNGLGETCOLORTABLEPARAMETERIVEXTPROC)wglGetProcAddress("glGetColorTableParameterivEXT");
			if(D_00DB2D24) {
			} else {
				C_006A68F0("wglGetProcAddress of glGetColorTableParameterivEXT");
			}
		}
		dx_dbg_puts("GL INIT: 105 \n");
		if(lolo.local_2) {//else 006A713D
			dx_dbg_puts("GL INIT: 110 \n");
			C_006A6A3A();//gl_code:display some GL strings?
			dx_dbg_puts("GL INIT: 120 \n");
			glRenderMode(GL_RENDER);
			if(bp08->f_00)
				glFrontFace(GL_CW);
			else
				glFrontFace(GL_CCW);
			glDisable(GL_LIGHTING);
			glDisable(GL_FOG);
			glPointSize(1.0f);
			glDisable(GL_POINT_SMOOTH);
			glLineWidth(1.0f);
			glDisable(GL_LINE_SMOOTH);
			glDisable(GL_LINE_STIPPLE);
			glDisable(GL_POLYGON_STIPPLE);
			glDepthFunc(GL_LEQUAL);
			glDepthRange(0.0, 1.0);
			glDepthMask(1);
			glEnable(GL_DEPTH_TEST);
			glDisable(GL_ALPHA_TEST);
			glDisable(GL_STENCIL_TEST);
			glDisable(GL_INDEX_LOGIC_OP);
			glColorMask(1, 1, 1, 1);
			glIndexMask(~0);
			if(C_006A6B73()) {//gl_code:has double buffer?
				if(bp08->f_04) {
					dx_dbg_puts("GL DOUBLE BUFFER \n");
					lolo.local_1->f_000 = 1;
				}
			} else {
				dx_dbg_puts("GL NO DOUBLE BUFFER \n");
			}
			if(lolo.local_1->f_000) {
				glDrawBuffer(GL_BACK);
			} else {
				glDrawBuffer(GL_FRONT);
			}
			C_006A6B92();//gl_code:CULL FACE/BACK
			C_006A71CA();//polygon mode: GL_FRONT_AND_BACK GL_FILL?
			glGetIntegerv(GL_MAX_PIXEL_MAP_TABLE, &lolo.local_1->f_004);
			C_006A73D3(0);//gl_code:setTextureEnabled
			C_006A6BD8(GL_MODULATE);//set texture env mode?
			glDisableClientState(GL_VERTEX_ARRAY);
			glDisableClientState(GL_COLOR_ARRAY);
			glDisableClientState(GL_TEXTURE_COORD_ARRAY);
			glDisableClientState(GL_NORMAL_ARRAY);
			glDisableClientState(GL_INDEX_ARRAY);
			glDisableClientState(GL_EDGE_FLAG_ARRAY);
			glMatrixMode(GL_PROJECTION);
			glLoadIdentity();
			glMatrixMode(GL_MODELVIEW);
			glLoadIdentity();
			dx_dbg_puts("GL INIT: 130 \n");
		} else {
			C_006A6C50(lolo.local_1);
			lolo.local_1 = 0;
		}
	}

	return lolo.local_1;
}

//gl_code:flush & swap buffers?
void C_006A7157(struct t_gl_code_450 *bp08) {
	HDC hDC;

	glFlush();
	if(bp08->f_000) {
		hDC = GetDC(C_00676578()->hWnd);
		if(hDC) {
			if(SwapBuffers(hDC)) {
				;
			} else {
				C_006A68F0("SwapBuffers");
			}
			ReleaseDC(C_00676578()->hWnd, hDC);
		}
	}
}

//polygon mode: GL_FRONT_AND_BACK GL_LINE?
void __006A71B5() {
	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
}

//polygon mode: GL_FRONT_AND_BACK GL_FILL?
void C_006A71CA() {
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

//gl_code:shade model:GL_FLAT
void C_006A71DF() {
	glShadeModel(GL_FLAT);
}

//gl_code:shade model:GL_SMOOTH
void C_006A71EF() {
	glShadeModel(GL_SMOOTH);
}

//gl_code: clear?
void C_006A71FF(float red, float green, float blue, float alpha, int bp18, int bp1c) {
	int dwMask;
	
	dwMask = 0;
	if(bp1c) {
		glDepthMask(1);
		glClearDepth(1.0);
		dwMask |= GL_DEPTH_BUFFER_BIT;//0x0100
	}
	if(bp18) {
		glClearColor(red, green, blue, alpha);
		dwMask |= GL_COLOR_BUFFER_BIT;//0x4000
	}
	if(dwMask)
		glClear(dwMask);
}

//gl_code:set dither on off
void C_006A7267(int bp08) {
	if(bp08)
		glEnable(GL_DITHER);
	else
		glDisable(GL_DITHER);
}

//gl_code:set depth test on/off
void C_006A728A(int bp08) {
	if(bp08)
		glEnable(GL_DEPTH_TEST);
	else
		glDisable(GL_DEPTH_TEST);
}

//gl_code:set depth mask
void C_006A72AD(int bp08) {
	glDepthMask(bp08);
}

//[local]:<empty>
void C_006A72BC(int _p08) {
}

//gl_code:blend mode 0
void C_006A72C1() {
	glEnable(GL_BLEND);
	C_006A72BC(1);//[local]:<empty>
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDisable(GL_ALPHA_TEST);
}

//gl_code:blend mode 1
void C_006A72F6() {
	glEnable(GL_BLEND);
	C_006A72BC(1);//[local]:<empty>
	glBlendFunc(1, 1);
	glDisable(GL_ALPHA_TEST);
}

//gl_code:blend mode 2
void C_006A7325(struct t_gl_code_450 *bp08) {
	glEnable(GL_BLEND);
	if(bp08->f_448) {
		C_006A72BC(0);//[local]:<empty>
	} else {
		C_006A72BC(1);//[local]:<empty>
		glBlendFunc(1, 1);
	}
	glDisable(GL_ALPHA_TEST);
}

//gl_code:blend mode 3
void C_006A736C() {
	glEnable(GL_BLEND);
	C_006A72BC(1);//[local]:<empty>
	glBlendFunc(1, 1);
	glDisable(GL_ALPHA_TEST);
}

//gl_code:blend mode 4
void C_006A739B() {
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_ALPHA_TEST);
	glAlphaFunc(GL_GREATER, 0.0f);
}

//gl_code:setTextureEnabled
void C_006A73D3(int bp08) {
	if(bp08)
		glEnable(GL_TEXTURE_2D);
	else
		glDisable(GL_TEXTURE_2D);
}

//gl_code:choose texture filter (linear/nearest)
void C_006A73F6(int bp08) {
	if(bp08) {
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	} else {
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	}
}

//gl_code:GL_PERSPECTIVE_CORRECTION_HINT GL_NICEST/GL_FASTEST
void C_006A7457(int bp08) {
	if(bp08)
		glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
	else
		glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_FASTEST);
}

//gl_code: texture wrap s
void C_006A7484(int bp08) {
	GLint local_1;

	if(bp08)
		local_1 = GL_REPEAT;
	else
		local_1 = GL_CLAMP;
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, local_1);
}

//gl_code: texture wrap t
void C_006A74B6(int bp08) {
	GLint local_1;

	if(bp08)
		local_1 = GL_REPEAT;
	else
		local_1 = GL_CLAMP;
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, local_1);
}

//gl_code:deleteTexture
void C_006A74E8(unsigned dwTextureHandle/*bp08*/) {
	glDeleteTextures(1, &dwTextureHandle);
}

//gl_code:bindTexture
void C_006A74F9(int dwTextureHandle/*bp08*/) {
	C_006A73D3(1);//gl_code:setTextureEnabled
	glBindTexture(GL_TEXTURE_2D, dwTextureHandle);
	C_006A69C9("glBindTexture", dwTextureHandle);
}

//gl_code:unbindTexture
void __006A7528() {
	glBindTexture(GL_TEXTURE_2D, 0);
}

//gl_code:createTexture
unsigned C_006A753A(int bp08, int bp0c, int dwWidth/*bp10*/, int dwHeight/*bp14*/, void *pPixels/*bp18*/) {
	struct {
		GLint dwInternalFormat;//local_5
		GLint dwBorder;//local_4
		GLenum dwFormat;//local_3
		GLenum dwType;//local_2
		GLuint dwTextureHandle;//local_1
	} lolo;

	lolo.dwBorder = 0;
	if(bp08) {
		lolo.dwFormat = GL_COLOR_INDEX;
		lolo.dwType = GL_UNSIGNED_BYTE;
		if(D_00DB2D20)
			lolo.dwInternalFormat = GL_COLOR_INDEX8_EXT;
		else
			lolo.dwInternalFormat = 1;
	} else {
		switch(bp0c) {
			case 2:
				lolo.dwFormat = GL_RGBA;
				lolo.dwType = GL_UNSIGNED_SHORT;
				lolo.dwInternalFormat = GL_RGB5_A1;
			break;
			case 3:
				lolo.dwFormat = GL_RGBA;
				lolo.dwType = GL_UNSIGNED_BYTE;
				lolo.dwInternalFormat = 3;
			break;
			case 4:
				lolo.dwFormat = GL_RGBA;
				lolo.dwType = GL_UNSIGNED_BYTE;
				lolo.dwInternalFormat = 4;
			break;
		}//end switch
	}
	glGenTextures(1, &lolo.dwTextureHandle);
	C_006A74F9(lolo.dwTextureHandle);//gl_code:bindTexture
	if(lolo.dwTextureHandle) {
		C_006A7484(1);//gl_code: texture wrap s
		C_006A696B("gl_wrap_or_clamp_u");
		C_006A74B6(1);//gl_code: texture wrap t
		C_006A696B("gl_wrap_or_clamp_v");
		C_006A7457(1);//gl_code:GL_PERSPECTIVE_CORRECTION_HINT GL_NICEST/GL_FASTEST
		C_006A696B("gl_perspective_correction");
		C_006A73F6(0);//gl_code:choose texture filter (linear/nearest)
		C_006A696B("gl_bilinear_filter");
		glTexImage2D(GL_TEXTURE_2D, 0, lolo.dwInternalFormat, dwWidth, dwHeight, lolo.dwBorder, lolo.dwFormat, lolo.dwType, pPixels);
		C_006A696B("glTexImage2D");
	}

	return lolo.dwTextureHandle;
}

//gl_code:free something?
void C_006A768E(struct t_gl_code_14 *bp08) {
	if(bp08) {
		mem_free(bp08->f_10, __FF7FILE__, 0x3e8);
		mem_free(bp08->f_00, __FF7FILE__, 0x3ea);
		mem_free(bp08->f_04, __FF7FILE__, 0x3eb);
		mem_free(bp08->f_08, __FF7FILE__, 0x3ec);
		mem_free(bp08->f_0c, __FF7FILE__, 0x3ed);
		mem_free(bp08, __FF7FILE__, 0x3ef);
	}
}

//gl_code:alloc something?
struct t_gl_code_14 *C_006A772F(int bp08) {
	struct t_gl_code_14 *local_1;

	local_1 = (struct t_gl_code_14 *)mem_calloc(1, sizeof(struct t_gl_code_14), __FF7FILE__, 0x3f7);
	if(local_1) {
		local_1->f_00 = (float *)mem_malloc(bp08 * sizeof(float), __FF7FILE__, 0x3fa);
		local_1->f_04 = (float *)mem_malloc(bp08 * sizeof(float), __FF7FILE__, 0x3fb);
		local_1->f_08 = (float *)mem_malloc(bp08 * sizeof(float), __FF7FILE__, 0x3fc);
		local_1->f_0c = (float *)mem_malloc(bp08 * sizeof(float), __FF7FILE__, 0x3fd);
		local_1->f_10 = (struct t_gl_code_10 *)mem_malloc(bp08 * sizeof(struct t_gl_code_10), __FF7FILE__, 0x3ff);
	}

	return local_1;
}

//gl_code:write palette?
void C_006A77F7(int num/*bp08*/, int src_start/*bp0c*/, tBGRA *pSrc/*bp10*/, struct t_gl_code_14 *bp14, struct t_gl_code_450 *bp18) {
	struct {
		int local_3;
		int i;//local_2
		tBGRA *local_1;
	} lolo;

	lolo.local_1 = pSrc;
	lolo.local_3 = src_start;
	for(lolo.i = 0; lolo.i < num; lolo.i ++) {
		bp14->f_00[lolo.local_3] = bp18->f_044[lolo.local_1->c.r];
		bp14->f_04[lolo.local_3] = bp18->f_044[lolo.local_1->c.g];
		bp14->f_08[lolo.local_3] = bp18->f_044[lolo.local_1->c.b];
		bp14->f_0c[lolo.local_3] = bp18->f_044[lolo.local_1->c.a];

		bp14->f_10[lolo.local_3].f_08 = bp18->f_044[lolo.local_1->c.r];
		bp14->f_10[lolo.local_3].f_04 = bp18->f_044[lolo.local_1->c.g];
		bp14->f_10[lolo.local_3].f_00 = bp18->f_044[lolo.local_1->c.b];
		bp14->f_10[lolo.local_3].f_0c = bp18->f_044[lolo.local_1->c.a];

		lolo.local_3 ++;
		lolo.local_1 ++;
	}
}

//gl_code:changeTexturePalette
void C_006A7928(int bp08, int bp0c, int bp10, int bp14, tBGRA *bp18, void *bp1c, struct tTextureObj *dummy) {
	struct {
		int local_64;
		int local_63;
		int local_62;
		int local_61;
		int local_60;
		char local_59[200];
		int local_9;
		int local_8;
		int local_7;
		int local_6;
		int local_5;
		int local_4;
		unsigned char local_3;
		int local_2;
		int local_1;
	} lolo;

	if(bp1c) {
		lolo.local_1 = bp10;
		lolo.local_2 = bp14 * bp10;
		if(D_00DB2D20) {
			lolo.local_6 = 1;
			if(bp08) {
				lolo.local_3 = bp18[lolo.local_2 + bp0c].c.a;
				bp18[lolo.local_2 + bp0c].c.a = 0;
			}
			D_00DB2D20(GL_TEXTURE_2D, GL_RGBA, bp10, GL_BGRA_EXT, GL_UNSIGNED_BYTE, &(bp18[lolo.local_2]));
			if(bp08) {
				bp18[lolo.local_2 + bp0c].c.a = lolo.local_3;
			}
			if(D_00DB2D24) {
				(*D_00DB2D24)(GL_TEXTURE_2D, GL_COLOR_TABLE_FORMAT_EXT, &lolo.local_63);
				(*D_00DB2D24)(GL_TEXTURE_2D, GL_COLOR_TABLE_WIDTH_EXT, &lolo.local_61);
				(*D_00DB2D24)(GL_TEXTURE_2D, GL_COLOR_TABLE_RED_SIZE_EXT, &lolo.local_64);
				(*D_00DB2D24)(GL_TEXTURE_2D, GL_COLOR_TABLE_GREEN_SIZE_EXT, &lolo.local_9);
				(*D_00DB2D24)(GL_TEXTURE_2D, GL_COLOR_TABLE_BLUE_SIZE_EXT, &lolo.local_62);
				(*D_00DB2D24)(GL_TEXTURE_2D, GL_COLOR_TABLE_LUMINANCE_SIZE_EXT, &lolo.local_8);
				(*D_00DB2D24)(GL_TEXTURE_2D, GL_COLOR_TABLE_INTENSITY_SIZE_EXT, &lolo.local_60);
				if(0) {
					sprintf(lolo.local_59, "GL PALETTE: 0x%X W%d %d %d %d %d %d | %d %d \n", lolo.local_63, lolo.local_61, lolo.local_64, lolo.local_9, lolo.local_62, lolo.local_8, lolo.local_60, bp14, bp10);
					dx_dbg_puts(lolo.local_59);
				}
			}
		}
	}
}

//gl_code:free texture group?
void C_006A7AC9(struct t_gl_code_08 *bp08) {
	struct {
		int i;//local_2
		int local_1;
	} lolo;

	if(bp08) {
		for(lolo.i = 0; lolo.i < bp08->f_00; lolo.i ++) {
			lolo.local_1 = bp08->f_04[lolo.i];
			if(lolo.local_1)
				C_006A74E8(lolo.local_1);//gl_code:deleteTexture
		}
		mem_free(bp08->f_04, __FF7FILE__, 0x4dc);
		mem_free(bp08, __FF7FILE__, 0x4dd);
	}
}

//gl_code:alloc texture group?
struct t_gl_code_08 *C_006A7B47(int dwCount/*bp08*/) {
	struct t_gl_code_08 *local_1;

	local_1 = (struct t_gl_code_08 *)mem_calloc(1, sizeof(struct t_gl_code_08), __FF7FILE__, 0x4e5);
	if(local_1) {
		local_1->f_00 = dwCount;
		local_1->f_04 = (GLint *)mem_calloc(dwCount, sizeof(GLint), __FF7FILE__, 0x4e9);
	}

	return local_1;
}

//gl_code:get texture name?
int C_006A7B97(int dwIndex/*bp08*/, struct t_gl_code_08 *bp0c) {
	GLint dwTextureHandle;

	dwTextureHandle = 0;
	if(bp0c) {
		if(dwIndex < 0)
			dwIndex = 0;
		dwTextureHandle = bp0c->f_04[dwIndex];
	}

	return dwTextureHandle;
}

//gl_code:set texture name?
void C_006A7BCB(int dwTextureHandle/*bp08*/, int dwIndex/*bp0c*/, struct t_gl_code_08 *bp10) {
	if(bp10) {
		if(dwIndex < 0)
			dwIndex = 0;
		bp10->f_04[dwIndex] = dwTextureHandle;
	}
}

//gl_code:swirl related?
void C_006A7BF2(
	int bp08,
	int bp0c,
	int bp10,
	int bp14,
	int bp18,
	int bp1c,
	int bp20,
	int bp24/*which source buffer*/,
	void *bp28
) {
	struct {
		unsigned  int *local_19;
		unsigned  int *local_18;
		int i;//local_17
		int j;//local_16
		void *local_15;
		int local_14;
		unsigned int *local_13;
		GLint local_12;
		GLint local_11;
		GLsizei local_10;
		GLsizei local_9;
		struct t_aa0 *local_8;
		int local_7;
		void *local_6;
		int local_5;
		int local_4;
		int local_3;
		int local_2;
		int local_1;
	} lolo;

	lolo.local_2 = 0;
	lolo.local_1 = 4;
	lolo.local_3 = bp10;
	lolo.local_4 = bp14;
	if(bp1c > 1) {
		lolo.local_3 = bp10 * bp1c;
		lolo.local_2 = 1;
	}
	if(bp20 > 1) {
		lolo.local_4 = bp14 * bp20;
		lolo.local_2 = 1;
	}
	if(lolo.local_2)
		lolo.local_6 = mem_calloc(1, lolo.local_3 * lolo.local_4 * lolo.local_1, __FF7FILE__, 0x52c);
	else
		lolo.local_6 = bp28;
	if(lolo.local_6) {//else 006A7D46
		lolo.local_5 = bp18 - (bp0c + lolo.local_4);
		glPixelStorei(GL_PACK_ALIGNMENT, 1);
		glFinish();
		switch(bp24) {
			case 0: glReadBuffer(GL_FRONT); break;
			case 1: case 2: glReadBuffer(GL_BACK); break;
		}
		lolo.local_8 = C_00676578();
		lolo.local_11 = bp08;//x
		lolo.local_12 = lolo.local_5;//y
		lolo.local_9 = lolo.local_3;//width
		lolo.local_10 = lolo.local_4;//height
		lolo.local_13 = (unsigned int *)lolo.local_6;//pixels
		if(lolo.local_12 < 0) {
			lolo.local_7 = 0 - lolo.local_12;
			lolo.local_12 = 0;
			lolo.local_10 -= lolo.local_7;
			lolo.local_13 += lolo.local_3 * lolo.local_7;
		}
		glReadPixels(lolo.local_11, lolo.local_12, lolo.local_9, lolo.local_10, GL_RGBA, GL_UNSIGNED_BYTE, lolo.local_13);
	}
	if(lolo.local_2) {
		lolo.local_14 = lolo.local_3 * (bp20 - 1);
		lolo.local_15 = bp28;
		lolo.local_19 = (unsigned  int *)lolo.local_6;
		lolo.local_18 = (unsigned int *)lolo.local_15;
		for(lolo.i = 0; lolo.i < bp14; lolo.i ++) {
			for(lolo.j = 0; lolo.j < bp10; lolo.j ++) {
				*lolo.local_18 = *lolo.local_19;
				lolo.local_19 += bp1c;
				lolo.local_18 += 1;
			}
			lolo.local_19 += lolo.local_14;
		}
		mem_free(lolo.local_6, __FF7FILE__, 0x58b);
	}
}

//gl_code:draw triangles(FLAT+TRANSFORM)?
void C_006A7DEE(int dwTriangleCount/*bp08*/, unsigned short *lpwIndices/*bp0c*/, struct t_dx_rend_vertex_20 *lpvVertices/*bp10*/, LPD3DMATRIX bp14) {
	struct {
		struct tVECTOR_F4 local_19;
		struct tVECTOR_F4 local_15;
		struct t_gl_Vertex *pVert_1;//local_11
		struct t_gl_Vertex *pVert_0;//local_10
		struct tVECTOR_F4 local_9;
		tBGRA local_5;
		struct t_gl_Vertex *pVert_2;//local_4
		int i;//local_3
		int dwIndex;//local_2
		struct t_gl_Vertex *pGlVertex;//local_1
	} lolo;

	lolo.pGlVertex = (struct t_gl_Vertex *)lpvVertices;
	if(USE_VERTEX_ARRAY) {
		glEnableClientState(GL_VERTEX_ARRAY);
		glVertexPointer(3, GL_FLOAT, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->f_00));
		glEnableClientState(GL_COLOR_ARRAY);
		glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->f_10));
		glDisableClientState(GL_TEXTURE_COORD_ARRAY);
		//
		glDrawElements(GL_TRIANGLES, dwTriangleCount, GL_UNSIGNED_SHORT, lpwIndices);
	} else {
		glBegin(GL_TRIANGLES);
		lolo.dwIndex = 0;
		for(lolo.i = dwTriangleCount; lolo.i > 0; lolo.i -= 3) {
			lolo.pVert_0 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 0]]);
			lolo.pVert_1 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 1]]);
			lolo.pVert_2 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 2]]);

			if(
				(fast_multVectorByTransform(bp14, (LPD3DVECTOR)&(lolo.pVert_0->f_00), &lolo.local_15), lolo.local_15.w > 0.0f) &&
				(fast_multVectorByTransform(bp14, (LPD3DVECTOR)&(lolo.pVert_1->f_00), &lolo.local_19), lolo.local_19.w > 0.0f) &&
				(fast_multVectorByTransform(bp14, (LPD3DVECTOR)&(lolo.pVert_2->f_00), &lolo.local_9), lolo.local_9.w > 0.0f)
			) {
				lolo.local_5 = lolo.pVert_0->f_10;
				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
//				glTexCoord2f(lolo.pVert_0->u, lolo.pVert_0->v);
				glVertex3f(lolo.local_15.x / lolo.local_15.w, lolo.local_15.y / lolo.local_15.w, lolo.local_15.z / lolo.local_15.w);

				lolo.local_5 = lolo.pVert_1->f_10;
//				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
//				glTexCoord2f(lolo.pVert_1->u, lolo.pVert_1->v);
				glVertex3f(lolo.local_19.x / lolo.local_19.w, lolo.local_19.y / lolo.local_19.w, lolo.local_19.z / lolo.local_19.w);

				lolo.local_5 = lolo.pVert_2->f_10;
//				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
//				glTexCoord2f(lolo.pVert_2->u, lolo.pVert_2->v);
				glVertex3f(lolo.local_9.x / lolo.local_9.w, lolo.local_9.y / lolo.local_9.w, lolo.local_9.z / lolo.local_9.w);
			}
			lolo.dwIndex += 3;
		}
		glEnd();
	}
}

//gl_code:draw triangles(GOURAUD+TRANSFORM)?
void C_006A8002(int dwTriangleCount/*bp08*/, unsigned short *lpwIndices/*bp0c*/, struct t_dx_rend_vertex_20 *lpvVertices/*bp10*/, LPD3DMATRIX bp14) {
	struct {
		struct tVECTOR_F4 local_19;
		struct tVECTOR_F4 local_15;
		struct t_gl_Vertex *pVert_1;//local_11
		struct t_gl_Vertex *pVert_0;//local_10
		struct tVECTOR_F4 local_9;
		tBGRA local_5;
		struct t_gl_Vertex *pVert_2;//local_4
		int i;//local_3
		int dwIndex;//local_2
		struct t_gl_Vertex *pGlVertex;//local_1
	} lolo;

	lolo.pGlVertex = (struct t_gl_Vertex *)lpvVertices;
	if(USE_VERTEX_ARRAY) {
		glEnableClientState(GL_VERTEX_ARRAY);
		glVertexPointer(3, GL_FLOAT, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->f_00));
		glEnableClientState(GL_COLOR_ARRAY);
		glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->f_10));
		glDisableClientState(GL_TEXTURE_COORD_ARRAY);
		//
		glDrawElements(GL_TRIANGLES, dwTriangleCount, GL_UNSIGNED_SHORT, lpwIndices);
	} else {
		glBegin(GL_TRIANGLES);
		lolo.dwIndex = 0;
		for(lolo.i = dwTriangleCount; lolo.i > 0; lolo.i -= 3) {
			lolo.pVert_0 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 0]]);
			lolo.pVert_1 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 1]]);
			lolo.pVert_2 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 2]]);

			if(
				(fast_multVectorByTransform(bp14, (LPD3DVECTOR)&(lolo.pVert_0->f_00), &lolo.local_15), lolo.local_15.w > 0.0f) &&
				(fast_multVectorByTransform(bp14, (LPD3DVECTOR)&(lolo.pVert_1->f_00), &lolo.local_19), lolo.local_19.w > 0.0f) &&
				(fast_multVectorByTransform(bp14, (LPD3DVECTOR)&(lolo.pVert_2->f_00), &lolo.local_9), lolo.local_9.w > 0.0f)
			) {
				lolo.local_5 = lolo.pVert_0->f_10;
				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
//				glTexCoord2f(lolo.pVert_0->u, lolo.pVert_0->v);
				glVertex3f(lolo.local_15.x / lolo.local_15.w, lolo.local_15.y / lolo.local_15.w, lolo.local_15.z / lolo.local_15.w);

				lolo.local_5 = lolo.pVert_1->f_10;
				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
//				glTexCoord2f(lolo.pVert_1->u, lolo.pVert_1->v);
				glVertex3f(lolo.local_19.x / lolo.local_19.w, lolo.local_19.y / lolo.local_19.w, lolo.local_19.z / lolo.local_19.w);

				lolo.local_5 = lolo.pVert_2->f_10;
				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
//				glTexCoord2f(lolo.pVert_2->u, lolo.pVert_2->v);
				glVertex3f(lolo.local_9.x / lolo.local_9.w, lolo.local_9.y / lolo.local_9.w, lolo.local_9.z / lolo.local_9.w);
			}
			lolo.dwIndex += 3;
		}
		glEnd();
	}
}

//gl_code:draw triangles(FLAT)?
void C_006A8242(int dwTriangleCount/*bp08*/, unsigned short *lpwIndices/*bp0c*/, struct t_dx_rend_vertex_20 *lpvVertices/*bp10*/) {
	struct {
		//
		//
		struct t_gl_Vertex *pVert_1;//local_7
		struct t_gl_Vertex *pVert_0;//local_6
		//
		tBGRA local_5;
		struct t_gl_Vertex *pVert_2;//local_4
		int i;//local_3
		int dwIndex;//local_2
		struct t_gl_Vertex *pGlVertex;//local_1
	} lolo;

	lolo.pGlVertex = (struct t_gl_Vertex *)lpvVertices;
	if(USE_VERTEX_ARRAY) {
		glEnableClientState(GL_VERTEX_ARRAY);
		glVertexPointer(4, GL_FLOAT, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->f_00));
		glEnableClientState(GL_COLOR_ARRAY);
		glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->f_10));
		glDisableClientState(GL_TEXTURE_COORD_ARRAY);
		//
		glDrawElements(GL_TRIANGLES, dwTriangleCount, GL_UNSIGNED_SHORT, lpwIndices);
	} else {
		glBegin(GL_TRIANGLES);
		lolo.dwIndex = 0;
		for(lolo.i = dwTriangleCount; lolo.i > 0; lolo.i -= 3) {
			lolo.pVert_0 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 0]]);
			lolo.pVert_1 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 1]]);
			lolo.pVert_2 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 2]]);

			//
			//
			//
			//
			{
				lolo.local_5 = lolo.pVert_0->f_10;
				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
//				glTexCoord2f(lolo.pVert_0->u, lolo.pVert_0->v);
				glVertex3f(lolo.pVert_0->f_00, lolo.pVert_0->f_04, lolo.pVert_0->f_08);

//				lolo.local_5 = lolo.pVert_1->f_10;
//				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
//				glTexCoord2f(lolo.pVert_1->u, lolo.pVert_1->v);
				glVertex3f(lolo.pVert_1->f_00, lolo.pVert_1->f_04, lolo.pVert_1->f_08);

//				lolo.local_5 = lolo.pVert_2->f_10;
//				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
//				glTexCoord2f(lolo.pVert_2->u, lolo.pVert_2->v);
				glVertex3f(lolo.pVert_2->f_00, lolo.pVert_2->f_04, lolo.pVert_2->f_08);
			}
			lolo.dwIndex += 3;
		}
		glEnd();
	}
}

//gl_code:draw triangles(GOURAUD)?
void C_006A83AE(int dwTriangleCount/*bp08*/, unsigned short *lpwIndices/*bp0c*/, struct t_dx_rend_vertex_20 *lpvVertices/*bp10*/) {
	struct {
		//
		//
		struct t_gl_Vertex *pVert_1;//local_7
		struct t_gl_Vertex *pVert_0;//local_6
		//
		tBGRA local_5;
		struct t_gl_Vertex *pVert_2;//local_4
		int i;//local_3
		int dwIndex;//local_2
		struct t_gl_Vertex *pGlVertex;//local_1
	} lolo;

	lolo.pGlVertex = (struct t_gl_Vertex *)lpvVertices;
	if(USE_VERTEX_ARRAY) {
		glEnableClientState(GL_VERTEX_ARRAY);
		glVertexPointer(4, GL_FLOAT, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->f_00));
		glEnableClientState(GL_COLOR_ARRAY);
		glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->f_10));
		glDisableClientState(GL_TEXTURE_COORD_ARRAY);
		//
		glDrawElements(GL_TRIANGLES, dwTriangleCount, GL_UNSIGNED_SHORT, lpwIndices);
	} else {
		glBegin(GL_TRIANGLES);
		lolo.dwIndex = 0;
		for(lolo.i = dwTriangleCount; lolo.i > 0; lolo.i -= 3) {
			lolo.pVert_0 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 0]]);
			lolo.pVert_1 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 1]]);
			lolo.pVert_2 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 2]]);

			//
			//
			//
			//
			{
				lolo.local_5 = lolo.pVert_0->f_10;
				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
//				glTexCoord2f(lolo.pVert_0->u, lolo.pVert_0->v);
				glVertex3f(lolo.pVert_0->f_00, lolo.pVert_0->f_04, lolo.pVert_0->f_08);

				lolo.local_5 = lolo.pVert_1->f_10;
				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
//				glTexCoord2f(lolo.pVert_1->u, lolo.pVert_1->v);
				glVertex3f(lolo.pVert_1->f_00, lolo.pVert_1->f_04, lolo.pVert_1->f_08);

				lolo.local_5 = lolo.pVert_2->f_10;
				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
//				glTexCoord2f(lolo.pVert_2->u, lolo.pVert_2->v);
				glVertex3f(lolo.pVert_2->f_00, lolo.pVert_2->f_04, lolo.pVert_2->f_08);
			}
			lolo.dwIndex += 3;
		}
		glEnd();
	}
}

//gl_code:draw triangles(TEXTURED FLAT+TRANSFORM)?
void C_006A8558(int dwTriangleCount/*bp08*/, unsigned short *lpwIndices/*bp0c*/, struct t_dx_rend_vertex_20 *lpvVertices/*bp10*/, LPD3DMATRIX bp14) {
	struct {
		struct tVECTOR_F4 local_19;
		struct tVECTOR_F4 local_15;
		struct t_gl_Vertex *pVert_1;//local_11
		struct t_gl_Vertex *pVert_0;//local_10
		struct tVECTOR_F4 local_9;
		tBGRA local_5;
		struct t_gl_Vertex *pVert_2;//local_4
		int i;//local_3
		int dwIndex;//local_2
		struct t_gl_Vertex *pGlVertex;//local_1
	} lolo;

	lolo.pGlVertex = (struct t_gl_Vertex *)lpvVertices;
	if(USE_VERTEX_ARRAY) {
		glEnableClientState(GL_VERTEX_ARRAY);
		glVertexPointer(3, GL_FLOAT, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->f_00));
		glEnableClientState(GL_COLOR_ARRAY);
		glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->f_10));
		glEnableClientState(GL_TEXTURE_COORD_ARRAY);
		glTexCoordPointer(2, GL_FLOAT, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->u));
		glDrawElements(GL_TRIANGLES, dwTriangleCount, GL_UNSIGNED_SHORT, lpwIndices);
	} else {
		glBegin(GL_TRIANGLES);
		lolo.dwIndex = 0;
		for(lolo.i = dwTriangleCount; lolo.i > 0; lolo.i -= 3) {
			lolo.pVert_0 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 0]]);
			lolo.pVert_1 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 1]]);
			lolo.pVert_2 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 2]]);

			if(
				(fast_multVectorByTransform(bp14, (LPD3DVECTOR)&(lolo.pVert_0->f_00), &lolo.local_15), lolo.local_15.w > 0.0f) &&
				(fast_multVectorByTransform(bp14, (LPD3DVECTOR)&(lolo.pVert_1->f_00), &lolo.local_19), lolo.local_19.w > 0.0f) &&
				(fast_multVectorByTransform(bp14, (LPD3DVECTOR)&(lolo.pVert_2->f_00), &lolo.local_9), lolo.local_9.w > 0.0f)
			) {
				lolo.local_5 = lolo.pVert_0->f_10;
				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
				glTexCoord2f(lolo.pVert_0->u, lolo.pVert_0->v);
				glVertex3f(lolo.local_15.x / lolo.local_15.w, lolo.local_15.y / lolo.local_15.w, lolo.local_15.z / lolo.local_15.w);

//				lolo.local_5 = lolo.pVert_1->f_10;
//				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
				glTexCoord2f(lolo.pVert_1->u, lolo.pVert_1->v);
				glVertex3f(lolo.local_19.x / lolo.local_19.w, lolo.local_19.y / lolo.local_19.w, lolo.local_19.z / lolo.local_19.w);

//				lolo.local_5 = lolo.pVert_2->f_10;
//				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
				glTexCoord2f(lolo.pVert_2->u, lolo.pVert_2->v);
				glVertex3f(lolo.local_9.x / lolo.local_9.w, lolo.local_9.y / lolo.local_9.w, lolo.local_9.z / lolo.local_9.w);
			}
			lolo.dwIndex += 3;
		}
		glEnd();
	}
}

//gl_code:draw triangles(TEXTURED GOURAUD+TRANSFORM)?
void C_006A87AC(int dwTriangleCount/*bp08*/, unsigned short *lpwIndices/*bp0c*/, struct t_dx_rend_vertex_20 *lpvVertices/*bp10*/, LPD3DMATRIX bp14) {
	struct {
		struct tVECTOR_F4 local_19;
		struct tVECTOR_F4 local_15;
		struct t_gl_Vertex *pVert_1;//local_11
		struct t_gl_Vertex *pVert_0;//local_10
		struct tVECTOR_F4 local_9;
		tBGRA local_5;
		struct t_gl_Vertex *pVert_2;//local_4
		int i;//local_3
		int dwIndex;//local_2
		struct t_gl_Vertex *pGlVertex;//local_1
	} lolo;

	lolo.pGlVertex = (struct t_gl_Vertex *)lpvVertices;
	if(USE_VERTEX_ARRAY) {
		glEnableClientState(GL_VERTEX_ARRAY);
		glVertexPointer(3, GL_FLOAT, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->f_00));
		glEnableClientState(GL_COLOR_ARRAY);
		glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->f_10));
		glEnableClientState(GL_TEXTURE_COORD_ARRAY);
		glTexCoordPointer(2, GL_FLOAT, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->u));
		glDrawElements(GL_TRIANGLES, dwTriangleCount, GL_UNSIGNED_SHORT, lpwIndices);
	} else {
		glBegin(GL_TRIANGLES);
		lolo.dwIndex = 0;
		for(lolo.i = dwTriangleCount; lolo.i > 0; lolo.i -= 3) {
			lolo.pVert_0 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 0]]);
			lolo.pVert_1 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 1]]);
			lolo.pVert_2 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 2]]);

			if(
				(fast_multVectorByTransform(bp14, (LPD3DVECTOR)&(lolo.pVert_0->f_00), &lolo.local_15), lolo.local_15.w > 0.0f) &&
				(fast_multVectorByTransform(bp14, (LPD3DVECTOR)&(lolo.pVert_1->f_00), &lolo.local_19), lolo.local_19.w > 0.0f) &&
				(fast_multVectorByTransform(bp14, (LPD3DVECTOR)&(lolo.pVert_2->f_00), &lolo.local_9), lolo.local_9.w > 0.0f)
			) {
				lolo.local_5 = lolo.pVert_0->f_10;
				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
				glTexCoord2f(lolo.pVert_0->u, lolo.pVert_0->v);
				glVertex3f(lolo.local_15.x / lolo.local_15.w, lolo.local_15.y / lolo.local_15.w, lolo.local_15.z / lolo.local_15.w);

				lolo.local_5 = lolo.pVert_1->f_10;
				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
				glTexCoord2f(lolo.pVert_1->u, lolo.pVert_1->v);
				glVertex3f(lolo.local_19.x / lolo.local_19.w, lolo.local_19.y / lolo.local_19.w, lolo.local_19.z / lolo.local_19.w);

				lolo.local_5 = lolo.pVert_2->f_10;
				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
				glTexCoord2f(lolo.pVert_2->u, lolo.pVert_2->v);
				glVertex3f(lolo.local_9.x / lolo.local_9.w, lolo.local_9.y / lolo.local_9.w, lolo.local_9.z / lolo.local_9.w);
			}
			lolo.dwIndex += 3;
		}
		glEnd();
	}
}

//gl_code:draw triangles(TEXTURED FLAT)?
void C_006A8A3E(int dwTriangleCount/*bp08*/, unsigned short *lpwIndices/*bp0c*/, struct t_dx_rend_vertex_20 *lpvVertices/*bp10*/) {
	struct {
		//
		//
		struct t_gl_Vertex *pVert_1;//local_7
		struct t_gl_Vertex *pVert_0;//local_6
		//
		tBGRA local_5;
		struct t_gl_Vertex *pVert_2;//local_4
		int i;//local_3
		int dwIndex;//local_2
		struct t_gl_Vertex *pGlVertex;//local_1
	} lolo;

	lolo.pGlVertex = (struct t_gl_Vertex *)lpvVertices;
	if(USE_VERTEX_ARRAY) {
		glEnableClientState(GL_VERTEX_ARRAY);
		glVertexPointer(4, GL_FLOAT, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->f_00));
		glEnableClientState(GL_COLOR_ARRAY);
		glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->f_10));
		glEnableClientState(GL_TEXTURE_COORD_ARRAY);
		glTexCoordPointer(2, GL_FLOAT, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->u));
		glDrawElements(GL_TRIANGLES, dwTriangleCount, GL_UNSIGNED_SHORT, lpwIndices);
	} else {
		glBegin(GL_TRIANGLES);
		lolo.dwIndex = 0;
		for(lolo.i = dwTriangleCount; lolo.i > 0; lolo.i -= 3) {
			lolo.pVert_0 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 0]]);
			lolo.pVert_1 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 1]]);
			lolo.pVert_2 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 2]]);

			//
			//
			//
			//
			{
				lolo.local_5 = lolo.pVert_0->f_10;
				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
				glTexCoord2f(lolo.pVert_0->u, lolo.pVert_0->v);
				glVertex3f(lolo.pVert_0->f_00, lolo.pVert_0->f_04, lolo.pVert_0->f_08);

//				lolo.local_5 = lolo.pVert_1->f_10;
//				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
				glTexCoord2f(lolo.pVert_1->u, lolo.pVert_1->v);
				glVertex3f(lolo.pVert_1->f_00, lolo.pVert_1->f_04, lolo.pVert_1->f_08);

//				lolo.local_5 = lolo.pVert_2->f_10;
//				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
				glTexCoord2f(lolo.pVert_2->u, lolo.pVert_2->v);
				glVertex3f(lolo.pVert_2->f_00, lolo.pVert_2->f_04, lolo.pVert_2->f_08);
			}
			lolo.dwIndex += 3;
		}
		glEnd();
	}
}

//used for world terrain mesh?
//gl_code:draw triangles(TEXTURED GOURAUD)?
void C_006A8BFC(int dwTriangleCount/*bp08*/, unsigned short *lpwIndices/*bp0c*/, struct t_dx_rend_vertex_20 *lpvVertices/*bp10*/) {
	struct {
		//
		//
		struct t_gl_Vertex *pVert_1;//local_7
		struct t_gl_Vertex *pVert_0;//local_6
		//
		tBGRA local_5;
		struct t_gl_Vertex *pVert_2;//local_4
		int i;//local_3
		int dwIndex;//local_2
		struct t_gl_Vertex *pGlVertex;//local_1
	} lolo;

	lolo.pGlVertex = (struct t_gl_Vertex *)lpvVertices;
	if(USE_VERTEX_ARRAY) {
		glEnableClientState(GL_VERTEX_ARRAY);
		glVertexPointer(4, GL_FLOAT, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->f_00));
		glEnableClientState(GL_COLOR_ARRAY);
		glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->f_10));
		glEnableClientState(GL_TEXTURE_COORD_ARRAY);
		glTexCoordPointer(2, GL_FLOAT, sizeof(struct t_gl_Vertex), &(lolo.pGlVertex->u));
		glDrawElements(GL_TRIANGLES, dwTriangleCount, GL_UNSIGNED_SHORT, lpwIndices);
	} else {
		glBegin(GL_TRIANGLES);
		lolo.dwIndex = 0;
		for(lolo.i = dwTriangleCount; lolo.i > 0; lolo.i -= 3) {
			lolo.pVert_0 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 0]]);
			lolo.pVert_1 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 1]]);
			lolo.pVert_2 = &(lolo.pGlVertex[lpwIndices[lolo.dwIndex + 2]]);

			//
			//
			//
			//
			{
				lolo.local_5 = lolo.pVert_0->f_10;
				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
				glTexCoord2f(lolo.pVert_0->u, lolo.pVert_0->v);
				glVertex3f(lolo.pVert_0->f_00, lolo.pVert_0->f_04, lolo.pVert_0->f_08);

				lolo.local_5 = lolo.pVert_1->f_10;
				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
				glTexCoord2f(lolo.pVert_1->u, lolo.pVert_1->v);
				glVertex3f(lolo.pVert_1->f_00, lolo.pVert_1->f_04, lolo.pVert_1->f_08);

				lolo.local_5 = lolo.pVert_2->f_10;
				glColor4ub(lolo.local_5.c.r, lolo.local_5.c.g, lolo.local_5.c.b, lolo.local_5.c.a);
				glTexCoord2f(lolo.pVert_2->u, lolo.pVert_2->v);
				glVertex3f(lolo.pVert_2->f_00, lolo.pVert_2->f_04, lolo.pVert_2->f_08);
			}
			lolo.dwIndex += 3;
		}
		glEnd();
	}
}

//gl_code:draw lines(FLAT)?
void C_006A8DF8(unsigned short *bp08, int bp0c, struct t_dx_rend_vertex_20 *lpvVertices/*bp10*/) {
	struct {
		struct t_gl_Vertex *pVert_1;//local_7
		struct t_gl_Vertex *pVert_0;//local_6
		int local_5;
		tBGRA local_4;
		int local_3;
		int i;//local_2
		struct t_gl_Vertex *pGlVertex;//local_1
	} lolo;

	lolo.pGlVertex = (struct t_gl_Vertex *)lpvVertices;
	glBegin(GL_LINES);
	for(lolo.i = bp0c; lolo.i > 0; lolo.i --) {
		lolo.local_3 = *bp08++;
		lolo.local_5 = *bp08++;

		lolo.pVert_0 = &(lolo.pGlVertex[lolo.local_3]);
		lolo.pVert_1 = &(lolo.pGlVertex[lolo.local_5]);
		
		lolo.local_4 = lolo.pVert_0->f_10;
		glColor4ub(lolo.local_4.c.r, lolo.local_4.c.g, lolo.local_4.c.b, lolo.local_4.c.a);
		glVertex3f(lolo.pVert_0->f_00, lolo.pVert_0->f_04, lolo.pVert_0->f_08);

//		lolo.local_4 = lolo.pVert_1->f_10;
//		glColor4ub(lolo.local_4.c.r, lolo.local_4.c.g, lolo.local_4.c.b, lolo.local_4.c.a);
		glVertex3f(lolo.pVert_1->f_00, lolo.pVert_1->f_04, lolo.pVert_1->f_08);
	}
	glEnd();
}

//gl_code:draw lines(GOURAUD)?
void C_006A8ECD(unsigned short *bp08, int bp0c, struct t_dx_rend_vertex_20 *lpvVertices/*bp10*/) {
	struct {
		struct t_gl_Vertex *pVert_1;//local_7
		struct t_gl_Vertex *pVert_0;//local_6
		int local_5;
		tBGRA local_4;
		int local_3;
		int i;//local_2
		struct t_gl_Vertex *pGlVertex;//local_1
	} lolo;

	lolo.pGlVertex = (struct t_gl_Vertex *)lpvVertices;
	glBegin(GL_LINES);
	for(lolo.i = bp0c; lolo.i > 0; lolo.i --) {
		lolo.local_3 = *bp08++;
		lolo.local_5 = *bp08++;

		lolo.pVert_0 = &(lolo.pGlVertex[lolo.local_3]);
		lolo.pVert_1 = &(lolo.pGlVertex[lolo.local_5]);

		lolo.local_4 = lolo.pVert_0->f_10;
		glColor4ub(lolo.local_4.c.r, lolo.local_4.c.g, lolo.local_4.c.b, lolo.local_4.c.a);
		glVertex3f(lolo.pVert_0->f_00, lolo.pVert_0->f_04, lolo.pVert_0->f_08);

		lolo.local_4 = lolo.pVert_1->f_10;
		glColor4ub(lolo.local_4.c.r, lolo.local_4.c.g, lolo.local_4.c.b, lolo.local_4.c.a);
		glVertex3f(lolo.pVert_1->f_00, lolo.pVert_1->f_04, lolo.pVert_1->f_08);
	}
	glEnd();
}

void __006A8FC1(int bp08, LPD3DMATRIX bp0c) {
	struct {
		LPD3DMATRIX local_17;
		D3DMATRIX local_16;
	} lolo;

	glMatrixMode(GL_MODELVIEW);
	if(bp08) {
		lolo.local_17 = bp0c;
	} else {
		C_0067C2C0(bp0c, &lolo.local_16);//dx_mat:transpose matrix 4x4
		lolo.local_17 = &lolo.local_16;
	}
	glLoadMatrixf((const GLfloat *)lolo.local_17);
}

void __006A9004(int bp08, LPD3DMATRIX bp0c) {
	struct {
		LPD3DMATRIX local_17;
		D3DMATRIX local_16;
	} lolo;

	glMatrixMode(GL_PROJECTION);
	if(bp08) {
		lolo.local_17 = bp0c;
	} else {
		C_0067C2C0(bp0c, &lolo.local_16);//dx_mat:transpose matrix 4x4
		lolo.local_17 = &lolo.local_16;
	}
	glLoadMatrixf((const GLfloat *)lolo.local_17);
}

void __006A9047(void) {
	char _local_[0x14];
}
