#pragma once

#include "ILogger.h"
#include "setting/ISettings.h"

/// <summary>
/// Базовый интерфейс для всех модулей в проекте.
/// </summary>
class IModule
{
public:
	/// <summary>
	/// Настройки
	/// </summary>
	virtual ISettings* GetSettings() = 0;
	virtual void SetSettings(ISettings* settings) = 0;

	/// <summary>
	/// Логирование
	/// </summary>
	virtual Log::ILogger* GetLogger() = 0;
	virtual void SetLogger(Log::ILogger* logger) = 0;
};