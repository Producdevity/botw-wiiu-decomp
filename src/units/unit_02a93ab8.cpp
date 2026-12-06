#include "botw/zeroed_pair.h"

extern "C" bool fn_02a93a54(void* p) { return false; }

extern "C" bool fn_02a93a5c(void* p) { return false; }

extern "C" bool fn_02a93a64(void* p) { return true; }

extern "C" bool fn_02a93a6c(void* p) { return true; }

extern "C" void* fn_02a93a78(void* storage) { return zeroed_pair::construct(storage); }
