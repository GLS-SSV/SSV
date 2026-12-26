#include "RM_ORBIT_SPEC.h"


// SPEC 25 (RM_ORBIT)
namespace dps
{
	RM_ORBIT_SPEC_Block_1::RM_ORBIT_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 250 )
	{
		return;
	}

	void RM_ORBIT_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void RM_ORBIT_SPEC_Block_1::Input( void )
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

	void RM_ORBIT_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	RM_ORBIT_SPEC::RM_ORBIT_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "RM_ORBIT_SPEC" )
	{
		Blocks.push_back( new RM_ORBIT_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void RM_ORBIT_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "RM_ORBIT_SPEC_FUNC" );
		return;
	}

	void RM_ORBIT_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "RM_ORBIT_SPEC_FUNC" );
		return;
	}

	bool RM_ORBIT_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void RM_ORBIT_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
