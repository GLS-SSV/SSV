#include "TCS_CONTROL_SPEC.h"


// SPEC 105 (TCS CONTROL)
namespace dps
{
	TCS_CONTROL_SPEC_Block_1::TCS_CONTROL_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 1050 )
	{
		return;
	}

	void TCS_CONTROL_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void TCS_CONTROL_SPEC_Block_1::Input( void )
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

	void TCS_CONTROL_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	TCS_CONTROL_SPEC::TCS_CONTROL_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "TCS_CONTROL_SPEC" )
	{
		Blocks.push_back( new TCS_CONTROL_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void TCS_CONTROL_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "TCS_CONTROL_FUNC" );
		return;
	}

	void TCS_CONTROL_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "TCS_CONTROL_FUNC" );
		return;
	}

	bool TCS_CONTROL_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void TCS_CONTROL_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
