/*
*/
#include <iostream>

#include "ClientEngine.h"
#include "Client.h"
#include "Command.h"

void Execute(IClientEngine* clientEngine, IClient* client)
{
	while (true)
	{
		if (!clientEngine->IsCommandRecvQueueEmpty())
		{
			std::unique_ptr<Command> cmdRecv = clientEngine->GetRecvCommand();
			if (cmdRecv == nullptr)
				continue;

			cmdRecv->SetClientEngine(clientEngine);
			cmdRecv->SetClient(client);
			cmdRecv->Execute();
		}
	}
}

int main()
{
	std::unique_ptr<IClientEngine> clientEngine = std::make_unique<ClientEngine>();
	std::unique_ptr<IClient> client = std::make_unique<Client>();

	if (clientEngine->CreateClient())
		clientEngine->Run();

	std::string login("client1");
	std::string password("password");
	std::string hashSession("");

	client->SetLogin(login);
	client->SetPassword(password);

	auto ExecuteMsg = [&]()
	{
		Execute(clientEngine.get(), client.get());
	};

	std::thread threadExecute(ExecuteMsg);
	threadExecute.detach();

	auto cmdReg = std::make_unique<CmdRegisterClient>(login, password);
	auto cmdLogin = std::make_unique<CmdLogin>(login, password);

	if (clientEngine != nullptr)
	{
		//clientEngine->AddSendCommand(std::move(cmdReg));
		clientEngine->AddSendCommand(std::move(cmdLogin));
	}

	while (hashSession.empty())
		hashSession = client->GetSessionHash();

	// In main thread read text from consol
	std::string line;
	std::string lineRes;
	while (std::getline(std::cin, line))
	{
		std::string clientSend("client1");
		std::string clientRecv("client1");

		auto cmdMsg = std::make_unique<CmdMessage>(login, clientRecv,
			line, hashSession);

		if (clientEngine != nullptr)
			clientEngine->AddSendCommand(std::move(cmdMsg));
	}

	//system("pause");
	//threadExecute.join();

	auto cmdLogout = std::make_unique<CmdLogout>(login, hashSession);
	if (clientEngine != nullptr)
		clientEngine->AddSendCommand(std::move(cmdLogout));

	system("pause");
	return 0;
}