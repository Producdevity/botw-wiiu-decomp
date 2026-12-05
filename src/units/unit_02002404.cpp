#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_1000116c[];

extern "C" const unsigned char data_1000117c[];

extern "C" const unsigned char data_10001194[];

extern "C" void fn_0200296c(void* object, unsigned flags);

extern "C" void fn_02002144(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_1000116c;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 0) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_1000117c;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 240) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_10001194;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 236) =
            dispatch_table_3;
        fn_0200296c(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" unsigned data_104990bc;

extern "C" float data_104990c0;

extern "C" float data_104990c4;

extern "C" unsigned data_104990c8;

extern "C" const float data_10000c24;

extern "C" const float data_10000c28;

extern "C" void fn_02002404() {
    data_104990bc = 0;
    data_104990c0 = data_10000c24;
    data_104990c4 = data_10000c28;
    data_104990c8 = 0x8004efu;
}

extern "C" bool fn_02002444(void*) { return true; }

extern "C" bool fn_02002480(void*) { return false; }

extern "C" const float data_10000c2c;

extern "C" float fn_0200248c(void* p) { return data_10000c2c; }

extern "C" bool fn_02002498(void*) { return false; }

extern "C" bool fn_020024a0(void*) { return false; }

extern "C" bool fn_020024b0(void*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10486470, data_10486474, data_10000c04, Pointer,
                            data_10486468, data_1048646c, data_10000bf4, Pointer, data_10485ce0,
                            data_10485ce4, data_10000be4, Token, data_10485cd8, data_10485cdc,
                            data_10000bd4, Token, data_10485cd0, data_10485cd4, data_10000bc4);

extern "C" bool fn_02002664(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
