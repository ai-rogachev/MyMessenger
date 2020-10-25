#pragma once

#include "IClientEngine.h"

/// <summary>
/// Интерфей для соединения.
/// Реализация выполняет отправку 
/// и получение команд.
/// Все комадны хранятся в ICommandManager.
/// IClientConnection достает и кладет команды
/// по необходимости.
/// </summary>
class IClientConnection
{
public:
	/// <summary>
	/// Установить менеджер команд
	/// </summary>
	/// <param name="cmdManager"></param>
	virtual void SetEngine(IClientEngine* engine) = 0;
	/// <summary>
	/// Запустить обмен сообщениями
	/// </summary>
	/// <returns></returns>
	virtual bool Start() = 0;
	/// <summary>
	/// Остановить обмен сообщения
	/// </summary>
	virtual void Stop() = 0;
	/// <summary>
	/// Создать соединение
	/// </summary>
	/// <param name="client"></param>
	/// <returns></returns>
	virtual bool CreateConnection() = 0;
};