#pragma once
/*
	2020-01-15
*/
#include <vector>

#include "IClient.h"
#include "ICommandManager.h"

class Message;

class Client : public IClient
{
public:
	Client();
	virtual ~Client();

	// Password
	void SetPassword(const std::string& password) override;
	std::string GetPassword() override;
	// Login
	void SetLogin(const std::string& login) override;
	std::string GetLogin() override;
	// Hash session
	void SetSessionHash(std::string& hash) override;
	std::string GetSessionHash() override;
	// Status
	void SetStatus(CLIENT_STATUS status) override;
	CLIENT_STATUS GetStatus() override;
	// Socket
	void SetSocket(uint32_t handle) override;
	uint32_t GetSocket() override;
	// buffer
	uint64_t GetBufferSize();
	void SetBufferSize(uint32_t bufferSize);
	void SetBufferSize(std::string& bufferSize);
	
	// Входящее сообщение
	virtual void AddUnprocessedRecvMsg(std::unique_ptr<Message> msg) override;
	// Входящая команды
	virtual void AddProcessedSendCmd(std::unique_ptr<Command> msg) override;

	// Сообщение для отправки
	virtual std::unique_ptr<Message> GetSendMsg() override;
	virtual bool hasSendMsg() override;

	virtual void SetCmdManager(std::unique_ptr<ICommandManager> cmdManager) override;
	virtual void SetContext(CmdContext* context) override;
	virtual void ExecuteCmd() override;

private:
	uint32_t m_socket;
	uint32_t m_bufferSize;

	CLIENT_STATUS m_status;

	std::string m_login;
	std::string m_hashSession;

	std::unique_ptr<ICommandManager> m_cmdManager;
};
