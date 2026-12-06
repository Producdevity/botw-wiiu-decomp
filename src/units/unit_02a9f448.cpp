#include "botw/zeroed_pair.h"

extern "C" bool fn_02a9f3e4(void* p) { return false; }

extern "C" bool fn_02a9f3ec(void* p) { return false; }

extern "C" bool fn_02a9f3f4(void* p) { return true; }

extern "C" bool fn_02a9f3fc(void* p) { return true; }

extern "C" void* fn_02a9f408(void* storage) { return zeroed_pair::construct(storage); }
