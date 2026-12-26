#include "ORBIT_TGT_SPEC.h"


// SPEC 34 (ORBIT_TGT)
namespace dps
{
	ORBIT_TGT_SPEC_Block_1::ORBIT_TGT_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 340 )
	{
		return;
	}

	void ORBIT_TGT_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void ORBIT_TGT_SPEC_Block_1::Input( void )
	{
		if (KEY() == ITEM())
		{
			switch (ITEM_NO())
			{
				case 1:
					break;
			}
		}
		return;
	}

	void ORBIT_TGT_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	ORBIT_TGT_SPEC::ORBIT_TGT_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "ORBIT_TGT_SPEC" )
	{
		Blocks.push_back( new ORBIT_TGT_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void ORBIT_TGT_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "ORBIT_TGT_SPEC_FUNC" );
		return;
	}

	void ORBIT_TGT_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "ORBIT_TGT_SPEC_FUNC" );
		return;
	}

	bool ORBIT_TGT_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void ORBIT_TGT_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
