#include "ClientController.h"

#include "ICommandManager.h"
#include "commands/CmdLogin.h"
#include "commands/CmdLogout.h"
#include "commands/CmdRegisterClient.h"
#include "commands/CmdMessage.h"

ClientController::ClientController() : 
    m_client(nullptr)
{
}

ClientController::~ClientController()
{
}

void ClientController::Login(const std::string& name, const std::string& pwd)
{
    auto cmdLogin = std::make_unique<CmdLogin>(name, pwd);
    m_client->AddProcessedSendCmd(std::move(cmdLogin));
}

void ClientController::Registre(std::string& name, std::string& pwd)
{
    auto cmdReg = std::make_unique<CmdRegisterClient>(name, pwd);
    m_client->AddProcessedSendCmd(std::move(cmdReg));
}

void ClientController::SendMessageTo(const std::string& name, const std::string& message)
{
    auto cmdMsg = std::make_unique<CmdMessage>(name, message);
    m_client->AddProcessedSendCmd(std::move(cmdMsg));
}

void ClientController::Logout()
{
    auto cmdLogout = std::make_unique<CmdLogout>();
    m_client->AddProcessedSendCmd(std::move(cmdLogout));
}