#include "VCAI.h"
#include "vc\vc_defs.h"
#include <algorithm>
#include <Orbitersdk.h>


VCAI::VCAI( VESSEL2* vessel ) : vessel( vessel )
{
	// Initialize commands
	struct Command declutter_hud_left =
	{
	    1,
	    {
		// click down
		{AID_F6_HUD, PANEL_MOUSE_LBDOWN, 0.111180, 0.583268, 0.0},
		{AID_F6_HUD, PANEL_MOUSE_LBUP, 0.111180, 0.583268, 0.2}
	    }
	};
	commands.push_back( declutter_hud_left );

	struct Command declutter_hud_right =
	{
	    2,
	    {
		// click down
		{AID_F8_HUD, PANEL_MOUSE_LBDOWN, 0.104207, 0.573408, 0.0},
		{AID_F8_HUD, PANEL_MOUSE_LBUP, 0.104207, 0.573408, 0.2}
	    }
	};
	commands.push_back( declutter_hud_right );

	struct Command ssme_pb =
	{
	    3,
	    {
		// press buttons
		{AID_C3_HI_1, PANEL_MOUSE_LBDOWN, 0.511891, 0.500988, 0.0},
		{AID_C3_HI_1, PANEL_MOUSE_LBDOWN, 0.140632, 0.686277, 0.0},
		{AID_C3_HI_1, PANEL_MOUSE_LBDOWN, 0.844750, 0.688900, 0.0},
		{AID_C3_HI_1, PANEL_MOUSE_LBUP, 0.511891, 0.500988, 0.5},
		{AID_C3_HI_1, PANEL_MOUSE_LBUP, 0.140632, 0.686277, 0.5},
		{AID_C3_HI_1, PANEL_MOUSE_LBUP, 0.844750, 0.688900, 0.5}
	    }
	};
	commands.push_back( ssme_pb );

	struct Command gear_arm_left =
	{
	    4,
	    {
		// open cover
		{AID_F6, PANEL_MOUSE_LBDOWN, 0.094436, 0.654137, 0.0},
		{AID_F6, PANEL_MOUSE_LBUP, 0.094436, 0.654137, 0.1},
		// press button
		{AID_F6, PANEL_MOUSE_LBDOWN, 0.094436, 0.654137, 0.6},
		{AID_F6, PANEL_MOUSE_LBUP, 0.094436, 0.654137, 1.1},
		// close cover
		{AID_F6, PANEL_MOUSE_LBDOWN, 0.059054, 0.645087, 2.1},
		{AID_F6, PANEL_MOUSE_LBUP, 0.059054, 0.645087, 2.2}
	    }
	};
	commands.push_back( gear_arm_left );

	struct Command gear_deploy_left =
	{
	    5,
	    {
		// open cover
		{AID_F6, PANEL_MOUSE_LBDOWN, 0.182135, 0.656539, 0.0},
		{AID_F6, PANEL_MOUSE_LBUP, 0.182135, 0.656539, 0.1},
		// press button
		{AID_F6, PANEL_MOUSE_LBDOWN, 0.182135, 0.656539, 0.6},
		{AID_F6, PANEL_MOUSE_LBUP, 0.182135, 0.656539, 1.1},
		// close cover
		{AID_F6, PANEL_MOUSE_LBDOWN, 0.148723, 0.649109, 2.1},
		{AID_F6, PANEL_MOUSE_LBUP, 0.148723, 0.649109, 2.2}
	    }
	};
	commands.push_back( gear_deploy_left );

	struct Command gear_arm_right =
	{
	    6,
	    {
		// open cover
		{AID_F8, PANEL_MOUSE_LBDOWN, 0.093036, 0.646968, 0.0},
		{AID_F8, PANEL_MOUSE_LBUP, 0.093036, 0.646968, 0.1},
		// press button
		{AID_F8, PANEL_MOUSE_LBDOWN, 0.093036, 0.646968, 0.6},
		{AID_F8, PANEL_MOUSE_LBUP, 0.093036, 0.646968, 1.1},
		// close cover
		{AID_F8, PANEL_MOUSE_LBDOWN, 0.056017, 0.619754, 2.1},
		{AID_F8, PANEL_MOUSE_LBUP, 0.056017, 0.619754, 2.2}
	    }
	};
	commands.push_back( gear_arm_right );

	struct Command gear_deploy_right =
	{
	    7,
	    {
		// open cover
		{AID_F8, PANEL_MOUSE_LBDOWN, 0.183536, 0.646968, 0.0},
		{AID_F8, PANEL_MOUSE_LBUP, 0.183536, 0.646968, 0.1},
		// press button
		{AID_F8, PANEL_MOUSE_LBDOWN, 0.183536, 0.646968, 0.6},
		{AID_F8, PANEL_MOUSE_LBUP, 0.183536, 0.646968, 1.1},
		// close cover
		{AID_F8, PANEL_MOUSE_LBDOWN, 0.146517, 0.619754, 2.1},
		{AID_F8, PANEL_MOUSE_LBUP, 0.146517, 0.619754, 2.2}
	    }
	};
	commands.push_back( gear_deploy_right );

	struct Command chute_armdpy_right =
	{
	    8,
	    {
		// open covers
		{AID_F3, PANEL_MOUSE_LBDOWN, 0.950825, 0.251450, 0.0},
		{AID_F3, PANEL_MOUSE_LBUP, 0.950825, 0.251450, 0.1},
		{AID_F3, PANEL_MOUSE_LBDOWN, 0.980389, 0.247533, 0.4},
		{AID_F3, PANEL_MOUSE_LBUP, 0.980389, 0.247533, 0.5},
		// press buttons
		{AID_F3, PANEL_MOUSE_LBDOWN, 0.950825, 0.251450, 1.0},
		{AID_F3, PANEL_MOUSE_LBDOWN, 0.980389, 0.247533, 1.0},
		{AID_F3, PANEL_MOUSE_LBUP, 0.950825, 0.251450, 1.5},
		{AID_F3, PANEL_MOUSE_LBUP, 0.980389, 0.247533, 1.5},
		// close coverss
		{AID_F3, PANEL_MOUSE_LBDOWN, 0.949464, 0.051642, 2.5},
		{AID_F3, PANEL_MOUSE_LBUP, 0.949464, 0.051642, 2.6},
		{AID_F3, PANEL_MOUSE_LBDOWN, 0.980150, 0.050434, 3.0},
		{AID_F3, PANEL_MOUSE_LBUP, 0.980150, 0.050434, 3.1}
	    }
	};
	commands.push_back( chute_armdpy_right );

	struct Command chute_jett_right =
	{
	    9,
	    {
		// open cover
		{AID_F4, PANEL_MOUSE_LBDOWN, 0.376725, 0.086604, 0.0},
		{AID_F4, PANEL_MOUSE_LBUP, 0.376725, 0.086604, 0.1},
		// press button
		{AID_F4, PANEL_MOUSE_LBDOWN, 0.376725, 0.086604, 0.6},
		{AID_F4, PANEL_MOUSE_LBUP, 0.376725, 0.086604, 1.1},
		// close cover
		{AID_F4, PANEL_MOUSE_LBDOWN, 0.375710, 0.019824, 2.1},
		{AID_F4, PANEL_MOUSE_LBUP, 0.375710, 0.019824, 2.2}
	    }
	};
	commands.push_back( chute_jett_right );
	return;
}

