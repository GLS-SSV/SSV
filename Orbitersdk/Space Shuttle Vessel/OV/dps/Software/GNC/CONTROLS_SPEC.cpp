#include "CONTROLS_SPEC.h"


// SPEC 53 (CONTROLS)
namespace dps
{
	CONTROLS_SPEC_Block_1::CONTROLS_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 530 )
	{
		return;
	}

	void CONTROLS_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void CONTROLS_SPEC_Block_1::Input( void )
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

	void CONTROLS_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	CONTROLS_SPEC::CONTROLS_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "CONTROLS_SPEC" )
	{
		Blocks.push_back( new CONTROLS_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void CONTROLS_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "CONTROLS_SPEC_FUNC" );
		return;
	}

	void CONTROLS_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "CONTROLS_SPEC_FUNC" );
		return;
	}

	bool CONTROLS_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void CONTROLS_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
