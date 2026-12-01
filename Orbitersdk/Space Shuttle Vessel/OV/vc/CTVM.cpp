#include "CTVM.h"
#include "../Atlantis.h"
#include "../VideoControlUnit.h"
#include "../../SSVSound.h"
#include <MathSSV.h>


namespace vc
{
	constexpr int MENUTOP_NAME_Y = static_cast<int>(IMAGE_SIZE * 0.13);// [px]
	constexpr int MENUTOP_OPTION_Y = static_cast<int>(IMAGE_SIZE * 0.155);// [px]

	constexpr int MENUTOP_X[3] = {static_cast<int>(IMAGE_SIZE * 0.15), static_cast<int>(IMAGE_SIZE * 0.275), static_cast<int>(IMAGE_SIZE * 0.4)};// [px]

	constexpr int MENU_SELECT_LINE_OFFSET_X1 = static_cast<int>(IMAGE_SIZE * 0.06);// [px]
	constexpr int MENU_SELECT_LINE_OFFSET_X2 = static_cast<int>(IMAGE_SIZE * 0.05);// [px]
	constexpr int MENU_SELECT_LINE_OFFSET_Y1 = static_cast<int>(IMAGE_SIZE * 0.01);// [px]
	constexpr int MENU_SELECT_LINE_OFFSET_Y2 = static_cast<int>(IMAGE_SIZE * 0.02);// [px]


	constexpr int TOPLINE_Y = static_cast<int>(IMAGE_SIZE * 0.17);// [px]
	constexpr int BOTTOMLINE_Y = static_cast<int>(IMAGE_SIZE * 0.77);// [px]

	constexpr int ZOOMLABEL_X = static_cast<int>(IMAGE_SIZE * 0.15);// [px]
	constexpr int PANLABEL_X = static_cast<int>(IMAGE_SIZE * 0.11);// [px]
	constexpr int TILTLABEL_X = static_cast<int>(IMAGE_SIZE * 0.33);// [px]
	constexpr int NAMELABEL_X = static_cast<int>(IMAGE_SIZE * 0.85);// [px]

	constexpr int CROSSHAIR_LENGTH = 20;// [px]

	constexpr double MENU_DISPLAY_TIME = 10.0;// time menu stays visible after last input [s]

	char* MENU_HEADINGS[3] = {"L-DATA", "C-DATA", "XHAIR"};
	constexpr unsigned int MENU_OPTIONS_MAX_IDX[3] = {1, 2, 2};
	char* MENU_OPTIONS[3][3] = {{"off", "on", ""},
				{"off", "grn", "wht"},
				{"off", "grn", "wht"}};

	#define CR_LIGHT_GREEN RGB( 0, 255, 0 )

	constexpr unsigned int MAX_LIGHT_VTX = 64;
	constexpr float POWER_LIGHT_ON_OFFSET_U = 0.0;
	constexpr float POWER_LIGHT_ON_OFFSET_V = 34.0 / 2048;

	constexpr float SWITCH_ROTATION_RATE = 0.5;// switch full rotation time [1/s]


	static oapi::Pen* skpThickLightGreenPen = NULL;
	static oapi::Pen* skpThinLightGreenPen = NULL;
	static oapi::Font* skpFontData = NULL;
	static oapi::Font* skpFontMenu = NULL;


