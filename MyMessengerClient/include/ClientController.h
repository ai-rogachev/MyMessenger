#pragma once

#include "IClientController.h"

class ICommandManager;

class ClientController : public IClientController
{
public:
	ClientController();
	virtual ~ClientController();

	// Inherited via IClientController
	virtual void Login(const std::string& name, const std::string& pwd) override;
	virtual void Logout() override;
	virtual void Registre(std::string& name, std::string& pwd) override;
	virtual void SendMessageTo(const std::string& name, const std::string& message) override;

	virtual IClient* GetClient() override;
	virtual void SetClient(IClient* client) override;

private:
	IClient* m_client;
};