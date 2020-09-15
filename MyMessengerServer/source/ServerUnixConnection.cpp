/*
	2020-01-15
*/
#ifndef WIN

#include <iostream>
#include "ServerUnixConnection.h"

const int INVALID_SOCKET = -1;
const int SOCKET_ERROR = -1;

ServerUnixConnection::ServerUnixConnection() :
	m_port("27015")
{
}

ServerUnixConnection::~ServerUnixConnection()
{
}

bool ServerUnixConnection::CreateServerConnection()
{
	if (!InitSock())
		return false;
	if (!CreateSock())
		return false;
	if (!BindSock())
		return false;
	if (!Listen())
		return false;

	return true;
}

bool ServerUnixConnection::SendMessage(IClient* client)
{
	uint32_t clientSocket = client->GetSocket();

	std::unique_ptr<Command> cmd = client->GetCommandSend();
	// command to JSON string
	std::string buffer = cmd->ToString();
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
		int res = send(clientSocket, buffer.c_str(), bufferSize, 0);
		if (res == SOCKET_ERROR)
		{
			//setproderr(PE_TCPERROR, GEL_FATAL);
			//printf("send buffer failed with error: %d\n", strerror(errno));
			close(clientSocket);	 
			return false;
		}
		bufSize -= res;
	}
	return true;
}

bool ServerUnixConnection::RecvMessage(IClient* client)
{
	uint32_t clientSocket = client->GetSocket();
	// get buffer size
	std::vector<char> bufSize(g_bufferSize);

	std::string size;
	std::string args;
	unsigned bufferSize = g_bufferSize;
	bool bSetSize = false;

	while (bufferSize > 0)
	{
		int iRes = recv(clientSocket, &bufSize[0], bufSize.size(), 0);
		// if connection was close
		if (iRes == 0)
		{
			CloseClientConnection(client);
			return false;
		}
		if (iRes == SOCKET_ERROR)
		{
			//int error = errno;
			//setproderr(PE_TCPERROR, GEL_FATAL);
			//printf("shutdown failed with error: %d\n", strerror(errno));
			close(clientSocket);
			 
			return false;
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

	std::unique_ptr<Command> cmd = m_cmdManager.CreateCommand(args);
	client->SetCommandRecv(std::move(cmd));

	return true;
}

void ServerUnixConnection::CloseClientConnection(IClient * client)
{
	close(client->GetSocket());
	m_engine->RemoveClient(client);
}

bool ServerUnixConnection::RunLoop()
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
			if (!client->IsCommandSendEmpty())
				FD_SET(client->GetSocket(), &m_writeSet);
			else
				FD_SET(client->GetSocket(), &m_readSet);

			client = m_engine->GetNextClient();
		}

		m_selectCount = select(0, &m_readSet, &m_writeSet, 0, 0);
		if (m_selectCount == SOCKET_ERROR)
		{
			//int error = errno;
			//setproderr(PE_TCPERROR, GEL_FATAL);
			//printf("select() returned with error %d\n", strerror(errno));
			return false;
		}
		else
		{
			printf("select() is OK!\n");
		}

		// Check for arriving connections on the listening socket.
		if (FD_ISSET(m_listenSocket, &m_readSet))
		{
			--m_selectCount;
			AcceptSock();
		}

		m_engine->ResetClientIterator();
		client = m_engine->GetNextClient();
		while (m_selectCount > 0 && client != nullptr)
		{
			if (FD_ISSET(client->GetSocket(), &m_readSet))
			{
				--m_selectCount;
				if (RecvMessage(client))
				{
					std::unique_ptr<Command> pCmd = client->GetCommandRecv();
					if (!pCmd)
						continue;
					
					pCmd->SetServerEngine(m_engine);
					pCmd->SetClient(client);

					pCmd->Execute();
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
				SendMessage(client);
			}
			client = m_engine->GetNextClient();
		}
	}
	return true;
}

void ServerUnixConnection::ReadConfigFile()
{
}

bool ServerUnixConnection::InitSock()
{
	// struct addrinfo hints;

	bzero(&m_socketInfo, sizeof(m_socketInfo));
	m_socketInfo.sin_family = AF_INET;
	m_socketInfo.sin_addr.s_addr = htonl(INADDR_ANY);
	m_socketInfo.sin_port = stoul(m_port);
	
	// // Resolve the server address and port
	// iRes = getaddrinfo(NULL, m_port.c_str(), &hints, &m_socketInfo);
	// if (iRes != 0)
	// {
	// 	printf("getaddrinfo failed with error: %d\n", iRes);
	// 	return false;
	// }
	return true;
}

bool ServerUnixConnection::CreateSock()
{
	// Create a SOCKET for connecting to server
	m_listenSocket = socket(AF_INET,
		SOCK_STREAM,
		0);

	if (m_listenSocket == INVALID_SOCKET)
	{
		//setproderr(PE_TCPERROR, GEL_FATAL);
		//printf("socket failed with error: %ld\n", strerror(errno));
		//freeaddrinfo(m_socketInfo);
		return false;
	}

	return MakeNonblocking(m_listenSocket);
}

bool ServerUnixConnection::BindSock()
{
	int iRes = bind(m_listenSocket,
		(struct sockaddr*)&m_socketInfo,
		sizeof(m_socketInfo));

	if (iRes == SOCKET_ERROR)
	{
		//setproderr(PE_TCPERROR, GEL_FATAL);
		//printf("bind failed with error: %d\n", strerror(errno));
		//freeaddrinfo(m_socketInfo);
		close(m_listenSocket);
		 
		return false;
	}

	//freeaddrinfo(m_socketInfo);
	return true;
}

bool ServerUnixConnection::Listen()
{
	int iRes = listen(m_listenSocket, SOMAXCONN);

	if (iRes == SOCKET_ERROR)
	{
		//printf("listen failed with error: %d\n", strerror(errno));
		close(m_listenSocket);
		 
		return false;
	}
	return true;
}

bool ServerUnixConnection::AcceptSock()
{
	uint32_t clientSocket;
	clientSocket = accept(m_listenSocket, NULL, NULL);

	if (clientSocket == INVALID_SOCKET) 
	{
		//setproderr(PE_TCPERROR, GEL_FATAL);
		//printf("accept failed with error: %d\n", strerror(errno));
		close(m_listenSocket);
			
		return false;
	}
	// ����� ��������� ����� � ������������� �����
	if (!MakeNonblocking(clientSocket))
		return false;

	// �������� ������ ������� � ������ �������
	auto client = std::make_unique<Client>();
	client->SetSocket(clientSocket);
	m_engine->AddClient(std::move(client));

	return true;
}

bool ServerUnixConnection::MakeNonblocking(uint32_t handle)
{
	unsigned long int on = 1;
	const int result = ioctl(handle, FIONBIO, &on);
	if (result < 0)
	{
		//setproderr(PE_TCPERROR, GEL_FATAL);
		//printf("ioctl (MakeNonblocking) failed - %s", strerror(errno));
		//tcpabort();
		return false;
	}
	return true;
}
#endif