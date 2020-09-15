#pragma once
#ifndef WIN
/*
*/
#include <string>
#include <vector>

#include <stdio.h>
#include <sys/types.h> 
#include <sys/socket.h> 
#include <sys/un.h>
#include <sys/time.h> // FD_SET and other
#include <unistd.h>
#include <errno.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/ioctl.h>

static const unsigned g_bufferSize = 1024;

class Command;
class CommandManager;

class ClientUnixConnection : public IClientConnection
{
public:
	ClientUnixConnection();
	virtual ~ClientUnixConnection();

	bool CreateClientConnection();

	bool SendCommand(Command& cmd);
	bool RecvCommand(std::unique_ptr<Command>& cmd);

	void SetClientEngine(IClientEngine* clientEngine) 
	{
		m_engine = clientEngine; 
	}

	bool RunSendLoop();
	bool RunRecvLoop();

private:
	std::string m_hostName;
	std::string m_port;

	uint32_t m_clientSocket;

	struct addrinfo* m_socketInfo;
	struct addrinfo* m_connectInfo;

	uint64_t m_bufferSize;

	CommandManager m_cmdManager;
	IClientEngine* m_engine;

private:
	void ReadConfigFile();

	bool InitWinSock();	// Initialize Winsock
	bool ConnectToSrv();
	bool MakeNonblocking(uint32_t handle);
};
#endif
