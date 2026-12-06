#include "botw/zeroed_pair.h"

extern "C" bool fn_02a8699c(void* p) { return false; }

extern "C" bool fn_02a869a4(void* p) { return false; }

extern "C" bool fn_02a869ac(void* p) { return true; }

extern "C" bool fn_02a869b4(void* p) { return true; }

extern "C" void* fn_02a869c0(void* storage) { return zeroed_pair::construct(storage); }
