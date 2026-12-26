#include "S_TRK_COAS_CNTL_SPEC.h"


// SPEC 22 (S_TRK_COAS_CNTL)
namespace dps
{
	S_TRK_COAS_CNTL_SPEC_Block_1::S_TRK_COAS_CNTL_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 220 )
	{
		return;
	}

	void S_TRK_COAS_CNTL_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void S_TRK_COAS_CNTL_SPEC_Block_1::Input( void )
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

	void S_TRK_COAS_CNTL_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	S_TRK_COAS_CNTL_SPEC::S_TRK_COAS_CNTL_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "S_TRK_COAS_CNTL_SPEC" )
	{
		Blocks.push_back( new S_TRK_COAS_CNTL_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void S_TRK_COAS_CNTL_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "S_TRK_COAS_CNTL_SPEC_FUNC" );
		return;
	}

	void S_TRK_COAS_CNTL_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "S_TRK_COAS_CNTL_SPEC_FUNC" );
		return;
	}

	bool S_TRK_COAS_CNTL_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void S_TRK_COAS_CNTL_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
