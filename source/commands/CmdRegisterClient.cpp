#include "commands/CmdRegisterClient.h"

const std::string CmdRegisterClient::m_type = "registerClient";

CmdRegisterClient::CmdRegisterClient()
{
}

CmdRegisterClient::CmdRegisterClient(std::string& cmdArg)
{
	rapidjson::Document doc;
	doc.Parse(cmdArg.c_str());
	std::unique_ptr<CmdRegisterClient> cmd = CmdRegisterClient::fromJSON(doc);

	m_login = cmd->m_login;
	m_password = cmd->m_password;
}

CmdRegisterClient::CmdRegisterClient(const std::string& login, const std::string& password) :
	m_login(login)
	, m_password(password)
{
}

CmdRegisterClient::~CmdRegisterClient()
{
}

std::string& CmdRegisterClient::GetLogin()
{
	return m_login;
}

std::string& CmdRegisterClient::GetPassword()
{
	return m_password;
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

std::unique_ptr<CmdRegisterClient> CmdRegisterClient::fromJSON(const rapidjson::Value& doc)
{
	if (!doc.IsObject())
		return std::unique_ptr<CmdRegisterClient>();

	static const char* members[] = { "login", "password" };

	//for (size_t i = 0; i < sizeof(members) / sizeof(members[0]); i++)
	//	if (!doc.HasMember(members[i]))
	//		throw std::runtime_error("missing fields");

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

void CmdRegisterClient::Execute()
{
	return m_context->Execute(this);
}
