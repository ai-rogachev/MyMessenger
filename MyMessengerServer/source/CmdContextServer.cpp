#include <memory>

#include "CmdContextServer.h"

#include "commands/CmdLogin.h"
#include "commands/CmdRegisterClient.h"
#include "commands/CmdMessage.h"
#include "commands/CmdError.h"

CmdContextServer::CmdContextServer() :
	m_serverEngine(nullptr)
{
}

CmdContextServer::~CmdContextServer()
{
}

void CmdContextServer::Execute(CmdLogin* cmd)
{
	IClient* client = cmd->GetClient();
	client->SetLogin(cmd->GetLogin());
	client->SetPassword(cmd->GetPassword());

	if (!m_serverEngine)
		return;
	m_serverEngine->Authentication(client);
}

void CmdContextServer::Execute(CmdRegisterClient* cmd)
{
	IClient* client = cmd->GetClient();
	
	client->SetLogin(cmd->GetLogin());
	client->SetPassword(cmd->GetPassword());

	if (!m_serverEngine)
		return;
	bool res = m_serverEngine->RegisterClient(client);
}

void CmdContextServer::Execute(CmdMessage* cmd)
{
	IClient* client = cmd->GetClient();
	if (!m_serverEngine)
		return;

	if (!cmd->CompareHash(client->GetSessionHash()))
	{
		// wrong user hash session
		auto cmdErr = std::make_unique<CmdError>(CmdError::CE_WRONGHASH);
		client->AddProcessedSendCmd(std::move(cmdErr));
	}
	m_serverEngine->ForwardMessage(client);
}

void CmdContextServer::Execute(CmdAcceptLogin* cmd)
{
	//IClient* client = GetClient();
	//client->SetSessionHash(m_strHashSession);
	//
	//IViewManager* clientViewManager = GetClientViewManager();
	//clientViewManager->LoginAccept();
}

void CmdContextServer::Execute(CmdLogout* cmd)
{
	//IClient* client = GetClient();
	//client->SetLogin(m_login);
	//
	//IServerEngine* server = GetServerEngine();
	//bool res = server->Logout(client);
}

void CmdContextServer::SetServerEngine(IServerEngine* serverEngine)
{
	m_serverEngine = serverEngine;
}
