#pragma once

#include "IClient.h"

class Command;

/// <summary>
/// Интерфейс пользоваетльского класс
/// для взаимодействия с пользовательским интерфейсом. 
/// Реализация интерфейса должна определать интерфей
/// далее реализация должна сама обрабатывать команды
/// и распределять их по пользовательскому интерфейсу.
/// </summary>
class IViewManager
{
public:
	/// <summary>
	/// Добавление команд из ICommandManager.
	/// Все полученные сообщения попадают сюда
	/// через этот метод.
	/// </summary>
	/// <param name="cmd">Попученная команда.</param>
	virtual void AddCommand(Command* cmd) = 0;


	virtual void LoginAccept() = 0;
	virtual void RegistreAccept() = 0;

	virtual void ShowMessage(IClient* client) = 0;
	virtual void ShowError(const std::string& error) = 0;
};