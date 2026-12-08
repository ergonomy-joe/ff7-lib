/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\directx.cpp"

#include "../ff7.h"
#include "sw.h"

#define RELEASE_BIS(a,f,l) if(a) { dx_dbg_Try((a)->Release(), f, l); (a) = 0; }
////////////////////////////////////////
//log related
struct t_directx_8_local {//size 8
	/*00*/int f_00;//active?initialized?
	/*04*/const char *f_04;//log file name
};

struct t_directx_20 {//size 0x20
	/*00*/GUID f_00;
	/*10*/char *f_10;//lpDriverName/lpszDeviceName
	/*14*/char *f_14;//lpDriverDescription/lpszDeviceDesc
	//-- for D3D --
	/*18*/LPD3DDEVICEDESC lpD3DHWDeviceDesc;
	/*1c*/LPD3DDEVICEDESC lpD3DSWDeviceDesc;
};
////////////////////////////////////////
extern struct t_dll_gfx_externals D_0090C930;//"dll_gfx_externals"
////////////////////////////////////////
char D_00DB2AF0[200];//a path
struct t_aa0 *D_00DB2BB8;
//00DB2BBC:""
//00DB2BC0:""
////////////////////////////////////////
unsigned D_0090D268[] = {16,32,8,24,0};//depths for Z-buffer
char *D_0090D280[] = {"HW", "SW"};
//0090D288	"APP.LOG"
////////////////////////////////////////
void C_006763F0(struct t_directx_8_local *bp08) {
	C_006600F2(sizeof(struct t_directx_8_local), bp08);
	bp08->f_00 = 1;
	bp08->f_04 = /*0090D288*/"APP.LOG";
}

//[local]init object size 0xaa0(1)?
struct t_aa0 *C_00676416(struct t_directx_8_local *bp08) {
	struct {
		char local_51[200];
		struct t_aa0 *local_1;
	}lolo;
	
	lolo.local_1 = (struct t_aa0 *)mem_calloc(1, sizeof(struct t_aa0), __FF7FILE__, 0x38);
	if(lolo.local_1) {
		lolo.local_1->f_834 = 1;
		lolo.local_1->f_838 = 1;
		sprintf(D_00DB2AF0, "%s", bp08->f_04);
		if(_getcwd(lolo.local_51, 200))
			sprintf(D_00DB2AF0, "%s/%s", lolo.local_51, bp08->f_04);
		if(bp08) {
			lolo.local_1->f_838 = bp08->f_00;
			if(bp08->f_00)
				lolo.local_1->f_83c = dx_dbg_fopen(D_00DB2AF0);
		}
		lolo.local_1->f_030 = TS_getCyclesPerSecond(&(lolo.local_1->f_038));
		lolo.local_1->fFOV = 90.0f;
		lolo.local_1->fNear = 5.0f;
		lolo.local_1->fFar = 2000.0f;
		lolo.local_1->f_a48 = 1;
		lolo.local_1->f_a8c = &D_0090C930;
		lolo.local_1->f_a94 = 0;
	}

	return lolo.local_1;
}

//directx:init some game object?
struct t_aa0 *__00676549() {
	struct t_directx_8_local local_2;

	C_006763F0(&local_2);

	return C_00676416(&local_2);//[local]init object size 0xaa0(1)?
}

//directx:set some game object?
void C_0067656B(struct t_aa0 *bp08) {
	D_00DB2BB8 = bp08;
}

//directx:get some game obj?
struct t_aa0 *C_00676578() {
	return D_00DB2BB8;
}

//convert game object to lpContext
void *C_00676582(struct t_aa0 *bp08) {
	return bp08;
}

//convert lpContext to game object
struct t_aa0 *C_0067658A(void *lpContext) {
	return (struct t_aa0 *)lpContext;
}

HWND __00676592() {
	struct {
		HWND hWnd;//local_2
		struct t_aa0 *local_1;
	}lolo;

	lolo.hWnd = 0;
	lolo.local_1 = C_00676578();
	if(lolo.local_1)
		lolo.hWnd = lolo.local_1->hWnd;

	return lolo.hWnd;
}

//directx:clean some game object?
void C_006765BD() {
	struct t_aa0 *local_1;

	local_1 = C_00676578();
	if(local_1) {
		dx_dbg_fclose(local_1->f_83c);
		mem_free(local_1, __FF7FILE__, 0x92);
		C_0067656B(0);//directx:set some game object?
	}
}

//directx:set quit flag to game obj?
void C_00676605(struct t_aa0 *bp08) {
	if(bp08)
		bp08->f_000 = 1;
}

//WndProc
LRESULT CALLBACK C_00676619(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	struct {
		int bp_4c;
		PAINTSTRUCT ps;//bp_48
		LRESULT bp_08;
		struct t_aa0 *bp_04;
	} lolo;

	lolo.bp_08 = 0;
	lolo.bp_04 = C_00676578();
	if(lolo.bp_04) {//else 006768CC
		lolo.bp_04->hWnd = hWnd;
		switch(uMsg) {
			case WM_CREATE:
			break;
			case WM_ACTIVATE:
			break;
			case WM_ACTIVATEAPP:
				if(lolo.bp_04->f_a28)
					(*lolo.bp_04->f_a28)(wParam, lolo.bp_04);
			break;
			case WM_DEVICECHANGE:
				if(lolo.bp_04->f_a2c)
					(*lolo.bp_04->f_a2c)(wParam, lParam, lolo.bp_04);
			break;
			case WM_TIMER:
			break;
			case WM_MOVE:
				lolo.bp_04->dwWindowX = (short)LOWORD(lParam);
				lolo.bp_04->dwWindowY = (short)((lParam >> 16) & 0xffff);//(int)(short)HIWORD(lParam);
			break;
			case WM_PAINT:
				BeginPaint(hWnd, &lolo.ps);
				EndPaint(hWnd, &lolo.ps);
			break;
			//--- mouse related ---
			case WM_MOUSEFIRST://(same as WM_MOUSEMOVE)
			case WM_LBUTTONDOWN:
			case WM_LBUTTONUP:
			case WM_LBUTTONDBLCLK:
			case WM_RBUTTONDOWN:
			case WM_RBUTTONUP:
			case WM_RBUTTONDBLCLK:
			case WM_MBUTTONDOWN:
			case WM_MBUTTONUP:
			case WM_MBUTTONDBLCLK:
				if(lolo.bp_04->f_9f0.f_14)
					(*lolo.bp_04->f_9f0.f_14)(uMsg, wParam, lParam, lolo.bp_04);
			break;
			//--- keyboard related ---
			case WM_KEYDOWN:
			case WM_KEYUP:
			case WM_CHAR:
				if(lolo.bp_04->f_9f0.f_18)
					lolo.bp_04->f_9f0.f_18(uMsg, wParam, lParam, lolo.bp_04);
				//-- CTRL + Q --
				if(uMsg == WM_KEYUP) {//else 00676834
					lolo.bp_4c = wParam;
					if(lolo.bp_4c == 'Q' && (GetAsyncKeyState(VK_CONTROL) & 1) == 1) {//else 00676834
						if(lolo.bp_04->f_a5c) {
							if((*lolo.bp_04->f_a5c)(lolo.bp_04))
								lolo.bp_04->f_a54 = 1;
						} else {
							lolo.bp_04->f_a54 = 1;
						}
					}
				}
			break;
			// --- ---
			case WM_SIZE:
				lolo.bp_04->dwWindowWidth = LOWORD(lParam);
				lolo.bp_04->dwWindowHeight = HIWORD(lParam);
#if (_MSC_VER < 1500)
				//
#else
				lolo.bp_04->dwWindowWidth = lolo.bp_04->dwDisplayWidth;
				lolo.bp_04->dwWindowHeight = lolo.bp_04->dwDisplayHeight;
#endif
				lolo.bp_04->f_020 = 0;
				switch(wParam) {
					case SIZE_MINIMIZED/*1*/: lolo.bp_04->f_020 = 1; break;
					case SIZE_RESTORED/*0*/: break;
				}//end switch
			break;
			case WM_CLOSE:
				dx_dbg_puts("WM_CLOSE \n");
				C_00676605(lolo.bp_04);//set quit flag to game obj?
				PostQuitMessage(0);
			break;
			case WM_QUIT:
				dx_dbg_puts("WM_QUIT \n");
				lolo.bp_04->f_060 = wParam;
			break;
			case WM_DESTROY:
			break;
			default:
				lolo.bp_08 = 1;
		}//end switch
	}
	if(lolo.bp_08)
		lolo.bp_08 = DefWindowProc(hWnd, uMsg, wParam, lParam);

	return lolo.bp_08;
}