	CTVM::CTVM( unsigned short id, Atlantis* _sts, const string& _ident ):AtlantisVCComponent( _sts, _ident ),
		power(true), id(id), menuoptions{0,0,0}, menuselect(0), powerswitch(false), menu(false), selectpressed(false), functionleft(false), functionright(false), menutime(0.0),
		contrast(0.5), brightness(0.8), color(0.5), tint(0.5), drivecontrast(0), drivebrightness(0), drivecolor(0), drivetint(0),
		pPower(NULL), pFunction(NULL), pSelect(NULL), pContrast(NULL), pBrightness(NULL), pColor(NULL), pTint(NULL),
		anim_power(NULL), anim_function(NULL), anim_select(NULL), anim_contrast(NULL), anim_brightness(NULL), anim_color(NULL), anim_tint(NULL)
	{
		if (STS()->D3D9())
		{
			if (!(hSurf = oapiCreateSurfaceEx( IMAGE_SIZE, IMAGE_SIZE, OAPISURFACE_RENDER3D | OAPISURFACE_TEXTURE | OAPISURFACE_RENDERTARGET | OAPISURFACE_NOMIPMAPS ))) throw std::exception( "oapiCreateSurfaceEx() failed" );

			if (!skpThickLightGreenPen)
				if (!(skpThickLightGreenPen = oapiCreatePen( 1, 3, CR_LIGHT_GREEN ))) throw std::exception( "oapiCreatePen() failed" );
			if (!skpThinLightGreenPen)
				if (!(skpThinLightGreenPen = oapiCreatePen( 1, 1, CR_LIGHT_GREEN ))) throw std::exception( "oapiCreatePen() failed" );
			if (!skpFontData)
				if (!(skpFontData = oapiCreateFontEx( 34, "Sans", 14, FW_BOLD, FontStyle::FONT_NORMAL, 0.0f ))) throw std::exception( "oapiCreateFontEx() failed" );
			if (!skpFontMenu)
				if (!(skpFontMenu = oapiCreateFontEx( 17, "Sans", 7, FW_BOLD, FontStyle::FONT_NORMAL, 0.0f ))) throw std::exception( "oapiCreateFontEx() failed" );}
		else
		{
			hSurf = NULL;
		}
		return;
	}

	CTVM::~CTVM( void )
	{
		if (skpThickLightGreenPen)
		{
			oapiReleasePen( skpThickLightGreenPen );
			skpThickLightGreenPen = NULL;
		}
		if (skpThinLightGreenPen)
		{
			oapiReleasePen( skpThinLightGreenPen );
			skpThinLightGreenPen = NULL;
		}
		if (skpFontData)
		{
			oapiReleaseFont( skpFontData );
			skpFontData = NULL;
		}
		if (skpFontMenu)
		{
			oapiReleaseFont( skpFontMenu );
			skpFontMenu = NULL;
		}

		if (pPower) delete pPower;
		if (pFunction) delete pFunction;
		if (pSelect) delete pSelect;
		if (pContrast) delete pContrast;
		if (pBrightness) delete pBrightness;
		if (pColor) delete pColor;
		if (pTint) delete pTint;

		if (hSurf) oapiDestroySurface( hSurf );
		return;
	}

	void CTVM::SetReferences( const VECTOR3& refPower, const VECTOR3& refFunction, const VECTOR3& refContrastBrightness, const VECTOR3& refColorTint )
	{
		this->refPower = refPower;
		this->refFunction = refFunction;
		this->refContrastBrightness = refContrastBrightness;
		this->refColorTint = refColorTint;
		return;
	}

	void CTVM::SetDirections( const VECTOR3& dirPower, const VECTOR3& dirFunction, const VECTOR3& dirSelect )
	{
		this->dirPower = dirPower;
		this->dirFunction = dirFunction;
		this->dirSelect = dirSelect;
		return;
	}

	void CTVM::SetGroups( UINT panelmesh, UINT grpPower, UINT grpFunction, UINT grpSelect, DWORD grpPowerLight, UINT grpContrast, UINT grpBrightness, UINT grpColor, DWORD grpTint, DWORD texScreen, DWORD matScreen )
	{
		this->panelmesh = panelmesh;
		this->grpPower = grpPower;
		this->grpFunction = grpFunction;
		this->grpSelect = grpSelect;
		this->grpPowerLight = grpPowerLight;
		this->grpContrast = grpContrast;
		this->grpBrightness = grpBrightness;
		this->grpColor = grpColor;
		this->grpTint = grpTint;
		this->texScreen = texScreen;
		this->matScreen = matScreen;
		return;
	}

	void CTVM::ConnectPowerSource( discsignals::DiscreteBundle* pBundle, unsigned short usLine )
	{
		PowerSource.Connect( pBundle, usLine );
		return;
	}

