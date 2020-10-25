#include "commands/CmdError.h"

const std::string CmdError::m_type = "error";

const std::map<int, std::string> CmdError::g_errorMsg = {
		{ CE_NOTREG, "A user with this name is not registered."},
		{ CE_WRONGLOGIN, "Invalid username or/and password. Try again."},
		{ CE_USEREXIST, "A user with the specified name already exists. Please change the name."},
		{ CE_USEROFFLINE, "User off-line. Message not delivered."}
};


CmdError::CmdError()
{
}

CmdError::CmdError(std::string& cmdArg)
{
	rapidjson::Document doc;
	doc.Parse(cmdArg.c_str());
	std::unique_ptr<CmdError> cmd = CmdError::fromJSON(doc);
	m_errorCode = cmd->m_errorCode;
	m_errorMsg = cmd->m_errorMsg;
}

CmdError::CmdError(int errorCode, std::string& errorMsg) :
	m_errorCode(errorCode)
	, m_errorMsg(errorMsg)
{
}

CmdError::CmdError(CMD_ERROR errorCode)
{
	m_errorCode = errorCode;
	m_errorMsg = g_errorMsg.at(m_errorCode);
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

	//for (size_t i = 0; i < sizeof(members) / sizeof(members[0]); i++)
	//	if (!doc.HasMember(members[i]))
	//		throw std::runtime_error("missing fields");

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

void CmdError::Execute()
{
	return m_context->Execute(this);
}