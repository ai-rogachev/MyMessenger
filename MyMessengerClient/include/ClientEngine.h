#pragma once
/*
*/
#include <iostream>
#include <string>
#include <functional>
#include <thread>

#include "IClientEngine.h"
#include "IClientConnection.h"
#include "CryptoProtection.h"

#include "ThreadsafeQueue.h"
#include "CommandManager.h"

class ClientEngine : public IClientEngine
{
public:
	ClientEngine();
	virtual ~ClientEngine();

    bool CreateClientConnection(IClient* client) override;
    
    bool StartClient() override;
    void CheckMessageQueue();

    void Login(const std::string& username, const std::string& pwd);
    void Registre(const std::string& username, const std::string& pwd);

    void SendMesage(const std::string& username, const std::string& msg);

    void Logout();

protected:
	virtual void AddSendCommand(std::unique_ptr<Command> cmd) override;
    std::unique_ptr<Command> GetSendCommand() override;

	virtual void AddRecvCommand(std::unique_ptr<Command> cmd) override;
    virtual std::unique_ptr<Command> GetRecvCommand() override;

    bool IsCommandSendQueueEmpty() override;
    bool IsCommandRecvQueueEmpty() override;

    bool Run() override;

    void SetClientMessage(IClient* client, Command* cmd);

    void EncryptMessage(IClient* client);
    void DecryptMessage(IClient* client);


private:
	ThreadSafeQueue< std::unique_ptr<Command>> m_cmdSendQueue;
	ThreadSafeQueue< std::unique_ptr<Command>> m_cmdRecvQueue;

	std::unique_ptr<IClientConnection> m_connect;

    std::function<void(IClient*)>     m_delegatShowMessage;
    std::function<void(std::string&)> m_delegatShowError;

    CommandManager m_cmdManager;
    std::unique_ptr<ICryptoPro> m_crypto;

    // IClientEngine interface
public:
    void CallbackSendMessage(IClient *client) override;
    void CallbackRecvMessage(IClient *client) override;
};

