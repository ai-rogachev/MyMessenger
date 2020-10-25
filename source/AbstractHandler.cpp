#include "AbstractHandler.h"

AbstractHandler::AbstractHandler() :
    next_handler_(nullptr) 
{
}

IHandler* AbstractHandler::SetNext(IHandler* handler)
{
    this->next_handler_ = handler;
    // Возврат обработчика отсюда позволит связать обработчики простым способом,
    // вот так:
    // $monkey->setNext($squirrel)->setNext($dog);
    return handler;
}

Message* AbstractHandler::Handle(Message* request) 
{
    if (this->next_handler_) 
    {
        return this->next_handler_->Handle(request);
    }
    return {};
}