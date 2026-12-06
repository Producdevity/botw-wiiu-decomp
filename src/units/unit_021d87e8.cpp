#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b61568((char*)object + 0x48, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_021d81a8(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_021d8208(void* p) { return true; }

typedef int s32;

extern "C" int fn_0359baa8(void*, void*, void*);

extern "C" void fn_03713120(void*, int, int, int, void*);

extern "C" s32 data_100480f0;

namespace {
struct Inner {
    unsigned char unknown_0[0x394];
    void* target;
};

struct InnerVtableOwner {
    Inner* inner;
    unsigned char unknown_4[8];
    void* const* vtable;
};
} // namespace

extern "C" void fn_021d8210(void* object) {
    void* const* vtable1;
    void* const* vtable2;
    void* target;

    fn_0359baa8(static_cast<InnerVtableOwner*>(object)->inner, &data_100480f0, 0);
    target = static_cast<InnerVtableOwner*>(object)->inner->target;
    if (target != 0) {
        fn_03713120(target, 0x42, 0x11, 0, 0);
    }
    (reinterpret_cast<s32 (*)(void*)>(
        (vtable1 = static_cast<InnerVtableOwner*>(object)->vtable)[71]))(object);
    (reinterpret_cast<s32 (*)(void*)>(
        (vtable2 = static_cast<InnerVtableOwner*>(object)->vtable)[73]))(object);
}

extern "C" unsigned char data_10048110[];

extern "C" unsigned char data_10048120[];

extern "C" unsigned char data_100480fc[];

extern "C" unsigned char data_10048130[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct FlyingCharacterFreeFallBase {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_021d84e4(FlyingCharacterFreeFallBase* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10048110;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10048120;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100480fc;
    }
    if (true) {
        fn_030e9d18(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10048130;
    }
    fn_030e9d18(self, &self->params[3], &key);
}

extern "C" bool fn_021d883c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d8848(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d8854(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d8860(void* p) { return false; }

extern "C" bool fn_021d8868(void* p) { return false; }

extern "C" bool fn_021d8870(void* p) { return true; }

extern "C" bool fn_021d8878(void* p) { return false; }

extern "C" bool fn_021d8880(void* p) { return false; }

extern "C" bool fn_021d8888(void* p) { return true; }

extern "C" void* fn_021d8894(void*, void*) { return 0; }

extern "C" int fn_021d889c(const void*) { return 0; }

extern "C" bool fn_021d88a4(void* p) { return true; }

extern "C" void* fn_021d88ac(const void*) { return 0; }

extern "C" bool fn_021d88b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d88c8(void*) {}

extern "C" void* fn_021d88cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d88d4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488680, data_1048867c, data_100480e0, Token,
                            data_10485ed4, data_10486d3c, data_100480d0, Token, data_10485ed0,
                            data_10486d38, data_100480c0);

extern "C" bool fn_021d88dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
