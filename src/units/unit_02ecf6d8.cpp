#include "botw/teardown.h"

extern "C" void fn_02ece85c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02eceaa0(void* object) {
    int flags = *(unsigned char*)((char*)object + 44) & 0xf8;
    unsigned char* slot = (unsigned char*)((char*)object + 44);
    *slot = flags;
}

extern "C" float data_1021ce40;

extern "C" void fn_02ecf5b4(void* object) { *(float*)((char*)object + 40) = data_1021ce40; }
