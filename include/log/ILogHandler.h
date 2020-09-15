#pragma once

#include <string>
namespace Log
{
	const int TYPE_LENGTH = 9;

	enum LOG_EVENT_TYPE
	{
		LET_DEBUG,
		LET_WARING,
		LET_ERROR,
		LET_INFO,
		LET_TRACE
	};

	class ILogHandler
	{
	public:
		virtual void LogEvent(LOG_EVENT_TYPE eventType, const std::string& msg) = 0;
	};
}