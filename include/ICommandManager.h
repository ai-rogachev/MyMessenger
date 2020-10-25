#pragma once

#include <memory>
#include <string>

#include "IModule.h"
#include "IEncrypter.h"

class Command;

/// <summary>
/// Интерфейс для менеджера команд.
/// Обмен происходит командами. 
/// Этот класс решает что с этими командами делать.
/// Что отправить, что получить и что с этим делать.
/// Как хранить команды это дело реализации!!
/// </summary>
class ICommandManager : public IModule
{
public:
	/// <summary>
	/// Создание команд из JSON
	/// </summary>
	/// <param name="msg">JSON сообщение</param>
	/// <returns>Команда</returns>
	virtual std::unique_ptr<Command> CreateCommand(std::string& msg) = 0;

	/// <summary>
	/// Шифрование
	/// </summary>
	//virtual IEncrypter* GetCryptoModule() = 0;
	virtual void SetCryptoModule(
		std::unique_ptr<IEncrypter> encrypter) = 0;

	/// <summary>
	/// Взять сообщение для отправки
	/// Используется в IClientConnection
	/// </summary>
	/// <returns></returns>
	virtual std::unique_ptr<Message> GetSendMsg() = 0;
	/// <summary>
	/// </summary>
	/// <returns></returns>
	virtual bool hasSendMsg() = 0;
	/// <summary>
	/// Добавить необработанное полученное сообщение
	/// Используется в IClientConnection
	/// </summary>
	/// <returns></returns>
	virtual void AddUnprocessedRecvMsg(std::unique_ptr<Message> msg) = 0;
	/// <summary>
	/// Добавить необработанную полученную команду
	/// Используется в IClientController
	/// </summary>
	/// <param name="msg"></param>
	virtual void AddProcessedSendCmd(std::unique_ptr<Command> cmd) = 0;
	/// <summary>
	/// 
	/// </summary>
	virtual void Execute() = 0;
	/// <summary>
	/// </summary>
	/// <param name="context"></param>
	virtual void SetContext(CmdContext* context) = 0;

protected:
	/// <summary>
	/// Обработка команды для отправки
	/// </summary>
	/// <param name="cmd"></param>
	virtual void ProcessSendCmd(Command* cmd) = 0;

	/// <summary>
	/// Обработка команды для получения
	/// </summary>
	/// <param name="cmd"></param>
	virtual void ProcessRecvMsg(Message* msg) = 0;
};