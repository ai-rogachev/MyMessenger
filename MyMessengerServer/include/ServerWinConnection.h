#pragma once
/*
	2020-01-15
*/
#ifdef WIN

#include <vector>
#include <limits>

struct IUnknown;
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment (lib, "Ws2_32.lib")
#pragma comment (lib, "Mswsock.lib")
#pragma comment (lib, "AdvApi32.lib")

#include "IClient.h"
#include "ISettings.h"
#include "IServerConnection.h"
#include "IServerConnectionEventsHandler.h"

class ServerWinConnection : public IServerConnection
{
public:
	ServerWinConnection();
	virtual ~ServerWinConnection();

	bool RunLoop();
	bool CreateServerConnection() override;
	void SetServerEngine(IServerEngine* clientEngine)
	{
		m_engine = clientEngine;
	}
	void SetEventHandler(IServerConnectionEventsHandler* handler)
	{
		m_eventsHandler = handler;
	}

	bool SendMessage(Message* msg);
	std::unique_ptr<Message> RecvMessage(IClient* client);
	void CloseClientConnection(IClient* client);

	// Settings
	std::string GetPort();
	void SetPort(std::string& port);

	unsigned GetBufferSize();
	void SetBufferSize(unsigned size);

	void LoadSetting();

	// Inherited via IModule
	virtual ISettings* GetSettings() override;
	virtual void SetSettings(ISettings* settings) override;

	virtual Log::ILogger* GetLogger() override;
	virtual void SetLogger(Log::ILogger* logger) override;

private:
	struct addrinfo* m_socketInfo = NULL;
	SOCKET m_listenSocket;
	FD_SET m_writeSet;
	FD_SET m_readSet;

	std::string m_port;
	unsigned m_bufferSize;
	int m_selectCount;

	IServerEngine* m_engine;
	IServerConnectionEventsHandler* m_eventsHandler;
	ISettings* m_settings;
private:
	void ReadConfigFile();

	bool InitWinSock();		// Initialize Winsock
	bool CreateWinSock();	// Create a socket
	bool BindWinSock();		// Setup the TCP listening socket
	bool Listen();			// Listening socket
	bool AcceptWinSock();	// Accept connection
	bool MakeNonblocking(SOCKET handle);
};

#endif