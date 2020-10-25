#pragma once
#include "commands/Command.h"

class CmdLogout : public Command
{
public:
	CmdLogout();
	CmdLogout(std::string& cmdArg);
	CmdLogout(std::string& login, std::string& hashSession);
	virtual ~CmdLogout();

	std::string ToString() override;

	// Inherited via Command
	virtual void Execute() override;
public:
	static const std::string m_type;

private:
	static std::unique_ptr<CmdLogout> fromJSON(const rapidjson::Value& doc);
	rapidjson::Document toJSON();

private:
	std::string m_login;
	std::string m_strHashSession;
};