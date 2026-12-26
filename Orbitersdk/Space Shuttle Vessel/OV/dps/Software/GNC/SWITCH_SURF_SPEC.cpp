#include "SWITCH_SURF_SPEC.h"


// SPEC 42 (SWITCH/SURF)
namespace dps
{
	SWITCH_SURF_SPEC_Block_1::SWITCH_SURF_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 420 )
	{
		return;
	}

	void SWITCH_SURF_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void SWITCH_SURF_SPEC_Block_1::Input( void )
	{
		/*if (KEY() == ITEM())
		{
			switch (ITEM_NO())
			{
				case 1:
					break;
				default:
					pGPC->DMC_MAC( 3, D_DEU_NUMBER() );// ILLEGAL ENTRY
					break;
			}
		}*/
		return;
	}

	void SWITCH_SURF_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	SWITCH_SURF_SPEC::SWITCH_SURF_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "SWITCH_SURF_SPEC" )
	{
		Blocks.push_back( new SWITCH_SURF_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void SWITCH_SURF_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "SWITCH_SURF_SPEC_FUNC" );
		return;
	}

	void SWITCH_SURF_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "SWITCH_SURF_SPEC_FUNC" );
		return;
	}

	bool SWITCH_SURF_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void SWITCH_SURF_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
