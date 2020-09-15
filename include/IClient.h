#pragma once
/*
	2020-01-15
	Interface for Client class
*/
#include <string>
#include <memory>

#include "Command.h"
#include "IHash.h"
#include "Message.h"

class IClient
{
public:
	enum CLIENT_STATUS
	{
		CS_ONLINE,
		CS_OFFLINE
	};
	// Message
	virtual void SetMsg(std::unique_ptr<Message> msg) = 0;
	virtual Message* GetMsg() = 0;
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
	// Receive message
	virtual std::string GetRecvMsg() = 0;
	virtual void SetRecvMsg(const std::string& str) = 0;
	virtual bool IsRecvMsgEmpty() = 0;
	// Send message
	virtual std::string GetSendMsg() = 0;
	virtual void SetSendMsg(const std::string& str) = 0;
	virtual bool IsSendMsgEmpty() = 0;
	// Socket
	virtual void SetSocket(uint32_t handle) = 0;
	virtual uint32_t GetSocket() = 0;
};