#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"

extern "C" const unsigned char data_1027fcd8[];

extern "C" const unsigned char data_1027fce8[];

extern "C" const unsigned char data_1027fd00[];

extern "C" void fn_03796418(void* object, unsigned flags);

extern "C" void fn_0310c8f0(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_1027fcd8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 0) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_1027fce8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 240) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_1027fd00;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 236) =
            dispatch_table_3;
        fn_03796418(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" bool fn_0310c968(void* p) { return true; }

extern "C" bool fn_0310c970(void* p) { return true; }

extern "C" bool fn_0310c9b8(void* p) { return false; }

extern "C" const float data_1027f834;

extern "C" float fn_0310c9fc(void* p) { return data_1027f834; }

extern "C" bool fn_0310ca08(void* p) { return false; }

extern "C" bool fn_0310ca10(void* p) { return false; }

extern "C" bool fn_0310ca20(void* p) { return false; }

extern "C" bool fn_0310ca28(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10492540, data_10492544, data_1027f7c8, Token,
                            data_10485cd8, data_10485cdc, data_1027f7b8, Token, data_10485cd0,
                            data_10485cd4, data_1027f7a8);

extern "C" bool fn_0310cbb0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned data_1054b098;

extern "C" float data_1054b09c;

extern "C" float data_1054b0a0;

extern "C" unsigned data_1054b0a4;

extern "C" const float data_1027fd28;

extern "C" const float data_1027fd2c;

extern "C" void fn_0310d2dc() {
    data_1054b098 = 0;
    data_1054b09c = data_1027fd28;
    data_1054b0a0 = data_1027fd2c;
    data_1054b0a4 = 0x8004efu;
}

extern "C" unsigned data_1048623c;

extern "C" RuntimeTag data_104864a8;

extern "C" const RuntimeVTable data_1027fd18;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1027fd18; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104864a8;
    if (data_1048623c == 0) {
        data_1048623c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_0310d31c(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
