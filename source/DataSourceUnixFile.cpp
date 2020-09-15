/*
*/

#include "DataSourceUnixFile.h"

DataSourceUnixFile::DataSourceUnixFile() :
	path("../")
	, contactList("contactList.txt")
	, pendingMsg("pendingMessage.txt")
	, regInfo("reg.txt")
{
}

DataSourceUnixFile::~DataSourceUnixFile()
{
}

bool DataSourceUnixFile::CreateClient(IClient * client)
{
	return true;
}

bool DataSourceUnixFile::RemoveClient(IClient * client)
{
	return true;
}

bool DataSourceUnixFile::CheckClient(IClient* client) 
{
	return true;
}