//
// Created by ENDERZOMBI102 on 11/12/2026.
//
#include "tier0/platform.h"
#include "tier0/l2cache.h"


CL2Cache::CL2Cache() = default;
CL2Cache::~CL2Cache() = default;
void CL2Cache::Start() { }
void CL2Cache::End() { }

#ifdef DBGFLAG_VALIDATE
	/// Validate our internal structures
	void Validate( CValidator& validator, tchar* pchName ) { }
#endif

