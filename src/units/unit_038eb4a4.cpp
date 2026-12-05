#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_038e9e94(void*) {}

extern "C" void fn_038e9e98(void*) {}

extern "C" void fn_038e9e9c(void*) {}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_038e9ea0(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_038e9f54(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_038e9fa0(void* p) { *((unsigned char*)p + 0) = 1; }

extern "C" unsigned char fn_038e9fbc(void* p) { return *((unsigned char*)p + 0); }

extern "C" void fn_038e9fc4(unsigned char* object) {
    for (;;) {
        unsigned old;
        volatile unsigned* value = reinterpret_cast<volatile unsigned*>(object + 4);
        old = __LWARX(value, 0);
        __DCBST(value, 0);
        if (__STWCX(value, 0, old + 1))
            return;
    }
}

extern "C" void fn_037e6024(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_038ea080(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_037e6024(object, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_038ea924(int);

extern "C" void fn_038ea99c(int value) { fn_038ea924(value); }

extern "C" void fn_038ea9a0(int);

extern "C" void fn_038ea9e8(int value) { fn_038ea9a0(value); }

struct Opaque_034fbaa8;

extern "C" unsigned int fn_034fbaa8(const Opaque_034fbaa8* object);

extern "C" void fn_038eaa98(int value) { fn_034fbaa8((const Opaque_034fbaa8*)(value + 32)); }

extern "C" unsigned fn_038eac4c(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" unsigned char fn_038eac54(void* p) { return *((unsigned char*)p + 0); }

extern "C" void fn_038eac5c(void* p) { *((unsigned char*)p + 0) = 0; }

extern "C" int data_1047cb64;

extern "C" void fn_038ead34(int value) { data_1047cb64 = value; }

extern "C" const char data_10594a74;

extern "C" const float data_10334e60;

extern "C" void* fn_0354ed84(void* owner, const void* name);

extern "C" void* fn_03510f04(void* object, void* owner);

extern "C" void fn_03bb60c8(void* target, float first, float second);

extern "C" void fn_038eb058(void* p) {
    char* self = (char*)p;
    void* object = fn_0354ed84(self + 12, &data_10594a74);
    *(void**)(self + 356) = object;
    if (object && fn_03510f04(object, self + 12)) {
        float second = *(float*)(*(char**)((char*)p + 308) + 460);
        fn_03bb60c8((char*)p + 320, data_10334e60, second);
    }
}

extern "C" void fn_03548860(void*);

extern "C" float data_10334e64;

namespace {
struct Object {
    char padding_0[0xC];
    char base[0x12C];
    int value_138;
    float value_13c;
};
} // namespace

extern "C" void fn_038eb2c8(void* object) {
    Object* self = (Object*)object;
    fn_03548860(self->base);
    self->value_138 = 0;
    self->value_13c = data_10334e64;
}

extern "C" const unsigned char data_10334dd8[];

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_038eb5b0(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_10334dd8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 12) =
            dispatch_table;
        fn_035486b0(static_cast<unsigned char*>(object) + 12, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10494158, data_104968a8, data_10334c70, Token,
                            data_10486c80, data_104912b4, data_10334c60, Token, data_10486c7c,
                            data_104912b0, data_10334c40);

extern "C" bool fn_038eb610(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_10334c40;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_10334c40; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_038eb94c(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
