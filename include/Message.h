#pragma once

#include <string>

class IClient;

class Message
{
public:
	Message() :
		m_sender("")
		, m_receiver("")
		, m_message("")
		, m_owner(nullptr)
	{
	}
	Message(std::string& msg);
	virtual ~Message() {}

	void SetSender(std::string& sender) { m_sender = sender; };
	void SetReceiver(std::string& receiver) { m_receiver = receiver; };

	std::string& GetSender() { return m_sender; };
	std::string& GetReceiver() { return m_receiver; };

	std::string& GetMsg() { return m_message; };
	void SetMsg(std::string& msg) { m_message = msg; };

	IClient* GetOwner();
	void SetOwner(IClient* client);
private:
	std::string m_sender;
	std::string m_receiver;

	std::string m_message;

	IClient* m_owner;
};