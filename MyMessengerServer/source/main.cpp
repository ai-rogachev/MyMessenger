/*
*/
#include <iostream>
#include "ServerEngine.h"

void mainLoop()
{
	std::unique_ptr<IServerEngine> server = std::make_unique<ServerEngine>();
	if (server->CreateServer())
		server->Run();
}

int main()
{
	mainLoop();
	return 0;
}