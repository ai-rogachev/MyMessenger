#pragma once
/*
*/
#include <memory>
#include <functional>
#include <atomic>

#include "Command.h"
#include "IClient.h"

class IClientEngine
{
protected:
    std::atomic<bool> m_stopLoop;

public:
    IClientEngine() :
        m_client(nullptr)
        , m_stopLoop(true) {};
	virtual ~IClientEngine() {};

    virtual void CallbackSendMessage(IClient* client) = 0;
    virtual void CallbackRecvMessage(IClient* client) = 0;

    virtual void AddSendCommand(std::unique_ptr<Command> cmd) = 0;
	virtual std::unique_ptr<Command> GetSendCommand() = 0;

    virtual void AddRecvCommand(std::unique_ptr<Command> cmd) = 0;
	virtual std::unique_ptr<Command> GetRecvCommand() = 0;
	
	virtual bool IsCommandSendQueueEmpty() = 0;
	virtual bool IsCommandRecvQueueEmpty() = 0;

    virtual bool CreateClientConnection(IClient* client) = 0;
	virtual bool Run() = 0;

    virtual void SetClient(IClient* client)
	{	
		m_client = client;	
	};
    
    virtual IClient* GetClient() 
    { 
        return m_client; 
    };

    virtual void SetClientController(IClientController* controller)
	{	
		m_clientController = controller;	
	};
    virtual IClientController* GetClientController() 
    { 
        return m_clientController; 
    };

    virtual bool StartClient() = 0;

    virtual void StopClient()
    {
        m_stopLoop = true;
    };

    virtual bool IsClientStoped()
    {
        return m_stopLoop.load();
    }
protected:
    IClient* m_client;
    IClientController* m_clientController;
};

