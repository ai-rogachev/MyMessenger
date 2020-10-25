#ifdef WIN
/*
*/
#include <iostream>
#include "ServerWinConnection.h"

ServerWinConnection::ServerWinConnection() :
	m_port("11044")
	, m_bufferSize(1024)
{
}

ServerWinConnection::~ServerWinConnection()
{
}

bool ServerWinConnection::CreateServerConnection()
{
	//LoadSetting();

	if (!InitWinSock())
		return false;
	if (!CreateWinSock())
		return false;
	if (!BindWinSock())
		return false;
	if (!Listen())
		return false;

	return true;
}

bool ServerWinConnection::SendMessage(Message* msg)
{
	auto client = msg->GetOwner();
	SOCKET clientSocket = client->GetSocket();

	// command to JSON string

	std::string buffer = msg->GetMsg();
	if (buffer.empty())
		return false;

	int bufferSize = buffer.size();
	std::string strBufSize = std::to_string((int)bufferSize);

	bufferSize = bufferSize + strBufSize.size() + 1;
	strBufSize = std::to_string((int)bufferSize);

	buffer = strBufSize + ";" + buffer;
	bufferSize = buffer.size();

	// send message while all not be sended
	size_t bufSize = bufferSize;
	while (bufSize > 0)
	{
		int res = send(clientSocket, buffer.c_str(), bufferSize, NULL);
		if (res == SOCKET_ERROR)
		{
			m_eventsHandler->OnReceiveMessage
				(string_format("send buffer failed with error: %d", 
					WSAGetLastError()));

			closesocket(clientSocket);
			WSACleanup();
			return false;
		}
		bufSize -= res;
	}
	return true;
}

std::unique_ptr<Message> ServerWinConnection::RecvMessage(IClient* client)
{
	SOCKET clientSocket = client->GetSocket();
	// get buffer size
	std::vector<char> bufSize(m_bufferSize);

	std::string size;
	std::string args;
	unsigned bufferSize = m_bufferSize;
	bool bSetSize = false;

	while (bufferSize > 0)
	{
		std::fill(bufSize.begin(), bufSize.end(), 0);
		int iRes = recv(clientSocket, &bufSize[0], bufSize.size(), NULL);
		if (iRes == SOCKET_ERROR)
		{
			int error = WSAGetLastError();
			// 
			if (error == WSAECONNRESET)
			{
				CloseClientConnection(client);
				return false;
			}
			if (error != WSAEWOULDBLOCK)
			{
				m_eventsHandler->OnError
					(string_format("shutdown failed with error: %d", 
						WSAGetLastError()));

				closesocket(clientSocket);
				WSACleanup();
				return false;
			}
			else
			{
				m_eventsHandler->OnError
					(string_format("recv() is OK!"));
				return false;
			}
		}
		std::string strBuf(bufSize.begin(), bufSize.end());
		if (strBuf.empty())
			break;

		if (!bSetSize)
		{
			bSetSize = true;

			size_t pos = strBuf.find(";");
			size = strBuf.substr(0, pos);
			args = strBuf.substr(pos + 1, iRes);

			unsigned uSize = std::stoul(size);
			bufferSize = uSize;
		}
		else
		{
			if (bufferSize > iRes)
			{
				std::string str(bufSize.begin(), bufSize.begin() + iRes);
				args = args + strBuf;
			}
			else
			{
				args = args + strBuf;
			}
		}
		bufferSize -= iRes;
	}
	m_eventsHandler->OnReceiveMessage(args);

	std::unique_ptr<Message> msg = std::make_unique<Message>(args);
	return msg;
}

void ServerWinConnection::CloseClientConnection(IClient * client)
{
	closesocket(client->GetSocket());
	m_engine->RemoveClient(client);
}

std::string ServerWinConnection::GetPort()
{
	return m_port;
}

void ServerWinConnection::SetPort(std::string& port)
{
	m_port = port;
}

unsigned ServerWinConnection::GetBufferSize()
{
	return m_bufferSize;
}

void ServerWinConnection::SetBufferSize(unsigned size)
{
	m_bufferSize = size;
}

void ServerWinConnection::LoadSetting()
{
	m_settings->Load(this);
}