	void CTVM::DefineVCAnimations( UINT vc_idx )
	{
		pPower = new MGROUP_ROTATE( vc_idx, &grpPower, 1, refPower, dirPower, static_cast<float>(66.0 * RAD) );
		anim_power = STS()->CreateAnimation( 0.5 );
		STS()->AddAnimationComponent( anim_power, 0.0, 1.0, pPower, NULL );
		OnPowerChange();

		pFunction = new MGROUP_ROTATE( vc_idx, &grpFunction, 1, refFunction, dirFunction, static_cast<float>(66.0 * RAD) );
		anim_function = STS()->CreateAnimation( 0.5 );
		STS()->AddAnimationComponent( anim_function, 0.0, 1.0, pFunction, NULL );

		pSelect = new MGROUP_TRANSLATE( vc_idx, &grpSelect, 1, dirSelect * 0.0025 );
		anim_select = STS()->CreateAnimation( 0.0 );
		STS()->AddAnimationComponent( anim_select, 0.0, 1.0, pSelect, NULL );

		pContrast = new MGROUP_ROTATE( vc_idx, &grpContrast, 1, refContrastBrightness, -dirSelect, static_cast<float>(300.0 * RAD) );
		anim_contrast = STS()->CreateAnimation( 0.5 );
		STS()->AddAnimationComponent( anim_contrast, 0.0, 1.0, pContrast, NULL );
		STS()->SetAnimation( anim_contrast, contrast );

		pBrightness = new MGROUP_ROTATE( vc_idx, &grpBrightness, 1, refContrastBrightness, -dirSelect, static_cast<float>(300.0 * RAD) );
		anim_brightness = STS()->CreateAnimation( 0.5 );
		STS()->AddAnimationComponent( anim_brightness, 0.0, 1.0, pBrightness, NULL );
		STS()->SetAnimation( anim_brightness, brightness );

		pColor = new MGROUP_ROTATE( vc_idx, &grpColor, 1, refColorTint, -dirSelect, static_cast<float>(300.0 * RAD) );
		anim_color = STS()->CreateAnimation( 0.5 );
		STS()->AddAnimationComponent( anim_color, 0.0, 1.0, pColor, NULL );
		STS()->SetAnimation( anim_color, color );

		pTint = new MGROUP_ROTATE( vc_idx, &grpTint, 1, refColorTint, -dirSelect, static_cast<float>(300.0 * RAD) );
		anim_tint = STS()->CreateAnimation( 0.5 );
		STS()->AddAnimationComponent( anim_tint, 0.0, 1.0, pTint, NULL );
		STS()->SetAnimation( anim_tint, tint );
		return;
	}

