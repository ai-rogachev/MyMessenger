#pragma once

#include "Message.h" 
#include "commands/Command.h"


class CmdMessage : public Command
{
public:
	CmdMessage();
	CmdMessage(std::string& cmdArg);
	CmdMessage(const std::string& clientSend, const std::string& clientRecv,
		const std::string& msg, const std::string& hashSession);
	CmdMessage(Message* msg);

	virtual ~CmdMessage();

	std::string ToString() override;

	// Inherited via Command
	virtual void Execute() override;

	bool CompareHash(std::string& hash);
	//std::string& GetClientSend();
	//std::string& GetClientRecv();

public:
	static const std::string m_type;

private:
	static std::unique_ptr<CmdMessage> fromJSON(const rapidjson::Value& doc);
	rapidjson::Document toJSON();

private:
	std::string m_strClientRecv;
	std::string m_strClientSend;

	std::string m_strMsg;
	std::string m_strHashSession;
};
