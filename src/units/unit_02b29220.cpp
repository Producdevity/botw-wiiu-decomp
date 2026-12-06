#include "botw/zeroed_pair.h"

extern "C" void* fn_02b27c14(void* storage) { return zeroed_pair::construct(storage); }

extern "C" unsigned data_1050a680;

extern "C" float data_1050a684;

extern "C" float data_1050a688;

extern "C" unsigned data_1050a68c;

extern "C" const float data_101ac3c8;

extern "C" const float data_101ac3cc;

extern "C" void fn_02b29220() {
    data_1050a680 = 0;
    data_1050a684 = data_101ac3c8;
    data_1050a688 = data_101ac3cc;
    data_1050a68c = 0x8004efu;
}
