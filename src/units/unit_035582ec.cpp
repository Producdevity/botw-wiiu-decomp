#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedWord {
    unsigned value;
};
} // namespace

extern "C" void* fn_03557ce4(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWord));
        if (!storage)
            return storage;
    }
    static_cast<ZeroedWord*>(storage)->value = 0;
    return storage;
}

extern "C" bool fn_03557d20(void* p) { return true; }

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_03557d28(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_035486b0, 0, 0>(object, release_flags);
}

extern "C" bool fn_03557d8c(void* p) { return false; }

extern "C" bool fn_03557d98(void* p) { return false; }

extern "C" bool fn_03557da4(void* p) { return false; }

extern "C" void fn_03548814(void*);

extern "C" void fn_03557dbc(void*, void*);

namespace {
struct StateMemberCallTarget {
    char unknown_0[0xC];
    char member_c[0x12C];
    int state_138;
    char unknown_13c[4];
    char member_140[1];
};
} // namespace

extern "C" void fn_03557ed0(void* object) {
    StateMemberCallTarget* view = static_cast<StateMemberCallTarget*>(object);
    if (view->state_138 == 1) {
        fn_03548814(view->member_c);
        fn_03557dbc(object, view->member_140);
    }
}

extern "C" const float data_102e1b64;

extern "C" void fn_03558278(void* p) {
    *(unsigned*)((char*)p + 312) = 3;
    *(float*)((char*)p + 316) = data_102e1b64;
}

extern "C" bool fn_03558290(void* object) { return (*(int*)((char*)object + 312)) != 0; }

extern "C" const unsigned char data_102e1adc[];

extern "C" void fn_035583a4(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_102e1adc;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 12) =
            dispatch_table;
        fn_035486b0(static_cast<unsigned char*>(object) + 12, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104941b4, data_10494220, data_102e19c8, Token,
                            data_10486c80, data_104912b4, data_102e19b8, Token, data_10486c7c,
                            data_104912b0, data_102e1998);

extern "C" bool fn_03558404(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_102e1998;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102e1998; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_0355856c(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
