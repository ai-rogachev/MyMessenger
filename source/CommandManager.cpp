/*
*/
#include "CommandManager.h"

#include "commands/CmdAcceptLogin.h"
#include "commands/CmdError.h"
#include "commands/CmdLogin.h"
#include "commands/CmdLogout.h"
#include "commands/CmdMessage.h"
#include "commands/CmdPublicClientKey.h"
#include "commands/CmdRegisterClient.h"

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

ISettings* CommandManager::GetSettings()
{
	return nullptr;
}

void CommandManager::SetSettings(ISettings* settings)
{
}

Log::ILogger* CommandManager::GetLogger()
{
	return nullptr;
}

void CommandManager::SetLogger(Log::ILogger* logger)
{
}

void CommandManager::SetCryptoModule(std::unique_ptr<IEncrypter> encrypter)
{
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
	if (command.compare(CmdAcceptLogin::m_type) == 0)
		return std::make_unique<CmdAcceptLogin>(commandArg);
	// message
	if (command.compare(CmdMessage::m_type) == 0)
		return std::make_unique<CmdMessage>(commandArg);
	// error
	if (command.compare(CmdError::m_type) == 0)
		return std::make_unique<CmdError>(commandArg);
	//// register group
	//if (command.compare(CmdRegisterGroup::m_type) == 0)
	//	return std::make_unique<CmdRegisterGroup>(commandArg);
	//// message to group
	//if (command.compare(CmdMessageGroup::m_type) == 0)
	//	return std::make_unique<CmdMessageGroup>(commandArg);
	//// add client to group
	//if (command.compare(CmdAddClientToGroup::m_type) == 0)
	//	return std::make_unique<CmdAddClientToGroup>(commandArg);
	//// remove client from group
	//if (command.compare(CmdRemoveClientFromGroup::m_type) == 0)
	//	return std::make_unique<CmdRemoveClientFromGroup>(commandArg);

	return std::unique_ptr<Command>();
}

/// <summary>
/// Обработка команд в 
/// очереди поступивших от 
/// пользовательского интерфейеса.
/// CLIENT -> NET
/// </summary>
/// <param name="cmd">Необработанная команда.</param>
void CommandManager::ProcessSendCmd(Command* cmd)
{
	// Перевод в JSON
	std::string strMsg = cmd->ToString();

	// Шифрование - пока пропустим
	// TODO

	// Сохранение сообщение
	std::unique_ptr<Message> msg = std::make_unique<Message>(strMsg);

	// После обработки добавить команду в очередь обработанных сообщений.
	m_msgProsessedSendQueue.push(std::move(msg));
}

/// <summary>
/// Обработка сообщения в очереди
/// поступивших из сети
/// NET -> CLIENT
/// </summary>
/// <param name="cmd">Необработанное сообщение.</param>
void CommandManager::ProcessRecvMsg(Message* msg)
{
	std::unique_ptr<Command> cmd;

	// Дешифрование - пока пропустить
	// TODO

	// Формирование команды из JSON
	cmd = CreateCommand(msg->GetMsg());

	if (cmd)
	{
		auto client = msg->GetOwner();
		cmd->SetClient(client);

		m_cmdUnprosessedRecvQueue.push(std::move(cmd));
	}
}

std::unique_ptr<Message> CommandManager::GetSendMsg()
{
	std::unique_ptr<Message> msg = nullptr;
	bool res = m_msgProsessedSendQueue.try_pop(msg);

	return msg;
}

bool CommandManager::hasSendMsg()
{
	return !m_msgProsessedSendQueue.empty();
}

void CommandManager::SetContext(CmdContext* context)
{
	m_context = context;
}

void CommandManager::Execute()
{
	if (!m_msgUnprosessedRecvQueue.empty())
	{
		std::unique_ptr<Message> msg = m_msgUnprosessedRecvQueue.pop();
		ProcessRecvMsg(msg.get());
	}
	if (!m_cmdUnprosessedRecvQueue.empty())
	{
		std::unique_ptr<Command> cmd = m_cmdUnprosessedRecvQueue.pop();

		// Выполнение
		cmd->SetContext(m_context);
		cmd->Execute();
	}
	if (!m_cmdProsessedSendQueue.empty())
	{
		std::unique_ptr<Command> cmd = m_cmdProsessedSendQueue.pop();
		ProcessSendCmd(cmd.get());
	}
}

/// <summary>
/// Добавить в очередь 
/// сообщение полученное по сети
/// </summary>
/// <param name="msg"></param>
void CommandManager::AddUnprocessedRecvMsg(std::unique_ptr<Message> msg)
{
	m_msgUnprosessedRecvQueue.push(std::move(msg));
}

/// <summary>
/// Добавить команду поступившую из
/// пользовательского интерфейса
/// </summary>
/// <param name="cmd"></param>
void CommandManager::AddProcessedSendCmd(std::unique_ptr<Command> cmd)
{
	m_cmdProsessedSendQueue.push(std::move(cmd));
}