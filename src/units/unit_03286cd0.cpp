#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_102a0ec8[];

extern "C" const unsigned char data_102a0ed8[];

extern "C" const unsigned char data_102a0ef0[];

extern "C" void fn_03796418(void* object, unsigned flags);

extern "C" void fn_032861dc(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_102a0ec8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 0) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_102a0ed8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 240) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_102a0ef0;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 236) =
            dispatch_table_3;
        fn_03796418(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" bool fn_03286254(void* p) { return true; }

extern "C" bool fn_0328625c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10492974, data_10492978, data_102a09e8, Token,
                            data_10485cd8, data_10485cdc, data_102a09d8, Token, data_10485cd0,
                            data_10485cd4, data_102a09c8);

extern "C" bool fn_03286290(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_03286364(void* p) { return false; }

extern "C" const float data_102a0a24;

extern "C" float fn_032863a8(void* p) { return data_102a0a24; }

extern "C" bool fn_032863b4(void* p) { return false; }

extern "C" bool fn_032863bc(void* p) { return false; }

extern "C" bool fn_032863cc(void* p) { return false; }

extern "C" bool fn_032863d4(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03286d28(void*, const void*);

extern "C" unsigned char data_102a0f10[];

extern "C" void* fn_03286550(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(12);
        if (!storage)
            return storage;
    }
    fn_03286d28(storage, arg);
    *(const void**)((char*)storage + 8) = data_102a0f10;
    return storage;
}

extern "C" unsigned data_1054cb68;

extern "C" float data_1054cb6c;

extern "C" float data_1054cb70;

extern "C" unsigned data_1054cb74;

extern "C" const float data_102a0f08;

extern "C" const float data_102a0f0c;

extern "C" void fn_03286cd0() {
    data_1054cb68 = 0;
    data_1054cb6c = data_102a0f08;
    data_1054cb70 = data_102a0f0c;
    data_1054cb74 = 0x8004efu;
}
