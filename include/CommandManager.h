#pragma once
/*
	2020-01-15
	Distributes teams between clients.
	Creates command objects for the desired client
	or to complete a request.
*/
#include <string>
#include <memory>
#include "Command.h"

class CommandManager
{
public:
	CommandManager();
	~CommandManager();
public:
	std::unique_ptr<Command> CreateCommand(std::string& msg);
private:
	std::unique_ptr<Command> CreateCommand(std::string& command, std::string& commandArg);
};