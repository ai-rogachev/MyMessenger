#include "commands/CmdAcceptLogin.h"

const std::string CmdAcceptLogin::m_type = "hashSession";

CmdAcceptLogin::CmdAcceptLogin()
{
}

CmdAcceptLogin::CmdAcceptLogin(std::string& cmdArg, bool parse/* = true*/)
{
	if (parse)
	{
		rapidjson::Document doc;
		doc.Parse(cmdArg.c_str());
		std::unique_ptr<CmdAcceptLogin> cmd = CmdAcceptLogin::fromJSON(doc);
		m_strHashSession = cmd->m_strHashSession;
	}
	else
	{
		m_strHashSession = cmdArg;
	}
}

CmdAcceptLogin::~CmdAcceptLogin()
{
}

std::string CmdAcceptLogin::ToString()
{
	rapidjson::Document doc = this->toJSON();
	rapidjson::StringBuffer buffer;

	rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
	doc.Accept(writer);

	const std::string& str = buffer.GetString();
	std::string result = m_type + ";" + str;

	return result;
}

std::unique_ptr<CmdAcceptLogin> CmdAcceptLogin::fromJSON(const rapidjson::Value& doc)
{
	if (!doc.IsObject())
		return std::unique_ptr<CmdAcceptLogin>();

	static const char* members[] =
	{ "hashSession" };

//	for (size_t i = 0; i < sizeof(members) / sizeof(members[0]); i++)
//		if (!doc.HasMember(members[i]))
//			throw std::runtime_error("missing fields");

	std::string m_strHashSession = doc[members[0]].GetString();

	return std::make_unique<CmdAcceptLogin>(m_strHashSession, false);
}

rapidjson::Document CmdAcceptLogin::toJSON()
{
	rapidjson::Value jsonVal;
	rapidjson::Document doc;
	auto& allocator = doc.GetAllocator();

	doc.SetObject();

	jsonVal.SetString(m_strHashSession.c_str(), allocator);
	doc.AddMember("hashSession", jsonVal, allocator);

	return doc;
}

void CmdAcceptLogin::Execute()
{
	return m_context->Execute(this);
}