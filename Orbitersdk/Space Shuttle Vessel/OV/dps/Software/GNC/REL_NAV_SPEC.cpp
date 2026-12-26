#include "REL_NAV_SPEC.h"


// SPEC 33 (REL_NAV)
namespace dps
{
	REL_NAV_SPEC_Block_1::REL_NAV_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 330 )
	{
		return;
	}

	void REL_NAV_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void REL_NAV_SPEC_Block_1::Input( void )
	{
		if (KEY() == ITEM())
		{
			switch (ITEM_NO())
			{
				case 1:
					break;
			}
		}
		return;
	}

	void REL_NAV_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	REL_NAV_SPEC::REL_NAV_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "REL_NAV_SPEC" )
	{
		Blocks.push_back( new REL_NAV_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void REL_NAV_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "REL_NAV_SPEC_FUNC" );
		return;
	}

	void REL_NAV_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "REL_NAV_SPEC_FUNC" );
		return;
	}

	bool REL_NAV_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void REL_NAV_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
