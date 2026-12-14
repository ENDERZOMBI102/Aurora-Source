//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose:
//
//=============================================================================//
#pragma once


class P4Event_BSQ_cache_reference;

class CL2Cache {
public:
	CL2Cache();
	~CL2Cache();

	void Start();
	void End();

	//-------------------------------------------------------------------------
	// GetL2CacheMisses
	//-------------------------------------------------------------------------
	int GetL2CacheMisses() {
		return m_iL2CacheMissCount;
	}

	#ifdef DBGFLAG_VALIDATE
		/// Validate our internal structures
		void Validate( CValidator& validator, tchar* pchName );
	#endif

private:
	int m_nID{};

	P4Event_BSQ_cache_reference* m_pL2CacheEvent{};
	int64 m_i64Start{};
	int64 m_i64End{};
	int m_iL2CacheMissCount{};
};
