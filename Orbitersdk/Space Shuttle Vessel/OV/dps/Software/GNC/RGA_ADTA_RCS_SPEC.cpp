#include "RGA_ADTA_RCS_SPEC.h"


// SPEC 41 (RGA/ADTA/RCS)
namespace dps
{
	RGA_ADTA_RCS_SPEC_Block_1::RGA_ADTA_RCS_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 410 )
	{
		return;
	}

	void RGA_ADTA_RCS_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void RGA_ADTA_RCS_SPEC_Block_1::Input( void )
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

	void RGA_ADTA_RCS_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	RGA_ADTA_RCS_SPEC::RGA_ADTA_RCS_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "RGA_ADTA_RCS_SPEC" )
	{
		Blocks.push_back( new RGA_ADTA_RCS_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void RGA_ADTA_RCS_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "RGA_ADTA_RCS_SPEC_FUNC" );
		return;
	}

	void RGA_ADTA_RCS_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "RGA_ADTA_RCS_SPEC_FUNC" );
		return;
	}

	bool RGA_ADTA_RCS_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void RGA_ADTA_RCS_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
