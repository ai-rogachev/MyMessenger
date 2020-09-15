#pragma once
/*
	2020-01-15
*/
#include "IClient.h"

class Message;

class Client : public IClient
{
public:
	Client();
	virtual ~Client();

	// Inherited via IClient
	// Message
	void SetMsg(std::unique_ptr<Message> msg) override;
	Message* GetMsg() override;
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
	void SetSocket(uint32_t handle) override
	{
		m_socket = handle;
	}
	uint32_t GetSocket() override
	{ 
		return m_socket;
	}
	uint64_t GetBufferSize()
	{
		return m_bufferSize;
	}
	void SetBufferSize(uint32_t bufferSize)
	{ 
		m_bufferSize = bufferSize;
	}
	void SetBufferSize(std::string& bufferSize)
	{
		m_bufferSize = std::stoul(bufferSize);
	}

private:
	uint32_t m_socket;
	uint32_t m_bufferSize;

	CLIENT_STATUS m_status;

	std::string m_login;
	std::string m_hashPassword;
	std::string m_hashSession;

    std::string m_recvMsg;
    std::string m_sendMsg;

	std::unique_ptr<Message> m_clientMsg;

	// Inherited via IClient
	// Receive
	virtual std::string GetRecvMsg() override;
	virtual void SetRecvMsg(const std::string & str) override;
	virtual bool IsRecvMsgEmpty() override;
	// Send
	virtual std::string GetSendMsg() override;
	virtual void SetSendMsg(const std::string & str) override;
	virtual bool IsSendMsgEmpty() override;
};
