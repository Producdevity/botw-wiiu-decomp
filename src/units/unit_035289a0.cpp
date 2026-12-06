#include "botw/runtime_tag_query.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_03528584(void* p) { return false; }

extern "C" bool fn_035285e8(void* p) { return true; }

typedef int s32;

typedef float f32;

extern "C" void* fn_0354ed84(void*, const void*);

extern "C" f32 data_102d7c8c;

extern "C" s32 data_10555e38;

namespace {
struct ScalarInitTarget {
    char unknown_0[0x144];
    f32 value;
};
} // namespace

extern "C" void fn_03528630(void* object) {
    fn_0354ed84((char*)object + 4, &data_10555e38);
    static_cast<ScalarInitTarget*>(object)->value = data_102d7c8c;
}

extern "C" unsigned data_1048b75c;

extern "C" RuntimeTag data_104912b8;

extern "C" const RuntimeVTable data_102d7aac;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d7aac; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b8;
    if (data_1048b75c == 0) {
        data_1048b75c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03528a58(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_035486b0(void*, unsigned);

extern "C" unsigned char data_102d7b34[];

extern "C" void fn_03528a94(void* self, int flags) {
    unsigned char* vtable = data_102d7b34;
    if (self != 0) {
        *(unsigned char**)((char*)self + 4) = vtable;
        fn_035486b0((char*)self + 4, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" void* fn_03528af4(void* p) { return (char*)p + 8; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c364, data_104912ac, data_102d7adc, Token,
                            data_1048b760, data_104912bc, data_102d7acc, Token, data_1048b75c,
                            data_104912b8, data_102d7aac);

extern "C" bool fn_03528bf4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
