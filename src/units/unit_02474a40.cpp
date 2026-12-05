#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_100bf384[];

extern "C" const unsigned char data_100bf394[];

extern "C" const unsigned char data_100bf3ac[];

extern "C" void fn_02af3f8c(void* object, unsigned flags);

extern "C" void fn_02474a94(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_100bf384;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 0) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_100bf394;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 240) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_100bf3ac;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 236) =
            dispatch_table_3;
        fn_02af3f8c(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" bool fn_02474b0c(void* p) { return true; }

extern "C" bool fn_02474b48(void* p) { return false; }

extern "C" const float data_100bee44;

extern "C" float fn_02474b54(void* p) { return data_100bee44; }

extern "C" bool fn_02474b60(void* p) { return false; }

extern "C" bool fn_02474b68(void* p) { return false; }

extern "C" bool fn_02474b78(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048678c, data_10486790, data_100bee34, Pointer,
                            data_10485ce0, data_10485ce4, data_100bee14, Pointer, data_10485cd8,
                            data_10485cdc, data_100bede4, Pointer, data_10485cd0, data_10485cd4,
                            data_100bedd4);

extern "C" bool fn_02474d2c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
