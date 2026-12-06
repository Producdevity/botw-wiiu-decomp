#include "botw/runtime_tag_query.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_03529384(void* p) { return false; }

typedef unsigned char u8;

typedef int s32;

extern "C" void* fn_0354ed84(void*, const void*);

extern "C" s32 data_10555e7c;

extern "C" s32 data_10555e84;

namespace {
struct MemberResultTarget {
    char unknown_0[4];
    char member[0x13C];
    u8 alternate;
    char unknown_141[3];
    void* result;
};
} // namespace

extern "C" void fn_03529428(void* object) {
    MemberResultTarget* self = static_cast<MemberResultTarget*>(object);

    void* member = self->member;
    if (self->alternate != 0) {
        self->result = fn_0354ed84(member, &data_10555e84);
        return;
    }
    self->result = fn_0354ed84(member, &data_10555e7c);
}

extern "C" unsigned data_1048b75c;

extern "C" RuntimeTag data_104912b8;

extern "C" const RuntimeVTable data_102d8078;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d8078; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b8;
    if (data_1048b75c == 0) {
        data_1048b75c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03529790(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_035486b0(void*, unsigned);

extern "C" unsigned char data_102d8100[];

extern "C" void fn_035297cc(void* self, int flags) {
    unsigned char* vtable = data_102d8100;
    if (self != 0) {
        *(unsigned char**)((char*)self + 4) = vtable;
        fn_035486b0((char*)self + 4, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" void* fn_0352982c(void* p) { return (char*)p + 8; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10493ffc, data_10494240, data_102d80a8, Token,
                            data_1048b760, data_104912bc, data_102d8098, Token, data_1048b75c,
                            data_104912b8, data_102d8078);

extern "C" bool fn_0352992c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
