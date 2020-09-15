#ifndef ILOGINVIEW_H
#define ILOGINVIEW_H
#pragma once

#include <string>

class ILoginView
{
public:
    void virtual ShowMsgBox(int type, const std::string& message) = 0;
};
#endif // ILOGINVIEW_H
