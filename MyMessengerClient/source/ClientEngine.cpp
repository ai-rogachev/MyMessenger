/*
*/

#include "ClientEngine.h"

#ifdef WIN
#include "ClientWinUnBlockConnection.h"
#else
#include "ClientUnixConnection.h"
#endif // WIN

ClientEngine::ClientEngine()
{
    m_crypto = std::make_unique<CryptoProtection>();
#ifdef WIN 
	m_connect = std::make_unique<ClientWinUnBlockConnection>();
#else
	m_connect = std::make_unique<ClientUnixConnection>();
#endif

}


ClientEngine::~ClientEngine()
{
}

bool ClientEngine::CreateClientConnection(IClient* client)
{
	return m_connect->CreateClientConnection();
}

bool ClientEngine::StartClient()
{
    if (CreateClientConnection(m_client))
    {
        m_stopLoop = false;
        Run();
        return true;
    }
    return false;
}

void ClientEngine::CheckMessageQueue()
{
    if (IsCommandRecvQueueEmpty() || IsClientStoped())
        return;

    // TODO
    // get recieve message from queue
    if (!IsCommandRecvQueueEmpty())
    {
        std::unique_ptr<Command> cmdRecv = GetRecvCommand();
        if (cmdRecv == nullptr)
            return;

        cmdRecv->SetClient(m_client);
        cmdRecv->SetClientController(m_clientController);
        
        cmdRecv->Execute();
	}
}

void ClientEngine::Login(const std::string& username, const std::string& pwd)
{
    m_client->SetLogin(username);
    m_client->SetPassword(pwd);

    // отправить запрос на авторизацию
    auto cmdLogin = std::make_unique<CmdLogin>(username, pwd);
    SetClientMessage(m_client, cmdLogin.get());

}

void ClientEngine::Registre(const std::string& username, const std::string& pwd)
{
    m_client->SetLogin(username);
    m_client->SetPassword(pwd);

    // отправить запрос на авторизацию
    auto cmdReg = std::make_unique<CmdRegisterClient>(username, pwd);
    SetClientMessage(m_client, cmdReg.get());
}

void ClientEngine::Logout()
{
    if (IsClientStoped())
        return;

    auto cmdLogout = std::make_unique<CmdLogout>(m_client->GetLogin(),
                                                 m_client->GetSessionHash());
    SetClientMessage(m_client, cmdLogout.get());
    while (!m_client->IsSendMsgEmpty())
    {
        Sleep(200);
    }
    // stop message loop
    StopClient();
}

void ClientEngine::SendMesage(const std::string& username, const std::string& msg)
{
    // send message to another client
    auto cmdReg = std::make_unique<CmdMessage>(m_client->GetLogin(),
                                               username, msg,
                                               m_client->GetSessionHash());
    SetClientMessage(m_client, cmdReg.get());
}

bool ClientEngine::Run()
{
	m_connect->SetClientEngine(this);
	
	auto sendLoop = [&]()
	{
		return m_connect->RunLoop();
	};

	// run in other thread
	std::thread threadLoop(sendLoop);
	threadLoop.detach();

	bool res = true;
	return res;
}

void ClientEngine::AddSendCommand(std::unique_ptr<Command> cmd)
{
	m_cmdSendQueue.push(std::move(cmd));
}

std::unique_ptr<Command> ClientEngine::GetSendCommand()
{
	if (m_cmdSendQueue.empty())
		return nullptr;
	std::unique_ptr<Command> cmd = nullptr;
	m_cmdSendQueue.wait_and_pop(cmd);

	return cmd;
}

void ClientEngine::AddRecvCommand(std::unique_ptr<Command> cmd)
{
	m_cmdRecvQueue.push(std::move(cmd));
}

std::unique_ptr<Command> ClientEngine::GetRecvCommand()
{
	if (m_cmdRecvQueue.empty())
		return nullptr;
	std::unique_ptr<Command> cmd = nullptr;
	m_cmdRecvQueue.wait_and_pop(cmd);

	return cmd;
}

bool ClientEngine::IsCommandSendQueueEmpty()
{
	return m_cmdSendQueue.empty();
}

bool ClientEngine::IsCommandRecvQueueEmpty()
{
	return m_cmdRecvQueue.empty();
}

void ClientEngine::SetClientMessage(IClient* client, Command* cmd)
{
    std::string command = cmd->ToString();
    client->SetSendMsg(command);
}

void ClientEngine::EncryptMessage(IClient *client)
{
    std::string encrypt = m_crypto->EncryptText(client->GetSendMsg());
    client->SetSendMsg(encrypt);
}

void ClientEngine::DecryptMessage(IClient *client)
{
    std::string decrypt = m_crypto->DecryptText(client->GetRecvMsg());
    client->SetRecvMsg(decrypt);
}

void ClientEngine::CallbackSendMessage(IClient *client)
{
    // TODO encrypt message
    EncryptMessage(client);
}

void ClientEngine::CallbackRecvMessage(IClient *client)
{
    // TODO decrypt message
    DecryptMessage(client);
    std::string decrypt = client->GetRecvMsg();

    // TODO create commane
    std::unique_ptr<Command> pCmd = m_cmdManager.CreateCommand(decrypt);
    if (!pCmd)
        return;

    // Add to queue
    AddRecvCommand(std::move(pCmd));
}
