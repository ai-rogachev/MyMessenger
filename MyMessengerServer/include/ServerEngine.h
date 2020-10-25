#pragma once
/*
	2020-01-15
*/
#include <unordered_map>

#include "Client.h"
#include "DataSourceWinFile.h"
#include "HashMd5.h"
#include "CmdContextServer.h"

#include "IServerEngine.h"
#include "IDataSource.h"
#include "IServerConnection.h"
#include "IServerConnectionEventsHandler.h"
#include "ILogger.h"

using namespace Log;

class ServerEngine : public IServerEngine
	, IServerConnectionEventsHandler
{
	using client_container = std::unordered_map<uint32_t, std::unique_ptr<IClient>>;
	using client_container_online = std::unordered_map<std::string, IClient*>;

public:
	ServerEngine();
	virtual ~ServerEngine();

	// Inherited via IServerEngine
	bool Run() override;
	bool CreateServer() override;
	bool ForwardMessage(IClient* fromClient) override;

	bool RegisterClient(IClient* client) override;
	void AddClient(std::unique_ptr<IClient> cmd) override;
	void RemoveClient(IClient* client) override;

	bool Authentication(IClient* client) override;
	bool Logout(IClient* client) override;

	int GetClientsCount() override;
	void ResetClientIterator();
	IClient* GetNextClient();
	IClient* GetClient(size_t i) override;

	// Inherited via IServerConnectionEventsHandler
	virtual void OnInitConnection(const std::string & msg) override;
	virtual void OnAccept(const std::string & msg) override;
	virtual void OnDisconnet(const std::string & msg) override;
	virtual void OnReceiveMessage(const std::string & msg) override;
	virtual void OnSendMessage(const std::string & msg) override;
	virtual void OnError(const std::string & msg) override;

private:
	std::unique_ptr<IHash> m_hash;
	std::unique_ptr<IDataSource> m_dataSource;
	std::unique_ptr<IServerConnection> m_connect;
	std::unique_ptr<IEncrypter> m_crypto;
	std::unique_ptr<Log::ILogger> m_log;
	std::unique_ptr<CmdContextServer> m_context;

	client_container m_clients;
	client_container::iterator m_iterator;
	client_container_online m_onlineClients;

private:
	void AddOnlineClient(IClient* client);
	bool RemoveOnlineClient(IClient* client);
	IClient* GetOnlineClient(std::string& login);

	void SendHashSession(IClient * client);

	virtual IClient * CreateClient(uint32_t socket) override;
};

