#pragma once
#include "commands/Command.h"

class CmdRegisterClient : public Command
{
public:
	CmdRegisterClient();
	CmdRegisterClient(std::string& cmdArg);
	CmdRegisterClient(const std::string& login, const std::string& password);
	virtual ~CmdRegisterClient();

	std::string& GetLogin();
	std::string& GetPassword();

	std::string ToString() override;

	// Inherited via Command
	virtual void Execute() override;
public:
	static const std::string m_type;

private:
	static std::unique_ptr<CmdRegisterClient> fromJSON(const rapidjson::Value& doc);
	rapidjson::Document toJSON();

private:
	std::string m_login;
	std::string m_password;
};