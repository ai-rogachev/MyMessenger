/*
*/

#include "Command.h"
#include "IServerEngine.h"
#include "IClientController.h"
#include "Message.h"
#include "..\include\Command.h"

const std::string CmdMessage::m_type = "message";
const std::string CmdRegisterClient::m_type = "registerClient";
const std::string CmdLogin::m_type = "loginClient";
const std::string CmdLogout::m_type = "logoutClient";
const std::string CmdClientSession::m_type = "hashSession";
const std::string CmdError::m_type = "error";
const std::string CmdRegisterGroup::m_type = "registerGroup";
const std::string CmdRemoveClientFromGroup::m_type = "removeClientFromGroup";
const std::string CmdAddClientToGroup::m_type = "addClientToGroup";
const std::string CmdMessageGroup::m_type = "messageGroup";

const std::map<int, std::string> CmdError::g_errorMsg = {
		{ CE_NOTREG, "A user with this name is not registered."},
		{ CE_WRONGLOGIN, "Invalid username or/and password. Try again."},
		{ CE_USEREXIST, "A user with the specified name already exists. Please change the name."},
		{ CE_USEROFFLINE, "User off-line. Message not delivered."}
};

CmdMessage::CmdMessage()
{
}

CmdMessage::CmdMessage(std::string & cmdArg)
{
	rapidjson::Document doc;
	doc.Parse(cmdArg.c_str());
	std::unique_ptr<CmdMessage> cmd = CmdMessage::fromJSON(doc);

	if (cmd == nullptr)
		return;

	m_strClientSend = cmd->m_strClientSend;
	m_strClientRecv = cmd->m_strClientRecv;
	m_strMsg = cmd->m_strMsg;
	m_strHashSession = cmd->m_strHashSession;
}

CmdMessage::CmdMessage(const std::string & clientSend, const std::string & clientRecv,
    const std::string & msg, const std::string& hashSession) :
      m_strClientRecv(clientRecv)
    , m_strClientSend(clientSend)
	, m_strMsg(msg)
	, m_strHashSession(hashSession)
{
}

CmdMessage::CmdMessage(Message* msg)
{
	m_strClientSend = msg->GetSender();
	m_strClientRecv = msg->GetReceiver();
	m_strMsg = msg->GetMsg();
	m_strHashSession = "";
}

CmdMessage::~CmdMessage()
{
}

bool CmdMessage::Execute()
{
	bool res = false;
	IClient* client = GetClient();

	auto msg = std::make_unique<Message>();
	msg->SetReceiver(m_strClientRecv);
	msg->SetSender(m_strClientSend);
	msg->SetMsg(m_strMsg);

	client->SetMsg(std::move(msg));

    IClientController* clientController = GetClientController();
    if (clientController)
	{
        clientController->ShowMessage(client);
		res = true;
	}
	else
	{
		IServerEngine* server = GetServerEngine();
		res = server->ForwardMessage(client);

		if (m_strHashSession.compare(client->GetSessionHash()) == 0)
		{
		}
		else
		{
			// wrong user hash session
			auto cmdErr = std::make_unique<CmdError>
				(CmdError::CE_WRONGHASH);
			std::string cmd = cmdErr->ToString();
			client->SetSendMsg(cmd);

			res = false;
		}
	}
	return res;
}

std::string CmdMessage::ToString()
{
	rapidjson::Document doc = this->toJSON();
	rapidjson::StringBuffer buffer;

	rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
	doc.Accept(writer);

	const std::string& str = buffer.GetString();
	std::string result = m_type + ";" + str;

	return result;
}

std::unique_ptr<CmdMessage> CmdMessage::fromJSON(const rapidjson::Value & doc)
{
	if (!doc.IsObject())
		return std::unique_ptr<CmdMessage>();

	static const char* members[] = 
		{ "clientRecv", "clientSend", "msg", "hashSession" };

	for(size_t i = 0; i < sizeof(members)/sizeof(members[0]); i++)
		if(!doc.HasMember(members[i]))
			throw std::runtime_error("missing fields");

	std::string clientRecv = doc[members[0]].GetString();
	std::string clientSend = doc[members[1]].GetString();
	std::string msg = doc[members[2]].GetString();
	std::string hashSession = doc[members[3]].GetString();

	return std::make_unique<CmdMessage>(clientSend, clientRecv, msg, hashSession);
}

