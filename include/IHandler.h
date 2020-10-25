#pragma once

class Message;

class IHandler
{
public:
	virtual IHandler* SetNext(IHandler* handler) = 0;
	virtual Message* Handle(Message* cmd) = 0;
};