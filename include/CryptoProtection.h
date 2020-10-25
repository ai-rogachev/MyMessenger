#pragma once

#include "IEncrypter.h"
#include "AbstractHandler.h"

#include "cryptopp\osrng.h"
#include "cryptopp\integer.h"
#include "cryptopp\nbtheory.h"
#include "cryptopp\dh.h"
#include "cryptopp\secblock.h"

class CryptoProtection : public IEncrypter, public AbstractHandler
{
public:
	CryptoProtection();
	~CryptoProtection() {};

	// Inherited via IEncrypter
	virtual std::string GetPublicKey() override;
	virtual std::string GetPrivateKey() override;

	virtual std::string EncryptText(const std::string & text) override;
	virtual std::string DecryptText(const std::string & text) override;

	// Inherited via AbstractHandler
	Message* Handle(Message* request) override;

private:
	void CalcKeys();

private:
	std::string m_publicKey;
	std::string m_privateKey;
};
