/*
*/
#include <iostream>
#include "ServerEngine.h"

void mainLoop()
{
	std::unique_ptr<IServerEngine> server = std::unique_ptr<IServerEngine>(new ServerEngine());
	if (server->CreateServer())
		server->Run();
}

int main()
{
	mainLoop();
	return 0;
}