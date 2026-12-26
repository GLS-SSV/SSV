#include "RCS_SPEC.h"


// SPEC 23 (RCS)
namespace dps
{
	RCS_SPEC_Block_1::RCS_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 230 )
	{
		return;
	}

	void RCS_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void RCS_SPEC_Block_1::Input( void )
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

	void RCS_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	RCS_SPEC::RCS_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "RCS_SPEC" )
	{
		Blocks.push_back( new RCS_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void RCS_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "RCS_SPEC_FUNC" );
		return;
	}

	void RCS_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "RCS_SPEC_FUNC" );
		return;
	}

	bool RCS_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void RCS_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
