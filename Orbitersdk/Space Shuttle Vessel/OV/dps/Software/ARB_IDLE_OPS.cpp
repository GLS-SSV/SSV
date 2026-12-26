#include "ARB_IDLE_OPS.h"


// OPS000
namespace dps
{
	OPS000_Mode_0_Block_1::OPS000_Mode_0_Block_1( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Block( pGPC, pCS, 0001 )
	{
		return;
	}

	void OPS000_Mode_0_Block_1::Init( void )
	{
#ifdef _DEBUG
		oapiWriteLogV( "(SSV_OV) [DEBUG] OPS000_Mode_0_Block_1::Init" );
#endif// _DEBUG
		// TODO
		return;
	}

	void OPS000_Mode_0_Block_1::Input( void )
	{
#ifdef _DEBUG
		oapiWriteLogV( "(SSV_OV) [DEBUG] OPS000_Mode_0_Block_1::Input" );
#endif// _DEBUG
		if (KEY() == ITEM())
		{
			switch (ITEM_NO())
			{
				case 1:
					// MC
					/*{
						int nNew;
						if (GetIntegerUnsigned( Data, nNew ))
						{
							if ((nNew >= 1) && (nNew <= 9) && (nNew != 5) && (nNew != 7))
							{
								// TODO
							}
							else return false;
						}
						else return false;
					}*/
					break;
				case 2:
				case 3:
				case 4:
				case 5:
				case 6:
					// GPC
					/*{
						int nNew;
						if (GetIntegerUnsigned( Data, nNew ))
						{
							if ((nNew == 0) || (nNew == (item - 1)))
							{
								// TODO
							}
							else return false;
						}
						else return false;
					}*/
					break;
					// CZ2V_STRING_MC
				case 7:
				case 8:
				case 9:
				case 10:
				case 11:
					// FC / PL
					/*{
						int nNew;
						if (GetIntegerUnsigned( Data, nNew ))
						{
							if ((nNew >= 0) && (nNew <= 5))
							{
								// TODO
							}
							else return false;
						}
						else return false;
					}*/
					break;
				case 12:
				case 13:
				case 14:
				case 15:
					// CRT
					/*{
						int nNew;
						if (GetIntegerUnsigned( Data, nNew ))
						{
							if ((nNew >= 0) && (nNew <= 5))
							{
								// TODO
							}
							else return false;
						}
						else return false;
					}*/
					break;
				case 16:
				case 17:
				case 18:
				case 19:
					// Launch / MM
					/*{
						int nNew;
						if (GetIntegerUnsigned( Data, nNew ))
						{
							if ((nNew >= 0) && (nNew <= 5))
							{
								// TODO
							}
							else return false;
						}
						else return false;
					}*/
					break;
				case 26:
					/*{
						int nNew;
						if (GetIntegerUnsigned( Data, nNew ))
						{
							if (((nNew >= 100) && (nNew <= 110)) || ((nNew >= 200) && (nNew <= 210)))
							{
								engunit_hex = nNew;
								for (int i = 0; i < 6; i++)
								{
									addidvalid[i] = false;
								}
							}
							else return false;
						}
						else return false;
					}*/
					break;
				case 27:
					/*engunit_hex = 0;
					for (int i = 0; i < 6; i++)
					{
						addidvalid[i] = false;
					}*/
					break;
				case 28:
				case 30:
				case 32:
				case 34:
				case 36:
				case 38:
					/*{
						unsigned int nNew;
						if (GetIntegerHex( Data, nNew ))
						{
							if (nNew < (SIMPLECOMPOOL_SIZE - ((engunit_hex >= 200) ? 1 : 0)))// limit to "last - 1" for 32b
							{
								addid[(item - 28) / 2] = nNew;
								addidvalid[(item - 28) / 2] = true;
							}
							else return false;
						}
						else return false;
					}*/
					break;
				default:
					pGPC->DMC_MAC( 3, D_DEU_NUMBER() );// ILLEGAL ENTRY
					return;
			}
		}
		return;
	}

	void OPS000_Mode_0_Block_1::CleanUp( void )
	{
#ifdef _DEBUG
		oapiWriteLogV( "(SSV_OV) [DEBUG] OPS000_Mode_0_Block_1::CleanUp" );
#endif// _DEBUG
		// TODO
		return;
	}


	OPS000_Mode_0::OPS000_Mode_0( SimpleGPCSystem* pGPC, ControlSegment* pCS ):CS_Mode( pGPC, pCS, 0 )
	{
		Blocks.push_back( new OPS000_Mode_0_Block_1( pGPC, pCS ) );
		return;
	}

	void OPS000_Mode_0::Init( void )
	{
#ifdef _DEBUG
		oapiWriteLogV( "(SSV_OV) [DEBUG] OPS000_Mode_0::Init" );
#endif// _DEBUG
		// TODO
		return;
	}

	void OPS000_Mode_0::CleanUp( void )
	{
#ifdef _DEBUG
		oapiWriteLogV( "(SSV_OV) [DEBUG] OPS000_Mode_0::CleanUp" );
#endif// _DEBUG
		// TODO
		return;
	}


	ARB_IDLE_OPS::ARB_IDLE_OPS( SimpleGPCSystem* pGPC ):ControlSegmentOPS( pGPC, "ARB_IDLE_OPS" )
	{
		Modes.push_back( new OPS000_Mode_0( pGPC, this ) );
		return;
	}

	void ARB_IDLE_OPS::Init( void )
	{
#ifdef _DEBUG
		oapiWriteLogV( "(SSV_OV) [DEBUG] ARB_IDLE_OPS::Init" );
#endif// _DEBUG
		pGPC->WriteCOMPOOL_A2IS( SCP_CZ1V_SYSUM_PAGE, 1, 1, 0, 3, 2 );
		pGPC->WriteCOMPOOL_A2IS( SCP_CZ1V_SYSUM_PAGE, 1, 2, 0, 3, 2 );
		return;
	}

	void ARB_IDLE_OPS::CleanUp( void )
	{
#ifdef _DEBUG
		oapiWriteLogV( "(SSV_OV) [DEBUG] ARB_IDLE_OPS::CleanUp" );
#endif// _DEBUG
		// TODO
		return;
	}

	bool ARB_IDLE_OPS::OnParseLine( const char* keyword, const char* value )
	{
		return ControlSegmentOPS::OnParseLine( keyword, value );
	}

	void ARB_IDLE_OPS::OnSaveState( FILEHANDLE scn ) const
	{
		ControlSegmentOPS::OnSaveState( scn );
		return;
	}
}
