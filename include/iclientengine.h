#pragma once

#include <memory>

#include "IModule.h"
#include "IClient.h"
//#include "IClientController.h"
#include "ICommandManager.h"
#include "IViewManager.h"
#include "log/ILogger.h"

class IClient;
class IEncrypter;
class IClientConnection;
class IClientController;

/// <summary>
/// Ѕазовый интерфей дл€ клиента.
/// ѕостроим клиент по модульному принципу,
/// чтобы потом проще заменить какой - то из модулей.
/// ¬ первом варианте клиент содержит 5 модулей.
/// 
/// IClientEngine - это логика  работы приложени€,
/// он сам решает что делать с модул€ми, что от них получать
/// и что с этим делать.
/// </summary>
class IClientEngine : public IModule
{
public:
    /// <summary>
    /// —оединение
    /// </summary>
    //virtual IClientConnection* GetConnection() = 0;
    virtual void SetConnection(
        std::unique_ptr<IClientConnection> connection) = 0;

    /// <summary>
    /// «апустить обмен командами
    /// </summary>
    virtual void Start() = 0;

    /// <summary>
    /// GUI - прием команд от пользовател€
    /// </summary>
    virtual IClientController* GetController() = 0;
    virtual void SetController(
        std::unique_ptr<IClientController> controller) = 0;

    /// <summary>
    /// Ћокальный клиент
    /// </summary>
    /// <param name="client"></param>
    virtual IClient* GetClient() = 0;
    virtual void SetClient(
        IClient* client) = 0;

    /// <summary>
    /// ћодуль управлени€ командами
    /// </summary>
    /// <returns></returns>
    virtual ICommandManager* GetCommandManager() = 0;
    virtual void SetCommandManager(
        std::unique_ptr<ICommandManager> cmdManager) = 0;

    /// <summary>
    /// 
    /// </summary>
    /// <param name="viewManager"></param>
    virtual void SetViewManager(IViewManager* viewManager) = 0;
};