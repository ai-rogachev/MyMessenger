#pragma once

#include "ICryptoProtection.h"

#include "cryptopp\osrng.h"
#include "cryptopp\integer.h"
#include "cryptopp\nbtheory.h"
#include "cryptopp\dh.h"
#include "cryptopp\secblock.h"

class CryptoProtection : public ICryptoPro
{
public:
	CryptoProtection();
	~CryptoProtection() {};

	// Inherited via ICryptoPro
	virtual std::string GetPublicKey() override;
	virtual std::string GetPrivateKey() override;

	virtual std::string EncryptText(const std::string & text) override;
	virtual std::string DecryptText(const std::string & text) override;

private:
	void CalcKeys();

private:
	std::string m_publicKey;
	std::string m_privateKey;
};
