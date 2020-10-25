#include "CryptoProtection.h"

CryptoProtection::CryptoProtection()
{
	CalcKeys();
}

// Генерируем приватный и публичный ключ
// Отправляем на сервер
// Сервер генерирует паб и прив ключи
// Отправляет клиенту

// Общий ключ выработан

// Сообщение шифруется поточнм алгоритмом Salsa20

// ПОТОМ - аутентификация при обменене ключами - auth DH
// ПОТОМ - аутентификация сообщений - HMAC
// https://www.cryptopp.com/wiki/Diffie-Hellman

void CryptoProtection::CalcKeys()
{	
	//CryptoPP::AutoSeededRandomPool prng;
	//CryptoPP::Integer p, q, g;
	//CryptoPP::PrimeAndGenerator pg;

	//pg.Generate(1, prng, 512, 511);
	//p = pg.Prime();
	//q = pg.SubPrime();
	//g = pg.Generator();

	//CryptoPP::DH dh(p, q, g);
	//CryptoPP::SecByteBlock t1(dh.PrivateKeyLength());
	//CryptoPP::SecByteBlock t2(dh.PublicKeyLength());
	//
	//dh.GenerateKeyPair(prng, t1, t2);
	//// Private key
	//CryptoPP::Integer k1(t1, t1.size());
	//// Public key
	//CryptoPP::Integer k2(t2, t2.size());
	//	
	//std::ostringstream stream;
	//stream << std::hex << k1 << std::endl;
	//m_publicKey = stream.str();

	//stream.clear();

	//stream << std::hex << k2 << std::endl;
	//m_privateKey = stream.str();
}

std::string CryptoProtection::GetPublicKey()
{
	return m_publicKey;
}

std::string CryptoProtection::GetPrivateKey()
{
	return m_privateKey;
}

std::string CryptoProtection::EncryptText(const std::string & text)
{
	// TODO EncryptText
    return text;
}

std::string CryptoProtection::DecryptText(const std::string & text)
{
	// TODO DecryptText
    return text;
}

Message* CryptoProtection::Handle(Message* request)
{
	return nullptr;
}