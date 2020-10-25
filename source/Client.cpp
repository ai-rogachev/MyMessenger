/*
	2020-01-15
*/
#include "Client.h"
#include "Message.h"
#include "CommandManager.h"

Client::Client() :
	m_socket(0)
	, m_bufferSize(0)
	, m_status(CS_OFFLINE)
{
	m_cmdManager = std::make_unique<CommandManager>();
}

Client::~Client()
{
}

void Client::SetPassword(const std::string& password)
{
}

std::string Client::GetPassword()
{
	return std::string();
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

void Client::SetSocket(uint32_t handle)
{
	m_socket = handle;
}

uint32_t Client::GetSocket()
{
	return m_socket;
}

uint64_t Client::GetBufferSize()
{
	return m_bufferSize;
}

void Client::SetBufferSize(uint32_t bufferSize)
{
	m_bufferSize = bufferSize;
}

void Client::SetBufferSize(std::string& bufferSize)
{
	m_bufferSize = std::stoul(bufferSize);
}

void Client::AddUnprocessedRecvMsg(std::unique_ptr<Message> msg)
{
	m_cmdManager->AddUnprocessedRecvMsg(std::move(msg));
}

void Client::SetCmdManager(std::unique_ptr<ICommandManager> cmdManager)
{
	m_cmdManager = std::move(cmdManager);
}

void Client::SetContext(CmdContext* context)
{
	m_cmdManager->SetContext(context);
}

void Client::ExecuteCmd()
{
	m_cmdManager->Execute();
}

// Для отправки
std::unique_ptr<Message> Client::GetSendMsg()
{
	return m_cmdManager->GetSendMsg();
}

bool Client::hasSendMsg()
{
	return m_cmdManager->hasSendMsg();
}

void Client::AddProcessedSendCmd(std::unique_ptr<Command> msg)
{
	m_cmdManager->AddProcessedSendCmd(std::move(msg));
}