rapidjson::Document CmdMessage::toJSON()
{
	rapidjson::Value jsonVal;
	rapidjson::Document doc;
	auto& allocator = doc.GetAllocator();

	doc.SetObject();
	
	jsonVal.SetString(m_strClientRecv.c_str(), allocator);
	doc.AddMember("clientRecv", jsonVal, allocator);

	jsonVal.SetString(m_strClientSend.c_str(), allocator);
	doc.AddMember("clientSend", jsonVal, allocator);

	jsonVal.SetString(m_strMsg.c_str(), allocator);
	doc.AddMember("msg", jsonVal, allocator);

	jsonVal.SetString(m_strHashSession.c_str(), allocator);
	doc.AddMember("hashSession", jsonVal, allocator);

	return doc;
}

//----------------------------------------------------------

CmdRegisterClient::CmdRegisterClient()
{
}

CmdRegisterClient::CmdRegisterClient(std::string & cmdArg)
{
	rapidjson::Document doc;
	doc.Parse(cmdArg.c_str());
	std::unique_ptr<CmdRegisterClient> cmd = CmdRegisterClient::fromJSON(doc);

	m_login = cmd->m_login;
	m_password = cmd->m_password;
}

CmdRegisterClient::CmdRegisterClient(const std::string & login, const std::string & password) :
	m_login(login)
	, m_password(password)
{
}

CmdRegisterClient::~CmdRegisterClient()
{
}

bool CmdRegisterClient::Execute()
{
	IClient* client = GetClient();

	client->SetLogin(m_login);
	client->SetPassword(m_password);

	IServerEngine* server = GetServerEngine();
	bool res = server->RegisterClient(client);

	return res;
}

std::string CmdRegisterClient::ToString()
{
	rapidjson::Document doc = this->toJSON();
	rapidjson::StringBuffer buffer;

	rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
	doc.Accept(writer);

	const std::string& str = buffer.GetString();
	std::string result = m_type + ";" + str;

	return result;
}

std::unique_ptr<CmdRegisterClient> CmdRegisterClient::fromJSON(const rapidjson::Value & doc)
{
	if (!doc.IsObject())
		return std::unique_ptr<CmdRegisterClient>();

	static const char* members[] = { "login", "password" };

	for (size_t i = 0; i < sizeof(members) / sizeof(members[0]); i++)
		if (!doc.HasMember(members[i]))
			throw std::runtime_error("missing fields");

	std::string login = doc[members[0]].GetString();
	std::string password = doc[members[1]].GetString();

	return std::make_unique<CmdRegisterClient>(login, password);
}

rapidjson::Document CmdRegisterClient::toJSON()
{
	rapidjson::Value jsonVal;
	rapidjson::Document doc;
	auto& allocator = doc.GetAllocator();

	doc.SetObject();

	jsonVal.SetString(m_login.c_str(), allocator);
	doc.AddMember("login", jsonVal, allocator);

	jsonVal.SetString(m_password.c_str(), allocator);
	doc.AddMember("password", jsonVal, allocator);

	return doc;
}

//----------------------------------------------------------

CmdLogin::CmdLogin()
{
}

CmdLogin::CmdLogin(std::string & cmdArg)
{
	rapidjson::Document doc;
	doc.Parse(cmdArg.c_str());
	std::unique_ptr<CmdLogin> cmd = CmdLogin::fromJSON(doc);

	m_login = cmd->m_login;
	m_password = cmd->m_password;
}

CmdLogin::CmdLogin(const std::string & login, const std::string& password) 
	: m_login(login)
	, m_password(password)
{
}

CmdLogin::~CmdLogin()
{
}

bool CmdLogin::Execute()
{
	IClient* client = GetClient();
	client->SetLogin(m_login);
	client->SetPassword(m_password);

	IServerEngine* server = GetServerEngine();
	if (!server)
		return false;
	bool res = server->Authentication(client);

	return res;
}

std::string CmdLogin::ToString()
{
	rapidjson::Document doc = this->toJSON();
	rapidjson::StringBuffer buffer;

	rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
	doc.Accept(writer);

	const std::string& str = buffer.GetString();
	std::string result = m_type + ";" + str;

	return result;
}

