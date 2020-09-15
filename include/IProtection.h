#pragma once

class IProtection
{
	virtual void CreatePublicKey() = 0;
	virtual void CreatePrivateKey() = 0;

	virtual void CalcPartialKey() = 0;
	virtual void CalcKey() = 0;
};