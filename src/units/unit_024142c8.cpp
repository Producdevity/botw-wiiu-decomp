#include "botw/virtual_callback_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100adda0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02413cf0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_024138e8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(176);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02413cf0(storage, a);
    *(const void**)((char*)storage + 12) = &data_100adda0;
    void* member = (char*)storage + 168;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

typedef int s32;

extern "C" void fn_0241413c(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_100add98;

namespace {
struct SubobjectOwner {
    char unknown_0[0xA8];
    char member;
};
} // namespace

extern "C" void fn_02413a00(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_0241413c(object);
    registration.second = &data_10263910;
    registration.first = &data_100add98;
    fn_030e9aa8(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_02413a54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02413a60(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02413a6c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02413a78(void* p) { return false; }

extern "C" bool fn_02413a80(void* p) { return false; }

extern "C" bool fn_02413a88(void* p) { return true; }

extern "C" bool fn_02413a90(void* p) { return false; }

extern "C" bool fn_02413a98(void* p) { return false; }

extern "C" bool fn_02413aa0(void* p) { return true; }

extern "C" void* fn_02413aac(void*, void*) { return 0; }

extern "C" int fn_02413ab4(const void*) { return 0; }

extern "C" bool fn_02413abc(void* p) { return true; }

extern "C" void* fn_02413ac4(const void*) { return 0; }

extern "C" bool fn_02413acc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02413ae0(void*) {}

extern "C" void* fn_02413ae4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02413aec(void*, const void*) { return true; }

extern "C" void fn_02413d78(void* object, unsigned flags);

extern "C" void fn_02413c9c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02413d78, 0, 0>(object, release_flags);
}

extern "C" void fn_0241272c(void* object, unsigned flags);

extern "C" void fn_02413d78(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0241272c, 0, 0>(object, release_flags);
}

extern "C" bool fn_0241431c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02414360(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0241436c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02414378(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02414384(void* p) { return false; }

extern "C" bool fn_0241438c(void* p) { return false; }

extern "C" bool fn_02414394(void* p) { return true; }

extern "C" bool fn_0241439c(void* p) { return false; }

extern "C" bool fn_024143a4(void* p) { return false; }

extern "C" bool fn_024143ac(void* p) { return true; }

extern "C" void* fn_024143b8(void*, void*) { return 0; }

extern "C" int fn_024143c0(const void*) { return 0; }

extern "C" bool fn_024143c8(void* p) { return true; }

extern "C" void* fn_024143d0(const void*) { return 0; }

extern "C" bool fn_024143d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024143ec(void*) {}

extern "C" void* fn_024143f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02414588(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048aaec, data_1048aaf0, data_100adee8, Pointer,
                            data_1048aad8, data_1048aad4, data_100aded8, Pointer, data_104875b8,
                            data_104875bc, data_100adec8, Token, data_10485ed4, data_10486d3c,
                            data_100adeb8, Token, data_10485ed0, data_10486d38, data_100adea8);

extern "C" bool fn_02414590(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
