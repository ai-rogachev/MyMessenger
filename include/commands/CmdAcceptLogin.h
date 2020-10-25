#pragma once 

#include <string>

#include "Command.h"

class CmdAcceptLogin : public Command
{
public:
	CmdAcceptLogin();
	CmdAcceptLogin(std::string& cmdArg, bool parse = true);
	virtual ~CmdAcceptLogin();

	std::string ToString() override;

	// Inherited via Command
	virtual void Execute() override;
public:
	static const std::string m_type;

private:
	static std::unique_ptr<CmdAcceptLogin> fromJSON(const rapidjson::Value& doc);
	rapidjson::Document toJSON();

private:
	std::string m_strHashSession;
};