//directx:initialize the window/launch init callback?
int C_0067692A(HINSTANCE hInstance/*bp08*/, struct t_aa0 *bp0c) {
	struct {
		char local_72[200];
		HDC hDC;//local_22
		RECT rect;//local_21
		int dwHeight_unused;//local_17
		int dwWidth_unused;//local_16
		int dwHeight;//local_15
		HWND hWnd;//local_14
		int dwWidth;//local_13
		DWORD dwStyle;//local_12
		WNDCLASS wndclass;//local_11
		int dwSuccess;//local_1
	} lolo;

	lolo.dwSuccess = 0;
	//-- --
	if(bp0c->f_9bc) {
		lolo.wndclass = bp0c->f_9c0;//sizeof(WNDCLASS) == 0x28
		lolo.wndclass.lpfnWndProc = C_00676619;
	} else {
		lolo.wndclass.style = CS_DBLCLKS|CS_HREDRAW|CS_VREDRAW;//0xb
		lolo.wndclass.lpfnWndProc = C_00676619;
		lolo.wndclass.cbClsExtra = 0;
		lolo.wndclass.cbWndExtra = 0;
		lolo.wndclass.hInstance = hInstance;
		lolo.wndclass.hIcon = 0;
		lolo.wndclass.hCursor = LoadCursor(0, IDC_ARROW);
		lolo.wndclass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);//4
		lolo.wndclass.lpszMenuName = 0;
		lolo.wndclass.lpszClassName = bp0c->f_9b8;
	}
	//-- --
	if(RegisterClass(&lolo.wndclass)) {
		if(bp0c->dwIsFullScreen)
			lolo.dwStyle = WS_POPUP;
		else
			lolo.dwStyle = WS_POPUP|WS_CAPTION|WS_SYSMENU|WS_GROUP;
		if(bp0c->f_9e8)
			lolo.dwStyle = bp0c->dwStyle;
		//-- for OpenGL --
		if(bp0c->f_a60 == 3)
			lolo.dwStyle |= WS_CLIPSIBLINGS|WS_CLIPCHILDREN;
		//-- --
		lolo.dwWidth = bp0c->dwDisplayWidth;
		lolo.dwHeight = bp0c->dwDisplayHeight;
		if(!bp0c->dwIsFullScreen) {
			lolo.rect.left = 0;
			lolo.rect.top = 0;
			lolo.rect.right = lolo.dwWidth;
			lolo.rect.bottom = lolo.dwHeight;
			//bug:shouldn't be AdjustWindowRectEx?
			// also, "(lolo.dwStyle & WS_SYSMENU) == 0" is an error: it should be 0.
#if (_MSC_VER < 1500)	//original
			AdjustWindowRect(&lolo.rect, lolo.dwStyle, (lolo.dwStyle & WS_SYSMENU) != 0);
			//these infos are never used
			lolo.dwWidth_unused = lolo.rect.right - lolo.rect.left + 1;
			lolo.dwHeight_unused = lolo.rect.bottom - lolo.rect.top + 1;
#else	//correct
			AdjustWindowRectEx(&lolo.rect, lolo.dwStyle, 0, WS_EX_APPWINDOW);
			lolo.dwWidth = lolo.rect.right - lolo.rect.left + 1;
			lolo.dwHeight = lolo.rect.bottom - lolo.rect.top + 1;
#endif
		}
		//-- --
		lolo.hWnd = CreateWindowEx(
			WS_EX_APPWINDOW,
			bp0c->f_9b8,//classname
			bp0c->f_9b4,//windows name
			lolo.dwStyle,//style
			CW_USEDEFAULT,//x
			CW_USEDEFAULT,//y
			lolo.dwWidth,//width
			lolo.dwHeight,//height
			0,
			0,
			hInstance,
			0
		);
		//-- --
		if(!bp0c->f_974)
			ShowCursor(FALSE);
		//-- --
		bp0c->hWnd = lolo.hWnd;
		if(lolo.hWnd) {
			lolo.dwSuccess = 1;
			ShowWindow(lolo.hWnd, 1);
			UpdateWindow(lolo.hWnd);
			lolo.hDC = GetDC(bp0c->hWnd);
			if(lolo.hDC) {//else 00676C02
				bp0c->f_004 = GetDeviceCaps(lolo.hDC, HORZRES);
				bp0c->f_008 = GetDeviceCaps(lolo.hDC, VERTRES);
				bp0c->f_00c = GetDeviceCaps(lolo.hDC, BITSPIXEL);
				//-- [windowed mode]check pixel depth --
				if(bp0c->dwIsFullScreen == 0 && bp0c->dwDisplayBPP > 0 && bp0c->dwDisplayBPP != bp0c->f_00c) {
					sprintf(lolo.local_72, "Requested bits per pixel (%d) doesn't match desktop bits per pixel (%d)", bp0c->dwDisplayBPP, bp0c->f_00c);
					C_00676C56(bp0c, lolo.local_72, "ERROR", MB_OK/*0*/);//directx:windows popup?
					lolo.dwSuccess = 0;
				}
				//-- --
				if(bp0c->dwDisplayBPP == 0)
					bp0c->dwDisplayBPP = bp0c->f_00c;
				//-- --
				ReleaseDC(bp0c->hWnd, lolo.hDC);
			}
			if(lolo.dwSuccess && bp0c->f_9f0.f_00) {
				//init callback
				if((*bp0c->f_9f0.f_00)(bp0c) == 0) {
					lolo.dwSuccess = 0;
				} else if(bp0c->f_9f0.f_08) {
					//start callback
					(*bp0c->f_9f0.f_08)(bp0c);
				}
			}
		}
	}

	return lolo.dwSuccess;
}

//directx:windows popup?
int C_00676C56(struct t_aa0 *bp08, const char *lpText/*bp0c*/, const char *lpCaption/*bp10*/, int uType/*bp14*/) {
	struct {
		char local_51[200];
		int local_1;
	}lolo;

	lolo.local_1 = IDCANCEL;
	if(bp08) {
		sprintf(lolo.local_51, "%s\n", lpCaption);
		dx_dbg_puts(lolo.local_51);
		sprintf(lolo.local_51, "  %s\n", lpText);
		dx_dbg_puts(lolo.local_51);
		if(bp08->dwIsFullScreen) {
			lolo.local_1 = IDOK;
		} else if(bp08->f_838) {
			lolo.local_1 = MessageBox(bp08->hWnd, lpText, lpCaption, uType);
		} else {
			lolo.local_1 = IDOK;
		}
	}

	return lolo.local_1;
}

//[local]init object size 0xaa0(2)?
struct t_aa0 *C_00676D0B(struct t_directx_8_local *bp08) {
	struct t_aa0 *local_1;
	
	local_1 = C_00676416(bp08);//[local]init object size 0xaa0(1)?
	if(local_1) {
		local_1->dwDisplayWidth = 640;
		local_1->dwDisplayHeight = 480;
		local_1->dwView_x0 = 0;
		local_1->dwView_y0 = 0;
		local_1->dwView_width = 640;
		local_1->dwView_height = 480;
		local_1->dwView_x1 = local_1->dwView_x0 + local_1->dwView_width - 1;
		local_1->dwView_y1 = local_1->dwView_y0 + local_1->dwView_height - 1;
#if (_MSC_VER < 1500)
		local_1->dwDisplayBPP = 16;
#else
		local_1->dwDisplayBPP = 0;//0 means we use the desktop bpp
#endif
		local_1->dwIsFullScreen = 1;//flag "full"?
		local_1->f_968 = 1;//flag "p/np"?
		local_1->f_96c = 0;//flag "sys"?
		local_1->f_960 = 2;//# of surfaces?
		local_1->f_a60 = 0;
		local_1->f_97c = 1;//flag related to "DDSCAPS_3DDEVICE"
		local_1->f_988 = 1;//HEL on
		local_1->f_98c = 1;//flag related to "dwDeviceZBufferBitDepth"
		local_1->f_994 = 1;
		local_1->f_998 = 0x20;//# of matrices per stack
		local_1->f_9b4 = "DEFAULT";
		local_1->f_9b8 = "DEFAULT CLASS";
		local_1->f_9f0.f_04 = C_00676605;//set quit flag to game obj?
		local_1->f_a48 = 1;//"flip on" flag?
	}

	return local_1;
}

//directx:init some game object?
struct t_aa0 *C_00676E7E() {
	struct t_directx_8_local local_2;

	C_006763F0(&local_2);

	return C_00676D0B(&local_2);//[local]init object size 0xaa0(2)?
}

//refresh "FPS"
void C_00676EA0(struct t_aa0 *bp08) {
	struct {
		LARGE_INTEGER local_8;
		double local_6;
		LARGE_INTEGER local_4;
		double local_2;
	} lolo;

	TS_getCPUTimeStamp(&lolo.local_8);
	TS_diff(&lolo.local_8, &(bp08->f_050), &lolo.local_4);
	lolo.local_2 = TS_toDouble(&lolo.local_4);
	if(lolo.local_2 >= bp08->f_030) {
		lolo.local_6 = lolo.local_2 - bp08->f_030;
		bp08->f_048 = bp08->f_040;
		bp08->f_040 = 0.0;
		TS_getCPUTimeStamp(&(bp08->f_050));
	}
}

//directx:try restore surfaces?
int C_00676F2A(struct t_aa0 *bp08) {
	int dwError;

	dwError = 0;
	if(bp08->f_a60 == 0) {//else 0067705A
		if(bp08->f_07c[0] && bp08->f_07c[0]->IsLost() == DDERR_SURFACELOST)//0x887601C2
			dwError |= !dx_dbg_Try(bp08->f_07c[0]->Restore(), __FF7FILE__, 0x27a);
		if(bp08->f_07c[1] && bp08->f_07c[1]->IsLost() == DDERR_SURFACELOST)//0x887601C2
			dwError |= !dx_dbg_Try(bp08->f_07c[1]->Restore(), __FF7FILE__, 0x282);
		if(bp08->f_1cc && bp08->f_1cc->IsLost() == DDERR_SURFACELOST)//0x887601C2
			dwError |= dx_dbg_Try(bp08->f_1cc->Restore(), __FF7FILE__, 0x28b);
	}

	return !dwError;
}

//GRAPHIC_0_10:Flip
void C_00677067(struct t_aa0 *bp08) {
	struct {
		DDBLTFX ddBltFx;//local_35
		int dwError;//local_10
		RECT srcRect;//local_9
		RECT destRect;//local_5
		HRESULT hResult;//local_1
	} lolo;

	if(bp08->dwIsFullScreen) {//else 006770DF
		//-- fullscreen --
		while(1) {//else 006770DA
			lolo.hResult = bp08->f_07c[0]->Flip(0, DDFLIP_WAIT/*1*/);
			if(lolo.hResult == DD_OK)
				break;
			if(lolo.hResult == DDERR_SURFACELOST) {//0x887601C2
				lolo.hResult = bp08->f_07c[0]->Restore();
				if(lolo.hResult != DD_OK)
					break;
			}
			if(lolo.hResult != DDERR_WASSTILLDRAWING)//0x8876021C
				break;
		}//end while
		//goto 00677261
	} else if(bp08->f_07c[0] && bp08->f_07c[1]) {
		//-- windowed --
		lolo.srcRect.left = 0;
		lolo.srcRect.top = 0;
		lolo.srcRect.right = bp08->dwWindowWidth;
		lolo.srcRect.bottom = bp08->dwWindowHeight;

		lolo.destRect.left = bp08->dwWindowX;
		lolo.destRect.top = bp08->dwWindowY;
		lolo.destRect.right = bp08->dwWindowX + bp08->dwWindowWidth;
		lolo.destRect.bottom = bp08->dwWindowY + bp08->dwWindowHeight;

		lolo.dwError = 0;
		if(bp08->f_07c[0]->IsLost() == DDERR_SURFACELOST)//0x887601C2
			lolo.dwError |= !dx_dbg_Try(bp08->f_07c[0]->Restore(), __FF7FILE__, 0x2cc);
		if(bp08->f_07c[1]->IsLost() == DDERR_SURFACELOST)//0x887601C2
			lolo.dwError |= !dx_dbg_Try(bp08->f_07c[1]->Restore(), __FF7FILE__, 0x2d0);
		if(!lolo.dwError) {
			memset(&lolo.ddBltFx, 0, sizeof(DDBLTFX));
			lolo.ddBltFx.dwSize = sizeof(DDBLTFX);//0x64
			lolo.ddBltFx.dwDDFX = DDBLTFX_NOTEARING;//8
			dx_dbg_Try(bp08->f_07c[0]->Blt(&lolo.destRect, bp08->f_07c[1], &lolo.srcRect, DDBLT_WAIT/*0x01000000l*/, &lolo.ddBltFx), __FF7FILE__, 0x2e4);
		}
	}
	//-- --
	C_00676EA0(bp08);//refresh "FPS"
}

