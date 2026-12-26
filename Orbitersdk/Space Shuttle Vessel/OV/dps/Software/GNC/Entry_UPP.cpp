/******* SSV File Modification Notice *******
Date         Developer
2020/04/01   GLS
2020/05/08   GLS
2020/06/20   GLS
2020/08/24   GLS
2021/08/23   GLS
2021/08/24   GLS
2021/12/29   GLS
2022/03/24   GLS
2022/08/05   GLS
2022/09/29   GLS
2022/12/01   indy91
2022/12/23   GLS
2026/12/26   GLS
********************************************/
#include "Entry_UPP.h"
#include "../../../Atlantis.h"
#include <MathSSV.h>


namespace dps
{
	// K-Loads
	constexpr float A3_TOL = -0.003f;// (V98U9425C) [rad]

	// constants
	constexpr float NAUTMI_PER_FT = 0.00016457884f;// FEET TO NAUTICAL MILES CONVERSION FACTOR (V97U5423C) [NM/ft]


	Entry_UPP::Entry_UPP( SimpleGPCSystem* _gpc ):SimpleGPCSoftware( _gpc, "Entry_UPP" )
	{
		return;
	}

	Entry_UPP::~Entry_UPP( void )
	{
		return;
	}

	void Entry_UPP::OnPostStep( double simt, double simdt, double mjd )
	{
		ENTRY_MID_TARGET();

		double weight = STS()->GetMass();
		WriteCOMPOOL_SS( SCP_WEIGHT, static_cast<float>(weight * KG2LBM * LBS2SL) );
		return;
	}

	void Entry_UPP::ENTRY_MID_TARGET( void )
	{
		VECTOR3 R_LS_EF = ReadCOMPOOL_VD( SCP_R_LS_EF );
		MATRIX3 M_EFTORW = ReadCOMPOOL_MS( SCP_M_EFTORW );
		float AZIMUTH_RW = ReadCOMPOOL_SS( SCP_AZIMUTH_RW );
		float YSGNP = ReadCOMPOOL_SS( SCP_YSGNP );
		float R_NEP = ReadCOMPOOL_SS( SCP_R_NEP );
		float PSHA = ReadCOMPOOL_SS( SCP_PSHA );
		VECTOR3 POSITION_WRT_RUNWAY = ReadCOMPOOL_VS( SCP_POSN_WRT_RW );
		float SIGNY = static_cast<float>(sign( POSITION_WRT_RUNWAY.data[1] ));// TODO calculate in GUIDECOMP()
		float RNG_TO_RW_THRESH;
		float DELAZ;
		ENT_RNG_BEAR( R_LS_EF, M_EFTORW, AZIMUTH_RW, YSGNP, R_NEP, PSHA, SIGNY, RNG_TO_RW_THRESH, DELAZ );

		WriteCOMPOOL_SS( SCP_PSHA, PSHA );
		WriteCOMPOOL_SS( SCP_R_NEP, R_NEP );
		WriteCOMPOOL_SS( SCP_RNG_TO_RW_THRESH, RNG_TO_RW_THRESH );
		WriteCOMPOOL_SS( SCP_DELAZ, DELAZ );
		WriteCOMPOOL_SS( SCP_MEDS_DELAZ, static_cast<float>(fabs( DELAZ )) );
		return;
	}

