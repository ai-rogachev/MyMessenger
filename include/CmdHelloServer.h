#pragma once
#include <string>

class CmdHelloServer
{
public:
	CmdHelloServer();
	virtual ~CmdHelloServer();

public:
	static const std::string m_type;

private:
	long m_publicKeyClt;
	long m_publicKeySrv;
	long m_partialKeyClt;
};

