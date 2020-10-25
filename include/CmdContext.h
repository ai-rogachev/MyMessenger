#pragma once 

#include <memory>

class Command;
class CmdRegisterClient;
class CmdAcceptLogin;
class CmdMessage;
class CmdLogin;
class CmdError;
class CmdLogout;

class CmdContext
{
public:
	virtual void Execute(Command* cmd) {};
	virtual void Execute(CmdLogin* cmd) {};
	virtual void Execute(CmdRegisterClient* cmd) {};
	virtual void Execute(CmdMessage* cmd) {};
	virtual void Execute(CmdAcceptLogin* cmd) {};
	virtual void Execute(CmdLogout* cmd) {};
	virtual void Execute(CmdError* cmd) {};
};