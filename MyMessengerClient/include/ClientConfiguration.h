#ifndef CLIENTCONFIGURATION_H
#define CLIENTCONFIGURATION_H

#pragma once

#include <string>

#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"

class ClientConfiguration
{

public:
    ClientConfiguration();

    std::string& getServerAddress();
    unsigned int getPort();

    void setServerAddress(std::string server);
    void setPort(unsigned int port);

private:
    void createDoc();
    void saveConfig();

private:
    const std::string m_path;
    std::string m_server;
    unsigned int m_port;
};

#endif // CLIENTCONFIGURATION_H
