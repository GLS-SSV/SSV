#include "OVERRIDE_SPEC.h"


// SPEC 51 (OVERRIDE)
namespace dps
{
	OVERRIDE_SPEC_Block_1::OVERRIDE_SPEC_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 510 )
	{
		return;
	}

	void OVERRIDE_SPEC_Block_1::Init( void )
	{
		// TODO
		return;
	}

	void OVERRIDE_SPEC_Block_1::Input( void )
	{
		if (KEY() == ITEM())
		{
			switch (ITEM_NO())
			{
				case 4:
					if ((pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_102 ) == 1) || (pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_103 ) == 1) || (pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_601 ) == 1))
					{
						pGPC->WriteCOMPOOL_IS( SCP_MAX_THROT_CMD, 1 );
						pGPC->WriteCOMPOOL_IS( SCP_ABT_THROT_CMD, 0 );
						pGPC->WriteCOMPOOL_IS( SCP_NOM_THROT_CMD, 0 );
					}
					else
					{
						pGPC->DMC_MAC( 3, D_DEU_NUMBER() );// ILLEGAL ENTRY
					}
					break;
				case 42:
					if ((pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_304 ) == 1) || (pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_305 ) == 1) ||
						(pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_602 ) == 1) || (pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_603 ) == 1))
					{
						pGPC->WriteCOMPOOL_IS( SCP_ENTRY_SW_OVERRIDE, (pGPC->ReadCOMPOOL_IS( SCP_ENTRY_SW_OVERRIDE ) == 0) ? 1 : 0 );
					}
					else
					{
						pGPC->DMC_MAC( 3, D_DEU_NUMBER() );// ILLEGAL ENTRY
					}
					break;
				case 43:
					if ((pGPC->ReadCOMPOOL_IS( SCP_OPS3_INDICATOR ) == 1) || (pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_602 ) == 1) || (pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_603 ) == 1))
					{
						if (pGPC->ReadCOMPOOL_IS( SCP_VENT_DOOR_SEQ_INIT ) == 0)
						{
							pGPC->WriteCOMPOOL_IS( SCP_VENT_DOOR_SEQ_INIT, 1 );
							pGPC->WriteCOMPOOL_IS( SCP_ALL_VENT_CLOSE_CMD, 0 );
						}
						else
						{
							pGPC->DMC_MAC( 3, D_DEU_NUMBER() );// ILLEGAL ENTRY
						}
					}
					else
					{
						pGPC->DMC_MAC( 3, D_DEU_NUMBER() );// ILLEGAL ENTRY
					}
					break;
				case 44:
					if ((pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_301 ) == 1) || (pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_302 ) == 1) || (pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_303 ) == 1) || (pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_304 ) == 1) ||
						(pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_602 ) == 1) || (((pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_305 ) == 1) || (pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_603 ) == 1)) && (pGPC->ReadCOMPOOL_IS( SCP_ROLLOUT_IND ) == 1)))
					{
						if (pGPC->ReadCOMPOOL_IS( SCP_VENT_DOOR_SEQ_INIT ) == 0)
						{
							pGPC->WriteCOMPOOL_IS( SCP_VENT_DOOR_SEQ_INIT, 1 );
							pGPC->WriteCOMPOOL_IS( SCP_ALL_VENT_CLOSE_CMD, 1 );
						}
						else
						{
							pGPC->DMC_MAC( 3, D_DEU_NUMBER() );// ILLEGAL ENTRY
						}
					}
					else
					{
						pGPC->DMC_MAC( 3, D_DEU_NUMBER() );// ILLEGAL ENTRY
					}
					break;
				case 45:
					if (pGPC->ReadCOMPOOL_IS( SCP_OPS3_INDICATOR ) == 1)
					{
						pGPC->WriteCOMPOOL_IS( SCP_WRAP_MODE, (pGPC->ReadCOMPOOL_IS( SCP_WRAP_MODE ) == 0) ? 1 : 0 );
					}
					else
					{
						pGPC->DMC_MAC( 3, D_DEU_NUMBER() );// ILLEGAL ENTRY
					}
					break;
				case 50:
					if ((pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_102 ) == 1) || (pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_103 ) == 1) || (pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_601 ) == 1))
					{
						pGPC->WriteCOMPOOL_IS( SCP_ABT_THROT_CMD, 1 );
						pGPC->WriteCOMPOOL_IS( SCP_NOM_THROT_CMD, 0 );
						pGPC->WriteCOMPOOL_IS( SCP_MAX_THROT_CMD, 0 );
					}
					else
					{
						pGPC->DMC_MAC( 3, D_DEU_NUMBER() );// ILLEGAL ENTRY
					}
					break;
				case 51:
					if ((pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_102 ) == 1) || (pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_103 ) == 1) || (pGPC->ReadCOMPOOL_IS( SCP_MM_CODE_601 ) == 1))
					{
						pGPC->WriteCOMPOOL_IS( SCP_NOM_THROT_CMD, 1 );
						pGPC->WriteCOMPOOL_IS( SCP_ABT_THROT_CMD, 0 );
						pGPC->WriteCOMPOOL_IS( SCP_MAX_THROT_CMD, 0 );
					}
					else
					{
						pGPC->DMC_MAC( 3, D_DEU_NUMBER() );// ILLEGAL ENTRY
					}
					break;
				default:
					pGPC->DMC_MAC( 3, D_DEU_NUMBER() );// ILLEGAL ENTRY
					break;
			}
		}
		return;
	}

	void OVERRIDE_SPEC_Block_1::CleanUp( void )
	{
		// TODO
		return;
	}



	OVERRIDE_SPEC::OVERRIDE_SPEC( SimpleGPCSystem* pGPC ):ControlSegmentSPEC( pGPC, "OVERRIDE_SPEC" )
	{
		Blocks.push_back( new OVERRIDE_SPEC_Block_1( pGPC, this ) );
		return;
	}

	void OVERRIDE_SPEC::Init( void )
	{
		pGPC->SCHEDULE( "OVERRIDE_SPEC_FUNC" );
		return;
	}

	void OVERRIDE_SPEC::CleanUp( void )
	{
		pGPC->CANCEL( "OVERRIDE_SPEC_FUNC" );
		return;
	}

	bool OVERRIDE_SPEC::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentSPEC::OnParseLine( keyword, value );
	}

	void OVERRIDE_SPEC::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentSPEC::OnSaveState( scn );
		return;
	}
}
