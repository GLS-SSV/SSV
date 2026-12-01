/****************************************************************************
  This file is part of Space Shuttle Vessel

  CCTV monitor definition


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
#ifndef __CTVM_H_
#define __CTVM_H_


#include "AtlantisVCComponent.h"
#include "discsignals.h"


namespace vc
{
	class CTVM:public AtlantisVCComponent
	{
		private:
			bool power;
			unsigned short id;
			unsigned short menuoptions[3];
			unsigned short menuselect;
			bool powerswitch;
			bool menu;
			bool selectpressed;
			bool functionleft;
			bool functionright;
			double menutime;
			double contrast;
			double brightness;
			double color;
			double tint;
			short drivecontrast;
			short drivebrightness;
			short drivecolor;
			short drivetint;

			SURFHANDLE hSurf;

			MGROUP_ROTATE* pPower;
			MGROUP_ROTATE* pFunction;
			MGROUP_TRANSLATE* pSelect;
			MGROUP_ROTATE* pContrast;
			MGROUP_ROTATE* pBrightness;
			MGROUP_ROTATE* pColor;
			MGROUP_ROTATE* pTint;

			UINT anim_power;
			UINT anim_function;
			UINT anim_select;
			UINT anim_contrast;
			UINT anim_brightness;
			UINT anim_color;
			UINT anim_tint;

			VECTOR3 refPower;
			VECTOR3 refFunction;
			VECTOR3 refContrastBrightness;
			VECTOR3 refColorTint;
			VECTOR3 dirPower;
			VECTOR3 dirFunction;
			VECTOR3 dirSelect;

			UINT grpPower;
			UINT grpFunction;
			UINT grpSelect;
			UINT grpContrast;
			UINT grpBrightness;
			UINT grpColor;
			UINT grpTint;
			DWORD grpPowerLight;
			DWORD texScreen;
			UINT panelmesh;
			UINT matScreen;

			discsignals::DiscInPort PowerSource;

			void OnPowerOn( void );
			void OnPowerOff( void );
			void OnPowerChange( void );
			void OnSelectPress( void );
			void OnSelectDepress( void );
			void OnFunctionLeft( void );
			void OnFunctionCenter( void );
			void OnFunctionRight( void );
			void OnContrastLeft( void );
			void OnContrastCenter( void );
			void OnContrastRight( void );
			void OnBrightnessLeft( void );
			void OnBrightnessCenter( void );
			void OnBrightnessRight( void );
			void OnColorLeft( void );
			void OnColorCenter( void );
			void OnColorRight( void );
			void OnTintLeft( void );
			void OnTintCenter( void );
			void OnTintRight( void );

			void UpdateLightUV( void );

		public:
			CTVM( unsigned short id, Atlantis* _sts, const string& _ident );
			virtual ~CTVM( void );

			void SetReferences( const VECTOR3& refPower, const VECTOR3& refFunction, const VECTOR3& refContrastBrightness, const VECTOR3& refColorTint );
			void SetDirections( const VECTOR3& dirPower, const VECTOR3& dirFunction, const VECTOR3& dirSelect );
			void SetGroups( UINT panelmesh, UINT grpPower, UINT grpFunction, UINT grpSelect, DWORD grpPowerLight, UINT grpContrast, UINT grpBrightness, UINT grpColor, DWORD grpTint, DWORD texScreen, DWORD matScreen );
			void ConnectPowerSource( discsignals::DiscreteBundle* pBundle, unsigned short usLine );

			virtual void DefineVCAnimations( UINT vc_idx ) override;
			virtual bool OnMouseEvent( int _event, float x, float y ) override;
			virtual bool OnReadState( FILEHANDLE scn ) override;
			virtual void OnSaveState( FILEHANDLE scn ) const override;
			virtual bool IsMultiLineSaveState( void ) const override { return true; };
			void OnPreStep( double simt, double simdt, double mjd ) override;

			void VisualCreated( void ) override;
			void UpdateScreenBrightness( void );
	};
};


#endif// __CTVM_H_
