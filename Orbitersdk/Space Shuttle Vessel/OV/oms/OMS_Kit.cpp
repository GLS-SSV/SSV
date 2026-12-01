#include "OMS_Kit.h"
#include <MotorValve.h>
#include <SolenoidValve.h>
#include <EngConst.h>
#include "../Atlantis.h"
#include "../ParameterValues.h"
#include "../../CommonDefs.h"
#include <cassert>


namespace oms
{
	const static char* MESHNAME = "SSV\\OV\\OMS_Kit";

	constexpr double VLV_OP = 0.95;// 0 = CL, 1 = OP

	constexpr VECTOR3 MESH_OFFSET = {0.0, 0.0, 0.0};// [m]

	constexpr double EMPTY_MASS[3] = {2978 * LBM2KG, 3955 * LBM2KG, 5257 * LBM2KG};// structure + empty tanks [kg]


	OMS_Kit::OMS_Kit( AtlantisSubsystemDirector* _director, const unsigned int tanksets ):AtlantisSubsystem( _director, "OMS_KIT" )
	{
		assert( (tanksets >= 1) && (tanksets <= 3) && "OMS_Kit::OMS_Kit.tanksets" );
		this->tanksets = tanksets;

		HeTankPressure1 = Sensor( 0.0, 5000.0 );
		HeTankPressure2 = Sensor( 0.0, 5000.0 );
		
		vman.AddValve( OMSHeliumIsolationAVlv = new SolenoidValve_2( "OMS Helium Isolation A", 0.0, 1000.0, true, nullptr, nullptr ) );
		vman.AddValve( OMSHeliumIsolationBVlv = new SolenoidValve_2( "OMS Helium Isolation B", 0.0, 1000.0, true, nullptr, nullptr ) );
		vman.AddValve( OMSVaporIsolation1Vlv = new SolenoidValve_2( "OMS Vapor Isolation 1", 0.0, 1000.0, true, nullptr, nullptr ) );
		vman.AddValve( OMSVaporIsolation2Vlv = new SolenoidValve_2( "OMS Vapor Isolation 2", 0.0, 1000.0, true, nullptr, nullptr ) );

		vman.AddValve( OMSFuelTankIsolationAVlv = new MotorValve( "OMS Fuel Tank Isolation A", 0.0, 100.0, nullptr, nullptr ) );
		vman.AddValve( OMSOxidTankIsolationAVlv = new MotorValve( "OMS Oxid Tank Isolation A", 0.0, 100.0, nullptr, nullptr ) );
		vman.AddValve( OMSFuelTankIsolationBVlv = new MotorValve( "OMS Fuel Tank Isolation B", 0.0, 100.0, nullptr, nullptr ) );
		vman.AddValve( OMSOxidTankIsolationBVlv = new MotorValve( "OMS Oxid Tank Isolation B", 0.0, 100.0, nullptr, nullptr ) );

		mesh_idx = MESH_UNDEFINED;
		hMesh = oapiLoadMeshGlobal( MESHNAME );
		return;
	}

	OMS_Kit::~OMS_Kit( void )
	{
	}

	double OMS_Kit::GetSubsystemMass( void ) const
	{
		return EMPTY_MASS[tanksets - 1];
	}

