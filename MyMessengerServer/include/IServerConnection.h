#pragma once
/*
	2020-01-15
*/
#include "IModule.h"
#include "IServerEngine.h"
#include "IServerConnectionEventsHandler.h"

class IServerConnection : public IModule
{
public:
	virtual bool RunLoop() = 0;
	virtual bool CreateServerConnection() = 0;
	virtual void SetServerEngine(IServerEngine* clientEngine) = 0;
	virtual void SetEventHandler(IServerConnectionEventsHandler* handler) = 0;
};