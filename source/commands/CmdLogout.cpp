#include "commands/CmdLogout.h"

const std::string CmdLogout::m_type = "logoutClient";

CmdLogout::CmdLogout()
{
}

CmdLogout::CmdLogout(std::string& cmdArg)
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

std::unique_ptr<CmdLogout> CmdLogout::fromJSON(const rapidjson::Value& doc)
{
	if (!doc.IsObject())
		return std::unique_ptr<CmdLogout>();

	static const char* members[] =
	{ "login", "hashSession" };

	//for (size_t i = 0; i < sizeof(members) / sizeof(members[0]); i++)
	//	if (!doc.HasMember(members[i]))
	//		throw std::runtime_error("missing fields");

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

void CmdLogout::Execute()
{
	return m_context->Execute(this);
}