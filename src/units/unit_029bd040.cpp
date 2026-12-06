#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017c210[];

extern "C" void* fn_029bc0fc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017c210;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_029bc168(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029bc17c(void* p) { return true; }

extern "C" void fn_029bc184(void* object) {
    char* value = *(char**)((char*)object + 20);
    *(char**)(value) = *(char**)(value) + 1;
}

extern "C" void fn_029bc19c(void* object) {
    char* value = *(char**)((char*)object + 20);
    *(char**)(value) = *(char**)(value)-1;
}

extern "C" bool fn_030ff89c(const void*, void*, const void*);

extern "C" unsigned char data_1017c1f4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029bc1b0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017c1f4;
    }
    fn_030ff89c(self, (char*)self + 20, &key);
}

extern "C" bool fn_029bc1f0(void* p) { return false; }

extern "C" bool fn_029bc1f8(void* p) { return false; }

extern "C" bool fn_029bc204(void* p) { return true; }

typedef unsigned char u8;

typedef int s32;

namespace {
struct CountedStateOwner {
    unsigned char unknown_0[0x24];
    u8* enabled;
    unsigned char unknown_28[0x20];
    s32* counter;
    unsigned char unknown_4c[0x10];
    s32 state;
    u8 counted;
};
} // namespace

extern "C" void fn_029bcac0(void* object_ptr) {
    if ((*static_cast<CountedStateOwner*>(object_ptr)->enabled != 0) &&
        (static_cast<CountedStateOwner*>(object_ptr)->state >= 2)) {
        static_cast<CountedStateOwner*>(object_ptr)->state = 5;
    }
    if ((static_cast<CountedStateOwner*>(object_ptr)->counted != 0) &&
        (static_cast<CountedStateOwner*>(object_ptr)->state <= 4)) {
        *static_cast<CountedStateOwner*>(object_ptr)->counter -= 1;
        static_cast<CountedStateOwner*>(object_ptr)->counted = 0;
    }
}

extern "C" bool fn_029bccac(void* p) { return false; }

extern "C" bool fn_029bccb4(void* p) { return false; }

extern "C" bool fn_029bccc0(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_10488980, data_10488984, data_1017c290, Pointer,
                               data_10488988, data_1048898c, data_1017c2a0, Pointer, data_10485ecc,
                               data_10487120, data_1017c280);

extern "C" bool fn_029bcd44(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_029bce00(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_1017c48c[];

extern "C" void* fn_029bce14(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017c48c;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_029bce80(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029bce94(void* p) { return true; }

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" unsigned char data_1017c470[];

extern "C" void fn_029bd000(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017c470;
    }
    fn_030ff810(self, (char*)self + 20, &key);
}
