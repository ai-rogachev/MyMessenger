#pragma once

#include <string>
#include <map>
#include <memory>

#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"
#include "CmdContext.h"

#include "Client.h"

class Command
{
public:
	Command();
	virtual ~Command() {};

	virtual void Execute() = 0;
	virtual std::string ToString() = 0;

	void SetContext(CmdContext* context);
	void SetClient(IClient* client);
	IClient* GetClient();

protected:
	IClient* m_client;
	CmdContext* m_context;
};