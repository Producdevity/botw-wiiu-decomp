#include "botw/zeroed_pair.h"

extern "C" bool fn_02a9d510(void* p) { return false; }

extern "C" bool fn_02a9d518(void* p) { return false; }

extern "C" bool fn_02a9d520(void* p) { return true; }

extern "C" bool fn_02a9d528(void* p) { return true; }

extern "C" void* fn_02a9d534(void* storage) { return zeroed_pair::construct(storage); }
