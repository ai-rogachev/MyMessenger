/*
*/
#include <iostream>

#include "IViewManager.h"

#include "CmdContextClient.h"
#include "ClientEngine.h"
#include "Client.h"

class ConsoleMyMessenger : public IViewManager
{
public:
	ConsoleMyMessenger()
	{
		m_engine = std::make_unique<ClientEngine>();
		m_engine->SetViewManager(this);

		m_client = m_engine->GetClient();
	}

	// Inherited via IViewManager
	virtual void AddCommand(Command* cmd) override
	{
	}

	void Start()
	{
		std::string login, pwd;
		std::cout << "Enter login and password : " << std::endl;
		std::cin >> login >> pwd;

		Login(login, pwd);
		m_client->ExecuteCmd();

		m_engine->Start();

		// запросов пользователя
		while (true)
		{
			m_client->ExecuteCmd();
		}
	}

private:
	void Login(std::string& login, std::string& pwd)
	{
		m_client->SetLogin(login);
		m_client->SetPassword(pwd);

		m_engine->GetController()->Login(login, pwd);
	}

	void Logout()
	{
	}

	virtual void LoginAccept() override
	{
		std::cout << "Login accept" << std::endl;
	}

	virtual void RegistreAccept() override
	{
	}

	virtual void ShowMessage(IClient* client) override
	{
	}

	virtual void ShowError(const std::string& error) override
	{
	}

private:
	IClient* m_client;
	std::unique_ptr<IClientEngine> m_engine;
};

int main()
{
	ConsoleMyMessenger messenger;
	messenger.Start();

	system("pause");
	return 0;
}