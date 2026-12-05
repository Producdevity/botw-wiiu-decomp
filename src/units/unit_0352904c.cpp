#include "botw/runtime_tag_query.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_03528d5c(void* p) { return false; }

extern "C" bool fn_03528dc0(void* p) { return true; }

extern "C" unsigned data_1048b75c;

extern "C" RuntimeTag data_104912b8;

extern "C" const RuntimeVTable data_102d7d98;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d7d98; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b8;
    if (data_1048b75c == 0) {
        data_1048b75c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03529080(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_035486b0(void*, unsigned);

extern "C" unsigned char data_102d7e20[];

extern "C" void fn_035290bc(void* self, int flags) {
    unsigned char* vtable = data_102d7e20;
    if (self != 0) {
        *(unsigned char**)((char*)self + 4) = vtable;
        fn_035486b0((char*)self + 4, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" void* fn_0352911c(void* p) { return (char*)p + 8; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10494258, data_10494500, data_102d7dc8, Token,
                            data_1048b760, data_104912bc, data_102d7db8, Token, data_1048b75c,
                            data_104912b8, data_102d7d98);

extern "C" bool fn_0352921c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
