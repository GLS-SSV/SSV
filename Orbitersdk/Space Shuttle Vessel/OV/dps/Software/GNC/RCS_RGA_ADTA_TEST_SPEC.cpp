#include "RCS_RGA_ADTA_TEST_SPEC.h"


// SPEC 102 (RCS/RGA/ADTA TEST)
namespace dps
{
	RCS_RGA_ADTA_TEST_SPEC_Block_1::RCS_RGA_ADTA_TEST_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 1020 )
	{
		return;
	}

	void RCS_RGA_ADTA_TEST_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void RCS_RGA_ADTA_TEST_SPEC_Block_1::Input( void )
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

	void RCS_RGA_ADTA_TEST_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	RCS_RGA_ADTA_TEST_SPEC::RCS_RGA_ADTA_TEST_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "RCS_RGA_ADTA_TEST_SPEC" )
	{
		Blocks.push_back( new RCS_RGA_ADTA_TEST_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void RCS_RGA_ADTA_TEST_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "RCS_RGA_ADTA_TEST_FUNC" );
		return;
	}

	void RCS_RGA_ADTA_TEST_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "RCS_RGA_ADTA_TEST_FUNC" );
		return;
	}

	bool RCS_RGA_ADTA_TEST_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void RCS_RGA_ADTA_TEST_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
