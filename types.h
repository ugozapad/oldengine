#ifndef CTYPES_H
#define CTYPES_H

#include <limits.h>

typedef unsigned char uchar;
typedef uchar byte;
typedef short int16;
typedef unsigned short uint16;
typedef unsigned int uint;

void myassert(const char* _Message, const char* _File, unsigned _Line);

#define THIS_FILE          __FILE__
#define THIS_FUNCTION      __FUNCTION__

#define ASSERT(f) \
	do \
	{ \
	if (!(f)) \
		myassert(#f, THIS_FILE, __LINE__); \
	} while (0) \

#define VERIFY(f)          ASSERT(f)

#endif
