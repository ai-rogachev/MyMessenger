#include "setting/SettingsConnection.h"
#include "ServerWinConnection.h"

void SettingConnection::Query(std::string& param, IModule* module)
{
}

void SettingConnection::Load(IModule* module)
{
	ServerWinConnection* server = static_cast<ServerWinConnection*>(module);
	std::string port("11044");

	server->SetPort(port);
	server->SetBufferSize(1024);
}

void SettingConnection::Save(IModule* module)
{
}