std::unique_ptr<CmdLogin> CmdLogin::fromJSON(const rapidjson::Value & doc)
{
	if (!doc.IsObject())
		return std::unique_ptr<CmdLogin>();

	static const char* members[] = { "login", "password" };

	for (size_t i = 0; i < sizeof(members) / sizeof(members[0]); i++)
		if (!doc.HasMember(members[i]))
			throw std::runtime_error("missing fields");

	std::string m_login = doc[members[0]].GetString();
	std::string m_password = doc[members[1]].GetString();

	return std::make_unique<CmdLogin>(m_login, m_password);
}

rapidjson::Document CmdLogin::toJSON()
{
	rapidjson::Value jsonVal;
	rapidjson::Document doc;
	auto& allocator = doc.GetAllocator();

	doc.SetObject();

	jsonVal.SetString(m_login.c_str(), allocator);
	doc.AddMember("login", jsonVal, allocator);

	jsonVal.SetString(m_password.c_str(), allocator);
	doc.AddMember("password", jsonVal, allocator);

	return doc;
}

//----------------------------------------------------------

CmdLogout::CmdLogout()
{
}

CmdLogout::CmdLogout(std::string & cmdArg)
{
	rapidjson::Document doc;
	doc.Parse(cmdArg.c_str());
	std::unique_ptr<CmdLogout> cmd = CmdLogout::fromJSON(doc);

	m_login = cmd->m_login;
	m_strHashSession = cmd->m_strHashSession;
}

CmdLogout::CmdLogout(std::string& login, std::string& hashSession) :
	m_login(login)
	, m_strHashSession(hashSession)
{
}

CmdLogout::~CmdLogout()
{
}

bool CmdLogout::Execute()
{
	IClient* client = GetClient();
	client->SetLogin(m_login);

	IServerEngine* server = GetServerEngine();
	bool res = server->Logout(client);

	return res;
}

std::string CmdLogout::ToString()
{
	rapidjson::Document doc = this->toJSON();
	rapidjson::StringBuffer buffer;

	rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
	doc.Accept(writer);

	const std::string& str = buffer.GetString();
	std::string result = m_type + ";" + str;

	return result;
}

std::unique_ptr<CmdLogout> CmdLogout::fromJSON(const rapidjson::Value & doc)
{
	if (!doc.IsObject())
		return std::unique_ptr<CmdLogout>();

	static const char* members[] =
	{ "login", "hashSession" };

	for (size_t i = 0; i < sizeof(members) / sizeof(members[0]); i++)
		if (!doc.HasMember(members[i]))
			throw std::runtime_error("missing fields");

	std::string m_login = doc[members[0]].GetString();
	std::string m_strHashSession = doc[members[1]].GetString();

	return std::make_unique<CmdLogout>(m_login, m_strHashSession);
}

rapidjson::Document CmdLogout::toJSON()
{
	rapidjson::Value jsonVal;
	rapidjson::Document doc;
	auto& allocator = doc.GetAllocator();

	doc.SetObject();

	jsonVal.SetString(m_login.c_str(), allocator);
	doc.AddMember("login", jsonVal, allocator);

	jsonVal.SetString(m_strHashSession.c_str(), allocator);
	doc.AddMember("hashSession", jsonVal, allocator);

	return doc;
}

//----------------------------------------------------------

CmdClientSession::CmdClientSession()
{
}

CmdClientSession::CmdClientSession(std::string & cmdArg, bool parse/* = true*/)
{
	if (parse)
	{
		rapidjson::Document doc;
		doc.Parse(cmdArg.c_str());
		std::unique_ptr<CmdClientSession> cmd = CmdClientSession::fromJSON(doc);
		m_strHashSession = cmd->m_strHashSession;
	}
	else
	{
		m_strHashSession = cmdArg;
	}
}

CmdClientSession::~CmdClientSession()
{
}

bool CmdClientSession::Execute()
{
	IClient* client = GetClient();
	client->SetSessionHash(m_strHashSession);

	IClientController* clientController = GetClientController();
	clientController->LoginAccept();
	bool res = true;

	return res;
}

std::string CmdClientSession::ToString()
{
	rapidjson::Document doc = this->toJSON();
	rapidjson::StringBuffer buffer;

	rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
	doc.Accept(writer);

	const std::string& str = buffer.GetString();
	std::string result = m_type + ";" + str;

	return result;
}

