/****************************************************************************
  This file is part of Space Shuttle Vessel

  Entry User Parameter Processing definition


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
/******* SSV File Modification Notice *******
Date         Developer
2020/05/08   GLS
2020/06/20   GLS
2021/07/03   GLS
2021/08/23   GLS
2021/08/24   GLS
2021/12/29   GLS
2022/09/29   GLS
2022/12/23   GLS
2026/12/26   GLS
********************************************/
/****************************************************************************
  This file is part of Space Shuttle Ultra

  Entry User Parameter Processing definition



  Space Shuttle Ultra is free software; you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation; either version 2 of the License, or
  (at your option) any later version.

  Space Shuttle Ultra is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with Space Shuttle Ultra; if not, write to the Free Software
  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA

  See https://www.gnu.org/licenses/old-licenses/gpl-2.0.en.html or
  file Doc\Space Shuttle Ultra\GPL.txt for more details.

  **************************************************************************/
#ifndef __ENTRY_UPP
#define __ENTRY_UPP


#include "../SimpleGPCSoftware.h"


namespace dps
{
	class Entry_UPP:public SimpleGPCSoftware
	{
		private:
			void ENTRY_MID_TARGET( void );
			void ENT_RNG_BEAR( const VECTOR3& R_LS_EF, const MATRIX3& M_EFTORW, const float AZIMUTH_RW, const float P, float& RADIUS_NEP, float& PSHA, const float SIGNY, float& RNG_TO_RW_THRESH, float& DELAZ ) const;

		public:
			explicit Entry_UPP( SimpleGPCSystem* _gpc );
			virtual ~Entry_UPP( void );

			void OnPostStep( double simt, double simdt, double mjd ) override;
	};

}

#endif// __ENTRY_UPP
