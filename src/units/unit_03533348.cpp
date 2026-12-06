#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_035326cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035327a4(void* p, unsigned char v) { *((unsigned char*)p + 4) = v; }

extern "C" bool fn_035327ac(void* p) { return false; }

extern "C" bool fn_035327b4(void* p) { return false; }

extern "C" bool fn_03532858(void* object) { return (*(int*)((char*)object + 120)) == 0; }

extern "C" int fn_0353286c(void* object) { return (*(unsigned short*)((char*)object + 516)) & 1; }

typedef int s32;

extern "C" void* fn_03510f04(void*, void*);

extern "C" void* fn_0354ed84(void*, const void*);

extern "C" s32 data_10555f40;

namespace {
struct Owner {
    char unknown_0[0xC];
    char anchor[0x170];
    void* target;
};
} // namespace

extern "C" void fn_0353296c(void* object) {
    Owner* owner = (Owner*)object;
    void* target;

    target = fn_0354ed84(owner->anchor, &data_10555f40);
    owner->target = target;
    if (target != 0) {
        fn_03510f04(target, owner->anchor);
    }
}

extern "C" void fn_03548860(void*);

extern "C" float data_102d9810;

namespace {
struct BlockValuesResetTarget {
    char unknown_0[0xC];
    char block_c[1];
    char unknown_d[0x12B];
    int value_138;
    char unknown_13c[0x30];
    int value_16c;
    int value_170;
    float value_174;
    float value_178;
};
} // namespace

extern "C" void fn_035332f8(void* object) {
    fn_03548860(static_cast<BlockValuesResetTarget*>(object)->block_c);
    float value = data_102d9810;
    static_cast<BlockValuesResetTarget*>(object)->value_170 = 0;
    static_cast<BlockValuesResetTarget*>(object)->value_174 = value;
    static_cast<BlockValuesResetTarget*>(object)->value_138 = 0;
    static_cast<BlockValuesResetTarget*>(object)->value_178 = value;
    static_cast<BlockValuesResetTarget*>(object)->value_16c = 0;
}

extern "C" const unsigned char data_102d9788[];

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_03533454(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_102d9788;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 12) =
            dispatch_table;
        fn_035486b0(static_cast<unsigned char*>(object) + 12, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486c90, data_104941e8, data_102d9688, Token,
                            data_10486c80, data_104912b4, data_102d9678, Token, data_10486c7c,
                            data_104912b0, data_102d9658);

extern "C" bool fn_035334b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_102d9658;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d9658; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_0353359c(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
