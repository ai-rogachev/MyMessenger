#include <iostream>
#include <iomanip>
#include <ctime>
#include <sstream>
#include <fstream>

#include "LogFile.h"

#pragma warning(disable : 4996) //_CRT_SECURE_NO_WARNINGS
namespace Log
{
	LogFile::LogFile(const std::string& path)
		: m_path(path)
	{
	}

	void LogFile::LogEvent(LOG_EVENT_TYPE eventType, const std::string& msg)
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

	void LogFile::WarningEvent(const std::string& logMsg)
	{
		WriteEventLog("WARNING", logMsg);
	}

	void LogFile::ErrorEvent(const std::string& logMsg)
	{
		WriteEventLog("ERROR", logMsg);
	}

	void LogFile::InfoEvent(const std::string& logMsg)
	{
		WriteEventLog("INFO", logMsg);
	}

	void LogFile::DebugEvent(const std::string& logMsg)
	{
		WriteEventLog("DEBUG", logMsg);
	}

	void LogFile::TraceEvent(const std::string& logMsg)
	{
		WriteEventLog("TRACE", logMsg);
	}

	void LogFile::WriteEventLog(const std::string& type, const std::string& logMsg)
	{
		std::ofstream logFile;
		logFile.open(m_path, std::ios::app);

		if (!logFile.is_open())
			return;

		auto t = std::time(nullptr);
		auto tm = *std::localtime(&t);

		std::ostringstream oss;
		oss << std::put_time(&tm, "[%Y-%m-%d %H:%M:%S]");
		auto strTime = oss.str();

		logFile
			<< strTime
			<< " "
			<< "[" << type << "]"
			<< std::setw(TYPE_LENGTH - type.length()) << " "
			<< logMsg
			<< std::endl;

		logFile.close();
	}
}