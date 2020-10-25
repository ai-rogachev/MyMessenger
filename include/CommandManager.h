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

#include "Message.h"
#include "ThreadsafeQueue.h"
#include "ICommandManager.h"

//class CmdRegisterClient;
//class CmdLogin;
//class CmdLogout;
//class CmdAcceptLogin;
//class CmdMessage;
//class CmdError;
//class CmdRegisterGroup;
//class CmdMessageGroup;
//class CmdAddClientToGroup;
//class CmdRemoveClientFromGroup;


/// <summary>
/// NET -> Unprosessed message -> Unprosessed command ->
///		-> Prosessed command -> Prosessed message -> NET
/// </summary>
class CommandManager : public ICommandManager
{
public:
	CommandManager();
	~CommandManager();
public:
	// Добавить команду "Необработанное сообщение"
	// или использовать класс Message
	std::unique_ptr<Command> CreateCommand(std::string& msg);

	// Inherited via ICommandManager
	virtual ISettings* GetSettings() override;
	virtual void SetSettings(ISettings* settings) override;

	virtual Log::ILogger* GetLogger() override;
	virtual void SetLogger(Log::ILogger* logger) override;

	virtual void SetCryptoModule(std::unique_ptr<IEncrypter> encrypter) override;

	virtual std::unique_ptr<Message> GetSendMsg() override;
	virtual bool hasSendMsg() override;

	virtual void AddUnprocessedRecvMsg(std::unique_ptr<Message> msg) override;
	virtual void AddProcessedSendCmd(std::unique_ptr<Command> cmd) override;

	virtual void Execute() override;
	virtual void SetContext(CmdContext* context) override;

protected:
	std::unique_ptr<Command> CreateCommand(std::string& command, std::string& commandArg);

	virtual void ProcessSendCmd(Command* cmd) override;
	virtual void ProcessRecvMsg(Message* msg) override;

protected:
	// очередь не выполненных полученных команд
	ThreadSafeQueue<std::unique_ptr<Command>> m_cmdUnprosessedRecvQueue;
	// очередь обработанных сообщений для отправки
	ThreadSafeQueue<std::unique_ptr<Message>> m_msgProsessedSendQueue;
	// очередь необработанных полученных сообщений
	ThreadSafeQueue<std::unique_ptr<Message>> m_msgUnprosessedRecvQueue;
	// очередь обработанных команд для  отправки
	ThreadSafeQueue<std::unique_ptr<Command>> m_cmdProsessedSendQueue;

	std::unique_ptr<IEncrypter>	m_encrypter;
	std::unique_ptr<ISettings>	m_setting;

	CmdContext* m_context;
};