#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0327e760(const unsigned char*) { return true; }

extern "C" const unsigned char data_1029e7a4[];

extern "C" const unsigned char data_1029e7b4[];

extern "C" const unsigned char data_1029e7cc[];

extern "C" void fn_03796418(void* object, unsigned flags);

extern "C" void fn_0327e87c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_1029e7a4;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 0) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_1029e7b4;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 240) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_1029e7cc;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 236) =
            dispatch_table_3;
        fn_03796418(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" unsigned data_1054caa0;

extern "C" float data_1054caa4;

extern "C" float data_1054caa8;

extern "C" unsigned data_1054caac;

extern "C" const float data_1029e2f0;

extern "C" const float data_1029e2f4;

extern "C" void fn_0327e944() {
    data_1054caa0 = 0;
    data_1054caa4 = data_1029e2f0;
    data_1054caa8 = data_1029e2f4;
    data_1054caac = 0x8004efu;
}

extern "C" bool fn_0327eb54(void* p) { return true; }

extern "C" bool fn_0327eb94(void* p) { return false; }

extern "C" const float data_1029e2f8;

extern "C" float fn_0327ebd8(void* p) { return data_1029e2f8; }

extern "C" bool fn_0327ebe4(void* p) { return false; }

extern "C" bool fn_0327ebec(void* p) { return false; }

extern "C" bool fn_0327ebfc(void* p) { return false; }

extern "C" bool fn_0327ec04(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10492968, data_1049296c, data_1029e2e0, Token,
                            data_10485cd8, data_10485cdc, data_1029e2d0, Token, data_10485cd0,
                            data_10485cd4, data_1029e258);

extern "C" bool fn_0327ed84(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
