#pragma once
/*
	2020-01-15
	Interface for ServerEngine class
	Create a new child class for change server logic.
*/
#include <memory>

#include "Command.h"
#include "IClient.h"

class IServerEngine
{
public:
	virtual bool Run() = 0;
	virtual bool CreateServer() = 0;
	virtual bool ForwardMessage(IClient* fromClient) = 0;

	virtual bool RegisterClient(IClient* client) = 0;
	virtual void AddClient(std::unique_ptr<IClient> client) = 0;
	virtual void RemoveClient(IClient* client) = 0;

	virtual bool Authentication(IClient* client) = 0;
	virtual bool Logout(IClient* client) = 0;

	virtual int GetClientsCount() = 0;
	virtual void ResetClientIterator() = 0;
	virtual IClient* GetNextClient() = 0;
	virtual IClient* GetClient(size_t i) = 0;
	virtual IClient* CreateClient(uint32_t socket) = 0;

	virtual void CallbackRecieveMsg(IClient* client) = 0;
	virtual void CallbackSendMsg(IClient* client) = 0;
};