bool ServerWinConnection::RunLoop()
{
	while (true)
	{
		FD_ZERO(&m_writeSet);
		FD_ZERO(&m_readSet);

		FD_SET(m_listenSocket, &m_readSet);

		m_engine->ResetClientIterator();
		IClient* client = m_engine->GetNextClient();
		while (client != nullptr)
		{
			if (client->hasSendMsg())
				FD_SET(client->GetSocket(), &m_writeSet);
			else
				FD_SET(client->GetSocket(), &m_readSet);

			client = m_engine->GetNextClient();
		}

		m_selectCount = select(0, &m_readSet, &m_writeSet, NULL, NULL);
		if (m_selectCount == SOCKET_ERROR)
		{
			int error = WSAGetLastError();
			if (WSAGetLastError() != WSAEWOULDBLOCK)
			{
			}
			m_eventsHandler->OnError
				(string_format("select() returned with error %d", 
					WSAGetLastError()));

			return false;
		}

		// Check for arriving connections on the listening socket.
		if (FD_ISSET(m_listenSocket, &m_readSet))
		{
			--m_selectCount;
			AcceptWinSock();
		}

		m_engine->ResetClientIterator();
		client = m_engine->GetNextClient();
		while (m_selectCount > 0 && client != nullptr)
		{
			if (FD_ISSET(client->GetSocket(), &m_readSet))
			{
				--m_selectCount;
				auto msg = RecvMessage(client);
				if (msg)
				{
					msg->SetOwner(client);
					client->AddUnprocessedRecvMsg(std::move(msg));
					// очень временно !! - потом убрать.
					client->ExecuteCmd();
				}
				else
				{
					client = nullptr;
					continue;
				}
			}
			if (FD_ISSET(client->GetSocket(), &m_writeSet))
			{
				--m_selectCount;
				auto msg = client->GetSendMsg();
				SendMessage(msg.get());
			}
			client = m_engine->GetNextClient();
		}
	}
	return true;
}

void ServerWinConnection::ReadConfigFile()
{
}

bool ServerWinConnection::InitWinSock()
{
	WSADATA wsaData;
	struct addrinfo hints;

	// Initialize Winsock
	int iRes = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iRes != 0)
	{
		m_eventsHandler->OnError
			(string_format("WSAStartup failed with error: %d", iRes));
		return false;
	}

	ZeroMemory(&hints, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;
	hints.ai_flags = AI_PASSIVE;

	// Resolve the server address and port
	iRes = getaddrinfo(NULL, m_port.c_str(), &hints, &m_socketInfo);
	if (iRes != 0)
	{
		m_eventsHandler->OnError
			(string_format("getaddrinfo failed with error: %d", iRes));
		WSACleanup();
		return false;
	}

	return true;
}

bool ServerWinConnection::CreateWinSock()
{
	// Create a SOCKET for connecting to server
	m_listenSocket = socket(m_socketInfo->ai_family,
		m_socketInfo->ai_socktype,
		m_socketInfo->ai_protocol);

	if (m_listenSocket == INVALID_SOCKET)
	{
		m_eventsHandler->OnError
			(string_format("socket failed with error: %ld", 
				WSAGetLastError()));

		freeaddrinfo(m_socketInfo);
		WSACleanup();
		return false;
	}

	return MakeNonblocking(m_listenSocket);
}

bool ServerWinConnection::BindWinSock()
{
	int iRes = bind(m_listenSocket,
		m_socketInfo->ai_addr,
		(int)m_socketInfo->ai_addrlen);

	if (iRes == SOCKET_ERROR)
	{
		m_eventsHandler->OnError
		(string_format("bind failed with error: %d", 
			WSAGetLastError()));

		freeaddrinfo(m_socketInfo);
		closesocket(m_listenSocket);
		WSACleanup();
		return false;
	}

	freeaddrinfo(m_socketInfo);
	return true;
}

bool ServerWinConnection::Listen()
{
	int iRes = listen(m_listenSocket, SOMAXCONN);

	if (iRes == SOCKET_ERROR)
	{
		m_eventsHandler->OnError
		(string_format("listen failed with error: %d", 
			WSAGetLastError()));

		closesocket(m_listenSocket);
		WSACleanup();
		return false;
	}
	return true;
}

bool ServerWinConnection::AcceptWinSock()
{
	SOCKET clientSocket;
	clientSocket = accept(m_listenSocket, NULL, NULL);

	if (clientSocket == INVALID_SOCKET) {
		if (WSAGetLastError() != WSAEWOULDBLOCK)
		{
			m_eventsHandler->OnError
				(string_format("accept failed with error: %d", 
					WSAGetLastError()));

			closesocket(m_listenSocket);
			WSACleanup();
			return false;
		}
		else
			m_eventsHandler->OnAccept
				(string_format("accept() Socket %d is fine!", clientSocket));
	}

	m_eventsHandler->OnAccept
		(string_format("accept() Socket %d", clientSocket));
	
	if (!MakeNonblocking(clientSocket))
		return false;

	m_engine->CreateClient(clientSocket);
	return true;
}

bool ServerWinConnection::MakeNonblocking(SOCKET handle)
{
	unsigned long int on = 1;
	const int result = ::ioctlsocket(handle, FIONBIO, &on);
	if (result < 0)
	{
		m_eventsHandler->OnError
			(string_format("error: ioctlsocket() = %d", 
				WSAGetLastError()));

		return false;
	}
	return true;
}

ISettings* ServerWinConnection::GetSettings()
{
	return nullptr;
}

void ServerWinConnection::SetSettings(ISettings* settings)
{
}

Log::ILogger* ServerWinConnection::GetLogger()
{
	return nullptr;
}

void ServerWinConnection::SetLogger(Log::ILogger* logger)
{
}
#endif