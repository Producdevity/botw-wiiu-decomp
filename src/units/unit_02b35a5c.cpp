#include "botw/zeroed_pair.h"

extern "C" void* fn_02b356ec(void* storage) { return zeroed_pair::construct(storage); }

extern "C" unsigned data_1050ae10;

extern "C" float data_1050ae14;

extern "C" float data_1050ae18;

extern "C" unsigned data_1050ae1c;

extern "C" const float data_101ad340;

extern "C" const float data_101ad344;

extern "C" void fn_02b35a5c() {
    data_1050ae10 = 0;
    data_1050ae14 = data_101ad340;
    data_1050ae18 = data_101ad344;
    data_1050ae1c = 0x8004efu;
}
