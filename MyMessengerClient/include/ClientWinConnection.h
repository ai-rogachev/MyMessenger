#pragma once
#ifdef WIN

/*
*/
#include <string>
#include <vector>

struct IUnknown;

#include <winsock2.h>
#include <ws2tcpip.h>

#include "IClientEngine.h"
#include "IClientConnection.h"
#include "CommandManager.h"

#pragma comment (lib, "Ws2_32.lib")
#pragma comment (lib, "Mswsock.lib")
#pragma comment (lib, "AdvApi32.lib")

static const unsigned g_bufferSize = 1024;

class Command;
class CommandManager;

class ClientWinConnection : public IClientConnection
{
public:
	ClientWinConnection();
	virtual ~ClientWinConnection();

	bool CreateClientConnection();
	void SetClientEngine(IClientEngine* clientEngine) 
	{
		m_engine = clientEngine; 
	}
	bool RunSendLoop();
	bool RunRecvLoop();

    bool RunLoop() { return false; };

	bool SendCommand(Command& cmd);
	bool RecvCommand(std::unique_ptr<Command>& cmd);

private:
	std::string m_port;
	std::string m_hostName;

	uint32_t m_clientSocket;
	uint32_t m_bufferSize;
	struct addrinfo* m_socketInfo;
	struct addrinfo* m_connectInfo;

	IClientEngine* m_engine;
	CommandManager m_cmdManager;

private:
	void ReadConfigFile();

	bool InitWinSock();
	bool ConnectToSrv();
	bool MakeNonblocking(SOCKET handle);
};
#endif
