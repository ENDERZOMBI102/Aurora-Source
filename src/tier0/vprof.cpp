//
// Created by ENDERZOMBI102 on 20/11/2024.
//
#include "tier0/vprof.h"
#include <iterator>


// -- CVProfNode
CVProfNode::~CVProfNode() = default;

CVProfNode* CVProfNode::GetSubNode( const tchar* pszName, int detailLevel, const tchar* pBudgetGroupName, int budgetFlags ) {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
	return nullptr;
}
CVProfNode* CVProfNode::GetSubNode( const tchar* pszName, int detailLevel, const tchar* pBudgetGroupName ) {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
	return nullptr;
}

void CVProfNode::MarkFrame() {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
}
void CVProfNode::ResetPeak() {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
}

void CVProfNode::Pause() {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
}
void CVProfNode::Resume() {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
}
void CVProfNode::Reset() {
	// TODO: What about siblings???
	for ( auto* cur{ this }; cur != nullptr; cur = cur->GetChild() ) {
		cur->m_iPrevL2CacheMiss = 0;
		cur->m_iCurL2CacheMiss = 0;
		cur->m_iTotalL2CacheMiss = 0;
		cur->m_nRecursions = 0;
		cur->m_nCurFrameCalls = 0;
		cur->m_CurFrameTime.m_Int64 = 0;
		cur->m_nPrevFrameCalls = 0;
		cur->m_PrevFrameTime.m_Int64 = 0;
		cur->m_nTotalCalls = 0;
		cur->m_TotalTime.m_Int64 = 0;
	}
}

void CVProfNode::EnterScope() {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
}
bool CVProfNode::ExitScope() {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
	return false;
}

void CVProfNode::SetCurFrameTime( ULONG milliseconds ) {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
}

int CVProfNode::s_iCurrentUniqueNodeID{};


// -- CVProfile
CVProfile::CVProfile()
	: m_Root{ "Root", 0, nullptr, "Root", BUDGETFLAG_CLIENT | BUDGETFLAG_SERVER } { }
CVProfile::~CVProfile() = default;

void CVProfile::Term() {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
}

CVProfNode* CVProfile::FindNode( CVProfNode* pStartNode, const tchar* pszNode ) {
	// using the stack to traverse the node tree shouldn't be a problem...

	// check if we arrived at a dead end
	if ( pStartNode == nullptr ) {
		return nullptr;
	}

	// or if we finally found our node
	if ( strcmp( pStartNode->GetName(), pszNode ) == 0 ) {
		return pStartNode;
	}

	// otherwise search the siblings
	if ( auto const node{ this->FindNode( pStartNode->GetSibling(), pszNode ) } ) {
		return node;
	}
	// then the children
	if ( auto const node{ this->FindNode( pStartNode->GetChild(), pszNode ) } ) {
		return node;
	}

	// else we didn't find it :c
	return nullptr;
}

void CVProfile::SetOutputStream( StreamOut_t const outputStream ) {
	m_pOutputStream = outputStream ? outputStream : Msg;
}
void CVProfile::OutputReport( int type, const tchar* pszStartNode, int budgetGroupID ) {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
}

int CVProfile::GetNumBudgetGroups() {
	return m_nBudgetGroupNames;
}
void CVProfile::GetBudgetGroupColor( int budgetGroupID, int& r, int& g, int& b, int& a ) {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
}
int CVProfile::BudgetGroupNameToBudgetGroupID( const tchar* const pBudgetGroupName ) {
	return this->BudgetGroupNameToBudgetGroupID( pBudgetGroupName, BUDGETFLAG_OTHER );
}
int CVProfile::BudgetGroupNameToBudgetGroupID( const tchar* const pBudgetGroupName, int const budgetFlagsToORIn ) {
	int res{ this->FindBudgetGroupName( pBudgetGroupName ) };
	if ( res == -1 ) {
		res = this->AddBudgetGroupName( pBudgetGroupName, budgetFlagsToORIn );
	}
	return res;
}
void CVProfile::RegisterNumBudgetGroupsChangedCallBack( void ( *pCallBack )() ) {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
}

void CVProfile::HideBudgetGroup( int budgetGroupID, bool bHide ) {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
}

// TODO: Handle invalid inputs
int* CVProfile::FindOrCreateCounter( const tchar* pName, CounterGroup_t const eCounterGroup ) {
	// does it already exist?
	for ( int i{}; i < m_NumCounters; i += 1 ) {
		if ( m_CounterGroups[i] == eCounterGroup and strcmp( m_CounterNames[i], pName ) == 0 ) {
			return &m_Counters[i];
		}
	}

	// nope, we need to create it
	AssertMsg( m_NumCounters < std::size( m_Counters ), "Asked for more vprof counters than we allocated!!" );
	auto cntr{ &m_Counters[m_NumCounters] };
	m_CounterGroups[m_NumCounters] = eCounterGroup;
	m_CounterNames[m_NumCounters] = pName;
	m_NumCounters += 1;
	return cntr;
}
void CVProfile::ResetCounters( CounterGroup_t const eCounterGroup ) {
	for ( int i{}; i < m_NumCounters; i += 1 ) {
		if ( m_CounterGroups[i] == eCounterGroup ) {
			m_Counters[i] = 0;
		}
	}
}

int CVProfile::GetNumCounters() const {
	return m_NumCounters;
}

const tchar* CVProfile::GetCounterName( int const index ) const {
	AssertMsg( index < m_NumCounters, "Asked for the name of a vprof counter that we don't have!!" );
	return m_CounterNames[index];
}
int CVProfile::GetCounterValue( int index ) const {
	AssertMsg( index < m_NumCounters, "Asked for the value of a vprof counter that we don't have!!" );
	return m_Counters[index];
}
const tchar* CVProfile::GetCounterNameAndValue( int index, int& val ) const {
	AssertMsg( index < m_NumCounters, "Asked for the data of a vprof counter that we don't have!!" );
	val = m_Counters[index];
	return m_CounterNames[index];
}
CounterGroup_t CVProfile::GetCounterGroup( int index ) const {
	AssertMsg( index < m_NumCounters, "Asked for the group of a vprof counter that we don't have!!" );
	return static_cast<CounterGroup_t>( m_CounterGroups[index] );
}

void CVProfile::FreeNodes_R( CVProfNode* pNode ) {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
}

void CVProfile::SumTimes( const tchar* pszStartNode, int budgetGroupID ) {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
}
void CVProfile::SumTimes( CVProfNode* pNode, int budgetGroupID ) {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
}
void CVProfile::DumpNodes( CVProfNode* pNode, int indent, bool bAverageAndCountOnly ) {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
}
int CVProfile::FindBudgetGroupName( const tchar* pBudgetGroupName ) {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
	return 0;
}
int CVProfile::AddBudgetGroupName( const tchar* pBudgetGroupName, int budgetFlags ) {
	AssertMsg( false, "%s: NOT IMPLEMENTED", __FUNCTION__ );
	return 0;
}

CVProfile g_VProfCurrentProfile{};
