#include "botw/zeroed_pair.h"

extern "C" bool fn_02aa1308(void* p) { return false; }

extern "C" bool fn_02aa1310(void* p) { return false; }

extern "C" bool fn_02aa1318(void* p) { return true; }

extern "C" bool fn_02aa1328(void* p) { return true; }

extern "C" void* fn_02aa1334(void* storage) { return zeroed_pair::construct(storage); }