	bool CTVM::OnMouseEvent( int _event, float x, float y )
	{
		constexpr float power_x_min = 0.2036f;
		constexpr float power_x_max = 0.3671f;
		constexpr float power_y_min = 0.1467f;
		constexpr float power_y_max = 0.2495f;

		constexpr float select_x_min = 0.1774f;
		constexpr float select_x_max = 0.4237f;
		constexpr float select_y_min = 0.3321f;
		constexpr float select_y_max = 0.4129f;

		constexpr float function_x_min = 0.3274f;
		constexpr float function_x_max = 0.6402f;
		constexpr float function_y_min = 0.4610f;
		constexpr float function_y_max = 0.5148f;

		constexpr float contrast_x_min = 0.3048f;
		constexpr float contrast_x_max = 0.7058f;
		constexpr float contrast_y_min = 0.5899f;
		constexpr float contrast_y_max = 0.6390f;

		constexpr float brightness_x_min = 0.3048f;
		constexpr float brightness_x_max = 0.7058f;
		constexpr float brightness_y_min = 0.7311f;
		constexpr float brightness_y_max = 0.7785f;

		constexpr float color_x_min = 0.3048f;
		constexpr float color_x_max = 0.7058f;
		constexpr float color_y_min = 0.7951f;
		constexpr float color_y_max = 0.8483f;

		constexpr float tint_x_min = 0.3048f;
		constexpr float tint_x_max = 0.7058f;
		constexpr float tint_y_min = 0.9233f;
		constexpr float tint_y_max = 0.9700f;

		// power
		if ((x > power_x_min) && (x < power_x_max))
		{
			if ((y > power_y_min) && (y < (power_y_min + 0.4 * (power_y_max - power_y_min))))
			{
				// on
				if (_event & PANEL_MOUSE_LBDOWN)
				{
					OnPowerOn();
					SoundPlay( STS()->GetSound(), SWITCH_THROW_SOUND );
					return true;
				}
			}
			else if ((y < power_y_max) && (y > (power_y_max - 0.4 * (power_y_max - power_y_min))))
			{
				// off
				if (_event & PANEL_MOUSE_LBDOWN)
				{
					OnPowerOff();
					SoundPlay( STS()->GetSound(), SWITCH_THROW_SOUND );
					return true;
				}
			}
		}
		// select
		if ((x > select_x_min) && (x < select_x_max))
		{
			if ((y > select_y_min) && (y < select_y_max))
			{
				if (_event & PANEL_MOUSE_LBDOWN)
				{
					OnSelectPress();
					SoundPlay( STS()->GetSound(), KEY_PRESS_SOUND );
					return true;
				}
				else if (_event & PANEL_MOUSE_LBUP)
				{
					OnSelectDepress();
					return true;
				}
			}
		}
		// function
		if ((y > function_y_min) && (y < function_y_max))
		{
			if ((x > function_x_min) && (x < (function_x_min + 0.4 * (function_x_max - function_x_min))))
			{
				if (_event & PANEL_MOUSE_LBDOWN)
				{
					OnFunctionLeft();
					SoundPlay( STS()->GetSound(), SWITCH_THROW_SOUND );
					return true;
				}
				else if (_event & PANEL_MOUSE_LBUP)
				{
					OnFunctionCenter();
					SoundPlay( STS()->GetSound(), SWITCH_THROW_SOUND );
					return true;
				}
			}
			else if ((x < function_x_max) && (x > (function_x_max - 0.4 * (function_x_max - function_x_min))))
			{
				if (_event & PANEL_MOUSE_LBDOWN)
				{
					OnFunctionRight();
					SoundPlay( STS()->GetSound(), SWITCH_THROW_SOUND );
					return true;
				}
				else if (_event & PANEL_MOUSE_LBUP)
				{
					OnFunctionCenter();
					SoundPlay( STS()->GetSound(), SWITCH_THROW_SOUND );
					return true;
				}
			}
		}
		// contrast
		if ((y > contrast_y_min) && (y < contrast_y_max))
		{
			if ((x > contrast_x_min) && (x < (contrast_x_min + 0.4 * (contrast_x_max - contrast_x_min))))
			{
				if (_event & PANEL_MOUSE_LBDOWN)
				{
					OnContrastLeft();
					return true;
				}
				else if (_event & PANEL_MOUSE_LBUP)
				{
					OnContrastCenter();
					return true;
				}
			}
			else if ((x < contrast_x_max) && (x > (contrast_x_max - 0.4 * (contrast_x_max - contrast_x_min))))
			{
				if (_event & PANEL_MOUSE_LBDOWN)
				{
					OnContrastRight();
					return true;
				}
				else if (_event & PANEL_MOUSE_LBUP)
				{
					OnContrastCenter();
					return true;
				}
			}
		}
		// brightness
		if ((y > brightness_y_min) && (y < brightness_y_max))
		{
			if ((x > brightness_x_min) && (x < (brightness_x_min + 0.4 * (brightness_x_max - brightness_x_min))))
			{
				if (_event & PANEL_MOUSE_LBDOWN)
				{
					OnBrightnessLeft();
					return true;
				}
				else if (_event & PANEL_MOUSE_LBUP)
				{
					OnBrightnessCenter();
					return true;
				}
			}
			else if ((x < brightness_x_max) && (x > (brightness_x_max - 0.4 * (brightness_x_max - brightness_x_min))))
			{
				if (_event & PANEL_MOUSE_LBDOWN)
				{
					OnBrightnessRight();
					return true;
				}
				else if (_event & PANEL_MOUSE_LBUP)
				{
					OnBrightnessCenter();
					return true;
				}
			}
		}
		// color
		if ((y > color_y_min) && (y < color_y_max))
		{
			if ((x > color_x_min) && (x < (color_x_min + 0.4 * (color_x_max - color_x_min))))
			{
				if (_event & PANEL_MOUSE_LBDOWN)
				{
					OnColorLeft();
					return true;
				}
				else if (_event & PANEL_MOUSE_LBUP)
				{
					OnColorCenter();
					return true;
				}
			}
			else if ((x < color_x_max) && (x > (color_x_max - 0.4 * (color_x_max - color_x_min))))
			{
				if (_event & PANEL_MOUSE_LBDOWN)
				{
					OnColorRight();
					return true;
				}
				else if (_event & PANEL_MOUSE_LBUP)
				{
					OnColorCenter();
					return true;
				}
			}
		}
		// tint
		if ((y > tint_y_min) && (y < tint_y_max))
		{
			if ((x > tint_x_min) && (x < (tint_x_min + 0.4 * (tint_x_max - tint_x_min))))
			{
				if (_event & PANEL_MOUSE_LBDOWN)
				{
					OnTintLeft();
					return true;
				}
				else if (_event & PANEL_MOUSE_LBUP)
				{
					OnTintCenter();
					return true;
				}
			}
			else if ((x < tint_x_max) && (x > (tint_x_max - 0.4 * (tint_x_max - tint_x_min))))
			{
				if (_event & PANEL_MOUSE_LBDOWN)
				{
					OnTintRight();
					return true;
				}
				else if (_event & PANEL_MOUSE_LBUP)
				{
					OnTintCenter();
					return true;
				}
			}
		}
		return false;
	}

