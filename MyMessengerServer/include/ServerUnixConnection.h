#pragma once
/*
	2020-01-15
*/
#ifndef WIN

#include <vector>
#include <limits>
#include <string>

#include <iostream>
#include <stdio.h>
#include <sys/select.h>
#include <sys/time.h> // FD_SET and other
#include <sys/types.h> 
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/ioctl.h>

#include "Client.h"
#include "IServerConnection.h"
#include "CommandManager.h"

static const unsigned g_bufferSize = 1024;

class ServerUnixConnection : public IServerConnection
{
public:
	ServerUnixConnection();
	virtual ~ServerUnixConnection();

	bool RunLoop();
	bool CreateServerConnection() override;
	void SetServerEngine(IServerEngine* clientEngine)
	{
		m_engine = clientEngine;
	}
	bool SendMessage(IClient* client);
	bool RecvMessage(IClient* client);
	void CloseClientConnection(IClient* client);

private:
	struct sockaddr_in m_socketInfo;
	uint64_t m_listenSocket;
	fd_set m_writeSet;
	fd_set m_readSet;

	std::string m_port;
	int m_selectCount;

	IServerEngine* m_engine;
	CommandManager m_cmdManager;

	//int errno;

private:
	void ReadConfigFile();

	bool InitSock();
	bool CreateSock();	// Create a socket
	bool BindSock();		// Setup the TCP listening socket
	bool Listen();			// Listening socket
	bool AcceptSock();	// Accept connection
	bool MakeNonblocking(uint32_t handle);
};

#endif