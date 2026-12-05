#include "botw/teardown.h"

extern "C" void fn_02b61568(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_1050c5dc;

extern "C" float data_1050c5e0;

extern "C" float data_1050c5e4;

extern "C" unsigned data_1050c5e8;

extern "C" const float data_101afca8;

extern "C" const float data_101afcac;

extern "C" void fn_02b61978() {
    data_1050c5dc = 0;
    data_1050c5e0 = data_101afca8;
    data_1050c5e4 = data_101afcac;
    data_1050c5e8 = 0x8004efu;
}
