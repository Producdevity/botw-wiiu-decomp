#include "botw/zeroed_pair.h"

extern "C" unsigned fn_031dff7c(void* p) { return *(unsigned*)((char*)p + 1284); }

extern "C" bool fn_031dff84(void* p) { return true; }

extern "C" void* fn_031dff8c(void* storage) { return zeroed_pair::construct(storage); }