std::unique_ptr<CmdClientSession> CmdClientSession::fromJSON(const rapidjson::Value & doc)
{
	if (!doc.IsObject())
		return std::unique_ptr<CmdClientSession>();

	static const char* members[] =
	{ "hashSession" };

	for (size_t i = 0; i < sizeof(members) / sizeof(members[0]); i++)
		if (!doc.HasMember(members[i]))
			throw std::runtime_error("missing fields");

	std::string m_strHashSession = doc[members[0]].GetString();

	return std::make_unique<CmdClientSession>(m_strHashSession, false);
}

rapidjson::Document CmdClientSession::toJSON()
{
	rapidjson::Value jsonVal;
	rapidjson::Document doc;
	auto& allocator = doc.GetAllocator();

	doc.SetObject();

	jsonVal.SetString(m_strHashSession.c_str(), allocator);
	doc.AddMember("hashSession", jsonVal, allocator);

	return doc;
}

//----------------------------------------------------------

CmdError::CmdError()
{
}

CmdError::CmdError(std::string & cmdArg)
{
	rapidjson::Document doc;
	doc.Parse(cmdArg.c_str());
	std::unique_ptr<CmdError> cmd = CmdError::fromJSON(doc);
	m_errorCode = cmd->m_errorCode;
	m_errorMsg = cmd->m_errorMsg;
}

CmdError::CmdError(int errorCode, std::string & errorMsg) :
	m_errorCode(errorCode)
	, m_errorMsg(errorMsg)
{
}

CmdError::CmdError(CMD_ERROR errorCode)
{
	m_errorCode = errorCode;
	m_errorMsg = g_errorMsg.at(m_errorCode);
}


bool CmdError::Execute()
{
    IClientController* clientController = GetClientController();
    if (clientController == nullptr)
        return false;
    clientController->ShowError(m_errorMsg);
	return true;
}

std::string CmdError::ToString()
{
	rapidjson::Document doc = this->toJSON();
	rapidjson::StringBuffer buffer;

	rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
	doc.Accept(writer);

	const std::string& str = buffer.GetString();
	std::string result = m_type + ";" + str;

	return result;
}

std::unique_ptr<CmdError> CmdError::fromJSON(const rapidjson::Value & doc)
{
	if (!doc.IsObject())
		return std::unique_ptr<CmdError>();

	static const char* members[] =
	{ "errorCode", "errorMsg" };

	for (size_t i = 0; i < sizeof(members) / sizeof(members[0]); i++)
		if (!doc.HasMember(members[i]))
			throw std::runtime_error("missing fields");

	int errorCode = doc[members[0]].GetInt();
	std::string errorMsg = doc[members[1]].GetString();

	return std::make_unique<CmdError>(errorCode, errorMsg);
}

rapidjson::Document CmdError::toJSON()
{
	rapidjson::Value jsonVal;
	rapidjson::Document doc;
	auto& allocator = doc.GetAllocator();

	doc.SetObject();

	jsonVal.SetInt(m_errorCode);
	doc.AddMember("errorCode", jsonVal, allocator);

	jsonVal.SetString(m_errorMsg.c_str(), allocator);
	doc.AddMember("errorMsg", jsonVal, allocator);

	return doc;
}

// Command Register Group
//----------------------------------------------------------

CmdRegisterGroup::CmdRegisterGroup()
{
}

CmdRegisterGroup::CmdRegisterGroup(std::string& cmdArg)
{
	rapidjson::Document doc;
	doc.Parse(cmdArg.c_str());
	std::unique_ptr<CmdRegisterGroup> cmd = CmdRegisterGroup::fromJSON(doc);

	if (cmd == nullptr)
		return;

	m_groupName = cmd->m_groupName;
	m_clientOwner = cmd->m_clientOwner;
}

CmdRegisterGroup::CmdRegisterGroup(std::string& groupName, std::string& clientOwner) :
	m_groupName(groupName)
	, m_clientOwner(clientOwner)
{
}

CmdRegisterGroup::~CmdRegisterGroup()
{
}

bool CmdRegisterGroup::Execute()
{
	return false;
}

std::string CmdRegisterGroup::ToString()
{
	rapidjson::Document doc = this->toJSON();
	rapidjson::StringBuffer buffer;

	rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
	doc.Accept(writer);

	const std::string& str = buffer.GetString();
	std::string result = m_type + ";" + str;

	return result;
}

