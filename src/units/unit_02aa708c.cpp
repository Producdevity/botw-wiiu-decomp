#include "botw/zeroed_pair.h"

extern "C" bool fn_02aa6d8c(void* p) { return false; }

extern "C" bool fn_02aa6d94(void* p) { return false; }

extern "C" bool fn_02aa6d9c(void* p) { return true; }

extern "C" bool fn_02aa6da4(void* p) { return true; }

extern "C" void* fn_02aa6db0(void* storage) { return zeroed_pair::construct(storage); }
