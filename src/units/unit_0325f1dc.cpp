#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0325f3b0(void*, const void*);

extern "C" unsigned char data_10299560[];

extern "C" void* fn_0325efb0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_0325f3b0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10299560;
    return storage;
}

extern "C" void fn_0325f420(void* object, unsigned flags);

extern "C" void fn_0325f014(void* object, unsigned flags) {
    teardown::destroy<fn_0325f420, 0, 0>(object, flags);
}

extern "C" unsigned data_1054c8a0;

extern "C" float data_1054c8a4;

extern "C" float data_1054c8a8;

extern "C" unsigned data_1054c8ac;

extern "C" const float data_10299558;

extern "C" const float data_1029955c;

extern "C" void fn_0325f1dc() {
    data_1054c8a0 = 0;
    data_1054c8a4 = data_10299558;
    data_1054c8a8 = data_1029955c;
    data_1054c8ac = 0x8004efu;
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fbc4, data_104928fc, data_1029952c, Pointer,
                            data_1048fbc0, data_104928f8, data_1029951c, Pointer, data_10485ed4,
                            data_10486d3c, data_1029950c, Pointer, data_10485ed0, data_10486d38,
                            data_102994fc);

extern "C" bool fn_0325f21c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
