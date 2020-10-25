#pragma once

#include <string>
#include <utility>

#include "IClient.h"
// #include "ICommandManager.h"
class ICommandManager;

/// <summary>
/// Класс для получения запросов от 
/// пользовательского интерфейса.
/// Контроллер формирует команды и 
/// отправляет их в менеджер команд.
/// Менеджер команд сам определит 
/// что с ними делать...
/// </summary>
class IClientController
{
public:
    virtual void Login(const std::string& name, const std::string& pwd) = 0;
    virtual void Logout() = 0;
    virtual void Registre(std::string& name, std::string& pwd) = 0;
    virtual void SendMessageTo(const std::string& name, const std::string& message) = 0;

    /// <summary>
    /// Клиент
    /// </summary>
    /// <returns></returns>
    virtual IClient* GetClient() = 0;
    virtual void SetClient(IClient* client) = 0;
};
