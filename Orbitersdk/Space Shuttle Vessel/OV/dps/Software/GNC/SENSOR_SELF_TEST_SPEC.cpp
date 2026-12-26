#include "SENSOR_SELF_TEST_SPEC.h"


// SPEC 101 (SENSOR SELF-TEST)
namespace dps
{
	SENSOR_SELF_TEST_SPEC_Block_1::SENSOR_SELF_TEST_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 1010 )
	{
		return;
	}

	void SENSOR_SELF_TEST_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void SENSOR_SELF_TEST_SPEC_Block_1::Input( void )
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

	void SENSOR_SELF_TEST_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	SENSOR_SELF_TEST_SPEC::SENSOR_SELF_TEST_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "SENSOR_SELF_TEST_SPEC" )
	{
		Blocks.push_back( new SENSOR_SELF_TEST_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void SENSOR_SELF_TEST_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "SENSOR_SELF_TEST_FUNC" );
		return;
	}

	void SENSOR_SELF_TEST_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "SENSOR_SELF_TEST_FUNC" );
		return;
	}

	bool SENSOR_SELF_TEST_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void SENSOR_SELF_TEST_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
