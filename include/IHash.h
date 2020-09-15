#pragma once
/*
	2020-01-15
	Interafce for Hash class
*/
#include <string>

class IHash
{
public:
	virtual std::string CreateHash(std::string& inputStr) = 0;
};