//directx:concatenate strings?
void C_00677272(const char *bp08, const char *bp0c, char *bp10) {
	sprintf(bp10, "%s%s\n", bp08, bp0c);
}

//directx:allocate "struct t_directx_20"[DD]
struct t_directx_20 *C_00677290() {
	struct t_directx_20 *local_1;

	local_1 = (struct t_directx_20 *)mem_calloc(1, sizeof(struct t_directx_20), __FF7FILE__, 0x300);

	return local_1;
}

//(callback)for list[DD]
void C_006772B4(struct t_directx_20 *bp08) {
	if(bp08) {
		mem_free(bp08->f_14, __FF7FILE__, 0x309);
		mem_free(bp08->f_10, __FF7FILE__, 0x30a);
		mem_free(bp08, __FF7FILE__, 0x30b);
	}
}

//add "struct t_directx_20" to list?[DD]
void C_00677307(struct t_directx_20 *bp08, struct t_aa0 *bp0c) {
	if(bp08) {
		if(bp0c->f_068 == 0)
			bp0c->f_068 = C_0069B0B0((void (*)(void *))C_006772B4);//list:create list[2]?
		C_0069B16E(bp08, bp0c->f_068);//list:add element(1)(add to head)?
	}
}

//for "DirectDrawEnumerate"[callback]
BOOL CALLBACK C_00677341(
	LPGUID lpGUID/*bp08*/,
	LPSTR lpDriverDescription/*bp0c*/,
	LPSTR lpDriverName/*bp10*/,
	LPVOID lpContext/*bp14*/
) {
	struct {
		struct t_directx_20 *local_53;
		struct t_aa0 *local_52;
		BOOL local_51;
		char local_50[200];
	} lolo;

	//
	lolo.local_51 = TRUE;
	if(lpGUID) {
		//-- --
		C_00677272(""/*00DB2BBC*/, lpDriverName, lolo.local_50);//directx:concatenate strings?
		dx_dbg_puts(lolo.local_50);
		C_00677272("  ", lpDriverDescription, lolo.local_50);//directx:concatenate strings?
		dx_dbg_puts(lolo.local_50);
		//-- --
		lolo.local_52 = C_0067658A(lpContext);
		if(lolo.local_52) {
			lolo.local_53 = C_00677290();//directx:allocate "struct t_directx_20"[DD]
			if(lolo.local_53) {
				lolo.local_53->f_00 = *lpGUID;
				lolo.local_53->f_10 = mem_strdup(lpDriverName);
				lolo.local_53->f_14 = mem_strdup(lpDriverDescription);
				//
				//
				C_00677307(lolo.local_53, lolo.local_52);//add "struct t_directx_20" to list?[DD]
			}
		}
	}

	return lolo.local_51;
}

//for "IDirectDraw::EnumDisplayModes"[callback]
HRESULT CALLBACK C_00677446(LPDDSURFACEDESC bp08, LPVOID lpContext) {
	struct {
		struct t_aa0 *local_53;
		char local_52[200];
		unsigned local_2;
		BOOL local_1;
	} lolo;
 
	lolo.local_1 = TRUE;
	lolo.local_2 = DDSD_PIXELFORMAT|DDSD_PITCH|DDSD_WIDTH|DDSD_HEIGHT;//0x100e
	if(((bp08->dwFlags | DDSD_CAPS) & lolo.local_2) == lolo.local_2) {//else 00677560
		sprintf(lolo.local_52, "DD MODE: W %d H %d P %d RGB %d BPP %d \n", bp08->dwWidth, bp08->dwHeight, bp08->lPitch, !((bp08->ddpfPixelFormat.dwFlags & DDPF_RGB/*0x40*/) == 0), bp08->ddpfPixelFormat.dwRGBBitCount);
		dx_dbg_puts(lolo.local_52);
		lolo.local_53 = C_0067658A(lpContext);
		if(lolo.local_53) {//else 00677560
			lolo.local_53->f_06c ++;
			if(
				bp08->dwWidth == lolo.local_53->dwDisplayWidth &&
				bp08->dwHeight == lolo.local_53->dwDisplayHeight &&
				(bp08->ddpfPixelFormat.dwFlags & DDPF_RGB) &&
				bp08->ddpfPixelFormat.dwRGBBitCount == lolo.local_53->dwDisplayBPP
			) {//else 00677560
				lolo.local_53->f_070 ++;
				dx_dbg_puts("DISPLAY MODE MATCH \n");
			}
		}
	}

	return lolo.local_1;
}

//directx:allocate "struct t_directx_20"[D3D]
struct t_directx_20 *C_00677569() {
	struct t_directx_20 *local_1;

	local_1 = (struct t_directx_20 *)mem_calloc(1, sizeof(struct t_directx_20), __FF7FILE__, 0x378);

	return local_1;
}

//(callback)for list[D3D]
void C_0067758D(struct t_directx_20 *bp08) {
	if(bp08) {
		mem_free(bp08->f_10, __FF7FILE__, 0x381);
		mem_free(bp08->f_14, __FF7FILE__, 0x382);
		mem_free(bp08->lpD3DHWDeviceDesc, __FF7FILE__, 0x383);
		mem_free(bp08->lpD3DSWDeviceDesc, __FF7FILE__, 0x384);
		mem_free(bp08, __FF7FILE__, 0x386);
	}
}

//add "struct t_directx_20" to list?[D3D]
void C_00677612(struct t_directx_20 *bp08, struct t_aa0 *bp0c) {
	if(bp08) {
		if(bp0c->f_2bc == 0)
			bp0c->f_2bc = C_0069B0B0((void (*)(void *))C_0067758D);//list:create list[2]?
		C_0069B16E(bp08, bp0c->f_2bc);//list:add element(1)(add to head)?
	}
}

//for "IDirect3D::EnumDevices"[callback]
HRESULT CALLBACK C_00677655(
	LPGUID lpGUID/*bp08*/,
	LPSTR lpDeviceDescription/*bp0c*/,
	LPSTR lpDeviceName/*bp10*/,
	LPD3DDEVICEDESC lpHWDesc/*bp14*/,
	LPD3DDEVICEDESC lpHELDesc/*bp18*/,
	LPVOID lpContext/*bp1c*/
) {
	struct {
		struct t_directx_20 *local_53;
		struct t_aa0 *local_52;
		HRESULT local_51;
		char local_50[200];
	} lolo;

	lolo.local_51 = 0;//D3DENUMRET_CANCEL
	//-- --
	lolo.local_51 = 1;//D3DENUMRET_OK
	if(lpGUID) {
		//-- --
		C_00677272(""/*00DB2BC0*/, lpDeviceName, lolo.local_50);//directx:concatenate strings?
		dx_dbg_puts(lolo.local_50);
		C_00677272("  ", lpDeviceDescription, lolo.local_50);//directx:concatenate strings?
		dx_dbg_puts(lolo.local_50);
		//-- --
		lolo.local_52 = C_0067658A(lpContext);
		if(lolo.local_52) {
			lolo.local_53 = C_00677569();//directx:allocate "struct t_directx_20"[D3D]
			if(lolo.local_53) {
				lolo.local_53->f_00 = *lpGUID;
				lolo.local_53->f_10 = mem_strdup(lpDeviceName);
				lolo.local_53->f_14 = mem_strdup(lpDeviceDescription);
				lolo.local_53->lpD3DHWDeviceDesc = (LPD3DDEVICEDESC)mem_memdup(lpHWDesc->dwSize, lpHWDesc);
				lolo.local_53->lpD3DSWDeviceDesc = (LPD3DDEVICEDESC)mem_memdup(lpHELDesc->dwSize, lpHELDesc);
				C_00677612(lolo.local_53, lolo.local_52);//add "struct t_directx_20" to list?[D3D]
			}
		}
	}

	return lolo.local_51;
}

int C_006777A2(int bp08, LPD3DDEVICEDESC bp0c) {
	int dwResult;

	dwResult = 0;
	if(bp0c->dwFlags && (bp0c->dwFlags & bp08))
		dwResult = 1;

	return dwResult;
}

//check color model against t_aa0::f_994[HEL only]
int C_006777D1(LPD3DDEVICEDESC bp08, struct t_aa0 *bp0c) {
	int dwResult;

	dwResult = 0;
	if(C_006777A2(D3DDD_COLORMODEL/*1*/, bp08)) {
		switch(bp08->dcmColorModel) {
			case D3DCOLOR_MONO://1
				if(!bp0c->f_994)
					dwResult = 1;
			break;
			case D3DCOLOR_RGB://2
				if(bp0c->f_994)
					dwResult = 1;
			break;
		}//end switch
	}

	return dwResult;
}

//called on "D3D device list"(callback)
int C_00677836(struct t_directx_20 *bp08, struct t_directx_20 **bp0c) {
	struct {
		LPD3DDEVICEDESC lpHWDesc;//local_5
		LPD3DDEVICEDESC lpHELDesc;//local_4
		int dwValid;//local_3
		int dwTryNext;//local_2
		struct t_aa0 *local_1;
	} lolo;

	lolo.dwTryNext = 1;
	lolo.dwValid = 0;
	lolo.local_1 = C_00676578();
	if(lolo.local_1) {
		lolo.lpHWDesc = bp08->lpD3DHWDeviceDesc;
		lolo.lpHELDesc = bp08->lpD3DSWDeviceDesc;
		if(lolo.local_1->f_988) {//else 0067789C
			//sw[emulation]
			if(lolo.lpHWDesc->dwFlags == 0 && C_006777D1(lolo.lpHELDesc, lolo.local_1))
				lolo.dwValid = 1;
		} else {
			//hw
			if(lolo.lpHWDesc->dwFlags)
				lolo.dwValid = 1;
		}
		if(lolo.dwValid) {
			*bp0c = bp08;
			lolo.dwTryNext = 0;
		}
	}

	return lolo.dwTryNext;
}

//directx:get DDSurface?
LPDIRECTDRAWSURFACE C_006778C8(int bp08) {
	struct {
		LPDIRECTDRAWSURFACE local_2;
		struct t_aa0 *local_1;
	}lolo;

	lolo.local_2 = 0;
	lolo.local_1 = C_00676578();
	if(lolo.local_1)
		lolo.local_2 = lolo.local_1->f_07c[bp08];

	return lolo.local_2;
}

