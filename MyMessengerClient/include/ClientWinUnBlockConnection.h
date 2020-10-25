#pragma once
#ifdef WIN

/*
*/
#include <string>
#include <vector>

struct IUnknown;

#include <winsock2.h>
#include <ws2tcpip.h>

#include "iclientengine.h"
#include "IClientConnection.h"

#pragma comment (lib, "Ws2_32.lib")
#pragma comment (lib, "Mswsock.lib")
#pragma comment (lib, "AdvApi32.lib")

static const unsigned g_bufferSize = 1024;

class Command;
class CommandManager;

class ClientWinUnBlockConnection : public IClientConnection
{
public:
	ClientWinUnBlockConnection();
	virtual ~ClientWinUnBlockConnection();

	// Inherited via IClientConnection
	virtual void SetEngine(IClientEngine* engine) override;
	virtual bool Start() override;
	virtual void Stop() override;
	virtual bool CreateConnection() override;

private:
	std::string m_port;
	std::string m_hostName;

	FD_SET m_writeSet;
	FD_SET m_readSet;

	uint64_t m_clientSocket;
	uint64_t m_bufferSize;
	struct addrinfo* m_socketInfo;
	struct addrinfo* m_connectInfo;

	IClientEngine* m_engine;
private:
	bool RunLoop();

	bool SendMsg(std::unique_ptr<Message>& msg);
	std::unique_ptr<Message> RecvMsg();

	bool InitWinSock();
	bool ConnectToSrv();
	bool MakeNonblocking(SOCKET handle);
};
#endif