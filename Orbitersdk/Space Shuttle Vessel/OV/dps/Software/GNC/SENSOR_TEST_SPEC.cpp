#include "SENSOR_TEST_SPEC.h"


// SPEC 40 (SENSOR_TEST)
namespace dps
{
	SENSOR_TEST_SPEC_Block_1::SENSOR_TEST_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 400 )
	{
		return;
	}

	void SENSOR_TEST_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void SENSOR_TEST_SPEC_Block_1::Input( void )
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

	void SENSOR_TEST_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	SENSOR_TEST_SPEC::SENSOR_TEST_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "SENSOR_TEST_SPEC" )
	{
		Blocks.push_back( new SENSOR_TEST_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void SENSOR_TEST_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "SENSOR_TEST_SPEC_FUNC" );
		return;
	}

	void SENSOR_TEST_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "SENSOR_TEST_SPEC_FUNC" );
		return;
	}

	bool SENSOR_TEST_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void SENSOR_TEST_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
