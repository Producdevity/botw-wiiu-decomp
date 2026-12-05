#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_102e7ca8[];

extern "C" const unsigned char data_102e7cb8[];

extern "C" const unsigned char data_102e7cd0[];

extern "C" void fn_03796418(void* object, unsigned flags);

extern "C" void fn_03596c10(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_102e7ca8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 0) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_102e7cb8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 240) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_102e7cd0;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 236) =
            dispatch_table_3;
        fn_03796418(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" unsigned data_10557e68;

extern "C" float data_10557e6c;

extern "C" float data_10557e70;

extern "C" unsigned data_10557e74;

extern "C" const float data_102e77fc;

extern "C" const float data_102e7800;

extern "C" void fn_03596c98() {
    data_10557e68 = 0;
    data_10557e6c = data_102e77fc;
    data_10557e70 = data_102e7800;
    data_10557e74 = 0x8004efu;
}

extern "C" bool fn_03596cd8(void* p) { return true; }

extern "C" bool fn_03596ce0(void* p) { return true; }

extern "C" bool fn_03596d24(void* p) { return false; }

extern "C" const float data_102e7804;

extern "C" float fn_03596d68(void* p) { return data_102e7804; }

extern "C" bool fn_03596d74(void* p) { return false; }

extern "C" bool fn_03596d7c(void* p) { return false; }

extern "C" bool fn_03596d8c(void* p) { return false; }

extern "C" bool fn_03596d94(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10494d80, data_10494d84, data_102e77ec, Token,
                            data_10485cd8, data_10485cdc, data_102e77dc, Token, data_10485cd0,
                            data_10485cd4, data_102e77cc);

extern "C" bool fn_03596f20(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
