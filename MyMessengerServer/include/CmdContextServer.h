#pragma once

#include "CmdContext.h"
#include "IServerEngine.h"

class CmdContextServer : public CmdContext
{
public:
	CmdContextServer();
	virtual ~CmdContextServer();

	// Inherited via CmdContext
	void Execute(CmdLogin* cmd) override;
	void Execute(CmdRegisterClient* cmd) override;
	void Execute(CmdMessage* cmd) override;
	void Execute(CmdAcceptLogin* cmd) override;
	void Execute(CmdLogout* cmd) override;

	void SetServerEngine(IServerEngine* serverEngine);
private:
	IServerEngine* m_serverEngine;
};