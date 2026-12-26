#include "CONTROLLERS_SPEC.h"


// SPEC 43 (CONTROLLERS)
namespace dps
{
	CONTROLLERS_SPEC_Block_1::CONTROLLERS_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 430 )
	{
		return;
	}

	void CONTROLLERS_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void CONTROLLERS_SPEC_Block_1::Input( void )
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

	void CONTROLLERS_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	CONTROLLERS_SPEC::CONTROLLERS_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "CONTROLLERS_SPEC" )
	{
		Blocks.push_back( new CONTROLLERS_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void CONTROLLERS_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "CONTROLLERS_SPEC_FUNC" );
		return;
	}

	void CONTROLLERS_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "CONTROLLERS_SPEC_FUNC" );
		return;
	}

	bool CONTROLLERS_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void CONTROLLERS_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
