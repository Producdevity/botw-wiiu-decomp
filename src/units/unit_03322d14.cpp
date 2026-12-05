#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_102b03a0[];

extern "C" const unsigned char data_102b03b0[];

extern "C" const unsigned char data_102b03c8[];

extern "C" void fn_03321cc8(void* object, unsigned flags);

extern "C" void fn_03322978(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_102b03a0;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 0) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_102b03b0;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 240) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_102b03c8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 236) =
            dispatch_table_3;
        fn_03321cc8(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" bool fn_033229f0(void* p) { return true; }

extern "C" bool fn_03322a2c(void* p) { return false; }

extern "C" const float data_102afefc;

extern "C" float fn_03322a70(void* p) { return data_102afefc; }

extern "C" bool fn_03322a7c(void* p) { return false; }

extern "C" bool fn_03322a84(void* p) { return false; }

extern "C" bool fn_03322a94(void* p) { return false; }

extern "C" bool fn_03322a9c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b0ec, data_1048b0f0, data_102afee4, Pointer,
                            data_104870d8, data_1048b0dc, data_102afed4, Pointer, data_10485cd8,
                            data_10485cdc, data_102afec4, Pointer, data_10485cd0, data_10485cd4,
                            data_102afeb4);

extern "C" bool fn_03322c18(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" unsigned data_1054df1c;

extern "C" float data_1054df20;

extern "C" float data_1054df24;

extern "C" unsigned data_1054df28;

extern "C" const float data_102b0424;

extern "C" const float data_102b0428;

extern "C" void fn_03322d14() {
    data_1054df1c = 0;
    data_1054df20 = data_102b0424;
    data_1054df24 = data_102b0428;
    data_1054df28 = 0x8004efu;
}