void VCAI::Command( const int command_id )
{
	// Check if command is already active
	if (isCommandActive( command_id ))
	{
		return;
	}

	// Find the command in our predefined commands
	auto cmd = std::find_if(
		commands.begin(), commands.end(),
		[command_id]( const struct Command& c )
		{
			return c.command_id == command_id;
		} );

	if (cmd == commands.end())
	{
		// Command not found
		return;
	}

	// Create active command instance
	ActiveCommand activeCmd;
	activeCmd.command = &(*cmd);
	activeCmd.timer = 0;
	activeCmd.current_action_index = 0;

	active_commands.push_back( activeCmd );
	active_command_ids[command_id] = true;
}

void VCAI::Run( const double delta_time )
{
	// Process each active command
	for (auto& active_cmd : active_commands)
	{
		// Accumulate time for this command
		active_cmd.timer += delta_time;

		// Execute any pending actions
		executePendingActions( active_cmd );
	}

	// Clean up completed commands
	removeCompletedCommands();

	return;
}

void VCAI::executePendingActions( ActiveCommand& active_cmd )
{
	// Process actions in order
	while (active_cmd.current_action_index < active_cmd.command->actions.size())
	{
		const auto& action = active_cmd.command->actions[active_cmd.current_action_index];
        
		// Check if action time has passed
		if (active_cmd.timer >= action.time_offset)
		{
			executeAction( action.id, action.event, action.x, action.y );
			active_cmd.current_action_index++;
		}
		else
		{
			// Actions are in order, so remaining actions haven't reached time yet
			break;
		}
	}
	return;
}

void VCAI::executeAction( int id, uint8_t event, double x, double y )
{
	// Call the clbkVCMouseEvent function in VESSEL2
	if (vessel)
	{
		VECTOR3 v = _V( x, y, 0 );
		vessel->clbkVCMouseEvent( id, event, v );
	}

	return;
}

bool VCAI::isCommandActive( const int command_id )
{
	return active_command_ids.find( command_id ) != active_command_ids.end();
}

void VCAI::removeCompletedCommands( void )
{
	// Remove commands that have completed all their actions
	active_commands.erase(
		std::remove_if( active_commands.begin(), active_commands.end(),
		[this](const ActiveCommand& cmd)
		{
			// Check if all actions have been executed
			return cmd.current_action_index >= cmd.command->actions.size();
		} ),
		active_commands.end() );

	// Update active command IDs map
	for (auto it = active_command_ids.begin(); it != active_command_ids.end();)
	{
		bool found = false;
		for (const auto& active_cmd : active_commands)
		{
			if (active_cmd.command->command_id == it->first)
			{
				found = true;
				break;
			}
		}
		if (!found)
		{
			it = active_command_ids.erase(it);
		}
		else
		{
			++it;
		}
	}
}