	void Entry_UPP::ENT_RNG_BEAR( const VECTOR3& R_LS_EF, const MATRIX3& M_EFTORW, const float AZIMUTH_RW, const float P, float& RADIUS_NEP, float& PSHA, const float SIGNY, float& RNG_TO_RW_THRESH, float& DELAZ ) const
	{
		VECTOR3 R_HAC_RW;
		VECTOR3 R_EF = ReadCOMPOOL_VD( SCP_R_EF );
		float RF0 = ReadCOMPOOL_SS( SCP_RF0 );
		float R1 = ReadCOMPOOL_SS( SCP_R1 );
		float R2 = ReadCOMPOOL_SS( SCP_R2 );
		OBJHANDLE hEarth = STS()->GetGravityRef();

		VECTOR3 ECEF_pos = GetPosition_ECEF( STS(), hEarth );
		float R_VEH_MAG = static_cast<float>(length( ECEF_pos ) * MPS2FPS);// TODO calculate in H_HDOT_ACCVERT()


		if (ReadCOMPOOL_SS( SCP_WEIGHT ) < ReadCOMPOOL_SS( SCP_WT_GS1 ))
		{
			R_HAC_RW.data[0] = ReadCOMPOOL_SS( SCP_X_HAC_LOW_MASS );
		}
		else
		{
			R_HAC_RW.data[0] = ReadCOMPOOL_SS( SCP_X_HAC_HIGH_MASS );
		}

		R_HAC_RW.data[1] = P * RF0;
		R_HAC_RW.data[2] = 0.0;

		VECTOR3 R_CC_EF = R_LS_EF + tmul( M_EFTORW, R_HAC_RW );
		VECTOR3 V_NORM = crossp( R_EF, R_CC_EF );
		double R_CC_MAG = length( R_CC_EF );
		double SIN_B = RADIUS_NEP / R_CC_MAG;

		double BEAR_VEH = atan2( V_NORM.data[2] * R_VEH_MAG, V_NORM.data[0] * R_EF.data[1] - V_NORM.data[1] * R_EF.data[0] );

		double BEAR_CC = atan2( V_NORM.data[2] * R_CC_MAG, V_NORM.data[0] * R_CC_EF.data[1] - V_NORM.data[1] * R_CC_EF.data[0] );

		if (BEAR_CC < 0) BEAR_CC += PI2;

		double COS_THET_VEH_CC = dotp( R_EF, R_CC_EF ) / (R_VEH_MAG * R_CC_MAG);
		double SIN_THET_VEH_CC = sqrt( 1 - (COS_THET_VEH_CC * COS_THET_VEH_CC) );

		double COS_THET_VEH_WP1 = COS_THET_VEH_CC + 0.5 * SIN_B * SIN_B * COS_THET_VEH_CC;
		double SIN_BEAR_CORR = SIN_B / SIN_THET_VEH_CC;
		double A2 = acos( COS_THET_VEH_WP1 * SIN_BEAR_CORR );

		double DIST_VEH_WP1 = acos( COS_THET_VEH_WP1 ) * R_CC_MAG;
		double BEAR_VEH_WP1 = BEAR_VEH - P * asin( SIN_BEAR_CORR );
		double A3 = PI05 - A2 + P * (AZIMUTH_RW - BEAR_CC);

		if (fabs( A3 ) > PI)
		{
			A3 -= PI2 * sign( A3 );
		}

		if ((PSHA > (ReadCOMPOOL_SS( SCP_PSHARS ) + 1.0)) || (A3 < A3_TOL) || (P != SIGNY))
		{
			A3 += PI2;
		}

		if (((A3 * DEG) - PSHA) > (530.0 - ReadCOMPOOL_SS( SCP_PSHARS )))
		{
			A3 -= PI2;
		}

		PSHA = static_cast<float>(A3 * DEG);
		RADIUS_NEP = RF0 + (R1 + R2 * PSHA);
		double D_ARC = (RF0 + (0.5 * R1 + 0.3333333 * R2 * PSHA) * PSHA) * PSHA * RAD;

		RNG_TO_RW_THRESH = static_cast<float>((DIST_VEH_WP1 + D_ARC - R_HAC_RW.data[0]) * NAUTMI_PER_FT);

		V_NORM = crossp( R_EF, ReadCOMPOOL_VS( SCP_V_RHO_EF ) );
		double PSI = atan2( V_NORM.data[2] * R_VEH_MAG, V_NORM.data[0] * R_EF.data[1] - V_NORM.data[1] * R_EF.data[0] );

		DELAZ = static_cast<float>(PSI - BEAR_VEH_WP1);

		if (fabs( DELAZ ) > PI) DELAZ -= static_cast<float>(PI2 * sign( DELAZ ));
		return;
	}
}
