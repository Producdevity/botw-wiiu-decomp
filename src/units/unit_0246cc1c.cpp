#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef unsigned char u8;

typedef int s32;

namespace {
struct FlagsVtableTarget {
    unsigned char unknown_0[0xB];
    u8 flags;
    void* const* vtable;
};
} // namespace

extern "C" u8 fn_0246c5a0(void* object) {
    FlagsVtableTarget* self = static_cast<FlagsVtableTarget*>(object);
    s32 result = 1;
    if (!(self->flags & 1) && (reinterpret_cast<s32 (*)()>(self->vtable[73])() == 0)) {
        result = 0;
    }
    return result;
}

extern "C" void fn_022e176c(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0246c6bc(void* arg0, unsigned arg1) {
    const unsigned flags = arg1;
    __schedule_barrier();
    if (arg0 != 0) {
        fn_022e176c(arg0, 0U);
        if (flags & 1) {
            fn_0308e6d0(arg0);
        }
    }
}

extern "C" unsigned char data_100be090[];

extern "C" unsigned char data_100be0a0[];

extern "C" unsigned char data_100be07c[];

extern "C" unsigned char data_100be0b0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_022e139c(void* arg0);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct Fn0246c84cSelf {
    unsigned char unknown_0[220];
    void* params[4];
};

extern "C" void fn_0246c84c(Fn0246c84cSelf* self) {
    SafeString key;
    SafeString* k = &key;
    fn_022e139c(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_100be090;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100be0a0;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100be07c;
    }
    if (true) {
        fn_030e9d18(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100be0b0;
    }
    fn_030e9d18(self, &self->params[3], k);
}

extern "C" bool fn_0246cc90(void* p) { return false; }

extern "C" bool fn_0246cc98(void* p) { return false; }

extern "C" bool fn_0246cca0(void* p) { return true; }

extern "C" bool fn_0246cca8(void* p) { return false; }

extern "C" bool fn_0246ccb0(void* p) { return false; }

extern "C" bool fn_0246ccb8(void* p) { return true; }

extern "C" void* fn_0246ccc4(void*, void*) { return 0; }

extern "C" int fn_0246cccc(const void*) { return 0; }

extern "C" bool fn_0246ccd4(void* p) { return true; }

extern "C" void* fn_0246ccdc(const void*) { return 0; }

extern "C" bool fn_0246cce4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0246ccf8(void*) {}

extern "C" void* fn_0246ccfc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0246cd04(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048adf0, data_1048adec, data_100be060, Pointer,
                            data_104896a0, data_104896a4, data_100be050, Pointer, data_10489698,
                            data_1048969c, data_100be040, Token, data_10485ed4, data_10486d3c,
                            data_100be030, Token, data_10485ed0, data_10486d38, data_100be020);

extern "C" bool fn_0246cd14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
