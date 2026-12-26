#include "ACTUATOR_CONTROL_SPEC.h"


// SPEC 113 (ACTUATOR CONTROL)
namespace dps
{
	ACTUATOR_CONTROL_SPEC_Block_1::ACTUATOR_CONTROL_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 1130 )
	{
		return;
	}

	void ACTUATOR_CONTROL_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void ACTUATOR_CONTROL_SPEC_Block_1::Input( void )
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

	void ACTUATOR_CONTROL_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	ACTUATOR_CONTROL_SPEC::ACTUATOR_CONTROL_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "ACTUATOR_CONTROL_SPEC" )
	{
		Blocks.push_back( new ACTUATOR_CONTROL_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void ACTUATOR_CONTROL_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "ACTUATOR_CONTROL_FUNC" );
		return;
	}

	void ACTUATOR_CONTROL_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "ACTUATOR_CONTROL_FUNC" );
		return;
	}

	bool ACTUATOR_CONTROL_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void ACTUATOR_CONTROL_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
