#pragma once
/*
	2020-01-15
	Class for messages
*/
#include <string>

class Message
{
public:
	Message() :
		m_sender("")
		, m_receiver("")
		, m_message("")
	{
	}

	~Message() {}

	void SetSender(std::string& sender) { m_sender = sender; };
	void SetReceiver(std::string& receiver) { m_receiver = receiver; };

	std::string& GetSender() { return m_sender; };
	std::string& GetReceiver() { return m_receiver; };

	std::string& GetMsg() { return m_message; };
	void SetMsg(std::string& msg) { m_message = msg; };

private:
	std::string m_sender;
	std::string m_receiver;

	std::string m_message;
};
