#ifndef CPLAYER_H
#define CPLAYER_H

#include "object.h"

class CPlayer : public CObject
{
public:
	CPlayer();
	~CPlayer();
	
	void Update();
	
};

#endif
