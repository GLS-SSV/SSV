#include "SWITCHES_SPEC.h"


// SPEC 44 (SWITCHES)
namespace dps
{
	SWITCHES_SPEC_Block_1::SWITCHES_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 440 )
	{
		return;
	}

	void SWITCHES_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void SWITCHES_SPEC_Block_1::Input( void )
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

	void SWITCHES_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	SWITCHES_SPEC::SWITCHES_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "SWITCHES_SPEC" )
	{
		Blocks.push_back( new SWITCHES_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void SWITCHES_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "SWITCHES_SPEC_FUNC" );
		return;
	}

	void SWITCHES_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "SWITCHES_SPEC_FUNC" );
		return;
	}

	bool SWITCHES_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void SWITCHES_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
