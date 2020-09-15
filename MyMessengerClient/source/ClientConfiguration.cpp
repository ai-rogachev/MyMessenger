#include <fstream>
#include "ClientConfiguration.h"

ClientConfiguration::ClientConfiguration() :
    m_path("config.cfg")
{
}

std::string& ClientConfiguration::getServerAddress()
{
    return m_server;
}

unsigned int ClientConfiguration::getPort()
{
    return m_port;
}

void ClientConfiguration::setServerAddress(std::string server)
{
    m_server = server;
}

void ClientConfiguration::setPort(unsigned int port)
{
    m_port = port;
}

void ClientConfiguration::createDoc()
{
    rapidjson::Value jsonVal;
    rapidjson::Document doc;
    auto& allocator = doc.GetAllocator();

    doc.SetObject();

    jsonVal.SetString(m_server.c_str(), allocator);
    doc.AddMember("login", jsonVal, allocator);

    jsonVal.SetString(std::to_string(m_port).c_str(), allocator);
    doc.AddMember("password", jsonVal, allocator);

    typedef rapidjson::GenericStringBuffer<rapidjson::UTF8<>, rapidjson::MemoryPoolAllocator<>> StringBuffer;
    StringBuffer buf (&allocator);
    rapidjson::Writer<StringBuffer> writer(buf);
    doc.Accept (writer);
    std::string json (buf.GetString(), buf.GetSize());

    std::fstream file;
    file.open (m_path, std::fstream::in | std::fstream::out);

    file << json;
    if (file.good())
        throw std::runtime_error ("Can't write the JSON string to the file!");
}

void ClientConfiguration::saveConfig()
{

}
