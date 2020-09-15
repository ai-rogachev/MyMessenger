/*
	2020-01-15
*/
#include "Client.h"
#include "Message.h"

Client::Client() :
	m_bufferSize(0)
{
}

Client::~Client()
{
}

void Client::SetMsg(std::unique_ptr<Message> msg)
{
	m_clientMsg = std::move(msg);
}

Message* Client::GetMsg()
{
	return m_clientMsg.get();
}

void Client::SetPassword(const std::string & password)
{
	m_hashPassword = password;
}

std::string Client::GetPassword()
{
	return m_hashPassword;
}

void Client::SetLogin(const std::string & login)
{
	m_login = login;
}

std::string Client::GetLogin()
{
	return m_login;
}

void Client::SetSessionHash(std::string& hash)
{
	m_hashSession = hash;
}

std::string Client::GetSessionHash()
{
	return m_hashSession;
}

void Client::SetStatus(CLIENT_STATUS hash)
{
}

IClient::CLIENT_STATUS Client::GetStatus()
{
	return m_status;
}

std::string Client::GetRecvMsg()
{
	return m_recvMsg;
}

void Client::SetRecvMsg(const std::string & str)
{
    m_recvMsg.replace(m_recvMsg.begin(), m_recvMsg.end(), str);
}

bool Client::IsRecvMsgEmpty()
{
    return m_recvMsg.empty();
}

std::string Client::GetSendMsg()
{
    return m_sendMsg;
}

void Client::SetSendMsg(const std::string & str)
{
    m_sendMsg.replace(m_sendMsg.begin(), m_sendMsg.end(), str);
}

bool Client::IsSendMsgEmpty()
{
    return m_sendMsg.empty();
}
