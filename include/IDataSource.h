#pragma once
/*
	2020-01-15
	Interface for DataSource like file, database and etc.
*/
#include <vector>
#include <string>
#include "IClient.h"

class IDataSource
{
public:
	// client
	virtual bool CreateClient(IClient* client) = 0;
	virtual bool RemoveClient(IClient* client) = 0;
	virtual bool CheckClient(IClient* client) = 0;
};