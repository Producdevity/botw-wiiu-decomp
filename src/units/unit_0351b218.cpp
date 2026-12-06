#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"

extern "C" const char data_10555cdc;

extern "C" const float data_102d5b0c;

extern "C" void* fn_0354ed84(void* owner, const void* name);

extern "C" void* fn_03510f04(void* object, void* owner);

extern "C" void fn_03bb60c8(void* target, float first, float second);

extern "C" void fn_0351adcc(void* p) {
    char* self = (char*)p;
    void* object = fn_0354ed84(self + 12, &data_10555cdc);
    *(void**)(self + 356) = object;
    if (object && fn_03510f04(object, self + 12)) {
        float second = *(float*)(*(char**)((char*)p + 308) + 460);
        fn_03bb60c8((char*)p + 320, data_102d5b0c, second);
    }
}

extern "C" void fn_03548860(void*);

extern "C" float data_102d5b10;

namespace {
struct BaseValueResetTarget {
    char unknown_0[0xC];
    char base[0x12C];
    int value_138;
    float value_13c;
};
} // namespace

extern "C" void fn_0351b03c(void* object) {
    BaseValueResetTarget* self = static_cast<BaseValueResetTarget*>(object);
    fn_03548860(self->base);
    self->value_138 = 0;
    self->value_13c = data_102d5b10;
}

extern "C" const unsigned char data_102d5a84[];

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_0351b324(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_102d5a84;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 12) =
            dispatch_table;
        fn_035486b0(static_cast<unsigned char*>(object) + 12, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1049414c, data_104942a8, data_102d591c, Token,
                            data_10486c80, data_104912b4, data_102d590c, Token, data_10486c7c,
                            data_104912b0, data_102d58ec);

extern "C" bool fn_0351b384(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_102d58ec;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d58ec; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_0351b6c0(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
