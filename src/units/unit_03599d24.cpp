#include "botw/zeroed_pair.h"

extern "C" void fn_03598b6c(void*) {}

extern "C" void* fn_03598b70(void* storage) { return zeroed_pair::construct(storage); }
