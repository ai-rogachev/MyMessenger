#pragma once

#include <string>

class IEncrypter
{
public:
	virtual std::string GetPublicKey() = 0;
	virtual std::string GetPrivateKey() = 0;

	virtual std::string EncryptText(const std::string& text) = 0;
	virtual std::string DecryptText(const std::string& text) = 0;
};
