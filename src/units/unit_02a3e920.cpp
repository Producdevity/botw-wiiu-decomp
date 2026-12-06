#include "botw/zeroed_pair.h"

extern "C" void* fn_02a3dcf4(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_02a3dd34(void* storage) { return zeroed_pair::construct(storage); }

extern "C" bool fn_02a3de1c(void* p) { return true; }

extern "C" const float data_10189120;

extern "C" float fn_02a3de24(void* p) { return data_10189120; }

extern "C" int fn_02a3de30() { return 1; }

extern "C" const float data_10189124;

extern "C" float fn_02a3de38(void* p) { return data_10189124; }