//get some IDirectDrawSurface object[for Direct3DDevice{2} creation]?
LPDIRECTDRAWSURFACE C_006778F7(struct t_aa0 *bp08) {
	struct {
		int local_2;
		LPDIRECTDRAWSURFACE local_1;
	}lolo;

	if(bp08->f_960 > 1)
		lolo.local_2 = 1;
	else
		lolo.local_2 = 0;
	lolo.local_1 = bp08->f_07c[lolo.local_2];

	return lolo.local_1;
}

//[local]
LPDIRECT3DDEVICE C_0067792D(LPDIRECTDRAWSURFACE bp08, GUID &bp0c) {
	LPDIRECT3DDEVICE local_1;

	local_1 = 0;
	if(dx_dbg_Try(bp08->QueryInterface(bp0c, (void **)&local_1), __FF7FILE__, 0x443)) {
		;//success
	} else {
		local_1 = 0;
	}

	return local_1;
}

//[local]Create the IDirect3DDevice?
int C_00677972(GUID &bp08, struct t_aa0 *bp0c) {
	bp0c->lpD3DDevice = C_0067792D(C_006778F7(bp0c), bp08);

	return (bp0c->lpD3DDevice != 0);
}

//[local]
LPDIRECT3DDEVICE2 C_006779AA(GUID &bp08, struct t_aa0 *bp0c) {
	LPDIRECT3DDEVICE2 lpD3DDevice2;

	lpD3DDevice2 = 0;
	if(dx_dbg_Try(bp0c->lpD3D2->CreateDevice(bp08, C_006778F7(bp0c), &lpD3DDevice2), __FF7FILE__, 0x45b)) {
		;//success
	} else {
		lpD3DDevice2 = 0;
	}

	return lpD3DDevice2;
}

//[local]Create the IDirect3DDevice2?
int C_00677A09(GUID &bp08, struct t_aa0 *bp0c) {
	bp0c->lpD3DDevice2 = C_006779AA(bp08, bp0c);

	return (bp0c->lpD3DDevice2 != 0);
}

////////////////////////////////////////
//
////////////////////////////////////////

//directx:alloc "struct tD3DTextureInfo"
struct tD3DTextureInfo *C_00677A38() {
//struct tTextureInfo *C_00677A38() {
	struct tD3DTextureInfo *local_1;

	local_1 = (struct tD3DTextureInfo *)mem_calloc(1, sizeof(struct tD3DTextureInfo), __FF7FILE__, 0x472);

	return /*(struct tTextureInfo *)*/local_1;
}

//(callback)[for "struct t_aa0::f_2c8"]destroy list element
void C_00677A5F(struct tD3DTextureInfo *bp08) {
	if(bp08) {
		mem_free(bp08->f_80, __FF7FILE__, 0x47b);
		mem_free(bp08, __FF7FILE__, 0x47c);
	}
}

//(callback)[for "struct t_aa0::f_2c8"]compare elements for sort
int C_00677A9C(struct tD3DTextureInfo *bp08, struct tD3DTextureInfo *bp0c) {
	int dwResult;

	dwResult = 0;
	if(bp08->dwBitsPerPixel == bp0c->dwBitsPerPixel) {//else 00677AEC
		if(bp08->dwAlphaBitCount == bp0c->dwAlphaBitCount)
			dwResult = 0;
		else if(bp08->dwAlphaBitCount < bp0c->dwAlphaBitCount)
			dwResult = -1;
		else
			dwResult = 1;
	} else {
		if(bp08->dwBitsPerPixel < bp0c->dwBitsPerPixel)
			dwResult = -1;
		else
			dwResult = 1;
	}

	return dwResult;
}

//graphicx.directx:add "struct tD3DTextureInfo" to list
void C_00677B11(struct tD3DTextureInfo *bp08, struct t_aa0 *bp0c) {
	if(bp0c->f_2c8 == 0)
		bp0c->f_2c8 = C_0069B0B0((void (*)(void *))C_00677A5F);//list:create list[2]?
	C_0069B56D((int (*)(void *, void *))C_00677A9C, bp08, bp0c->f_2c8);//list:insert element+sort?
}

//for "IDirect3DDevice::EnumTextureFormats"[callback]
HRESULT CALLBACK C_00677B53(LPDDSURFACEDESC lpDdsd, LPVOID lpContext) {
	struct {
		struct tD3DTextureInfo *local_3;
		//
		struct tD3DTextureInfo *local_2;
		struct t_aa0 *local_1;
	} lolo;

	if(lpContext) {
		lolo.local_1 = C_0067658A(lpContext);
		if(lolo.local_1) {
			lolo.local_2 = (lolo.local_3 = C_00677A38());//graphicx.directx:alloc "struct tD3DTextureInfo"
			if(lolo.local_2) {//else 00677BC6
				lolo.local_2->f_80 = (LPDDSURFACEDESC)mem_memdup(lpDdsd->dwSize, lpDdsd);
				C_00685FF0(&(lpDdsd->ddpfPixelFormat), (struct tTextureInfo *)lolo.local_2);//dx_graph:init "struct tTextureInfo"?
				C_00677B11(lolo.local_2, lolo.local_1);//graphicx.directx:add "struct tD3DTextureInfo" to list
			}
			lolo.local_2 = 0;
		}
	}

	return 1;
}

//(callback)[for "struct t_aa0::f_2c8"]display element
int C_00677BD8(struct tD3DTextureInfo *bp08, void **_p0c) {
	struct {
		char local_51[200];
		int local_1;
	}lolo;

	lolo.local_1 = 1;
	if(bp08) {
		sprintf(lolo.local_51, "  PALETTE %d BITS %d RGBA %d:%d:%d:%d \n",
			bp08->dwUsePalette,
			bp08->dwBitsPerPixel,
			bp08->dwRedBitCount,
			bp08->dwGreenBitCount,
			bp08->dwBlueBitCount,
			bp08->dwAlphaBitCount
		);
		dx_dbg_puts(lolo.local_51);
	}

	return lolo.local_1;
}

////////////////////////////////////////
//
////////////////////////////////////////

//is z-buffer depth valid?
int C_00677C42(unsigned dwDepth/*bp08*/, int dwDeviceZBufferBitDepth/*bp0c*/) {
	int dwResult;

	dwResult = 0;
	switch(dwDepth) {
		case 8: if(dwDeviceZBufferBitDepth & DDBD_8/*0x800*/) dwResult = 1; break;
		case 16: if(dwDeviceZBufferBitDepth & DDBD_16/*0x400*/) dwResult = 1; break;
		case 24: if(dwDeviceZBufferBitDepth & DDBD_24/*0x200*/) dwResult = 1; break;
		case 32: if(dwDeviceZBufferBitDepth & DDBD_32/*0x100*/) dwResult = 1; break;
	}//end switch

	return dwResult;
}

//directx:get valid z-buffer depth
int C_00677CFF(int dwDeviceZBufferBitDepth/*bp08*/) {
	struct {
		int i;//local_2
		unsigned dwDepth;//local_1
	}lolo;

	lolo.i = 0;
	do {
		//D_0090D268[] should be declared here?
		lolo.dwDepth = D_0090D268[lolo.i];
		if(C_00677C42(lolo.dwDepth, dwDeviceZBufferBitDepth))//is z-buffer depth valid?
			break;
		lolo.i ++;
	} while(lolo.dwDepth > 0);

	return lolo.dwDepth;
}

//init/clean D3DDEVICEDESC
void C_00677D45(LPD3DDEVICEDESC bp08) {
	memset(bp08, 0, sizeof(D3DDEVICEDESC));
	bp08->dwSize = sizeof(D3DDEVICEDESC);//0xcc
	bp08->dpcTriCaps.dwSize = sizeof(D3DPRIMCAPS);//0x38
	bp08->dpcLineCaps.dwSize = sizeof(D3DPRIMCAPS);//0x38
	bp08->dtcTransformCaps.dwSize = sizeof(D3DTRANSFORMCAPS);//8
	bp08->dlcLightingCaps.dwSize = sizeof(D3DLIGHTINGCAPS);//0x10
}

//init/clean DDSURFACEDESC
void C_00677D89(LPDDSURFACEDESC bp08) {
	memset(bp08, 0, sizeof(DDSURFACEDESC));
	bp08->dwSize = sizeof(DDSURFACEDESC);//0x6c
	bp08->ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);//0x20
}

//GRAPHIC_0_00:Start
int C_00677DAF(struct t_aa0 *_p08) {
	return 1;
}

//GRAPHIC_0_04:Stop
void C_00677DB9(struct t_aa0 *_p08) {
}

