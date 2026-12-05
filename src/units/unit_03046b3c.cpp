#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" bool fn_03044e78(void* p) { return true; }

extern "C" void fn_02de6728(void* object, unsigned flags);

extern "C" void fn_03046190(void* object, unsigned flags);

extern "C" void fn_03046268(void* object, unsigned flags);

extern "C" void fn_030463a0(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0304502c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_030463a0((char*)object + 1040, 2U);
        fn_03046268((char*)object + 1008, 2U);
        fn_03046190((char*)object + 952, 2U);
        fn_02de6728(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_03045f58(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10486754, data_10492180, data_10259948, Pointer,
                            data_10486448, data_1048b62c, data_10259938, Pointer, data_10486418,
                            data_1048b628, data_10259928, Token, data_10486218, data_1048b624,
                            data_10259918, Token, data_10486204, data_1048b620, data_10259908);

extern "C" bool fn_03045f60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_03046190(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_030461a4(void* p) { return (char*)p + 32; }

extern "C" void fn_03046268(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char* fn_0304627c(unsigned char* object) { return object + 12; }

extern "C" void fn_030463a0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_030463b4(void* p) { return (char*)p + 56; }

extern "C" unsigned char fn_030463bc(void* p) { return *((unsigned char*)p + 1); }

extern "C" void fn_03046a68(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
