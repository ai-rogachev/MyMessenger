#ifdef WIN
/*
*/
#include <iostream>

#include "ClientWinUnBlockConnection.h"

#include "Command.h"
#include "CommandManager.h"

ClientWinUnBlockConnection::ClientWinUnBlockConnection() :
    m_hostName("188.243.16.111")
    , m_port("11044")
{
}

ClientWinUnBlockConnection::~ClientWinUnBlockConnection()
{
}

bool ClientWinUnBlockConnection::CreateClientConnection()
{
	if (!InitWinSock())
		return false;
	if (!ConnectToSrv())
		return false;

	return true;
}

bool ClientWinUnBlockConnection::RunLoop()
{
	while (true)
	{
		FD_ZERO(&m_writeSet);
		FD_ZERO(&m_readSet);
		FD_SET(m_clientSocket, &m_readSet);
		
        IClient* client = m_engine->GetClient();
        if (m_engine->IsClientStoped() && client->IsSendMsgEmpty())
            break;

        if (!client->IsSendMsgEmpty())
            FD_SET(m_clientSocket, &m_writeSet);
        else
            FD_SET(m_clientSocket, &m_readSet);

        timeval time_out; // Таймаут
        time_out.tv_sec = 0;time_out.tv_usec = 100000; //Таймаут 0.1 секунды.

        int m_selectCount = select(0, &m_readSet, &m_writeSet, NULL, &time_out);
		if (m_selectCount == SOCKET_ERROR)
		{
			int error = WSAGetLastError();
			if (WSAGetLastError() != WSAEWOULDBLOCK)
			{
			}
			// printf("select() returned with error %d\n", WSAGetLastError());
            // return false;
            continue;
		}
		else
		{
			// printf("select() is OK!\n");
		}

        if (FD_ISSET(m_clientSocket, &m_readSet))
		{
            if (RecvCommand(client))
            {
                // TODO callback to engine
                m_engine->CallbackRecvMessage(client);
            }
		}
        if (FD_ISSET(m_clientSocket, &m_writeSet))
		{
            if (!client->IsSendMsgEmpty())
			{
                m_engine->CallbackSendMessage(client);
                SendCommand(client);
			}
		}
	}
	return true;	
}

bool ClientWinUnBlockConnection::SendCommand(IClient* client)
{
	// command to JSON string
    std::string buffer = client->GetSendMsg(); //cmd.ToString();
	if (buffer.empty())
		return false;

	int bufferSize = buffer.size();
	std::string strBufSize = std::to_string((int) bufferSize);

	bufferSize = bufferSize + strBufSize.size() + 1;
	strBufSize = std::to_string((int) bufferSize);

	buffer = strBufSize + ";" + buffer;
	bufferSize = buffer.size();

	// send message while all not be sended
	size_t bufSize = bufferSize;
	while (bufSize > 0)
	{
		int res = send(m_clientSocket, buffer.c_str(), bufferSize, NULL);
		if (res == SOCKET_ERROR)
		{
			printf("send buffer failed with error: %d\n", WSAGetLastError());
			closesocket(m_clientSocket);
			WSACleanup();
			return false;
		}
		bufSize -= res;
	}

    client->SetSendMsg("");
	return true;
}

bool ClientWinUnBlockConnection::RecvCommand(IClient* client)
{
	// get buffer size
	std::vector<char> bufSize(g_bufferSize);

	std::string size;
	std::string args;
	unsigned bufferSize = g_bufferSize;
	bool bSetSize = false;

	while (bufferSize > 0)
	{
        if (m_engine->IsClientStoped())
            break;

		std::fill(bufSize.begin(), bufSize.end(), 0);
		int iRes = recv(m_clientSocket, &bufSize[0], bufSize.size(), NULL);
		if (iRes == SOCKET_ERROR)
		{
			if (WSAGetLastError() != WSAEWOULDBLOCK)
			{
				printf("shutdown failed with error: %d\n", WSAGetLastError());
				closesocket(m_clientSocket);
				WSACleanup();
				return false;
			}
			else
			{
				printf("recv() is OK!\n");
				return false;
			}
		}
		std::string strBuf(bufSize.begin(), bufSize.end());

		if (!bSetSize)
		{
			bSetSize = true;

			size_t pos = strBuf.find(";");
			size = strBuf.substr(0, pos);
			args = strBuf.substr(pos + 1, strBuf.size());

			unsigned uSize = std::stoul(size);
			bufferSize = uSize;
		}
		else
		{
			args = args + strBuf;
		}
		bufferSize -= iRes;
	}

	std::cout << args << std::endl;
    client->SetRecvMsg(args);

	return true;
}

void ClientWinUnBlockConnection::ReadConfigFile()
{
}

bool ClientWinUnBlockConnection::InitWinSock()
{
	WSADATA wsaData;

	int iRes = 0;
	iRes = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iRes != 0)
	{
		printf("WSAStartup failed with error: %d\n", iRes);
		return false;
	}

	struct addrinfo hints;
	ZeroMemory(&hints, sizeof(hints));
    hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;

	// Resolve the server address and port
	iRes = getaddrinfo(m_hostName.c_str(), m_port.c_str(), &hints, &m_socketInfo);
	if (iRes != 0) {
		printf("getaddrinfo failed with error: %d\n", iRes);
		WSACleanup();
		return false;
	}

	return true;
}

bool ClientWinUnBlockConnection::ConnectToSrv()
{
	int iRes = 0;
	// Attempt to connect to an address until one succeeds
	for (m_connectInfo = m_socketInfo; 
			m_connectInfo != NULL; m_connectInfo = m_connectInfo->ai_next)
	{
		// Create a SOCKET for connecting to server
		m_clientSocket = socket(m_connectInfo->ai_family, 
			m_connectInfo->ai_socktype, m_connectInfo->ai_protocol);

		if (m_clientSocket == INVALID_SOCKET)
		{
			printf("socket failed with error: %ld\n", WSAGetLastError());
			WSACleanup();
			return false;
		}

		// Connect to server.
		iRes = connect(m_clientSocket, m_connectInfo->ai_addr,
			(int) m_connectInfo->ai_addrlen);
		
		if (iRes == SOCKET_ERROR) 
		{
			closesocket(m_clientSocket);
			m_clientSocket = INVALID_SOCKET;
            int error = WSAGetLastError();
            fprintf(stderr, "error: connect()=%d\n", WSAGetLastError());
			continue;
		}
		break;
	}

	freeaddrinfo(m_socketInfo);

	if (m_clientSocket == INVALID_SOCKET) {
		printf("Unable to connect to server!\n");
		WSACleanup();
		return false;
	}

	if (!MakeNonblocking(m_clientSocket))
		return false;

    //m_engine->GetClient()->SetSocket(m_clientSocket);
	return true;
}

bool ClientWinUnBlockConnection::MakeNonblocking(SOCKET handle)
{
	unsigned long int on = 1;
	const int result = ::ioctlsocket(handle, FIONBIO, &on);
	if (result < 0)
	{
		fprintf(stderr, "error: ioctlsocket()=%d\n", WSAGetLastError());
		return false;
	}
	return true;
}
#endif
