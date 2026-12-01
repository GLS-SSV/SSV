#ifndef VCAI_H
#define VCAI_H

#include <vector>
#include <unordered_map>


class VESSEL2;

// Action structure
struct Action
{
	int id;
	uint8_t event;
	double x;
	double y;
	double time_offset;
};

// Command structure
struct Command
{
	unsigned int command_id;
	std::vector<Action> actions;
};

// Active command structure for execution
struct ActiveCommand
{
	const Command* command;
	double timer;
	size_t current_action_index;
};

class VCAI
{
	private:
		VESSEL2* vessel;
		std::vector<Command> commands;
		std::vector<ActiveCommand> active_commands;
		std::unordered_map<int, bool> active_command_ids;

		// Internal method to call external function clbkVCMouseEvent
		void executeAction( int id, uint8_t event, double x, double y );

		// Helper method to check if command is already running
		bool isCommandActive( int command_id );

		// Helper method to remove completed commands
		void removeCompletedCommands( void );

		// Helper method to execute pending actions for an active command
		void executePendingActions( ActiveCommand& active_cmd );

	public:
		// Constructor that accepts pointer to VESSEL2 instance
		VCAI( VESSEL2* vessel );

		// Execute a predefined command by ID
		void Command( const int command_id );

		// Main update function that receives delta-time from last call
		void Run( const double delta_time );	
};

#endif // VCAI_H
