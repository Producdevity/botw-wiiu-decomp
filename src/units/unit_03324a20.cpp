#include "botw/runtime_tag_query.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned data_10485e98;

extern "C" RuntimeTag data_1048652c;

extern "C" const RuntimeVTable data_102b04f0;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102b04f0; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_1048652c;
    if (data_10485e98 == 0) {
        data_10485e98 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03324308(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" unsigned char data_10549fec[];

extern "C" void* fn_03324344() { return data_10549fec; }

extern "C" void* fn_03324350() { return data_10549fec; }

extern "C" const unsigned char data_102b0ac4[];

extern "C" const unsigned char data_102b0ad4[];

extern "C" const unsigned char data_102b0aec[];

extern "C" void fn_03796418(void* object, unsigned flags);

extern "C" void fn_03324504(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_102b0ac4;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 0) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_102b0ad4;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 240) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_102b0aec;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 236) =
            dispatch_table_3;
        fn_03796418(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" bool fn_03324a74(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10492e2c, data_10492e30, data_102b0600, Token,
                            data_10485cd8, data_10485cdc, data_102b05f0, Token, data_10485cd0,
                            data_10485cd4, data_102b05e0);

extern "C" bool fn_03324aa4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_03324c2c(void* p) { return false; }

extern "C" const float data_102b0614;

extern "C" float fn_03324c70(void* p) { return data_102b0614; }
