#pragma once

#include "ILogHandler.h"
namespace Log
{
	class LogFile : public ILogHandler
	{
	public:
		LogFile(const std::string& path);

		void LogEvent(LOG_EVENT_TYPE eventType, const std::string& msg) override;

	private:
		void WarningEvent(const std::string& logMsg);
		void ErrorEvent(const std::string& logMsg);
		void InfoEvent(const std::string& logMsg);
		void DebugEvent(const std::string& logMsg);
		void TraceEvent(const std::string& logMsg);

		void WriteEventLog(const std::string& type, const std::string& logMsg);

	private:
		std::string m_path;
	};
}