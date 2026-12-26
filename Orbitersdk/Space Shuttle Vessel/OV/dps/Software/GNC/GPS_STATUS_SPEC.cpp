#include "GPS_STATUS_SPEC.h"


// SPEC 55 (GPS STATUS)
namespace dps
{
	GPS_STATUS_SPEC_Block_1::GPS_STATUS_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 550 )
	{
		return;
	}

	void GPS_STATUS_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void GPS_STATUS_SPEC_Block_1::Input( void )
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

	void GPS_STATUS_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	GPS_STATUS_SPEC::GPS_STATUS_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "GPS_STATUS_SPEC" )
	{
		Blocks.push_back( new GPS_STATUS_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void GPS_STATUS_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "GPS_STATUS_FUNC" );
		return;
	}

	void GPS_STATUS_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "GPS_STATUS_FUNC" );
		return;
	}

	bool GPS_STATUS_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void GPS_STATUS_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