	void CTVM::OnPowerOn( void )
	{
		powerswitch = true;
		OnPowerChange();
		return;
	}

	void CTVM::OnPowerOff( void )
	{
		powerswitch = false;
		OnPowerChange();
		return;
	}

	void CTVM::OnPowerChange( void )
	{
		STS()->SetAnimation( anim_power, powerswitch ? 1.0 : 0.0 );
		return;
	}

	void CTVM::OnSelectPress( void )
	{
		selectpressed = true;
		STS()->SetAnimation( anim_select, 1.0 );
		return;
	}

	void CTVM::OnSelectDepress( void )
	{
		STS()->SetAnimation( anim_select, 0.0 );
		return;
	}

	void CTVM::OnFunctionLeft( void )
	{
		functionleft = true;
		STS()->SetAnimation( anim_function, 1.0 );
		return;
	}

	void CTVM::OnFunctionCenter( void )
	{
		STS()->SetAnimation( anim_function, 0.5 );
		return;
	}

	void CTVM::OnFunctionRight( void )
	{
		functionright = true;
		STS()->SetAnimation( anim_function, 0.0 );
		return;
	}

	void CTVM::OnContrastLeft( void )
	{
		drivecontrast = -1;
		return;
	}

	void CTVM::OnContrastCenter( void )
	{
		drivecontrast = 0;
		return;
	}

	void CTVM::OnContrastRight( void )
	{
		drivecontrast = 1;
		return;
	}

	void CTVM::OnBrightnessLeft( void )
	{
		drivebrightness = -1;
		return;
	}

	void CTVM::OnBrightnessCenter( void )
	{
		drivebrightness = 0;
		return;
	}

	void CTVM::OnBrightnessRight( void )
	{
		drivebrightness = 1;
		return;
	}

	void CTVM::OnColorLeft( void )
	{
		drivecolor = -1;
		return;
	}

	void CTVM::OnColorCenter( void )
	{
		drivecolor = 0;
		return;
	}

	void CTVM::OnColorRight( void )
	{
		drivecolor = 1;
		return;
	}

	void CTVM::OnTintLeft( void )
	{
		drivetint = -1;
		return;
	}

	void CTVM::OnTintCenter( void )
	{
		drivetint = 0;
		return;
	}

	void CTVM::OnTintRight( void )
	{
		drivetint = 1;
		return;
	}

