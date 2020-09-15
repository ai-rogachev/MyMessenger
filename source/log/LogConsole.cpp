#include <iostream>
#include <iomanip>
#include <ctime>
#include <sstream>

#include "LogConsole.h"

#pragma warning(disable : 4996) //_CRT_SECURE_NO_WARNINGS
namespace Log
{
	void LogConsole::LogEvent(LOG_EVENT_TYPE eventType, const std::string& msg)
	{
		switch (eventType)
		{
		case LET_DEBUG:
			DebugEvent(msg);
			break;
		case LET_ERROR:
			ErrorEvent(msg);
			break;
		case LET_INFO:
			InfoEvent(msg);
			break;
		case LET_TRACE:
			TraceEvent(msg);
			break;
		case LET_WARING:
			WarningEvent(msg);
			break;
		default:
			break;
		}
	}

	void LogConsole::WarningEvent(const std::string& logMsg)
	{
		WriteEventLog("WARNING", logMsg);
	}

	void LogConsole::ErrorEvent(const std::string& logMsg)
	{
		WriteEventLog("ERROR", logMsg);
	}

	void LogConsole::InfoEvent(const std::string& logMsg)
	{
		WriteEventLog("INFO", logMsg);
	}

	void LogConsole::DebugEvent(const std::string& logMsg)
	{
		WriteEventLog("DEBUG", logMsg);
	}

	void LogConsole::TraceEvent(const std::string& logMsg)
	{
		WriteEventLog("TRACE", logMsg);
	}

	void LogConsole::WriteEventLog(const std::string& type, const std::string& logMsg)
	{
		auto t = std::time(nullptr);
		auto tm = *std::localtime(&t);

		std::ostringstream oss;
		oss << std::put_time(&tm, "[%Y-%m-%d %H:%M:%S]");
		auto strTime = oss.str();

		std::cout
			<< strTime
			<< " "
			<< "[" << type << "]"
			<< std::setw(TYPE_LENGTH - type.length()) << " "
			<< logMsg
			<< std::endl;
	}
}