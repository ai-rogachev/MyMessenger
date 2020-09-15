#pragma once

#include "IClientEngine.h"

class IClientConnection
{
public:
	virtual bool CreateClientConnection() = 0;
	virtual void SetClientEngine(IClientEngine* clientEngine) = 0;
	virtual bool RunLoop() = 0;
	//virtual bool RunRecvLoop() = 0;
};