std::unique_ptr<CmdRegisterGroup> CmdRegisterGroup::fromJSON(const rapidjson::Value& doc)
{
	if (!doc.IsObject())
		return std::unique_ptr<CmdRegisterGroup>();

	static const char* members[] =
	{ "groupName", "clientOwner" };

	for (size_t i = 0; i < sizeof(members) / sizeof(members[0]); i++)
		if (!doc.HasMember(members[i]))
			throw std::runtime_error("missing fields");

	std::string groupName = doc[members[0]].GetString();
	std::string clientOwner = doc[members[1]].GetString();

	return std::make_unique<CmdRegisterGroup>(groupName, clientOwner);
}

rapidjson::Document CmdRegisterGroup::toJSON()
{
	rapidjson::Value jsonVal;
	rapidjson::Document doc;
	auto& allocator = doc.GetAllocator();

	doc.SetObject();

	jsonVal.SetString(m_groupName.c_str(), allocator);
	doc.AddMember("groupName", jsonVal, allocator);

	jsonVal.SetString(m_clientOwner.c_str(), allocator);
	doc.AddMember("clientOwner", jsonVal, allocator);

	return doc;
}

//----------------------------------------------------------

CmdMessageGroup::CmdMessageGroup()
{
}

CmdMessageGroup::CmdMessageGroup(std::string& cmdArg)
{
	rapidjson::Document doc;
	doc.Parse(cmdArg.c_str());
	std::unique_ptr<CmdMessageGroup> cmd = CmdMessageGroup::fromJSON(doc);

	if (cmd == nullptr)
		return;

	m_strGroupRecv	 = cmd->m_strGroupRecv;
	m_strClientSend	 = cmd->m_strClientSend;
	m_strMsg		 = cmd->m_strMsg;
	m_strHashSession = cmd->m_strHashSession;
}							

CmdMessageGroup::CmdMessageGroup(std::string& clientSend, std::string& groupRecv,
	std::string& msg, std::string& hashSession) :
	m_strClientSend(clientSend)
	, m_strGroupRecv(groupRecv)
	, m_strMsg(msg)
	, m_strHashSession(hashSession)
{
}

CmdMessageGroup::CmdMessageGroup(Message* msg)
{
}

CmdMessageGroup::~CmdMessageGroup()
{
}

bool CmdMessageGroup::Execute()
{
	return false;
}

std::string CmdMessageGroup::ToString()
{
	rapidjson::Document doc = this->toJSON();
	rapidjson::StringBuffer buffer;

	rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
	doc.Accept(writer);

	const std::string& str = buffer.GetString();
	std::string result = m_type + ";" + str;

	return result;
}

std::unique_ptr<CmdMessageGroup> CmdMessageGroup::fromJSON(const rapidjson::Value& doc)
{
	if (!doc.IsObject())
		return std::unique_ptr<CmdMessageGroup>();

	static const char* members[] =
	{ "groupRecv", "clientSend", "message", "hashSession" };

	for (size_t i = 0; i < sizeof(members) / sizeof(members[0]); i++)
		if (!doc.HasMember(members[i]))
			throw std::runtime_error("missing fields");

	std::string groupRecv = doc[members[0]].GetString();
	std::string clientSend = doc[members[1]].GetString();

	std::string message = doc[members[2]].GetString();
	std::string hashSession = doc[members[3]].GetString();

	return std::make_unique<CmdMessageGroup>(groupRecv, clientSend, message, hashSession);
}

rapidjson::Document CmdMessageGroup::toJSON()
{
	rapidjson::Value jsonVal;
	rapidjson::Document doc;
	auto& allocator = doc.GetAllocator();

	doc.SetObject();

	jsonVal.SetString(m_strGroupRecv.c_str(), allocator);
	doc.AddMember("groupRecv", jsonVal, allocator);

	jsonVal.SetString(m_strClientSend.c_str(), allocator);
	doc.AddMember("clientSend", jsonVal, allocator);

	jsonVal.SetString(m_strMsg.c_str(), allocator);
	doc.AddMember("message", jsonVal, allocator);

	jsonVal.SetString(m_strHashSession.c_str(), allocator);
	doc.AddMember("hashSession", jsonVal, allocator);

	return doc;
}

//----------------------------------------------------------

CmdAddClientToGroup::CmdAddClientToGroup()
{
}

CmdAddClientToGroup::CmdAddClientToGroup(std::string& cmdArg)
{
	rapidjson::Document doc;
	doc.Parse(cmdArg.c_str());
	std::unique_ptr<CmdAddClientToGroup> cmd = CmdAddClientToGroup::fromJSON(doc);

	if (cmd == nullptr)
		return;

	m_groupName  = cmd->m_groupName;
	m_clientName = cmd->m_clientName;
}

