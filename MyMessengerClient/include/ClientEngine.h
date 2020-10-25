#pragma once

#include <iostream>
#include <string>
#include <thread>

#include "IClientEngine.h"
#include "ClientController.h"
#include "CmdContextClient.h"

class Command;

class ClientEngine : public IClientEngine
{
public:
	ClientEngine();
	virtual ~ClientEngine();

	// Inherited via IClientEngine
	virtual void Start() override;

	virtual ISettings* GetSettings() override;
	virtual void SetSettings(ISettings* settings) override;

	virtual Log::ILogger* GetLogger() override;
	virtual void SetLogger(Log::ILogger* logger) override;

	virtual void SetConnection(std::unique_ptr<IClientConnection> connection) override;
	virtual void SetController(std::unique_ptr<IClientController> controller) override;

	virtual IClient* GetClient() override;
	virtual void SetClient(IClient* client) override;

	virtual ICommandManager* GetCommandManager() override;
	virtual void SetCommandManager(std::unique_ptr<ICommandManager> cmdManager) override;

	virtual void SetViewManager(IViewManager* viewManager) override;

private:
	std::unique_ptr<IClient>			m_client;
	std::unique_ptr<CmdContextClient>	m_context;
	std::unique_ptr<ISettings>			m_settings;
	std::unique_ptr<Log::ILogger>		m_logger;
	std::unique_ptr<IClientConnection>	m_connect;
	std::unique_ptr<IClientController>	m_controller;
	std::unique_ptr<ICommandManager>	m_cmdManager;

	// Inherited via IClientEngine
	virtual IClientController* GetController() override;
};