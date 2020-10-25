#pragma once
#include "IHandler.h"

class AbstractHandler : public IHandler 
{
public:
    AbstractHandler();
    IHandler* SetNext(IHandler* handler) override;
    Message* Handle(Message* request) override;

private:
    IHandler* next_handler_;
};