#pragma once
/*
	2020-01-15
*/
#include "IHash.h"
#include "md5.h"

class HashMd5 : public IHash
{
public:
	HashMd5();
	virtual ~HashMd5();

	// Inherited via IHash
	std::string CreateHash(std::string& inputStr) override;
};
