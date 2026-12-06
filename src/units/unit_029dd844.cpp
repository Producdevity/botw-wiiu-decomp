#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_029dc804(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_029dc818(void* p) { return (char*)p + 44; }

extern "C" void fn_029dcb94(void* object, unsigned flags);

extern "C" void fn_029dc8e8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_029dcb94, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_10182be4[];

extern "C" unsigned char data_10182bf0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029dcc4c(void*);

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_029dc94c(void* self) {
    SafeString key;
    if (true) {
        fn_029dcc4c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10182be4;
        fn_030ff740(self, (char*)self + 80, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10182bf0;
    }
    fn_030ff740(self, (char*)self + 88, &key);
}

extern "C" bool fn_029dc9c8(void* p) { return false; }

extern "C" bool fn_029dc9d0(void* p) { return false; }

extern "C" bool fn_029dcac8(void* p) { return false; }

extern "C" int fn_029dcafc(void* p) { return 3; }

extern "C" int fn_029dcb04(void* p) { return 7; }

extern "C" void fn_029dcf60(void* object, unsigned flags);

extern "C" void fn_029dcb94(void* object, unsigned flags) {
    teardown::destroy<fn_029dcf60, 0, 0>(object, flags);
}

typedef short s16;

typedef int s32;

extern "C" int fn_029dd06c(void*);

namespace {
struct ValueResetTarget {
    char unknown_0[0x48];
    s16 value_48;
};
} // namespace

extern "C" s32 fn_029dcbe8(void* object) {
    if (fn_029dd06c(object) == 0) {
        return 0;
    }
    static_cast<ValueResetTarget*>(object)->value_48 = 0;
    return 1;
}

extern "C" bool fn_029dcd30(void* p) { return false; }

extern "C" bool fn_029dcd38(void* p) { return false; }

extern "C" void* fn_029dce30(void* p) { return (char*)p + 48; }

extern "C" bool fn_029dce38(void* p) { return false; }

extern "C" bool fn_029dce40(void* p) { return true; }

extern "C" bool fn_029dce48(void* p) { return true; }

extern "C" bool fn_029dd5ec(void* p) { return false; }

extern "C" bool fn_029dd5f4(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_10488980, data_10488984, data_10182dc0, Pointer,
                               data_10488988, data_1048898c, data_10182d90, Pointer, data_10485ecc,
                               data_10487120, data_10182d60);

extern "C" bool fn_029dd67c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_029dd738(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_029dd834(void* p) { return (char*)p + 48; }

extern "C" bool fn_029dd83c(void* p) { return false; }

extern "C" unsigned data_104fa6b0;

extern "C" float data_104fa6b4;

extern "C" float data_104fa6b8;

extern "C" unsigned data_104fa6bc;

extern "C" const float data_10182ef0;

extern "C" const float data_10182ef4;

extern "C" void fn_029dd844() {
    data_104fa6b0 = 0;
    data_104fa6b4 = data_10182ef0;
    data_104fa6b8 = data_10182ef4;
    data_104fa6bc = 0x8004efu;
}