//graphic related init?
int C_00677DBE(struct t_aa0 *bp08) {
	struct {
		int i_1;//local_7
		int dw3d2d_maxZ;//local_6
		int dw3d2d_maxIndexes;//local_5
		int dw3d2d_maxNodes;//local_4
		int i_0;//local_3
		struct tStack *local_2;
		int local_1;
	} lolo;

	lolo.local_1 = 0;
	if(bp08) {
		bp08->f_2e8 = C_0069B0B0((void (*)(void *))C_006A21B0);//list:create list[2]?
		bp08->f_944 = C_0068AB84(bp08);//dx_rendi:init?
		C_0068B518(bp08);//dx_rendi:create global 5 "struct tRenderState" objects?
		C_006A239F(bp08);//dx_rend:init some global objects
		bp08->f_794 = C_00685128();//dx_stat:init structure(size 0xfc)?
		bp08->f_798 = C_00685128();//dx_stat:init structure(size 0xfc)?
		C_006600F2(sizeof(struct t_global_fc), bp08->f_798);
		bp08->f_914 = C_006A908C((void (*)(void *))C_00682B18);//file.registry:create?

		dx_dbg_puts("MATRIX INITIALIZE \n");
		//-- create 2 stacks of 0x20 D3DMATRIX --
		if(bp08->f_998 > 0) {//else 00677F2A
			lolo.local_2 = C_006A2924(bp08->f_998);//stack:create
			if(lolo.local_2) {//else 00677ED4
				bp08->f_2f4 = lolo.local_2;
				for(lolo.i_0 = 0; lolo.i_0 < lolo.local_2->f_00; lolo.i_0 ++)
					lolo.local_2->f_08[lolo.i_0] = dx_mat_D3DMATRIX_alloc();
			}
			//-- --
			lolo.local_2 = C_006A2924(bp08->f_998);//stack:create
			if(lolo.local_2) {//else 00677F2A
				bp08->f_2f8 = lolo.local_2;
				for(lolo.i_0 = 0; lolo.i_0 < lolo.local_2->f_00; lolo.i_0 ++)
					lolo.local_2->f_08[lolo.i_0] = dx_mat_D3DMATRIX_alloc();
			}
		}
		//-- create view matrix --
		bp08->f_2fc = dx_mat_D3DMATRIX_alloc();
		//-- --
		lolo.dw3d2d_maxNodes = 0x800;
		lolo.dw3d2d_maxZ = 0x10000;
		lolo.dw3d2d_maxIndexes = 0x200;
		bp08->f_920 = C_006654FB(lolo.dw3d2d_maxNodes, lolo.dw3d2d_maxZ, lolo.dw3d2d_maxIndexes);//dx_3d2d:init?
		bp08->f_300 = C_0068F7EA(0x200);//instance:init
		bp08->f_910 = C_00670DA4(0x32, 0x100, 0x32, 0x100, bp08);//dx_sfx:alloc "struct t_dx_sfx_70 *"
		//-- create a stack of 20 "struct MATRIX" --
		bp08->f_918 = C_006A2924(20);//stack:create
		if(bp08->f_918) {//else 0067803E
			for(lolo.i_1 = 0; lolo.i_1 < bp08->f_918->f_00; lolo.i_1 ++) {
				bp08->f_918->f_08[lolo.i_1] = mem_calloc(1, sizeof(struct MATRIX), __FF7FILE__, 0x5a0);
				if(bp08->f_918->f_08[lolo.i_1])
					C_00661939((struct MATRIX *)bp08->f_918->f_08[lolo.i_1]);//psx:identity
			}//end for
		}
		//-- --
		TS_getCPUTimeStamp(&(bp08->f_050));
		bp08->f_938 = C_006A2823(100);//dx_rend:"transparent" heap init
		lolo.local_1 = 1;
	}

	return lolo.local_1;
}

