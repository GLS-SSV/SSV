#include "DAP_CONFIG_SPEC.h"


// SPEC 20 (DAP_CONFIG)
namespace dps
{
	DAP_CONFIG_SPEC_Block_1::DAP_CONFIG_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 200 )
	{
		return;
	}

	void DAP_CONFIG_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void DAP_CONFIG_SPEC_Block_1::Input( void )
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

	void DAP_CONFIG_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	DAP_CONFIG_SPEC::DAP_CONFIG_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "DAP_CONFIG_SPEC" )
	{
		Blocks.push_back( new DAP_CONFIG_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void DAP_CONFIG_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "DAP_CONFIG_SPEC_FUNC" );
		return;
	}

	void DAP_CONFIG_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "DAP_CONFIG_SPEC_FUNC" );
		return;
	}

	bool DAP_CONFIG_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void DAP_CONFIG_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
