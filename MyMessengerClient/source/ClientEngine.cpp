#include "ClientEngine.h"
#include "CommandManager.h"

#include "log/LogConsole.h"
#include "setting/SettingsClient.h"

#ifdef WIN
#include "ClientWinUnBlockConnection.h"
#else
#include "ClientUnixConnection.h"
#endif // WIN
#include "Client.h"

ClientEngine::ClientEngine()
{
    m_cmdManager = std::make_unique<CommandManager>();
    m_settings = std::make_unique<SettingsClient>();
    m_logger = std::make_unique<Log::LogConsole>();
    m_controller = std::make_unique<ClientController>();

#ifdef WIN
    m_connect = std::make_unique<ClientWinUnBlockConnection>();
#else
	m_connect = std::make_unique<ClientUnixConnection>();
#endif
    m_context = std::make_unique<CmdContextClient>();

    m_connect->SetEngine(this);
    m_cmdManager->SetLogger(m_logger.get());

    m_client = std::make_unique<Client>();
    m_controller->SetClient(m_client.get());
}

ClientEngine::~ClientEngine()
{
}

ISettings* ClientEngine::GetSettings()
{
    return m_settings.get();
}

void ClientEngine::SetSettings(ISettings* settings)
{
}

Log::ILogger* ClientEngine::GetLogger()
{
    return m_logger.get();
}

void ClientEngine::SetLogger(Log::ILogger* logger)
{
    m_logger.reset(logger);
}

void ClientEngine::SetConnection(std::unique_ptr<IClientConnection> connection)
{
    m_connect = std::move(connection);
}

void ClientEngine::SetController(std::unique_ptr<IClientController> controller)
{
    m_controller = std::move(controller);
}

IClient* ClientEngine::GetClient()
{
    return m_client.get();
}

void ClientEngine::SetClient(IClient* client)
{
    m_client.reset(client);
}

void ClientEngine::SetCommandManager(std::unique_ptr<ICommandManager> cmdManager)
{
    m_cmdManager = std::move(cmdManager);
}

IClientController* ClientEngine::GetController()
{
    return m_controller.get();
}

void ClientEngine::SetViewManager(IViewManager* viewManager)
{
    m_context->SetViewManager(viewManager);
    m_client->SetContext(m_context.get());
}

ICommandManager* ClientEngine::GetCommandManager()
{
    return m_cmdManager.get();
}

void ClientEngine::Start()
{
    // Создать и запустить подключение
    bool res = m_connect->CreateConnection();
    if (res)
    {
        m_connect->Start();

        auto sendLoop = [&]()
        {
            return m_connect->Start();
        };

        // run in other thread
        std::thread threadLoop(sendLoop);
        threadLoop.detach();

        bool res = true;
    }
}