//graphic driver:START?
int C_0067806E(struct t_aa0 *bp08) {
	struct {
		struct fBGRA bp_870;
		struct t_f0 *bp_860;
		D3DVIEWPORT2 bp_85c;
		D3DVIEWPORT bp_830;
		D3DDEVICEDESC bp_804;//size 0xcc;
		D3DDEVICEDESC bp_738;//size 0xcc;
		DDSURFACEDESC bp_66c;
		char bp_600[200];
		DDSURFACEDESC bp_538;
		int dwZBufferSysMem;//bp_4cc
		int dwZBufferUseRequestedDepth;//bp_4c8
		int bp_4c4;
		LPDIRECTDRAWSURFACE bp_4c0;
		int dwDeviceZBufferBitDepth;//bp_4bc
		struct t_directx_20 *bp_4b8;
		void *bp_4b4;
		DDSURFACEDESC bp_4b0;
		int i;//bp_444
		DDSCAPS bp_440;
		DDSCAPS bp_43c;
		int bp_438;
		DDSURFACEDESC bp_434;
		DDSCAPS bp_3c8;
		unsigned long bp_3c4;
		unsigned long bp_3c0;
		DDSCAPS bp_3bc;
		DDCAPS bp_3b8;//size 0x16c(should be DDCAPS_DX5)
		LPDIRECTDRAW2 lpDD2;//bp_24c
		DDCAPS bp_248;//size 0x16c(should be DDCAPS_DX5)
		LPDIRECTDRAW lpDD;//bp_0dc
		LPDIRECTDRAW lpDD_bis;//bp_0d8
		struct t_f0 *(*bp_0d4)(struct t_aa0 *);
		LPGUID lpGUID;//bp_0d0
		int dwSuccess;//bp_0cc
		char bp_0c8[200];
	} lolo;

	dx_dbg_puts("INITIALIZE DD/D3D START \n");
	lolo.dwSuccess = 0;
	if(bp08) {//else 00679617
		switch(bp08->f_a60) {
			case 0://Direct3D
				bp08->f_934 = C_006AA080(bp08);
				bp08->f_a68.f_0c = 2|1;//DirectDraw+Direct3D
			break;
			case 1://Soft renderer
				bp08->f_934 = C_006A9DF0(bp08);
				bp08->f_a68.f_0c = 1;//DirectDraw
				bp08->f_97c = 0;
			break;
			case 2://"Custom" -- calls "new_dll_graphics_driver" if possible
				lolo.bp_0d4 = (struct t_f0 *(*)(struct t_aa0 *))bp08->f_a68.f_20;
				if(lolo.bp_0d4) {
					bp08->f_934 = lolo.bp_0d4(bp08);
					lolo.dwSuccess = 1;
				}
			break;
			case 3://OpenGL
				bp08->f_934 = C_006A9B60(bp08);
				bp08->f_97c = 0;
				lolo.dwSuccess = 1;
			break;
			default:
				return 0;
		}//end switch
		if(bp08->f_934) {
			;//success
		} else {
			return 0;
		}
		//-- force fullscreen when DD_GUID is set --
		if(!bp08->f_968)
			bp08->dwIsFullScreen = 1;//flag "full"?
		//====----.................----===
		//====---- DirectDraw init ----====
		//====----.................----===
		if(bp08->f_a68.f_0c & 1) {//else 00678DE4
			lolo.lpGUID = 0;
			//-- enumerate --
			if(dx_dbg_Try(DirectDrawEnumerate(C_00677341, C_00676582(bp08)), __FF7FILE__, 0x603)) {
				if(!bp08->f_968) {//else 00678246
					if(bp08->f_068 && bp08->f_068->dwCount > 0)
						lolo.lpGUID = (LPGUID)bp08->f_068->pHead->pData;
					else
						bp08->f_968 = 1;
				}
			}
			//-- create a secondary instance --
			//(debug in fullscreen mode? Anyway, this stuff is not used)
			if(!bp08->f_968) {
				if(bp08->dwIsFullScreen) {
					if(dx_dbg_Try(DirectDrawCreate(0, &(bp08->f_248), 0), __FF7FILE__, 0x61c)) {//else 00678369
						lolo.lpDD_bis = bp08->f_248;
						C_00677D89(&(bp08->f_250));//init/clean DDSURFACEDESC
						if(dx_dbg_Try(lolo.lpDD_bis->GetDisplayMode(&(bp08->f_250)), __FF7FILE__, 0x624))
							bp08->f_24c = 1;
						if(dx_dbg_Try(lolo.lpDD_bis->SetCooperativeLevel(bp08->hWnd, DDSCL_NORMAL), __FF7FILE__, 0x629))
							dx_dbg_Try(lolo.lpDD_bis->SetDisplayMode(bp08->dwDisplayWidth, bp08->dwDisplayHeight, bp08->dwDisplayBPP), __FF7FILE__, 0x62b);
					}
				}
			}
			//-- create main instance --
			if(dx_dbg_Try(DirectDrawCreate(lolo.lpGUID, &(bp08->lpDD), 0), __FF7FILE__, 0x634)) {//else 00678DE4
				lolo.lpDD = bp08->lpDD;
				//-- fullscreen --
				if(bp08->dwIsFullScreen) {//else 00678402
					C_00677D89(&(bp08->f_1dc));//init/clean DDSURFACEDESC
					if(dx_dbg_Try(lolo.lpDD->GetDisplayMode(&(bp08->f_1dc)), __FF7FILE__, 0x641))
						bp08->f_1d8 = 1;
				}
				//-- --
				memset(&lolo.bp_3b8, 0, sizeof(DDCAPS));//0x16c
				memset(&lolo.bp_248, 0, sizeof(DDCAPS));//0x16c
				lolo.bp_3b8.dwSize = sizeof(DDCAPS);//0x16c
				lolo.bp_248.dwSize = sizeof(DDCAPS);//0x16c
				if(dx_dbg_Try(bp08->lpDD->GetCaps(&lolo.bp_3b8, &lolo.bp_248), __FF7FILE__, 0x64e)) {//else 006784DB
					bp08->f_4bc = lolo.bp_3b8;//size 0x16c
					bp08->f_628 = lolo.bp_248;//size 0x16c
					if(bp08->f_948) {//else 006784DB
						dx_dbg_puts("HAL \n");
						C_0067E10F(&lolo.bp_3b8);
						dx_dbg_puts("HEL \n");
						C_0067E10F(&lolo.bp_248);
					}
				}
				//--- "DIRECT DRAW 2" ---
				lolo.lpDD2 = 0;
				if(dx_dbg_Try(lolo.lpDD->QueryInterface(IID_IDirectDraw2, (void **)&(bp08->lpDD2)), __FF7FILE__, 0x65f)) {
					lolo.lpDD2 = bp08->lpDD2;
					dx_dbg_puts("DIRECT DRAW 2 \n");
				}
				if(lolo.lpDD2 && !(lolo.bp_3b8.dwCaps & DDCAPS_NOHARDWARE)) {//else 006785C8
					lolo.bp_3bc.dwCaps = DDSCAPS_OFFSCREENPLAIN;//0x00000040l;
					if(dx_dbg_Try(lolo.lpDD2->GetAvailableVidMem(&lolo.bp_3bc, &lolo.bp_3c0, &lolo.bp_3c4), __FF7FILE__, 0x66d)) {//else 006785C8
						sprintf(lolo.bp_0c8, "TOTAL %d FREE %d \n", lolo.bp_3c0, lolo.bp_3c4);
						dx_dbg_puts(lolo.bp_0c8);
					}
				}
				//--- ---
				dx_dbg_Try(lolo.lpDD->EnumDisplayModes(0, 0, C_00676582(bp08), C_00677446), __FF7FILE__, 0x67b);
				//--- ---
				if(dx_dbg_Try(lolo.lpDD->QueryInterface(IID_IDirect3D, (void **)&(bp08->lpD3D)), __FF7FILE__, 0x687))
					dx_dbg_Try(bp08->lpD3D->EnumDevices(C_00677655, C_00676582(bp08)), __FF7FILE__, 0x689);
				if(0);
				if(0);
//00678677
				if(bp08->dwIsFullScreen) {//else 0067872E
					//-- fullscreen --
					if(bp08->f_070 <= 0)
						dx_dbg_puts("NO REQUESTED DISPLAY MODES SUPPORTED \n");
					if(dx_dbg_Try(lolo.lpDD->SetCooperativeLevel(bp08->hWnd, DDSCL_EXCLUSIVE|DDSCL_FULLSCREEN), __FF7FILE__, 0x6a2)) {//else 0067872C
						dx_dbg_puts("EXCLUSIVE MODE \n");
						if(dx_dbg_Try(lolo.lpDD->SetDisplayMode(bp08->dwDisplayWidth, bp08->dwDisplayHeight, bp08->dwDisplayBPP), __FF7FILE__, 0x6b1)) {
							;//
						} else {
							return 0;
						}
					}
//0067872C	goto 0067875C
				} else {
					//-- windowed --
					dx_dbg_Try(lolo.lpDD->SetCooperativeLevel(bp08->hWnd, DDSCL_NORMAL), __FF7FILE__, 0x6c0);
				}
//0067875C
				if(lolo.bp_3b8.dwCaps & DDCAPS_NOHARDWARE) {
					dx_dbg_puts("DIRECT DRAW: NO HARDWARE \n");
					bp08->f_96c = 1;
				}
				memset(&lolo.bp_3c8, 0, sizeof(DDSCAPS));
				C_00677D89(&lolo.bp_434);//init/clean DDSURFACEDESC
				lolo.bp_434.dwFlags = DDSD_CAPS;
				if(bp08->f_960 <= 0)
					bp08->f_960 = 1;
				if(bp08->f_960 > 3)
					bp08->f_960 = 3;
				lolo.bp_434.dwWidth = bp08->dwDisplayWidth;
				lolo.bp_434.dwHeight = bp08->dwDisplayHeight;
				if(bp08->dwIsFullScreen) {//else 0067882D
					if(bp08->f_960 > 1) {
						lolo.bp_434.dwFlags |= DDSD_BACKBUFFERCOUNT;
						lolo.bp_434.ddsCaps.dwCaps |= DDSCAPS_FLIP|DDSCAPS_COMPLEX;//0x18
					}
				} else {
					lolo.bp_434.ddsCaps.dwCaps |= DDSCAPS_FRONTBUFFER;
				}
				lolo.bp_434.ddsCaps.dwCaps |= DDSCAPS_PRIMARYSURFACE;
				if(0) {//else 006788C0
					lolo.bp_438 = 0;
					if(bp08->f_4bc.ddsCaps.dwCaps & DDSCAPS_VIDEOMEMORY)
						lolo.bp_438 = 1;
					if(bp08->f_96c)
						lolo.bp_434.ddsCaps.dwCaps |= DDSCAPS_SYSTEMMEMORY;
					else if(lolo.bp_438)
						lolo.bp_434.ddsCaps.dwCaps |= DDSCAPS_VIDEOMEMORY;
					else
						lolo.bp_434.ddsCaps.dwCaps |= DDSCAPS_SYSTEMMEMORY;
				} else {
					if(bp08->f_96c)
						lolo.bp_434.ddsCaps.dwCaps |= DDSCAPS_SYSTEMMEMORY;
					else
						lolo.bp_434.ddsCaps.dwCaps |= DDSCAPS_VIDEOMEMORY;
				}
				if(bp08->f_97c)
					lolo.bp_434.ddsCaps.dwCaps |= DDSCAPS_3DDEVICE;
				lolo.bp_434.dwBackBufferCount = bp08->f_960 - 1;
				if(dx_dbg_Try(lolo.lpDD->CreateSurface(&lolo.bp_434, &(bp08->f_07c[0]), 0), __FF7FILE__, 0x722)) {//else 00678DE4
					if(bp08->f_948) {
						dx_dbg_puts("DD FRONT SURFACE \n");
						bp08->f_07c[0]->GetCaps(&lolo.bp_43c);
						C_0067DF84(&lolo.bp_43c);
					}
					C_00677D89(&(bp08->f_088[0]));//init/clean DDSURFACEDESC
					dx_dbg_Try(bp08->f_07c[0]->GetSurfaceDesc(&(bp08->f_088[0])), __FF7FILE__, 0x733);
					if(bp08->dwIsFullScreen) {//else 00678B58
						//--- fullscreen ---
						for(lolo.i = 1; lolo.i < bp08->f_960; lolo.i ++) {
							lolo.bp_3c8.dwCaps = DDSCAPS_BACKBUFFER;//4
							if(dx_dbg_Try(bp08->f_07c[0]->GetAttachedSurface(&lolo.bp_3c8, &(bp08->f_07c[lolo.i])), __FF7FILE__, 0x73f)) {//else 00678B42
								if(bp08->f_948) {
									dx_dbg_puts("DD BACK SURFACE \n");
									bp08->f_07c[lolo.i]->GetCaps(&lolo.bp_440);
									C_0067DF84(&lolo.bp_440);
								}
								C_00679FE9(bp08->f_978, bp08->f_07c[lolo.i]);//directx:calls "IDirectDrawSurface::SetColorKey"
								C_00677D89(&(bp08->f_088[lolo.i]));//init/clean DDSURFACEDESC
								dx_dbg_Try(bp08->f_07c[lolo.i]->GetSurfaceDesc(&(bp08->f_088[lolo.i])), __FF7FILE__, 0x751);
								lolo.dwSuccess = 1;
							} else {
								lolo.dwSuccess = 0;
								break;
							}
						}
						//goto 00678DE4
					} else {
						//--- windowed ---
						//clipper
						if(
							dx_dbg_Try(lolo.lpDD->CreateClipper(0, &(bp08->f_1d4), 0), __FF7FILE__, 0x763) &&
							dx_dbg_Try(bp08->f_1d4->SetHWnd(0, bp08->hWnd), __FF7FILE__, 0x765)
						) dx_dbg_Try(bp08->f_07c[0]->SetClipper(bp08->f_1d4), __FF7FILE__, 0x768);
						//create back surface(s)
						memset(&lolo.bp_3c8.dwCaps, 0, sizeof(DDSCAPS));
						C_00677D89(&lolo.bp_4b0);//init/clean DDSURFACEDESC
						lolo.bp_4b0.dwFlags = DDSD_WIDTH|DDSD_HEIGHT|DDSD_CAPS;//7
						lolo.bp_4b0.dwWidth = bp08->dwDisplayWidth;
						lolo.bp_4b0.dwHeight = bp08->dwDisplayHeight;
						lolo.bp_4b0.ddsCaps.dwCaps |= DDSCAPS_OFFSCREENPLAIN;
						if(bp08->f_97c)
							lolo.bp_4b0.ddsCaps.dwCaps |= DDSCAPS_3DDEVICE;
						if(bp08->f_970)
							lolo.bp_4b0.ddsCaps.dwCaps |= DDSCAPS_SYSTEMMEMORY;
						else
							lolo.bp_4b0.ddsCaps.dwCaps |= DDSCAPS_VIDEOMEMORY;
						for(lolo.i = 1; lolo.i < bp08->f_960; lolo.i ++) {
							if(dx_dbg_Try(lolo.lpDD->CreateSurface(&lolo.bp_4b0, &(bp08->f_07c[lolo.i]), 0), __FF7FILE__, 0x78c)) {//else 00678DD3
								//note: why set clipper to f_07c[0] again?
								if(dx_dbg_Try(bp08->f_07c[0]->SetClipper(bp08->f_1d4), __FF7FILE__, 0x78f)) {//else 00678DC5
									C_00677D89(&(bp08->f_088[lolo.i]));//init/clean DDSURFACEDESC
									dx_dbg_Try(bp08->f_07c[lolo.i]->GetSurfaceDesc(&(bp08->f_088[lolo.i])), __FF7FILE__, 0x792);
									C_00679FE9(bp08->f_978, bp08->f_07c[lolo.i]);//directx:calls "IDirectDrawSurface::SetColorKey"
									lolo.dwSuccess = 1;
								} else {
									lolo.dwSuccess = 0;
									break;
								}
							} else {
								lolo.dwSuccess = 0;
								break;
							}
						}//end for
					}
					//--- ---
				}//CreateSurface
			}//DirectDrawCreate
		}
//00678DE4
		//====----...............----====
		//====---- Direct3D init ----====
		//====----...............----====
		if(bp08->f_a68.f_0c & 2) {//else 00679469
			if(lolo.dwSuccess && bp08->f_97c) {//else 0067943B
				lolo.dwSuccess = 0;
				lolo.bp_4b4 = 0;
				C_0069B2F7((int (*)(void *, void **))C_00677836, &lolo.bp_4b4, bp08->f_2bc);//list:call function on all elements?
				if(lolo.bp_4b4) {//else 00679340
					lolo.dwSuccess = 1;
					lolo.bp_4b8 = (struct t_directx_20 *)lolo.bp_4b4;
					//-- [hw]Check if driver supports z-buffer --
					if(bp08->f_988 == 0) {
						lolo.dwDeviceZBufferBitDepth = lolo.bp_4b8->lpD3DHWDeviceDesc->dwDeviceZBufferBitDepth;
						if(lolo.dwDeviceZBufferBitDepth == 0)
							bp08->f_98c = 0;
					}
					//-- create && attach z-buffer --
					if(bp08->f_97c && bp08->f_98c) {//else 00679126
						lolo.dwSuccess = 0;
						//(looks like C_006778F7)
						if(bp08->f_960 > 1)
							lolo.bp_4c4 = 1;
						else
							lolo.bp_4c4 = 0;
						lolo.bp_4c0 = C_006778C8(lolo.bp_4c4);//directx:get DDSurface?
						if(lolo.bp_4c0) {//else 00679126
							C_00677D89(&lolo.bp_538);//init/clean DDSURFACEDESC
							lolo.bp_538.dwFlags = DDSD_ZBUFFERBITDEPTH|DDSD_WIDTH|DDSD_HEIGHT|DDSD_CAPS;//7
							lolo.bp_538.dwWidth = bp08->dwDisplayWidth;
							lolo.bp_538.dwHeight = bp08->dwDisplayHeight;
							lolo.bp_538.ddsCaps.dwCaps |= DDSCAPS_ZBUFFER;//0x00020000
							if(bp08->f_988) {
								//sw[emulation]
								lolo.dwDeviceZBufferBitDepth = lolo.bp_4b8->lpD3DSWDeviceDesc->dwDeviceZBufferBitDepth;
								lolo.dwZBufferSysMem = 1;
							} else {
								//hw
								lolo.dwDeviceZBufferBitDepth = lolo.bp_4b8->lpD3DHWDeviceDesc->dwDeviceZBufferBitDepth;
								lolo.dwZBufferSysMem = 0;
							}
							lolo.dwZBufferUseRequestedDepth = 0;
							if(C_00677C42(bp08->f_990, lolo.dwDeviceZBufferBitDepth))//is z-buffer depth valid?
								lolo.dwZBufferUseRequestedDepth = 1;
							if(lolo.dwZBufferUseRequestedDepth)
								lolo.bp_538.dwZBufferBitDepth = bp08->f_990;
							else
								lolo.bp_538.dwZBufferBitDepth = C_00677CFF(lolo.dwDeviceZBufferBitDepth);//directx:get valid z-buffer depth
							if(lolo.dwZBufferSysMem)
								lolo.bp_538.ddsCaps.dwCaps |= DDSCAPS_SYSTEMMEMORY;
							else
								lolo.bp_538.ddsCaps.dwCaps |= DDSCAPS_VIDEOMEMORY;
							if(
								dx_dbg_Try(bp08->lpDD->CreateSurface(&lolo.bp_538, &(bp08->f_1cc), 0), __FF7FILE__, 0x816) &&
								dx_dbg_Try(lolo.bp_4c0->AddAttachedSurface(bp08->f_1cc), __FF7FILE__, 0x818)
							) {//else 00679126
								//D_0090D280[] should be declared here?
								C_00677D89(&lolo.bp_66c);//init/clean DDSURFACEDESC
								dx_dbg_Try(bp08->f_1cc->GetSurfaceDesc(&lolo.bp_66c), __FF7FILE__, 0x826);
								sprintf(lolo.bp_600, "%d-BIT Z BUFFER CREATED IN %s \n", lolo.bp_66c.dwZBufferBitDepth, D_0090D280[lolo.dwZBufferSysMem]);
								dx_dbg_puts(lolo.bp_600);
								lolo.dwSuccess = 1;
							}
						}
					}
//00679126
					//-- create IDirect3DDevice --
					if(lolo.dwSuccess && C_00677972(lolo.bp_4b8->f_00, bp08)) {//else 006792D6
						C_00677D45(&lolo.bp_804);//init/clean D3DDEVICEDESC
						C_00677D45(&lolo.bp_738);//init/clean D3DDEVICEDESC
						if(dx_dbg_Try(bp08->lpD3DDevice->GetCaps(&lolo.bp_804, &lolo.bp_738), __FF7FILE__, 0x83e)) {//else 0067924C
							bp08->f_324 = lolo.bp_804;//0xcc
							bp08->f_3f0 = lolo.bp_738;//0xcc
							dx_dbg_puts("HAL \n");
							C_0067F149(bp08->f_948, &lolo.bp_804, &(bp08->f_304), &(bp08->f_30c));//d3d:display device desc?
							dx_dbg_puts("HEL \n");
							C_0067F149(bp08->f_948, &lolo.bp_738, &(bp08->f_314), &(bp08->f_31c));//d3d:display device desc?
						}
//0067924C
						//----
						//note: there is a problem in D3D/HW mode
						// when palletized surfaces are not availables.
						// This is obvious with text, which is always
						// displayed with the same grey palette.
						// Setting NVIDIA FIX on seems to fix the problem.
						//----
						lolo.dwSuccess = 0;
						if(dx_dbg_Try(bp08->lpD3DDevice->EnumTextureFormats(C_00677B53, C_00676582(bp08)), __FF7FILE__, 0x84c)) {//else 006792D6
							dx_dbg_puts("TEXTURE FORMATS: \n");
							C_0069B361((int (*)(void *, void **))C_00677BD8, 0, bp08->f_2c8);//list: call function on each element?
							bp08->f_2cc = lolo.bp_4b8;
							lolo.dwSuccess = 1;
						}
					}
//006792D6
					//-- Create IDirect3D2/IDirect3DDevice2 --
					if(bp08->dwUseD3D2) {//else 00679340
						if(lolo.dwSuccess) {
							dx_dbg_puts("INITIALIZE D3D 2 \n");
							if(C_006A3332(bp08))//dx_rend5:initialize Direct3D2?
								lolo.dwSuccess = 1;
							else
								lolo.dwSuccess = 0;
						}
						if(lolo.dwSuccess)
							lolo.dwSuccess = C_00677A09(lolo.bp_4b8->f_00, bp08);//Create the IDirect3DDevice2?
					}
					//-- --
				}
//00679340
				if(lolo.dwSuccess == 0)
					return lolo.dwSuccess;
				//-- VIEWPORT INITIALIZE --
				dx_dbg_puts("VIEWPORT INITIALIZE \n");
				C_006A9252(bp08);//dx_view:init(1)?
				C_006A93FA(&lolo.bp_830, bp08);//dx_view:viewport reset(1)?
				C_006A9423(&lolo.bp_830, bp08);//dx_view:set something(1)?
				//-- material for bg --
				bp08->f_2d4 = C_0067A083(bp08);//dx_mat:create material?
				//-- VIEWPORT2 INITIALIZE --
				dx_dbg_puts("VIEWPORT 2 INITIALIZE \n");
				C_006A9506(bp08);//dx_view:init(2)?
				C_006A9683(&lolo.bp_85c, bp08);//dx_view:viewport reset(2)?
				C_006A96AC(&lolo.bp_85c, bp08);//dx_view:set something(2)?

				if(bp08->dwUseD3D2 && lolo.dwSuccess) {//else 0067943B
					if(C_006A33BA(1, 1, C_006778C8(1), bp08->lpD3DViewport2, bp08))//dx_rend5:set rendertarget/currentViewport
						lolo.dwSuccess = 1;
					else
						lolo.dwSuccess = 0;
				}
			}
//0067943B
			if(lolo.dwSuccess && (bp08->f_304.f_04 & 2))//has D3DPSHADECAPS_ALPHAGOURAUDBLEND//else 00679469
				bp08->f_a68.f_10 |= 1;
		}
		//====----.....----====
		//====---- *** ----====
		//====----.....----====
//00679469
		bp08->f_064 = lolo.dwSuccess;
		//-- lock unlock text --
		if(lolo.dwSuccess) {
			dx_dbg_puts("LOCK UNLOCK TEST \n");
			if(g_drv_lockSurface(4))//4 means "init buffer 1"?
				g_drv_unlockSurface(1);
		}
		//-- driver init? --
		if(lolo.dwSuccess) {//else 0067955F
			//-- palette related? --
			C_00686396(bp08->f_a44->red_table, bp08->f_a44->green_table, bp08->f_a44->blue_table, &(bp08->f_79c));//dx_graph:init "system" palette?
			bp08->f_a34 = &(bp08->f_a44->red_table[2]);
			bp08->f_a38 = &(bp08->f_a44->green_table[2]);
			bp08->f_a3c = &(bp08->f_a44->blue_table[2]);
			//-- call graphic driver's function _00?init --
			lolo.bp_860 = C_00666BBE(bp08);
			lolo.dwSuccess = lolo.bp_860->f_00(bp08);//Start
		}
		//-- --
		if(lolo.dwSuccess) {//else 006795EF
			lolo.bp_870.r = 0; lolo.bp_870.g = 0; lolo.bp_870.b = 0; lolo.bp_870.a = 1.0f;
			g_drv_viewport(0, 0, bp08->dwDisplayWidth, bp08->dwDisplayHeight, bp08);
			g_drv_clearColor(&lolo.bp_870, bp08);
			g_drv_clearAll(bp08);
			g_drv_flip(bp08);
			g_drv_clearAll(bp08);
		}
		//-- --
		if(lolo.dwSuccess)
			lolo.dwSuccess = C_00677DBE(bp08);//graphic related init?
		//-- --
		dx_dbg_puts("INITIALIZE DD/D3D END \n");
	}

	return lolo.dwSuccess;
}