	bool CTVM::OnReadState( FILEHANDLE scn )
	{
		char* line;

		while (oapiReadScenario_nextline( scn, line ))
		{
			if (!_strnicmp( line, "@ENDOBJECT", 10 ))
			{
				return true;
			}
			else if (!_strnicmp( line, "POWER", 5 ))
			{
				if (!_strnicmp( line + 6, "ON", 2 )) powerswitch = true;
			}
			else if (!_strnicmp( line, "L-DATA", 6 ))
			{
				sscanf_s( (char*)(line + 7), "%hu", &menuoptions[0] );
				if (menuoptions[0] > MENU_OPTIONS_MAX_IDX[0]) menuoptions[0] = MENU_OPTIONS_MAX_IDX[0];
			}
			else if (!_strnicmp( line, "C-DATA", 6 ))
			{
				sscanf_s( (char*)(line + 7), "%hu", &menuoptions[1] );
				if (menuoptions[1] > MENU_OPTIONS_MAX_IDX[1]) menuoptions[1] = MENU_OPTIONS_MAX_IDX[1];
			}
			else if (!_strnicmp( line, "XHAIR", 5 ))
			{
				sscanf_s( (char*)(line + 6), "%hu", &menuoptions[2] );
				if (menuoptions[2] > MENU_OPTIONS_MAX_IDX[2]) menuoptions[2] = MENU_OPTIONS_MAX_IDX[2];
			}
			else if (!_strnicmp( line, "CONTRAST", 8 ))
			{
				sscanf_s( (char*)(line + 8), "%lf", &contrast );
				contrast = range( 0.0, contrast, 1.0 );
			}
			else if (!_strnicmp( line, "BRIGHTNESS", 10 ))
			{
				sscanf_s( (char*)(line + 10), "%lf", &brightness );
				brightness = range( 0.0, brightness, 1.0 );
			}
			else if (!_strnicmp( line, "COLOR", 5 ))
			{
				sscanf_s( (char*)(line + 5), "%lf", &color );
				color = range( 0.0, color, 1.0 );
			}
			else if (!_strnicmp( line, "TINT", 4 ))
			{
				sscanf_s( (char*)(line + 4), "%lf", &tint );
				tint = range( 0.0, tint, 1.0 );
			}
		}
		return false;
	}

	void CTVM::OnSaveState( FILEHANDLE scn ) const
	{
		oapiWriteScenario_string( scn, "POWER", powerswitch ? "ON" : "OFF" );
		oapiWriteScenario_int( scn, "L-DATA", menuoptions[0] );
		oapiWriteScenario_int( scn, "C-DATA", menuoptions[1] );
		oapiWriteScenario_int( scn, "XHAIR", menuoptions[2] );
		oapiWriteScenario_float( scn, "CONTRAST", contrast );
		oapiWriteScenario_float( scn, "BRIGHTNESS", brightness );
		oapiWriteScenario_float( scn, "COLOR", color );
		oapiWriteScenario_float( scn, "TINT", tint );
		return;
	}

