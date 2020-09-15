/*
*/
#include "CommandManager.h"


CommandManager::CommandManager()
{
}

CommandManager::~CommandManager()
{
}

std::unique_ptr<Command> CommandManager::CreateCommand(std::string & msg)
{
	size_t pos = msg.find(";");
	std::string cmd = msg.substr(0, pos);
	std::string args = msg.substr(pos + 1, msg.size());

	return CreateCommand(cmd, args);
}

std::unique_ptr<Command> CommandManager::CreateCommand(std::string & command, std::string & commandArg)
{
	// retister client
	if (command.compare(CmdRegisterClient::m_type) == 0)
		return std::make_unique<CmdRegisterClient>(commandArg);
	// login
	if (command.compare(CmdLogin::m_type) == 0)
		return std::make_unique<CmdLogin>(commandArg);
	// logout
	if (command.compare(CmdLogout::m_type) == 0)
		return std::make_unique<CmdLogout>(commandArg);
	// hash session
	if (command.compare(CmdClientSession::m_type) == 0)
		return std::make_unique<CmdClientSession>(commandArg);
	// message
	if (command.compare(CmdMessage::m_type) == 0)
		return std::make_unique<CmdMessage>(commandArg);
	// error
	if (command.compare(CmdError::m_type) == 0)
		return std::make_unique<CmdError>(commandArg);
	// register group
	if (command.compare(CmdRegisterGroup::m_type) == 0)
		return std::make_unique<CmdRegisterGroup>(commandArg);
	// message to group
	if (command.compare(CmdMessageGroup::m_type) == 0)
		return std::make_unique<CmdMessageGroup>(commandArg);
	// add client to group
	if (command.compare(CmdAddClientToGroup::m_type) == 0)
		return std::make_unique<CmdAddClientToGroup>(commandArg);
	// remove client from group
	if (command.compare(CmdRemoveClientFromGroup::m_type) == 0)
		return std::make_unique<CmdRemoveClientFromGroup>(commandArg);

	return std::unique_ptr<Command>();
}
