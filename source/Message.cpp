#include "Message.h"

Message::Message(std::string& msg)
{
	m_message = msg;
}

IClient* Message::GetOwner()
{
	return m_owner;
}

void Message::SetOwner(IClient* client)
{
	m_owner = client;
}
