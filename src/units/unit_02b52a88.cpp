#include "botw/zeroed_pair.h"

extern "C" void* fn_02b525c0(void* storage) { return zeroed_pair::construct(storage); }

extern "C" unsigned data_1050bcd4;

extern "C" float data_1050bcd8;

extern "C" float data_1050bcdc;

extern "C" unsigned data_1050bce0;

extern "C" const float data_101af228;

extern "C" const float data_101af22c;

extern "C" void fn_02b52a88() {
    data_1050bcd4 = 0;
    data_1050bcd8 = data_101af228;
    data_1050bcdc = data_101af22c;
    data_1050bce0 = 0x8004efu;
}
