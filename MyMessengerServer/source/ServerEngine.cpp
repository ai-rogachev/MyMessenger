/*
*/
#include <cstdlib>
#include <ctime>

#include "ServerEngine.h"
#include "LogConsole.h"

#ifdef WIN

#include "ServerWinConnection.h"
#include "DataSourceWinFile.h"

#else

#include "ServerUnixConnection.h"
#include "DataSourceUnixFile.h"

#endif // WIN

ServerEngine::ServerEngine()
{
	m_hash = std::make_unique<HashMd5>();
	m_crypto = std::make_unique<CryptoProtection>();
	m_log = std::make_unique<LogConsole>();
#ifdef WIN
	m_connect = std::make_unique<ServerWinConnection>();
	m_dataSource = std::make_unique<DataSourceWinFile>();
#else
	m_connect = std::make_unique<ServerUnixConnection>();
	m_dataSource = std::make_unique<DataSourceUnixFile>();
#endif

	m_connect->SetEventHandler(this);
}

ServerEngine::~ServerEngine()
{
}

bool ServerEngine::CreateServer()
{
	return m_connect->CreateServerConnection();
}

bool ServerEngine::Run()
{
	m_connect->SetServerEngine(this);
	m_connect->RunLoop();
	return false;
}

void ServerEngine::AddClient(std::unique_ptr<IClient> client)
{
	m_clients.emplace(client->GetSocket(), std::move(client));
}

void ServerEngine::RemoveClient(IClient * client)
{
	RemoveOnlineClient(client);
	m_clients.erase(client->GetSocket());
}

bool ServerEngine::RegisterClient(IClient* client)
{
	bool res = m_dataSource->CreateClient(client);
	if (res)
	{
		SendHashSession(client);
		AddOnlineClient(client);
	}
	else
	{
		// user with this login already exist
		auto cmdErr = std::make_unique<CmdError>
			(CmdError::CE_USEREXIST);
		SetClientSendMessage(client, cmdErr.get());
	}
	return res;
}

bool ServerEngine::Authentication(IClient * client)
{
	bool IsSame = m_dataSource->CheckClient(client);
	if (IsSame)
	{
		SendHashSession(client);
		AddOnlineClient(client);
	}
	else
	{
		// username or password is incorrect
		auto cmdErr = std::make_unique<CmdError>
			(CmdError::CE_WRONGLOGIN);
		SetClientSendMessage(client, cmdErr.get());
	}
	return IsSame;
}

bool ServerEngine::Logout(IClient * client)
{
	if (!RemoveOnlineClient(client))
	{
		// username or password is incorrect
		auto cmdErr = std::make_unique<CmdError>
			(CmdError::CE_USEROFFLINE);

		SetClientSendMessage(client, cmdErr.get());
		return false;
	}
	std::string empty("");
	client->SetSessionHash(empty);

	return true;
}

bool ServerEngine::ForwardMessage(IClient * fromClient)
{
	Message* msg = fromClient->GetMsg();
	IClient* toClient = GetOnlineClient(msg->GetReceiver());
	if (toClient == nullptr)
	{
		auto cmdErr = std::make_unique<CmdError>
			(CmdError::CE_USEROFFLINE);
		SetClientSendMessage(fromClient, cmdErr.get());
		return false;
	}

	auto cmd = std::make_unique<CmdMessage>(msg);

	SetClientSendMessage(toClient, cmd.get());
	return true;
}

IClient * ServerEngine::GetClient(size_t i)
{
	if (i >= m_clients.size())
		return nullptr;

	int count = i;
	client_container::iterator it = m_clients.begin();
	while (count > 0)
	{
		++it;
		--count;
	}
	return it->second.get();
}

IClient * ServerEngine::GetNextClient()
{
	IClient* cl = nullptr;
	if (m_iterator != m_clients.end())
	{
		cl = m_iterator->second.get();
		++m_iterator;
		return cl;
	}
	return cl;
}

void ServerEngine::AddOnlineClient(IClient * client)
{
	m_onlineClients.emplace(client->GetLogin(), client);
}

bool ServerEngine::RemoveOnlineClient(IClient* client)
{
	bool res = true;
	if (m_onlineClients.find(client->GetLogin()) != m_onlineClients.end())
		m_onlineClients.erase(client->GetLogin());
	else
		res = false;
	return res;
}

IClient * ServerEngine::GetOnlineClient(std::string & login)
{
	if (m_onlineClients.find(login) == m_onlineClients.end())
		return nullptr;

	IClient * client = m_onlineClients.at(login);
	return client;
}

void ServerEngine::SendHashSession(IClient * client)
{
	std::srand(std::time(nullptr));
	int randomVariable = std::rand();

	std::string rand = std::to_string(randomVariable);

	std::string session = client->GetLogin();
	session += client->GetPassword();
	session += rand;

	session = m_hash->CreateHash(session);

	auto cmdSession = std::make_unique<CmdClientSession>(session, false);
	client->SetSessionHash(session);

	SetClientSendMessage(client, cmdSession.get());
}

void ServerEngine::EncryptMessage(IClient * client)
{
	std::string encrypt = m_crypto->EncryptText(client->GetSendMsg());
	client->SetSendMsg(encrypt);
}

void ServerEngine::DecryptMessage(IClient * client)
{
	std::string decrypt = m_crypto->DecryptText(client->GetRecvMsg());
	client->SetRecvMsg(decrypt);
}

void ServerEngine::SetClientSendMessage(IClient * client, Command * cmd)
{
	std::string strCommand = cmd->ToString();
	client->SetSendMsg(strCommand);
}

void ServerEngine::CallbackRecieveMsg(IClient * client)
{
	// Encrypte message
	DecryptMessage(client);
	std::string& decrypt = client->GetRecvMsg();
	
	// Create command
	std::unique_ptr<Command> pCmd = m_cmdManager.CreateCommand(decrypt);
	if (!pCmd)
		return;

	// Execute
	pCmd->SetServerEngine(this);
	pCmd->SetClient(client);
	pCmd->Execute();
}

void ServerEngine::CallbackSendMsg(IClient* client)
{
	EncryptMessage(client);
}

IClient * ServerEngine::CreateClient(uint32_t socket)
{
	auto client = std::make_unique<Client>();
	client->SetSocket(socket);
	AddClient(std::move(client));

	return client.get();
}

void ServerEngine::OnError(const std::string & msg)
{
	m_log->LogEvent(LOG_EVENT_TYPE::LET_ERROR, msg);
}

void ServerEngine::OnInitConnection(const std::string & msg)
{
	m_log->LogEvent(LOG_EVENT_TYPE::LET_INFO, msg);
}

void ServerEngine::OnAccept(const std::string & msg)
{
	m_log->LogEvent(LOG_EVENT_TYPE::LET_INFO, msg);
}

void ServerEngine::OnDisconnet(const std::string & msg)
{
}

void ServerEngine::OnRecieveMessage(const std::string & msg)
{
	m_log->LogEvent(LOG_EVENT_TYPE::LET_INFO, msg);
}

void ServerEngine::OnSendMessage(const std::string & msg)
{
	m_log->LogEvent(LOG_EVENT_TYPE::LET_INFO, msg);
}
