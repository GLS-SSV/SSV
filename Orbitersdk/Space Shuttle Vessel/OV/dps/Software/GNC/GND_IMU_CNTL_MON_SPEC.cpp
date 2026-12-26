#include "GND_IMU_CNTL_MON_SPEC.h"


// SPEC 104 (GND IMU CNTL/MON)
namespace dps
{
	GND_IMU_CNTL_MON_SPEC_Block_1::GND_IMU_CNTL_MON_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 1040 )
	{
		return;
	}

	void GND_IMU_CNTL_MON_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void GND_IMU_CNTL_MON_SPEC_Block_1::Input( void )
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

	void GND_IMU_CNTL_MON_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	GND_IMU_CNTL_MON_SPEC::GND_IMU_CNTL_MON_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "GND_IMU_CNTL_MON_SPEC" )
	{
		Blocks.push_back( new GND_IMU_CNTL_MON_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void GND_IMU_CNTL_MON_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "GND_IMU_CNTL_MON_FUNC" );
		return;
	}

	void GND_IMU_CNTL_MON_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "GND_IMU_CNTL_MON_FUNC" );
		return;
	}

	bool GND_IMU_CNTL_MON_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void GND_IMU_CNTL_MON_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
