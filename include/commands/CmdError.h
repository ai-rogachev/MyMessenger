#pragma once
#include "commands/Command.h"

class CmdError : public Command
{
public:
	enum CMD_ERROR
	{
		CE_NOTREG,
		CE_WRONGLOGIN,
		CE_USEREXIST,
		CE_USEROFFLINE,
		CE_WRONGHASH
	};

	CmdError();
	CmdError(std::string& cmdArg);
	CmdError(int errorCode, std::string& errorMsg);
	CmdError(CMD_ERROR errorCode);
	virtual ~CmdError() {};

	std::string ToString() override;

	// Inherited via Command
	virtual void Execute() override;
public:
	static const std::string m_type;
	static const std::map<int, std::string> g_errorMsg;

private:
	static std::unique_ptr<CmdError> fromJSON(const rapidjson::Value& doc);
	rapidjson::Document toJSON();

private:
	int m_errorCode;
	std::string m_errorMsg;
};
