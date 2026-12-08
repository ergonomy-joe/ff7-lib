/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#define __FF7FILE__ "C:\\lib\\src\\graphics\\TexCache.cpp"

//note: seems to be used only in case of "NVIDIA FIX"

#include "../ff7.h"

#pragma warning(disable: 4786)

#include <map>
#include <list>
////////////////////////////////////////
class TexCache {
public:
	//the key is composed of the address of the "texture header"
	//and the current palette index
	typedef std::pair<struct tTexHeader *, unsigned> key;
	typedef std::pair<key, LPDIRECTDRAWSURFACE> pair;
	typedef std::map<key, LPDIRECTDRAWSURFACE> basetype;
	//-- --
	static basetype D_00DB2CE8;

	/*D_00DB2CFC*/static unsigned TexCountCur;//for stats?
	/*__00DB2D00*/static unsigned __00DB2D00;
	/*D_00DB2D04*/static unsigned TexCountMax;//for stats?
	/*D_00DB2D08*/static unsigned MemUsedCur;
	/*D_00DB2D0C*/static unsigned MemUsedMax;//for stats?
	//-- --
	static LPDIRECTDRAWSURFACE C_0069CC39(const TexCache::key &bp08);
	void __0069D269(void);//destructor?
};
////////////////////////////////////////
TexCache::basetype TexCache::D_00DB2CE8;

/*D_00DB2CFC*/unsigned TexCache::TexCountCur;
/*__00DB2D00*/unsigned TexCache::__00DB2D00;
/*D_00DB2D04*/unsigned TexCache::TexCountMax;
/*D_00DB2D08*/unsigned TexCache::MemUsedCur;
/*D_00DB2D0C*/unsigned TexCache::MemUsedMax;
////////////////////////////////////////
LPDIRECTDRAWSURFACE TexCache::C_0069CC39(const TexCache::key &bp08) {
	TexCache::basetype::iterator local_1 = TexCache::D_00DB2CE8.find(bp08);
	if(local_1 != TexCache::D_00DB2CE8.end())
		return local_1->second;

	return 0;
}

//TexCache:GetByKey?
LPDIRECTDRAWSURFACE C_0069CD04(struct tTexHeader *bp08, unsigned bp0c) {
	return TexCache::C_0069CC39(TexCache::key(bp08, bp0c));
}

//TexCache:clean?
void C_0069CD26() {
	for(
		TexCache::basetype::iterator local_1 = TexCache::D_00DB2CE8.begin();
		local_1 != TexCache::D_00DB2CE8.end();
		++ local_1
	) {
		HRESULT hResult = local_1->second->Release();
	}
	TexCache::D_00DB2CE8.clear();
}

//TexCache:SetWithKey?
bool C_0069CDD4(struct tTexHeader *bp08, unsigned bp0c, LPDIRECTDRAWSURFACE bp10) {
	TexCache::TexCountCur ++;
	TexCache::TexCountMax = max(TexCache::TexCountMax, TexCache::TexCountCur);
	TexCache::MemUsedCur += 0x100 * 0x100 * 2;//0x20000
	TexCache::MemUsedMax = max(TexCache::MemUsedMax, TexCache::MemUsedCur);
	//
	TexCache::key local_2(bp08, bp0c);
	TexCache::D_00DB2CE8.insert(TexCache::pair(local_2, bp10));

	return true;
}

typedef std::list<TexCache::basetype::iterator> tList;

//TexCache:release textures?
bool C_0069CE8E(struct tTexHeader *bp08) {
	tList loc_A;

	//-- find all the textures sharing the same header --
	for(
		TexCache::basetype::iterator loc_C = TexCache::D_00DB2CE8.begin();
		loc_C != TexCache::D_00DB2CE8.end();
		++ loc_C
	) {
		if(loc_C->first.first == bp08) {
			loc_A.push_back(loc_C);
		}
	}
	//-- release those textures --
	for(
		tList::iterator loc_B = loc_A.begin();
		loc_B != loc_A.end();
		++ loc_B
	) {
		HRESULT loc_D = (*loc_B)->second->Release();
		TexCache::D_00DB2CE8.erase(*loc_B);
		TexCache::MemUsedCur -= 0x100 * 0x100 * 2;//0x20000
		TexCache::TexCountCur --;
	}
	//-- --

	return true;
}

//TexCache:release one texture/palette?
bool __0069D156(struct tTexHeader *bp08, unsigned bp0c) {
	TexCache::key loc_A(bp08, bp0c);
	TexCache::basetype::iterator loc_C = TexCache::D_00DB2CE8.find(loc_A);
	if(loc_C == TexCache::D_00DB2CE8.end())
		return false;
	HRESULT loc_B = loc_C->second->Release();
	TexCache::D_00DB2CE8.erase(loc_C);
	TexCache::MemUsedCur -= 0x100 * 0x100 * 2;//0x20000
	TexCache::TexCountCur --;

	return true;
}

//destructor?
void TexCache::__0069D269() {
	C_0069CD26();//TexCache:clean?
}

//TexCache:release memory?
bool C_0069D279(unsigned dwSize/*bp08*/) {
	DDSURFACEDESC loc_E;
	FillMemory(&loc_E, 0, sizeof(DDSURFACEDESC));
	loc_E.dwSize = sizeof(DDSURFACEDESC);

	tList loc_A;
	unsigned loc_B = 0;

	//-- make a list of "releasable" textures --
	for(
		TexCache::basetype::iterator loc_D = TexCache::D_00DB2CE8.begin();
		loc_D != TexCache::D_00DB2CE8.end();
		++ loc_D
	) {
		//it the actual palette index is different from the one in the key
		//then we put it in the list
		struct tTexHeader *loc_F = loc_D->first.first;
		int loc_G = loc_D->first.second;
		if(loc_G != loc_F->dwCurrentPaletteIndex)
			loc_A.push_back(loc_D);
	}
	//-- try to release 1 texture at list as big as dwSize --
	for(
		tList::iterator loc_C = loc_A.begin();
		loc_C != loc_A.end();
		++ loc_C
	) {
		LPDIRECTDRAWSURFACE loc_H = (*loc_C)->second;
		if(dx_dbg_Try(loc_H->GetSurfaceDesc(&loc_E), __FF7FILE__, 0xa2)) {//else 0069D55C
			int loc_I = loc_E.lPitch * loc_E.dwHeight;
			if(loc_I >= dwSize) {//else 0069D557
				HRESULT loc_M = (*loc_C)->second->Release();
				TexCache::D_00DB2CE8.erase(*loc_C);
				TexCache::MemUsedCur -= loc_I;
				TexCache::TexCountCur --;
				return true;
			}
		} else {
			return false;
		}
	}
	//-- try to release textures until dwSize is reached --
	for(
#if (_MSC_VER < 1500)
#else
		tList::iterator
#endif
		loc_C = loc_A.begin();
		loc_C != loc_A.end();
		++ loc_C
	) {
		LPDIRECTDRAWSURFACE loc_J = (*loc_C)->second;
		if(dx_dbg_Try(loc_J->GetSurfaceDesc(&loc_E), __FF7FILE__, 0xba)) {//else 0069D82C
			int loc_L = loc_E.lPitch * loc_E.dwHeight;
			loc_B += loc_L;
			HRESULT loc_K = (*loc_C)->second->Release();
			TexCache::D_00DB2CE8.erase(*loc_C);
			TexCache::MemUsedCur -= loc_L;
			TexCache::TexCountCur --;
			if(loc_B >= dwSize)
				return true;
		} else {
				return false;
		}
	}
	//-- --

	return false;
}
