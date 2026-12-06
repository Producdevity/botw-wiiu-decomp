#include "botw/zeroed_pair.h"

extern "C" bool fn_035707b8(void* p) { return false; }

extern "C" void* fn_03570a0c(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void fn_03570ac8() {}
