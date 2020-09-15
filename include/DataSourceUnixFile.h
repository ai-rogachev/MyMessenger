#pragma once
/*
	2020-01-15
*/
#include <iostream>
#include <fstream>
#include "IDataSource.h"

class DataSourceUnixFile : public IDataSource
{
public:
	DataSourceUnixFile();
	virtual ~DataSourceUnixFile();

	bool CreateClient(IClient* client) override;
	bool RemoveClient(IClient* client) override;
	bool CheckClient(IClient* client) override;

private:
	std::string path;
	std::string contactList;
	std::string pendingMsg;

	std::string regInfo;
};