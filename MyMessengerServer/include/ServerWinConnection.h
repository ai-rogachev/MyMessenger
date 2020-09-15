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
#include "IServerConnection.h"
#include "IServerConnectionEventsHandler.h"

static const unsigned g_bufferSize = 1024;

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

	bool SendMessage(IClient* client);
	bool RecvMessage(IClient* client);
	void CloseClientConnection(IClient* client);

private:
	struct addrinfo* m_socketInfo = NULL;
	SOCKET m_listenSocket;
	FD_SET m_writeSet;
	FD_SET m_readSet;

	std::string m_port;
	int m_selectCount;

	IServerEngine* m_engine;
	IServerConnectionEventsHandler* m_eventsHandler;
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