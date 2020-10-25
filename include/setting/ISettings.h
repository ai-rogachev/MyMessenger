#pragma once

#include <string>

class IModule;

/// <summary>
/// Интерфейс для всех конфигураций модуля
/// </summary>
class ISettings
{
public:
	virtual void Query(std::string& param, IModule* module) = 0;
	virtual void Load(IModule* module) = 0;
	virtual void Save(IModule* module) = 0;
};