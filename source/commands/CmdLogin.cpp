#include "commands/CmdLogin.h"

const std::string CmdLogin::m_type = "loginClient";

CmdLogin::CmdLogin()
{
}

CmdLogin::CmdLogin(std::string& cmdArg)
{
	rapidjson::Document doc;
	doc.Parse(cmdArg.c_str());
	std::unique_ptr<CmdLogin> cmd = CmdLogin::fromJSON(doc);

	m_login = cmd->m_login;
	m_password = cmd->m_password;
}

CmdLogin::CmdLogin(const std::string& login, const std::string& password)
	: m_login(login)
	, m_password(password)
{
}

CmdLogin::~CmdLogin()
{
}

std::string& CmdLogin::GetLogin()
{
	return m_login;
}

std::string& CmdLogin::GetPassword()
{
	return m_password;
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

std::unique_ptr<CmdLogin> CmdLogin::fromJSON(const rapidjson::Value& doc)
{
	if (!doc.IsObject())
		return std::unique_ptr<CmdLogin>();

	static const char* members[] = { "login", "password" };

	//for (size_t i = 0; i < sizeof(members) / sizeof(members[0]); i++)
	//	if (!doc.HasMember(members[i]))
	//		throw std::runtime_error("missing fields");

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

void CmdLogin::Execute()
{
	return m_context->Execute(this);
}