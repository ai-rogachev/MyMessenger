#ifdef WIN
#pragma once
/*
	2020-01-15
*/
#include <iostream>
#include <fstream>
#include "IDataSource.h"

class DataSourceWinFile : public IDataSource
{
public:
	DataSourceWinFile();
	virtual ~DataSourceWinFile();

	bool CreateClient(IClient* client) override;
	bool RemoveClient(IClient* client) override;
	bool CheckClient(IClient* client) override;

private:
	std::string path;
	std::string contactList;
	std::string pendingMsg;

	std::string regInfo;
};
#endif