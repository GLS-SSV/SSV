#include "OVERRIDE_SPEC_FUNC.h"


namespace dps
{
	OVERRIDE_SPEC_FUNC::OVERRIDE_SPEC_FUNC( SimpleGPCSystem *_gpc ):SimpleGPCSoftware( _gpc, "OVERRIDE_SPEC_FUNC" )
	{
		return;
	}

	OVERRIDE_SPEC_FUNC::~OVERRIDE_SPEC_FUNC( void )
	{
		return;
	}

	void OVERRIDE_SPEC_FUNC::OnPostStep( double simt, double simdt, double mjd )
	{
		return;
	}

	bool OVERRIDE_SPEC_FUNC::OnParseLine( const char* keyword, const char* value )
	{
		return false;
	}

	void OVERRIDE_SPEC_FUNC::OnSaveState( FILEHANDLE scn ) const
	{
		return;
	}
}