CmdAddClientToGroup::CmdAddClientToGroup(std::string& groupName, std::string& clientName) :
	m_groupName(groupName)
	, m_clientName(clientName)
{
}

CmdAddClientToGroup::~CmdAddClientToGroup()
{
}

bool CmdAddClientToGroup::Execute()
{
	return false;
}

std::string CmdAddClientToGroup::ToString()
{
	rapidjson::Document doc = this->toJSON();
	rapidjson::StringBuffer buffer;

	rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
	doc.Accept(writer);

	const std::string& str = buffer.GetString();
	std::string result = m_type + ";" + str;

	return result;
}

std::unique_ptr<CmdAddClientToGroup> CmdAddClientToGroup::fromJSON(const rapidjson::Value& doc)
{
	if (!doc.IsObject())
		return std::unique_ptr<CmdAddClientToGroup>();

	static const char* members[] =
	{ "groupName", "clientName" };

	for (size_t i = 0; i < sizeof(members) / sizeof(members[0]); i++)
		if (!doc.HasMember(members[i]))
			throw std::runtime_error("missing fields");

	std::string groupName = doc[members[0]].GetString();
	std::string clientName = doc[members[1]].GetString();

	return std::make_unique<CmdAddClientToGroup>(groupName, clientName);
}

rapidjson::Document CmdAddClientToGroup::toJSON()
{
	rapidjson::Value jsonVal;
	rapidjson::Document doc;
	auto& allocator = doc.GetAllocator();

	doc.SetObject();

	jsonVal.SetString(m_groupName.c_str(), allocator);
	doc.AddMember("groupName", jsonVal, allocator);

	jsonVal.SetString(m_clientName.c_str(), allocator);
	doc.AddMember("clientName", jsonVal, allocator);

	return doc;
}

//----------------------------------------------------------

CmdRemoveClientFromGroup::CmdRemoveClientFromGroup()
{
}

CmdRemoveClientFromGroup::CmdRemoveClientFromGroup(std::string& cmdArg)
{
	rapidjson::Document doc;
	doc.Parse(cmdArg.c_str());
	std::unique_ptr<CmdRemoveClientFromGroup> cmd = CmdRemoveClientFromGroup::fromJSON(doc);

	if (cmd == nullptr)
		return;

	m_groupName = cmd->m_groupName;
	m_clientName = cmd->m_clientName;
}

CmdRemoveClientFromGroup::CmdRemoveClientFromGroup(std::string& groupName, std::string& clientName) :
	m_groupName(groupName)
	, m_clientName(clientName)
{
}

CmdRemoveClientFromGroup::~CmdRemoveClientFromGroup()
{
}

bool CmdRemoveClientFromGroup::Execute()
{
	return false;
}

std::string CmdRemoveClientFromGroup::ToString()
{
	rapidjson::Document doc = this->toJSON();
	rapidjson::StringBuffer buffer;

	rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
	doc.Accept(writer);

	const std::string& str = buffer.GetString();
	std::string result = m_type + ";" + str;

	return result;
}

std::unique_ptr<CmdRemoveClientFromGroup> CmdRemoveClientFromGroup::fromJSON(const rapidjson::Value& doc)
{
	if (!doc.IsObject())
		return std::unique_ptr<CmdRemoveClientFromGroup>();

	static const char* members[] =
	{ "groupName", "clientName" };

	for (size_t i = 0; i < sizeof(members) / sizeof(members[0]); i++)
		if (!doc.HasMember(members[i]))
			throw std::runtime_error("missing fields");

	std::string groupName = doc[members[0]].GetString();
	std::string clientName = doc[members[1]].GetString();

	return std::make_unique<CmdRemoveClientFromGroup>(groupName, clientName);
}

rapidjson::Document CmdRemoveClientFromGroup::toJSON()
{
	rapidjson::Value jsonVal;
	rapidjson::Document doc;
	auto& allocator = doc.GetAllocator();

	doc.SetObject();

	jsonVal.SetString(m_groupName.c_str(), allocator);
	doc.AddMember("groupName", jsonVal, allocator);

	jsonVal.SetString(m_clientName.c_str(), allocator);
	doc.AddMember("clientName", jsonVal, allocator);

	return doc;
}
