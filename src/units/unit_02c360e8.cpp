#include "botw/zeroed_pair.h"

extern "C" void fn_02c360a4(int a0) {}

extern "C" void* fn_02c360a8(void* storage) { return zeroed_pair::construct(storage); }

extern "C" unsigned data_10512e48;

extern "C" float data_10512e4c;

extern "C" float data_10512e50;

extern "C" unsigned data_10512e54;

extern "C" const float data_101c3708;

extern "C" const float data_101c370c;

extern "C" void fn_02c360e8() {
    data_10512e48 = 0;
    data_10512e4c = data_101c3708;
    data_10512e50 = data_101c370c;
    data_10512e54 = 0x8004efu;
}
