#include "IMU_ALIGN_SPEC.h"


// SPEC 21 (IMU_ALIGN)
namespace dps
{
	IMU_ALIGN_SPEC_Block_1::IMU_ALIGN_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 210 )
	{
		return;
	}

	void IMU_ALIGN_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void IMU_ALIGN_SPEC_Block_1::Input( void )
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

	void IMU_ALIGN_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	IMU_ALIGN_SPEC::IMU_ALIGN_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "IMU_ALIGN_SPEC" )
	{
		Blocks.push_back( new IMU_ALIGN_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void IMU_ALIGN_SPEC::Init( void )
	{
		//pGPC->SCHEDULE( "IMU_ALIGN_SPEC_FUNC" );
		return;
	}

	void IMU_ALIGN_SPEC::CleanUp( void )
	{
		//pGPC->CANCEL( "IMU_ALIGN_SPEC_FUNC" );
		return;
	}

	bool IMU_ALIGN_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void IMU_ALIGN_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
