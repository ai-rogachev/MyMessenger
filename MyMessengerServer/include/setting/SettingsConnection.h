#pragma once

#include "ISettings.h"
#include "ISettingsSource.h"

class SettingConnection : public ISettings
{
public:
	// Inherited via ISettings
	virtual void Query(std::string& param, IModule* module) override;
	virtual void Load(IModule* module) override;
	virtual void Save(IModule* module) override;

private:
	ISettingsSource* m_pSource;
};