	void OMS_Kit::Realize( void )
	{
		DiscreteBundle* pBundle;
		pBundle = BundleManager()->CreateBundle( "ROMS_HE_VAPOR_ISOL_A", 8 );
		OMSHeliumIsolationAVlv->ConnectInput( 0, pBundle, 0 );
		OMSHeliumIsolationAVlv->ConnectPositionSensor( 0, true, pBundle, 1 );
		OMSHeliumIsolationBVlv->ConnectInput( 0, pBundle, 2 );
		OMSHeliumIsolationBVlv->ConnectPositionSensor( 0, true, pBundle, 3 );
		OMSVaporIsolation1Vlv->ConnectInput( 0, pBundle, 4 );
		OMSVaporIsolation1Vlv->ConnectPositionSensor( 0, true, pBundle, 5 );
		OMSVaporIsolation2Vlv->ConnectInput( 0, pBundle, 6 );
		OMSVaporIsolation2Vlv->ConnectPositionSensor( 0, true, pBundle, 7 );
		OMS_HE_ISOV_A_POWER_OP.Connect( pBundle, 0 );
		OMS_HE_ISOV_B_POWER_OP.Connect( pBundle, 2 );
		OMS_VAP_ISOV_1_POWER_OP.Connect( pBundle, 4 );
		OMS_VAP_ISOV_2_POWER_OP.Connect( pBundle, 6 );

		/*pBundle = BundleManager()->CreateBundle( "ROMS_TANK_ISOL_A", 10 );
		OMSFuelTankIsolationAVlv->ConnectInput( pBundle, 0 );
		OMSOxidTankIsolationAVlv->ConnectInput( pBundle, 1 );
		OMSFuelTankIsolationAVlv->ConnectPositionSensor( 0, true, pBundle, 2 );
		OMSFuelTankIsolationAVlv->ConnectPositionSensor( 0, false, pBundle, 3 );
		OMSFuelTankIsolationAVlv->ConnectPositionSensor( 1, true, pBundle, 4 );
		OMSFuelTankIsolationAVlv->ConnectPositionSensor( 1, false, pBundle, 5 );
		OMSOxidTankIsolationAVlv->ConnectPositionSensor( 0, true, pBundle, 6 );
		OMSOxidTankIsolationAVlv->ConnectPositionSensor( 0, false, pBundle, 7 );
		OMSOxidTankIsolationAVlv->ConnectPositionSensor( 1, true, pBundle, 8 );
		OMSOxidTankIsolationAVlv->ConnectPositionSensor( 1, false, pBundle, 9 );

		pBundle = BundleManager()->CreateBundle( "ROMS_TANK_ISOL_B", 10 );
		OMSFuelTankIsolationBVlv->ConnectInput( pBundle, 0 );
		OMSOxidTankIsolationBVlv->ConnectInput( pBundle, 1 );
		OMSFuelTankIsolationBVlv->ConnectPositionSensor( 0, true, pBundle, 2 );
		OMSFuelTankIsolationBVlv->ConnectPositionSensor( 0, false, pBundle, 3 );
		OMSFuelTankIsolationBVlv->ConnectPositionSensor( 1, true, pBundle, 4 );
		OMSFuelTankIsolationBVlv->ConnectPositionSensor( 1, false, pBundle, 5 );
		OMSOxidTankIsolationBVlv->ConnectPositionSensor( 0, true, pBundle, 6 );
		OMSOxidTankIsolationBVlv->ConnectPositionSensor( 0, false, pBundle, 7 );
		OMSOxidTankIsolationBVlv->ConnectPositionSensor( 1, true, pBundle, 8 );
		OMSOxidTankIsolationBVlv->ConnectPositionSensor( 1, false, pBundle, 9 );*/

		pBundle = STS()->BundleManager()->CreateBundle( "OMSKit_DC", 16 );
		OMS_HEPRESS_VAPORISOL_A_SW_OPEN.Connect( pBundle, 0 );
		OMS_HEPRESS_VAPORISOL_A_SW_CLOSE.Connect( pBundle, 1 );
		OMS_HEPRESS_VAPORISOL_B_SW_OPEN.Connect( pBundle, 2 );
		OMS_HEPRESS_VAPORISOL_B_SW_CLOSE.Connect( pBundle, 3 );

		pBundle = BundleManager()->CreateBundle( "ROMS_GPC_CMD", 8 );
		OMS_HE_ISOV_A_OP.Connect( pBundle, 0 );
		OMS_HE_ISOV_B_OP.Connect( pBundle, 1 );
		OMS_VAP_ISOV_1_OP.Connect( pBundle, 2 );
		OMS_VAP_ISOV_2_OP.Connect( pBundle, 3 );

		/*pBundle = BundleManager()->CreateBundle( "ROMS_SENSORS", 16 );
		HeTankPressure1.Connect( pBundle, 3 );
		HeTankPressure2.Connect( pBundle, 4 );*/

		AddMesh();

		STS()->SetOMSKitCap();
		return;
	}

	void OMS_Kit::AddMesh( void )
	{
		VECTOR3 pos = MESH_OFFSET;
		mesh_idx = STS()->AddMesh( hMesh, &pos );
		STS()->SetMeshVisibilityMode( mesh_idx, MESHVIS_EXTERNAL | MESHVIS_VC | MESHVIS_EXTPASS );
		oapiWriteLog( "(SSV_OV) [INFO] OMS Kit mesh added" );
		return;
	}

	bool OMS_Kit::OnParseLine( const char* line )
	{
		return vman.OnParseLine( line );
	}

	void OMS_Kit::OnSaveState( FILEHANDLE scn ) const
	{
		vman.OnSaveState( scn );
		return;
	}

	void OMS_Kit::OnPreStep( double simt, double simdt, double mjd )
	{
		// solenoid valves driver logic
		// OMS Helium Isolation A
		{
			bool op = OMS_HEPRESS_VAPORISOL_A_SW_OPEN || (OMS_HE_ISOV_A_OP && !OMS_HEPRESS_VAPORISOL_A_SW_CLOSE);
			if (op) OMS_HE_ISOV_A_POWER_OP.SetLine();
			else OMS_HE_ISOV_A_POWER_OP.ResetLine();
		}

		// OMS Helium Isolation B
		{
			bool op = OMS_HEPRESS_VAPORISOL_B_SW_OPEN || (OMS_HE_ISOV_B_OP && !OMS_HEPRESS_VAPORISOL_B_SW_CLOSE);
			if (op) OMS_HE_ISOV_B_POWER_OP.SetLine();
			else OMS_HE_ISOV_B_POWER_OP.ResetLine();
		}

		// OMS Vapor Isolation 1
		{
			bool op = OMS_VAP_ISOV_1_OP || OMS_HEPRESS_VAPORISOL_A_SW_OPEN || OMS_HEPRESS_VAPORISOL_B_SW_OPEN;
			if (op) OMS_VAP_ISOV_1_POWER_OP.SetLine();
			else OMS_VAP_ISOV_1_POWER_OP.ResetLine();
		}

		// OMS Vapor Isolation 2
		{
			bool op = OMS_VAP_ISOV_2_OP || OMS_HEPRESS_VAPORISOL_A_SW_OPEN || OMS_HEPRESS_VAPORISOL_B_SW_OPEN;
			if (op) OMS_VAP_ISOV_2_POWER_OP.SetLine();
			else OMS_VAP_ISOV_2_POWER_OP.ResetLine();
		}

		// TODO pre or post?
		vman.OnPostStep( simt, simdt, mjd );
		return;
	}

	bool OMS_Kit::GetFeedStatus( double& press ) const
	{
		if (((OMSFuelTankIsolationAVlv->GetPos() > VLV_OP) && (OMSOxidTankIsolationAVlv->GetPos() > VLV_OP)) ||
			((OMSFuelTankIsolationAVlv->GetPos() > VLV_OP) && (OMSOxidTankIsolationAVlv->GetPos() > VLV_OP)))
		{
			// TODO get press
			press = 120;
			return true;
		}
		return false;
	}
}