	void CTVM::OnPreStep( double simt, double simdt, double mjd )
	{
		// animate rotary switches
		if (drivecontrast != 0)
		{
			contrast += drivecontrast * SWITCH_ROTATION_RATE * simdt;
			contrast = range( 0.0, contrast, 1.0 );
			STS()->SetAnimation( anim_contrast, contrast );
		}
		if (drivebrightness != 0)
		{
			brightness += drivebrightness * SWITCH_ROTATION_RATE * simdt;
			brightness = range( 0.0, brightness, 1.0 );
			STS()->SetAnimation( anim_brightness, brightness );
			UpdateScreenBrightness();
		}
		if (drivecolor != 0)
		{
			color += drivecolor * SWITCH_ROTATION_RATE * simdt;
			color = range( 0.0, color, 1.0 );
			STS()->SetAnimation( anim_color, color );
		}
		if (drivetint != 0)
		{
			tint += drivetint * SWITCH_ROTATION_RATE * simdt;
			tint = range( 0.0, tint, 1.0 );
			STS()->SetAnimation( anim_tint, tint );
		}

		// only works in D3D9
		if (!STS()->D3D9()) return;

		bool new_power = powerswitch && PowerSource.IsSet();
		if (new_power != power)
		{
			power = new_power;

			selectpressed = false;
			functionleft = false;
			functionright = false;
			menu = false;
			menuselect = 0;
			menuoptions[0] = 0;
			menuoptions[1] = 0;
			menuoptions[2] = 0;

			oapiClearSurface( hSurf );

			UpdateLightUV();
		}
		if (!power) return;

		// handle menu visibility and config
		if (selectpressed || functionleft || functionright)
		{
			// set timer of menu off
			menutime = simt + MENU_DISPLAY_TIME;

			// accept inputs if menu already on
			if (menu)
			{
				if (selectpressed)
				{
					if (menuoptions[menuselect] == MENU_OPTIONS_MAX_IDX[menuselect]) menuoptions[menuselect] = 0;
					else menuoptions[menuselect]++;
				}
				else if (functionleft)
				{
					if (menuselect == 0) menuselect = 2;
					else menuselect--;
				}
				else if (functionright)
				{
					if (menuselect == 2) menuselect = 0;
					else menuselect++;
				}
			}
			else
			{
				// show menu
				menu = true;
			}
			selectpressed = false;
			functionleft = false;
			functionright = false;
		}
		else if (menu)
		{
			if (menutime <= simt)
			{
				menu = false;
			}
		}

		// draw on image
		std::string name = "";
		double pan = 0.0;
		double tilt = 0.0;
		double zoom = 0.0;
		char cbuf[32];

		// get image
		STS()->GetVCU()->GetMonitorImage( id, hSurf, name, pan, tilt, zoom );

		oapi::Sketchpad* skp = oapiGetSketchpad( hSurf );
		if (skp == NULL)
		{
			oapiWriteLog( "(SSV_OV) [ERROR] CTVM skp" );
			return;
		}

		skp->SetTextColor( CR_LIGHT_GREEN );

		//// menu ////
		if (menu)
		{
			skp->SetTextAlign( oapi::Sketchpad::TAlign_horizontal::CENTER );
			skp->SetFont( skpFontMenu );
			skp->SetPen( skpThinLightGreenPen );
			for (int i = 0; i < 3; i++)
			{
				skp->Text( MENUTOP_X[i], MENUTOP_NAME_Y, MENU_HEADINGS[i], strlen( MENU_HEADINGS[i] ) );
				skp->Text( MENUTOP_X[i], MENUTOP_OPTION_Y, MENU_OPTIONS[i][menuoptions[i]], strlen( MENU_OPTIONS[i][menuoptions[i]] ) );
			}

			skp->Line( MENUTOP_X[menuselect] + MENU_SELECT_LINE_OFFSET_X1, MENUTOP_NAME_Y + MENU_SELECT_LINE_OFFSET_Y1, MENUTOP_X[menuselect] + MENU_SELECT_LINE_OFFSET_X2, MENUTOP_NAME_Y + MENU_SELECT_LINE_OFFSET_Y1 );
			skp->Line( MENUTOP_X[menuselect] - MENU_SELECT_LINE_OFFSET_X1, MENUTOP_NAME_Y + MENU_SELECT_LINE_OFFSET_Y1, MENUTOP_X[menuselect] - MENU_SELECT_LINE_OFFSET_X2, MENUTOP_NAME_Y + MENU_SELECT_LINE_OFFSET_Y1 );
			skp->Line( MENUTOP_X[menuselect] + MENU_SELECT_LINE_OFFSET_X1, MENUTOP_NAME_Y + MENU_SELECT_LINE_OFFSET_Y1, MENUTOP_X[menuselect] + MENU_SELECT_LINE_OFFSET_X1, MENUTOP_NAME_Y + MENU_SELECT_LINE_OFFSET_Y2 );
			skp->Line( MENUTOP_X[menuselect] - MENU_SELECT_LINE_OFFSET_X1, MENUTOP_NAME_Y + MENU_SELECT_LINE_OFFSET_Y1, MENUTOP_X[menuselect] - MENU_SELECT_LINE_OFFSET_X1, MENUTOP_NAME_Y + MENU_SELECT_LINE_OFFSET_Y2 );
		}

		skp->SetTextAlign( oapi::Sketchpad::TAlign_horizontal::LEFT );
		skp->SetFont( skpFontData );
		skp->SetPen( skpThickLightGreenPen );

		//// lens data ////
		if (menuoptions[0] == 1)
		{
			// zoom
			sprintf_s( cbuf, 32, "%04.1f ºFOV", zoom );
			skp->Text( ZOOMLABEL_X, TOPLINE_Y, cbuf, strlen( cbuf ) );
		}

		//// camera data ////
		if (menuoptions[1] == 1)
		{
			// pan
			sprintf_s( cbuf, 32, "%+06.1fP", pan );
			skp->Text( PANLABEL_X, BOTTOMLINE_Y, cbuf, strlen( cbuf ) );
			// tilt
			sprintf_s( cbuf, 32, "%+06.1fT", tilt );
			skp->Text( TILTLABEL_X, BOTTOMLINE_Y, cbuf, strlen( cbuf ) );
			// name
			skp->Text( NAMELABEL_X, BOTTOMLINE_Y, name.c_str(), name.length() );
		}

		//// crosshairs ////
		if (menuoptions[2] == 1)
		{
			skp->Line( IMAGE_SIZE2, IMAGE_SIZE2 - CROSSHAIR_LENGTH, IMAGE_SIZE2, IMAGE_SIZE2 + CROSSHAIR_LENGTH );// center V
			skp->Line( IMAGE_SIZE2 - CROSSHAIR_LENGTH, IMAGE_SIZE2, IMAGE_SIZE2 + CROSSHAIR_LENGTH, IMAGE_SIZE2 );// center H
			skp->Line( 0, IMAGE_SIZE2, CROSSHAIR_LENGTH, IMAGE_SIZE2 );// left
			skp->Line( IMAGE_SIZE - CROSSHAIR_LENGTH, IMAGE_SIZE2, IMAGE_SIZE, IMAGE_SIZE2 );// right
			skp->Line( IMAGE_SIZE2, IMAGE_SIZE / 8, IMAGE_SIZE2, (IMAGE_SIZE / 8) + CROSSHAIR_LENGTH );// top
			skp->Line( IMAGE_SIZE2, IMAGE_SIZE - (IMAGE_SIZE / 8) - CROSSHAIR_LENGTH, IMAGE_SIZE2, IMAGE_SIZE );// bottom
		}

		oapiReleaseSketchpad( skp );
		return;
	}

