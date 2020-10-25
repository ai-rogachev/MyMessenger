#pragma once
/*
	2020-01-15
	Interface for Client class
*/
#include <string>
#include <memory>

#include "IHash.h"
#include "Command.h"
#include "Message.h"

class ICommandManager;

class IClient
{
public:
	enum CLIENT_STATUS
	{
		CS_ONLINE,
		CS_OFFLINE
	};
	// Password
	virtual void SetPassword(const std::string& password) = 0;
	virtual std::string GetPassword() = 0;
	// Login
	virtual void SetLogin(const std::string& name) = 0;
	virtual std::string GetLogin() = 0;
	// Hash session
	virtual void SetSessionHash(std::string& hash) = 0;
	virtual std::string GetSessionHash() = 0;
	// Status
	virtual void SetStatus(CLIENT_STATUS status) = 0;
	virtual CLIENT_STATUS GetStatus() = 0;
	// Send message
	virtual std::unique_ptr<Message> GetSendMsg() = 0;
	virtual bool hasSendMsg() = 0;
	// Socket
	virtual void SetSocket(uint32_t handle) = 0;
	virtual uint32_t GetSocket() = 0;
	/// <summary>
	/// Добавить необработанное полученное сообщение
	/// Используется в IClientConnection
	/// </summary>
	/// <returns></returns>
	virtual void AddUnprocessedRecvMsg(std::unique_ptr<Message> msg) = 0;
	/// <summary>
	/// Добавить необработанную полученную команду
	/// Используется в IClientController
	/// </summary>
	/// <param name="msg"></param>
	virtual void AddProcessedSendCmd(std::unique_ptr<Command> msg) = 0;
	/// <summary>
	/// Изменить манагер команд
	/// </summary>
	/// <param name="cmdManager"></param>
	virtual void SetCmdManager(std::unique_ptr<ICommandManager> cmdManager) = 0;
	/// <summary>
	/// Клиент знает в каком контексте он находится
	/// </summary>
	/// <param name="context"></param>
	virtual void SetContext(CmdContext* context) = 0;

	virtual void ExecuteCmd() = 0;

};