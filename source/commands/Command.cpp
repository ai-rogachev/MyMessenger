#include "commands\Command.h"
#include "IClient.h"

Command::Command() : 
	m_client(nullptr)
	, m_context(nullptr)
{
}

void Command::SetContext(CmdContext* context)
{
	m_context = context;
}

void Command::SetClient(IClient* client)
{
	m_client = client;
}

IClient* Command::GetClient()
{
	return m_client;
}