	void CTVM::VisualCreated( void )
	{
		// only works in D3D9
		if (!STS()->D3D9()) return;

		// handle screen texture
		DEVMESHHANDLE hDevMesh = STS()->GetDevMesh( STS()->Get_vis(), panelmesh );
		if (hDevMesh != NULL) oapiSetTexture( hDevMesh, texScreen, hSurf );

		// handle power light
		UpdateLightUV();

		// handle screen brightness
		UpdateScreenBrightness();
		return;
	}

	void CTVM::UpdateLightUV( void )
	{
		if (STS()->Get_vis() == 0) return;
		MESHHANDLE panelTemplate = STS()->GetMeshTemplate( panelmesh );
		MESHGROUPEX* mg = oapiMeshGroupEx( panelTemplate, grpPowerLight );
		DEVMESHHANDLE hDevpanelmesh = STS()->GetDevMesh( STS()->Get_vis(), panelmesh );

		assert( (mg->nVtx <= MAX_LIGHT_VTX) && "CTVM::UpdateLightUV.mg->nVtx" );
		static NTVERTEX Vtx[MAX_LIGHT_VTX];
		for (unsigned short i = 0; i < mg->nVtx; i++)
		{
			Vtx[i].tu = mg->Vtx[i].tu + (power ? POWER_LIGHT_ON_OFFSET_U : 0.0f);
			Vtx[i].tv = mg->Vtx[i].tv + (power ? POWER_LIGHT_ON_OFFSET_V : 0.0f);
		}

		GROUPEDITSPEC grpSpec;
		grpSpec.flags = GRPEDIT_VTXTEX;
		grpSpec.Vtx = Vtx;
		grpSpec.nVtx = mg->nVtx;
		grpSpec.vIdx = NULL;

		oapiEditMeshGroup( hDevpanelmesh, grpPowerLight, &grpSpec );
		return;
	}

	void CTVM::UpdateScreenBrightness( void )
	{
		DEVMESHHANDLE hMesh = STS()->GetDevMesh( STS()->Get_vis(), panelmesh );
		MATERIAL mat;
		oapiMeshMaterial( hMesh, matScreen, &mat );
		mat.emissive.r = mat.emissive.g = mat.emissive.b = (float)brightness;
		oapiSetMaterial( hMesh, matScreen, &mat );
		return;
	}
};
