/****************************************************************************
  This file is part of Space Shuttle Vessel

  Orbital Maneuvering System Kit subsystem definition


  Space Shuttle Vessel is free software; you can redistribute it and/or
  modify it under the terms of the GNU General Public License as published by
  the Free Software Foundation; either version 2 of the License, or
  (at your option) any later version.

  Space Shuttle Vessel is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with Space Shuttle Vessel; if not, write to the Free Software
  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA

  See https://www.gnu.org/licenses/old-licenses/gpl-2.0.en.html or
  file SSV-LICENSE.txt for more details.

  **************************************************************************/
#ifndef __OMS_KIT_H_
#define __OMS_H_


#include "../AtlantisSubsystem.h"
#include <discsignals.h>
#include <ValveManager.h>
#include <Sensor.h>


using namespace discsignals;

class MotorValve;
class SolenoidValve_2;


namespace oms
{
	class OMS_Kit:public AtlantisSubsystem
	{
		private:
			unsigned int tanksets;

			MESHHANDLE hMesh;
			UINT mesh_idx;


			Sensor HeTankPressure1;
			Sensor HeTankPressure2;

			ValveManager vman;

			SolenoidValve_2* OMSHeliumIsolationAVlv;
			SolenoidValve_2* OMSHeliumIsolationBVlv;
			SolenoidValve_2* OMSVaporIsolation1Vlv;
			SolenoidValve_2* OMSVaporIsolation2Vlv;

			// TODO 2 vlvs in series?
			MotorValve* OMSFuelTankIsolationAVlv;
			MotorValve* OMSOxidTankIsolationAVlv;
			MotorValve* OMSFuelTankIsolationBVlv;
			MotorValve* OMSOxidTankIsolationBVlv;


			DiscInPort OMS_HE_ISOV_A_OP;
			DiscInPort OMS_HEPRESS_VAPORISOL_A_SW_OPEN;
			DiscInPort OMS_HEPRESS_VAPORISOL_A_SW_CLOSE;
			DiscOutPort OMS_HE_ISOV_A_POWER_OP;
			DiscInPort OMS_HE_ISOV_B_OP;
			DiscInPort OMS_HEPRESS_VAPORISOL_B_SW_OPEN;
			DiscInPort OMS_HEPRESS_VAPORISOL_B_SW_CLOSE;
			DiscOutPort OMS_HE_ISOV_B_POWER_OP;

			DiscInPort OMS_VAP_ISOV_1_OP;
			DiscOutPort OMS_VAP_ISOV_1_POWER_OP;
			DiscInPort OMS_VAP_ISOV_2_OP;
			DiscOutPort OMS_VAP_ISOV_2_POWER_OP;


			void AddMesh( void );


		public:
			OMS_Kit( AtlantisSubsystemDirector* _director, const unsigned int tanksets );
			virtual ~OMS_Kit( void );

			double GetSubsystemMass( void ) const;
			void Realize( void ) override;
			bool OnParseLine( const char* line ) override;
			void OnSaveState( FILEHANDLE scn ) const override;
			bool SingleParamParseLine( void ) const override {return true;};
			void OnPreStep( double simt, double simdt, double mjd ) override;

			bool GetFeedStatus( double& press ) const;
	};
}


#endif// __OMS_H_
