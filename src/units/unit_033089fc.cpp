#include "botw/ghs_intrinsics.h"

extern "C" void* fn_03306e88(void* p) { return (char*)p + 488; }

extern "C" unsigned char data_102addd4[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_032e051c(void*, int);

extern "C" void fn_0331d6b4(void*, int);

extern "C" void fn_03306e90(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 292)) = data_102addd4;
        fn_0331d6b4((char*)object + 256, 0);
        fn_032e051c(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_03309128(void* p) { return true; }

extern "C" const float data_102adbec;

extern "C" float fn_03309130(void* p) { return data_102adbec; }

extern "C" float fn_03309150(void* p) { return data_102adbec; }

extern "C" bool fn_0330915c(void* p) { return false; }

extern "C" const float data_102adc18;

extern "C" float fn_03309164(void* p) { return data_102adc18; }

extern "C" bool fn_033091ec(void* p) { return false; }

extern "C" bool fn_033091f8(void* p) { return false; }

extern "C" float fn_0330922c(void* p) { return data_102adc18; }

extern "C" float fn_03309238(void* p) { return data_102adbec; }

extern "C" float fn_03309244(void* p) { return data_102adbec; }

extern "C" float fn_03309250(void* p) { return data_102adbec; }

extern "C" float fn_0330925c(void* p) { return data_102adbec; }

extern "C" float fn_03309268(void* p) { return data_102adbec; }

extern "C" float fn_03309274(void* p) { return data_102adbec; }

extern "C" float fn_03309280(void* p) { return data_102adbec; }
