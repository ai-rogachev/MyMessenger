#pragma once

#include <memory>
#include <string>
#include <stdexcept>

// from
// https://stackoverflow.com/questions/2342162/stdstring-formatting-like-sprintf

template<typename ... Args>
std::string string_format(const std::string& format, Args ... args)
{
	size_t size = snprintf(nullptr, 0, format.c_str(), args ...) + 1; // Extra space for '\0'
	if (size <= 0) 
	{ 
		throw std::runtime_error("Error during formatting."); 
	}
	std::unique_ptr<char[]> buf(new char[size]);
	snprintf(buf.get(), size, format.c_str(), args ...);
	return std::string(buf.get(), buf.get() + size - 1); // We don't want the '\0' inside
}

class IServerConnectionEventsHandler
{
public:
	virtual void OnInitConnection(const std::string& msg) = 0;
	virtual void OnAccept(const std::string& msg) = 0;
	virtual void OnDisconnet(const std::string& msg) = 0;
	virtual void OnReceiveMessage(const std::string& msg) = 0;
	virtual void OnSendMessage(const std::string& msg) = 0;
	virtual void OnError(const std::string& msg) = 0;
};