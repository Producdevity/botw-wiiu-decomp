#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_10000b20[];

extern "C" const unsigned char data_10000b30[];

extern "C" const unsigned char data_10000b48[];

extern "C" void fn_03288af0(void* object, unsigned flags);

extern "C" void fn_02001994(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_10000b20;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 0) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_10000b30;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 240) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_10000b48;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 236) =
            dispatch_table_3;
        fn_03288af0(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" bool fn_02001a48(void*) { return false; }

extern "C" const float data_10000658;

extern "C" float fn_02001a8c(void* p) { return data_10000658; }

extern "C" bool fn_02001a98(void*) { return false; }

extern "C" bool fn_02001aa0(void*) { return false; }

extern "C" bool fn_02001ab0(void*) { return false; }

extern "C" bool fn_02001ab8(void*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486338, data_1048633c, data_10000628, Pointer,
                            data_10486328, data_1048632c, data_10000618, Pointer, data_10485cd8,
                            data_10485cdc, data_10000608, Pointer, data_10485cd0, data_10485cd4,
                            data_100005f8);

extern "C" bool fn_02001c24(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
