#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03268640(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03261350(void*, const void*);

extern "C" unsigned char data_1029aa34[];

extern "C" void* fn_03268698(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(140);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_03261350(storage, a);
    *(const void**)((char*)storage + 12) = data_1029aa34;
    *(unsigned*)((char*)storage + 136) = 0;
    return storage;
}

extern "C" unsigned data_1054c938;

extern "C" float data_1054c93c;

extern "C" float data_1054c940;

extern "C" unsigned data_1054c944;

extern "C" const float data_1029aa2c;

extern "C" const float data_1029aa30;

extern "C" void fn_032687f0() {
    data_1054c938 = 0;
    data_1054c93c = data_1029aa2c;
    data_1054c940 = data_1029aa30;
    data_1054c944 = 0x8004efu;
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488244, data_10488248, data_1029aa0c, Pointer,
                            data_104879f8, data_104879fc, data_1029a9fc, Pointer, data_10485ed4,
                            data_10486d3c, data_1029a9dc, Pointer, data_10485ed0, data_10486d38,
                            data_1029a9cc);

extern "C" bool fn_03268830(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
