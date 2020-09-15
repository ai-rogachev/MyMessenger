#pragma once
/*
	2020-01-15
*/
#include <string>
#include <map>
#include <memory>

#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"

class IClient;
class Message;

class IClientController;
class IServerEngine;

class Command
{
public:
	Command() : 
		m_clientController(nullptr)
		, m_serverEngine(nullptr) {};
	virtual ~Command() {};

	virtual bool Execute() { return false; };
	virtual std::string ToString() { return std::string(""); };

	IClientController* GetClientController() { return m_clientController; };
	void SetClientController(IClientController* controller) { m_clientController = controller; };

	IServerEngine* GetServerEngine() { return m_serverEngine; };
	void SetServerEngine(IServerEngine* engine) { m_serverEngine = engine; };

	IClient* GetClient() { return m_client; };
	void SetClient(IClient* client) { m_client = client; };
private:
	IClientController* m_clientController;
	IServerEngine* m_serverEngine;

	IClient* m_client;
};

//----------------------------------------------------------

class CmdMessage : public Command
{
public:
	CmdMessage();
	CmdMessage(std::string& cmdArg);
    CmdMessage(const std::string& clientSend,const std::string& clientRecv,
        const std::string& msg, const std::string& hashSession);
	CmdMessage(Message* msg);

	virtual ~CmdMessage();

	bool Execute() override;
	std::string ToString() override;

public:
	static const std::string m_type;

private:
	static std::unique_ptr<CmdMessage> fromJSON(const rapidjson::Value& doc);
	rapidjson::Document toJSON();

private:
	std::string m_strClientRecv;
	std::string m_strClientSend;

	std::string m_strMsg;
	std::string m_strHashSession;
};

//----------------------------------------------------------

class CmdRegisterClient : public Command
{
public:
	CmdRegisterClient();
	CmdRegisterClient(std::string& cmdArg);
    CmdRegisterClient(const std::string& login, const std::string& password);
	virtual ~CmdRegisterClient();

	bool Execute() override;
	std::string ToString() override;

public:
	static const std::string m_type;

private:
	static std::unique_ptr<CmdRegisterClient> fromJSON(const rapidjson::Value& doc);
	rapidjson::Document toJSON();

private:
	std::string m_login;
	std::string m_password;
};

//----------------------------------------------------------

class CmdLogin : public Command
{
public:
	CmdLogin();
	CmdLogin(std::string& cmdArg);
	CmdLogin(const std::string& login, const std::string& password);
	virtual ~CmdLogin();

	bool Execute() override;
	std::string ToString() override;

public:
	static const std::string m_type;

private:
	static std::unique_ptr<CmdLogin> fromJSON(const rapidjson::Value& doc);
	rapidjson::Document toJSON();

private:
	std::string m_login;
	std::string m_password;
};

//----------------------------------------------------------

class CmdClientSession : public Command
{
public:
	CmdClientSession();
	CmdClientSession(std::string& cmdArg, bool parse = true );
	virtual ~CmdClientSession();

	bool Execute() override;
	std::string ToString() override;

public:
	static const std::string m_type;

private:
	static std::unique_ptr<CmdClientSession> fromJSON(const rapidjson::Value& doc);
	rapidjson::Document toJSON();

private:
	std::string m_strHashSession;
};

//----------------------------------------------------------

class CmdLogout : public Command
{
public:
	CmdLogout();
	CmdLogout(std::string& cmdArg);
	CmdLogout(std::string& login, std::string& hashSession);
	virtual ~CmdLogout();

	bool Execute() override;
	std::string ToString() override;

public:
	static const std::string m_type;

private:
	static std::unique_ptr<CmdLogout> fromJSON(const rapidjson::Value& doc);
	rapidjson::Document toJSON();

private:
	std::string m_login;
	std::string m_strHashSession;
};

//----------------------------------------------------------

class CmdError : public Command
{
public:
	enum CMD_ERROR
	{
		CE_NOTREG,
		CE_WRONGLOGIN,
		CE_USEREXIST,
		CE_USEROFFLINE,
		CE_WRONGHASH
	};

	CmdError();
	CmdError(std::string& cmdArg);
	CmdError(int errorCode, std::string& errorMsg);
	CmdError(CMD_ERROR errorCode);
	virtual ~CmdError() {};

	bool Execute() override;
	std::string ToString() override;

public:
	static const std::string m_type;
	static const std::map<int, std::string> g_errorMsg;

private:
	static std::unique_ptr<CmdError> fromJSON(const rapidjson::Value& doc);
	rapidjson::Document toJSON();

private:
	int m_errorCode;
	std::string m_errorMsg;
};

//----------------------------------------------------------

class CmdRegisterGroup : public Command
{
	public:
	CmdRegisterGroup();
	CmdRegisterGroup(std::string& cmdArg);
	CmdRegisterGroup(std::string& groupName, std::string& clientOwner);
	virtual ~CmdRegisterGroup();

	bool Execute() override;
	std::string ToString() override;

public:
	static const std::string m_type;

private:
	static std::unique_ptr<CmdRegisterGroup> fromJSON(const rapidjson::Value& doc);
	rapidjson::Document toJSON();

private:
	std::string m_groupName;
	std::string m_clientOwner;
};

//----------------------------------------------------------

class CmdMessageGroup : public Command
{
public:
	CmdMessageGroup();
	CmdMessageGroup(std::string& cmdArg);
	CmdMessageGroup(std::string& clientSend, std::string& groupRecv, 
		std::string& msg, std::string& hashSession);
	CmdMessageGroup(Message* msg);

	virtual ~CmdMessageGroup();

	bool Execute() override;
	std::string ToString() override;

public:
	static const std::string m_type;

private:
	static std::unique_ptr<CmdMessageGroup> fromJSON(const rapidjson::Value& doc);
	rapidjson::Document toJSON();

private:
	std::string m_strGroupRecv;
	std::string m_strClientSend;

	std::string m_strMsg;
	std::string m_strHashSession;
};

//----------------------------------------------------------

class CmdAddClientToGroup : public Command
{
public:
	CmdAddClientToGroup();
	CmdAddClientToGroup(std::string& cmdArg);
	CmdAddClientToGroup(std::string& groupName, std::string& clientName);
	virtual ~CmdAddClientToGroup();

	bool Execute() override;
	std::string ToString() override;

public:
	static const std::string m_type;

private:
	static std::unique_ptr<CmdAddClientToGroup> fromJSON(const rapidjson::Value& doc);
	rapidjson::Document toJSON();

private:
	std::string m_groupName;
	std::string m_clientName;
};

//----------------------------------------------------------

class CmdRemoveClientFromGroup : public Command
{
public:
	CmdRemoveClientFromGroup();
	CmdRemoveClientFromGroup(std::string& cmdArg);
	CmdRemoveClientFromGroup(std::string& groupName, std::string& clientName);
	virtual ~CmdRemoveClientFromGroup();

	bool Execute() override;
	std::string ToString() override;

public:
	static const std::string m_type;

private:
	static std::unique_ptr<CmdRemoveClientFromGroup> fromJSON(const rapidjson::Value& doc);
	rapidjson::Document toJSON();

private:
	std::string m_groupName;
	std::string m_clientName;
};


//----------------------------------------------------------

class CmdAddClientToFriendList : public Command
{
	bool Execute() { return false; };
};

//----------------------------------------------------------

class CmdGetFriendList : public Command
{
	bool Execute() { return false; };
};
