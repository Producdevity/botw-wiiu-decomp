#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"

extern "C" bool fn_035103b0(void* p) { return false; }

extern "C" bool fn_035103b8(void* p) { return false; }

extern "C" bool fn_035103c4(void* p) { return true; }

typedef float f32;

extern "C" void fn_03510d48(void*, int, float);

extern "C" void* fn_03510f04(void*, void*);

struct LinearRamp;

extern "C" void fn_03bb5814(LinearRamp*);

namespace {
struct Owner {
    char unknown_0[0xC];
    char anchor[0x134];
    f32 ramp;
    char unknown_144[0x10];
    void* target;
};
} // namespace

extern "C" void fn_03510450(void* owner) {
    void* target;

    fn_03bb5814((LinearRamp*)&((Owner*)owner)->ramp);
    target = ((Owner*)owner)->target;
    if ((target != 0) && (fn_03510f04(target, ((Owner*)owner)->anchor) != 0)) {
        fn_03510d48(((Owner*)owner)->target, 1, ((Owner*)owner)->ramp);
    }
}

namespace {
struct StateMemberInitTarget {
    char unknown_0[0xC];
    char member_c[0x12C];
    int state;
};
} // namespace

extern "C" void fn_03548814(void*);

extern "C" void fn_03510674(void* object) {
    int state = static_cast<StateMemberInitTarget*>(object)->state;
    if (state != 1) {
        fn_03548814(static_cast<StateMemberInitTarget*>(object)->member_c);
        static_cast<StateMemberInitTarget*>(object)->state = 1;
    }
}

extern "C" const unsigned char data_102d4748[];

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_03510924(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_102d4748;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 12) =
            dispatch_table;
        fn_035486b0(static_cast<unsigned char*>(object) + 12, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e448, data_104940f0, data_102d4648, Token,
                            data_10486c80, data_104912b4, data_102d4638, Token, data_10486c7c,
                            data_104912b0, data_102d4618);

extern "C" bool fn_03510984(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_102d4618;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d4618; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03510aec(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
