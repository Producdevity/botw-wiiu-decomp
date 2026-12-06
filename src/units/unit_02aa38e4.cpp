#include "botw/zeroed_pair.h"

extern "C" bool fn_02aa3870(void* p) { return false; }

extern "C" bool fn_02aa3878(void* p) { return false; }

extern "C" bool fn_02aa3880(void* p) { return true; }

extern "C" bool fn_02aa3890(void* p) { return true; }

extern "C" void* fn_02aa389c(void* storage) { return zeroed_pair::construct(storage); }

extern "C" bool fn_02aa38dc(void* p) { return false; }