//graphic related clean?
void C_00679633(struct t_aa0 *bp08) {
	struct {
		int local_3;
		struct tStack *local_2;
		int local_1;
	}lolo;

	C_006A27F4(bp08->f_938);//dx_rend:"transparent" heap clean
	C_006654BC(bp08->f_920);//dx_3d2d:clean?
	C_0068B4C7(bp08);//dx_rendi:destroy global 5 "struct tRenderState" objects?
	C_0068AAC0(bp08->f_944, bp08);//dx_rendi:clean?
	bp08->f_944 = 0;
	C_006A2631(bp08);//dx_rend:clean some global objects
	C_00685110(bp08->f_798);//dx_stat:clean?
	bp08->f_798 = 0;
	C_00685110(bp08->f_794);//dx_stat:clean?
	bp08->f_794 = 0;
	//-- stack of "struct MATRIX" --
	if(bp08->f_918) {
		for(lolo.local_1 = 0; lolo.local_1 < bp08->f_918->f_00; lolo.local_1 ++)
			mem_free(bp08->f_918->f_08[lolo.local_1], __FF7FILE__, 0x91c);
		C_006A28F0(bp08->f_918);//stack:destroy
	}
	//-- 2 stacks of D3DMATRIX --
	lolo.local_2 = bp08->f_2f8;
	if(lolo.local_2) {
		for(lolo.local_3 = 0; lolo.local_3 < lolo.local_2->f_00; lolo.local_3 ++)
			dx_mat_D3DMATRIX_free((LPD3DMATRIX)lolo.local_2->f_08[lolo.local_3]);
		C_006A28F0(lolo.local_2);//stack:destroy
	}

	lolo.local_2 = bp08->f_2f4;
	if(lolo.local_2) {
		for(lolo.local_3 = 0; lolo.local_3 < lolo.local_2->f_00; lolo.local_3 ++)
			dx_mat_D3DMATRIX_free((LPD3DMATRIX)lolo.local_2->f_08[lolo.local_3]);
		C_006A28F0(lolo.local_2);//stack:destroy
	}
	//-- --
	dx_mat_D3DMATRIX_free(bp08->f_2fc);
	C_0068F7BD(bp08->f_300);//instance:clean
	bp08->f_300 = 0;
	C_00670C97(bp08->f_910);//dx_sfx:clean some objects
	bp08->f_910 = 0;
	C_006A9060(bp08->f_914);//file.registry:clean?
	bp08->f_914 = 0;
	C_0069B131(&(bp08->f_2e8));//list:free list[3]?
}

