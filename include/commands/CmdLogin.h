#pragma once
#include "commands/Command.h"

class CmdLogin : public Command
{
public:
	CmdLogin();
	CmdLogin(std::string& cmdArg);
	CmdLogin(const std::string& login, const std::string& password);
	virtual ~CmdLogin();

	std::string& GetLogin();
	std::string& GetPassword();

	std::string ToString() override;

	// Inherited via Command
	virtual void Execute() override;
public:
	static const std::string m_type;

private:
	static std::unique_ptr<CmdLogin> fromJSON(const rapidjson::Value& doc);
	rapidjson::Document toJSON();

private:
	std::string m_login;
	std::string m_password;
};