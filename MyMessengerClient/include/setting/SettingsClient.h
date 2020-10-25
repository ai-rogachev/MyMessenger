#pragma once

#include "setting/ISettings.h"

class SettingsClient : public ISettings
{
	// Inherited via ISettings
	virtual void Query(std::string& param, IModule* module) override;
	virtual void Load(IModule* module) override;
	virtual void Save(IModule* module) override;
};
