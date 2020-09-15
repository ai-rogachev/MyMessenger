#ifdef WIN
/*
*/

struct IUnknown;
#include <windows.h>
#include "DataSourceWinFile.h"

DataSourceWinFile::DataSourceWinFile() :
	path("./")
	, contactList("contactList.txt")
	, pendingMsg("pendingMessage.txt")
	, regInfo("reg.txt")
{
}

DataSourceWinFile::~DataSourceWinFile()
{
}

bool DataSourceWinFile::CreateClient(IClient * client)
{
    std::string strLogin = client->GetLogin();
    if (CreateDirectoryA( (LPCSTR) strLogin.c_str(), NULL))
	{
		std::ofstream contacts;
		contacts.open(client->GetLogin() + "/" + regInfo);
		contacts << client->GetLogin() << std::endl;
		contacts << client->GetPassword() << std::endl;
		contacts.close();
	}
	else if (ERROR_ALREADY_EXISTS == GetLastError())
	{
		return false;
	}
	else
	{
		int res = GetLastError();
		return false;
	}
	return true;
}

bool DataSourceWinFile::RemoveClient(IClient * client)
{
	return true;
}

bool DataSourceWinFile::CheckClient(IClient* client) 
{
	std::ifstream contacts;
	contacts.open(client->GetLogin() + "/" + regInfo);

	std::string loginSrv;
	std::string passwordSrv;

	if (!contacts.bad())
	{
		contacts >> loginSrv;
		contacts >> passwordSrv;

		auto passwordCl = client->GetPassword();
		auto loginCl = client->GetLogin();

		if (loginSrv.compare(loginCl) == 0 &&
			passwordSrv.compare(passwordCl) == 0)
		{
			contacts.close();
			return true;
		}
	}
	contacts.close();
	return false;
}
#endif
