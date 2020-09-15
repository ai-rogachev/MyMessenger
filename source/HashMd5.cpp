/*
*/
#include "HashMd5.h"

HashMd5::HashMd5()
{
}

HashMd5::~HashMd5()
{
}

std::string HashMd5::CreateHash(std::string& inputStr)
{
	MD5 md5 = MD5(inputStr);
	return md5.hexdigest();
}
