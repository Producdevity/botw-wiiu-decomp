#include "botw/zeroed_pair.h"

extern "C" bool fn_02a9847c(void* p) { return false; }

extern "C" bool fn_02a98484(void* p) { return false; }

extern "C" bool fn_02a9848c(void* p) { return true; }

extern "C" bool fn_02a98494(void* p) { return true; }

extern "C" void* fn_02a984a0(void* storage) { return zeroed_pair::construct(storage); }
