#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_0351e4e0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_035486b0, 0, 0>(object, release_flags);
}

extern "C" bool fn_0351e544(void* p) { return false; }

extern "C" bool fn_0351e550(void* p) { return false; }

extern "C" bool fn_0351e55c(void* p) { return false; }

extern "C" int data_10555d98;

extern "C" void fn_0351e594(void* object) {
    *(int*)((char*)object + 376) = 0;
    data_10555d98 = 0;
}

extern "C" void fn_03548860(void*);

extern "C" float data_102d66ec;

namespace {
struct BaseValueResetTarget {
    char unknown_0[0xC];
    char base[0x12C];
    int value_138;
    char unknown_13c[0x40];
    float value_17c;
};
} // namespace

extern "C" void fn_0351eafc(void* object) {
    BaseValueResetTarget* self = static_cast<BaseValueResetTarget*>(object);
    fn_03548860(self->base);
    self->value_138 = 0;
    self->value_17c = data_102d66ec;
}

extern "C" const unsigned char data_102d6660[];

extern "C" void fn_0351f034(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_102d6660;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 12) =
            dispatch_table;
        fn_035486b0(static_cast<unsigned char*>(object) + 12, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10494170, data_104941dc, data_102d6560, Token,
                            data_10486c80, data_104912b4, data_102d6550, Token, data_10486c7c,
                            data_104912b0, data_102d6530);

extern "C" bool fn_0351f094(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_102d6530;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d6530; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_0351f1fc(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
