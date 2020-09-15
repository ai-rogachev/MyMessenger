#pragma once

#include <string>
#include <utility>
#include "IClient.h"

class IClientController
{
public:
    void virtual OnTimer() = 0;

    virtual void Login(const std::string& name, const std::string& pwd) = 0;
    virtual void Registre(std::string& name, std::string& pwd) = 0;
    
    virtual void LoginAccept() = 0;
    virtual void RegistreAccept() = 0;

    virtual void ShowMessage(IClient* client) = 0;
    virtual void ShowError(const std::string& error) = 0;

    virtual void CreateReciever(const std::string& name) = 0;
    virtual void CloseMessageWindows(const std::string& name) = 0;
    virtual void CloseMainWindow() = 0;

    virtual void SendMessageTo(const std::string& name, const std::string& message) = 0;

    virtual void Logout() = 0;
};
