#include "GPC_BTU_IF_SPEC.h"


// SPEC 112 (GPC/BTU I/F)
namespace dps
{
	GPC_BTU_IF_SPEC_Block_1::GPC_BTU_IF_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 1120 )
	{
		return;
	}

	void GPC_BTU_IF_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void GPC_BTU_IF_SPEC_Block_1::Input( void )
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

	void GPC_BTU_IF_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	GPC_BTU_IF_SPEC::GPC_BTU_IF_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "GPC_BTU_IF_SPEC" )
	{
		Blocks.push_back( new GPC_BTU_IF_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void GPC_BTU_IF_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "GPC_BTU_IF_FUNC" );
		return;
	}

	void GPC_BTU_IF_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "GPC_BTU_IF_FUNC" );
		return;
	}

	bool GPC_BTU_IF_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void GPC_BTU_IF_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
