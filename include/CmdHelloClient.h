/*
Send public keys to server
*/
#pragma once
#include <string>

#include "IProtection.h"

class CmdHelloClient
{
public:
	CmdHelloClient();
	virtual ~CmdHelloClient();

public:
	static const std::string m_type;

private:
	IProtection* m_pProto;

};