//directx:graphic driver:STOP?
void C_00679864(struct t_aa0 *bp08) {
	struct {
		int i;//local_6
		struct t_f0 *local_5;
		struct fBGRA local_4;
	}lolo;

	dx_dbg_puts("UNINITIALIZE DD \n");
	if(bp08) {
		lolo.local_4.r = 0; lolo.local_4.g = 0; lolo.local_4.b = 0; lolo.local_4.a = 1.0f;
		g_drv_clearColor(&lolo.local_4, bp08);
		g_drv_clearAll(bp08);
		g_drv_flip(bp08);
		g_drv_clearAll(bp08);
		C_00679633(bp08);//graphic related clean?
		//-- call gfx driver's function _04?cleanup --
		lolo.local_5 = C_00666BBE(bp08);
		lolo.local_5->f_04(bp08);//Stop
		//-- --
		if(bp08->f_968 && bp08->dwIsFullScreen && bp08->lpDD)
			bp08->lpDD->FlipToGDISurface();
		C_006A3280(bp08);//dx_rend5:clean
		C_0067A067(&(bp08->f_2d4));//dx_mat:release material?
		C_006A91F0(bp08);//dx_view:clean(1)?
		RELEASE(bp08->lpD3DDevice);
		RELEASE(bp08->lpD3D);
		RELEASE(bp08->f_1cc);
		RELEASE_BIS(bp08->f_1d0, __FF7FILE__, 0x9ad);
		if(bp08->dwIsFullScreen) {
			RELEASE_BIS(bp08->f_07c[0], __FF7FILE__, 0x9bd);
		} else {
			for(lolo.i = bp08->f_960 - 1; lolo.i >= 0; lolo.i --)
				RELEASE_BIS(bp08->f_07c[lolo.i], __FF7FILE__, 0x9cc);
		}
		RELEASE_BIS(bp08->lpDD2, __FF7FILE__, 0x9db);
		if(bp08->f_1d8 && bp08->lpDD) {
			dx_dbg_Try(bp08->lpDD->SetCooperativeLevel(bp08->hWnd, DDSCL_NORMAL), __FF7FILE__, 0x9e8);
			dx_dbg_Try(bp08->lpDD->RestoreDisplayMode(), __FF7FILE__, 0x9f1);
			bp08->f_1d8 = 0;
		}
		RELEASE(bp08->lpDD);
		//-- --
		if(bp08->f_248) {
			//-- --
			if(bp08->f_24c) {
				dx_dbg_Try(bp08->f_248->SetCooperativeLevel(bp08->hWnd, DDSCL_NORMAL), __FF7FILE__, 0xa07);
				dx_dbg_Try(bp08->f_248->RestoreDisplayMode(), __FF7FILE__, 0xa10);
				bp08->f_24c = 0;
			}
			//-- --
			dx_dbg_Try(bp08->f_248->Release(), __FF7FILE__, 0xa1d);
			bp08->f_248 = 0;
		}
		//-- --
		C_0069B131(&(bp08->f_068));//list:free list[3]?
		C_0069B131(&(bp08->f_2c8));//list:free list[3]?
		C_0069B131(&(bp08->f_2bc));//list:free list[3]?
		if(bp08->f_a68.f_18 && bp08->f_a68.f_1c)
			FreeLibrary(bp08->f_a68.f_1c);
		mem_free(bp08->f_a64, __FF7FILE__, 0xa38);
		C_006A6740(bp08->f_934);//graphics.driver:release "struct t_f0 *"
		bp08->f_064 = 0;
		dx_dbg_puts("END UNINITIALIZE DD \n");
	}
}

//GRAPHIC_1_08:Lock
//GRAPHIC_0_08:Lock
int C_00679D12(int bp08) {
	struct {
		int local_9;
		RECT local_8;
		void *local_4;
		LPDDSURFACEDESC local_3;
		struct t_aa0 *local_2;
		int local_1;
	}lolo;

	//-- set "init buffer 1" flag --
	lolo.local_1 = 0;
	if(bp08 == 4) {//4 means "init buffer 1"?
		bp08 = 1;
		lolo.local_1 = 1;
	}
	//-- --
	lolo.local_3 = 0;
	lolo.local_2 = C_00676578();
	if(lolo.local_2 && lolo.local_2->f_07c[bp08]) {
		lolo.local_9 = 1;
		lolo.local_4 = 0;
		//-- flag "full" --
		if(lolo.local_2->dwIsFullScreen) {
			//-- on --
			lolo.local_8.left = 0;
			lolo.local_8.top = 0;
			lolo.local_8.right = lolo.local_2->dwDisplayWidth - 1;
			lolo.local_8.bottom = lolo.local_2->dwDisplayHeight - 1;
		} else {
			//-- off --
			lolo.local_8.left = 0;
			lolo.local_8.top = 0;
			lolo.local_8.right = lolo.local_2->dwWindowWidth - 1;
			lolo.local_8.bottom = lolo.local_2->dwWindowHeight - 1;
		}
		//-- --
		lolo.local_2->f_088[bp08].dwSize = sizeof(DDSURFACEDESC);//0x6c
		lolo.local_2->f_088[bp08].ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);//0x20
		lolo.local_9 = 0;
		//-- flag "full" --
		if(lolo.local_2->dwIsFullScreen) {
			//-- on --
			if(lolo.local_2->f_07c[0]->IsLost() == DDERR_SURFACELOST)//0x887601C2
				lolo.local_9 |= dx_dbg_Try(lolo.local_2->f_07c[0]->Restore(), __FF7FILE__, 0xa76);
		} else {
			//-- off --
			if(lolo.local_2->f_07c[bp08]->IsLost() == DDERR_SURFACELOST)//0x887601C2
				lolo.local_9 |= dx_dbg_Try(lolo.local_2->f_07c[bp08]->Restore(), __FF7FILE__, 0xa7d);
		}
		//-- --
		if(!lolo.local_9) {
			if(dx_dbg_Try(lolo.local_2->f_07c[bp08]->Lock(&lolo.local_8, &(lolo.local_2->f_088[bp08]), DDLOCK_WAIT/*1*/, lolo.local_4), __FF7FILE__, 0xa8a)) {
				lolo.local_3 = &(lolo.local_2->f_088[bp08]);
				lolo.local_2->f_79c.dwWidth = lolo.local_3->dwWidth;
				lolo.local_2->f_79c.dwHeight = lolo.local_3->dwHeight;
				lolo.local_2->f_79c.dwPitch = lolo.local_3->lPitch;
				lolo.local_2->f_79c.pPixels = lolo.local_3->lpSurface;
				//-- "init buffer 1"? --
				if(lolo.local_1)
					C_00685FF0(&(lolo.local_3->ddpfPixelFormat), &(lolo.local_2->f_79c));//dx_graph:init "struct tTextureInfo"?
				//-- --
			}
		}
	}

	return (int)lolo.local_3;
}

//GRAPHIC_1_0C:Unlock
//GRAPHIC_0_0C:Unlock
int C_00679F6E(int bp08) {
	struct {
		struct t_aa0 *local_2;
		int dwSuccess;//local_1
	}lolo;

	lolo.dwSuccess = 0;
	lolo.local_2 = C_00676578();
	if(lolo.local_2 && lolo.local_2->f_07c[bp08] && dx_dbg_Try(lolo.local_2->f_07c[bp08]->Unlock(lolo.local_2->f_088[bp08].lpSurface), __FF7FILE__, 0xaab))
		lolo.dwSuccess = 1;

	return lolo.dwSuccess;
}

//directx:calls "IDirectDrawSurface::SetColorKey"
int C_00679FE9(int dwColorKey/*bp08*/, LPDIRECTDRAWSURFACE bp0c) {
	struct {
		DDCOLORKEY ddColorKey;//local_4
		int dwSuccess;//local_2
		int dwFlags;//local_1
	} lolo;

	//----
	//note: the dwColorKey parameter is always "struct t_aa0::f_978",
	// but the surfaces passed as parameter may have a lot of different
	// format: RGB888, RGBA4444, RGB565, ...
	// so the only possible value for dwColorKey is 0.
	//----
#if 0
	DDPIXELFORMAT ddPixelFormat = {sizeof(DDPIXELFORMAT)};
	if(bp0c->GetPixelFormat(&ddPixelFormat) == DD_OK) {
		if(ddPixelFormat.dwFlags & DDPF_RGB) {
#define MK_RGB888(r,g,b) (((r) << 16) | ((g) << 8) | (b))
#define MK_RGB565(r,g,b) (((r) << 11) | ((g) << 5) | (b))
#define MK_RGBA4444(r,g,b,a) (((a) << 12) | ((r) << 8) | ((g) << 4) | (b))
			if(
				ddPixelFormat.dwRGBBitCount == 32 &&
				!(ddPixelFormat.dwFlags & DDPF_ALPHAPIXELS) &&
				ddPixelFormat.dwRBitMask == 0xff0000 &&
				ddPixelFormat.dwGBitMask == 0x00ff00 &&
				ddPixelFormat.dwBBitMask == 0x0000ff
			) {
				dwColorKey = MK_RGB888(0, 0, 0);
			} else if(
				ddPixelFormat.dwRGBBitCount == 16 &&
				(ddPixelFormat.dwFlags & DDPF_ALPHAPIXELS) && ddPixelFormat.dwRGBAlphaBitMask == 0xf000 &&
				ddPixelFormat.dwRBitMask == 0x0f00 &&
				ddPixelFormat.dwGBitMask == 0x00f0 &&
				ddPixelFormat.dwBBitMask == 0x000f
			) {
				dwColorKey = MK_RGBA4444(0,0,0,0);
			} else if(
				ddPixelFormat.dwRGBBitCount == 16 &&
				!(ddPixelFormat.dwFlags & DDPF_ALPHAPIXELS) &&
				ddPixelFormat.dwRBitMask == 0xf800 &&
				ddPixelFormat.dwGBitMask == 0x07e0 &&
				ddPixelFormat.dwBBitMask == 0x001f
			) {
				dwColorKey = MK_RGB565(0,0,0);
			} else if(
				ddPixelFormat.dwRGBBitCount == 4 &&
				(ddPixelFormat.dwFlags & DDPF_PALETTEINDEXED4)
			) {
				//palletized surface seems to be available only in HEL
				dwColorKey = 0;
			} else if(
				ddPixelFormat.dwRGBBitCount == 8 &&
				(ddPixelFormat.dwFlags & DDPF_PALETTEINDEXED8)
			) {
				//palletized surface seems to be available only in HEL
				dwColorKey = 0;
			} else {
				dwColorKey = 0;
			}
#undef MK_RGB565
#undef MK_RGB888
#undef MK_RGBA4444
		}
	}
#endif
	lolo.dwSuccess = 0;
	if(bp0c) {
		lolo.dwFlags = 0;
		lolo.dwFlags |= DDCKEY_SRCBLT;//8
		lolo.ddColorKey.dwColorSpaceLowValue = dwColorKey;
		lolo.ddColorKey.dwColorSpaceHighValue = dwColorKey;
		if(dx_dbg_Try(bp0c->SetColorKey(lolo.dwFlags, &lolo.ddColorKey), __FF7FILE__, 0xac9))
			lolo.dwSuccess = 1;
	}

	return lolo.dwSuccess;
}
