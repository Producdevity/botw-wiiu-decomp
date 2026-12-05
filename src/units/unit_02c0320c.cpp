#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_101bf3f0[];

extern "C" const unsigned char data_101bf400[];

extern "C" const unsigned char data_101bf418[];

extern "C" void fn_03796418(void* object, unsigned flags);

extern "C" void fn_02c02d88(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_101bf3f0;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 0) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_101bf400;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 240) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_101bf418;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 236) =
            dispatch_table_3;
        fn_03796418(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" bool fn_02c02e00(void* p) { return true; }

extern "C" bool fn_02c02e44(void* p) { return false; }

extern "C" const float data_101bef4c;

extern "C" float fn_02c02e88(void* p) { return data_101bef4c; }

extern "C" bool fn_02c02e94(void* p) { return false; }

extern "C" bool fn_02c02e9c(void* p) { return false; }

extern "C" bool fn_02c02eac(void* p) { return false; }

extern "C" bool fn_02c02eb4(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1049054c, data_10490550, data_101bef34, Token,
                            data_10485cd8, data_10485cdc, data_101bef24, Token, data_10485cd0,
                            data_10485cd4, data_101bef14);

extern "C" bool fn_02c03038(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

struct Opaque_029505d0;

extern "C" void* fn_02c030fc(const Opaque_029505d0* object);

extern "C" void* fn_02c02d00(void* p);

extern "C" void fn_02c031e0(int handle) {
    void* object = fn_02c030fc((const Opaque_029505d0*)handle);
    if (object != 0) {
        fn_02c02d00(object);
    }
}

extern "C" unsigned data_1050fd14;

extern "C" float data_1050fd18;

extern "C" float data_1050fd1c;

extern "C" unsigned data_1050fd20;

extern "C" const float data_101bf460;

extern "C" const float data_101bf464;

extern "C" void fn_02c0320c() {
    data_1050fd14 = 0;
    data_1050fd18 = data_101bf460;
    data_1050fd1c = data_101bf464;
    data_1050fd20 = 0x8004efu;
}
