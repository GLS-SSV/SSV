#include "NWS_CHECK_SPEC.h"


// SPEC 45 (NWS CHECK)
namespace dps
{
	NWS_CHECK_SPEC_Block_1::NWS_CHECK_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 450 )
	{
		return;
	}

	void NWS_CHECK_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void NWS_CHECK_SPEC_Block_1::Input( void )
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

	void NWS_CHECK_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	NWS_CHECK_SPEC::NWS_CHECK_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "NWS_CHECK_SPEC" )
	{
		Blocks.push_back( new NWS_CHECK_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void NWS_CHECK_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "NWS_CHECK_FUNC" );
		return;
	}

	void NWS_CHECK_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "NWS_CHECK_FUNC" );
		return;
	}

	bool NWS_CHECK_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void NWS_CHECK_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
