#include "commands/CmdMessage.h"

const std::string CmdMessage::m_type = "message";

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

std::unique_ptr<CmdMessage> CmdMessage::fromJSON(const rapidjson::Value& doc)
{
	if (!doc.IsObject())
		return std::unique_ptr<CmdMessage>();

	static const char* members[] =
	{ "clientRecv", "clientSend", "msg", "hashSession" };

	//for (size_t i = 0; i < sizeof(members) / sizeof(members[0]); i++)
	//	if (!doc.HasMember(members[i]))
	//		throw std::runtime_error("missing fields");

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

void CmdMessage::Execute()
{
	return m_context->Execute(this);
}

bool CmdMessage::CompareHash(std::string& hash)
{
	return m_strHashSession.compare(hash) == 0;
}