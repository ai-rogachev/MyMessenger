#pragma once 

#include "CmdContext.h"
#include "IViewManager.h"

class CmdAcceptLogin;
class CmdMessage;
class CmdLogin;
class CmdError;

class CmdContextClient : public CmdContext
{
public:
	CmdContextClient();
	virtual ~CmdContextClient();

	// Inherited via CmdContext
	//virtual void Execute(Command* cmd) override;
	void Execute(CmdAcceptLogin* cmd);
	void Execute(CmdMessage* cmd);
	void Execute(CmdError* cmd);

	void SetViewManager(IViewManager* viewManager);
private:
	IViewManager* m_viewManager;
};