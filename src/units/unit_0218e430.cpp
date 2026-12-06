#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1003a850;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_032676b0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0218e27c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_032676b0(storage, a);
    *(const void**)((char*)storage + 12) = &data_1003a850;
    void* member = (char*)storage + 32;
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

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0218e310(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0218e36c(void* p) { return true; }

typedef int s32;

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_03267a68(void*);

extern "C" s32 data_1003a840;

namespace {
struct MemberPairBinder {
    char unknown_0[0x20];
    char member_20[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0218e380(void* object) {
    Pair pair;

    fn_03267a68(object);
    pair.second = &data_10263910;
    pair.first = &data_1003a840;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_20, &pair.first);
}

extern "C" unsigned data_104a67a4;

extern "C" float data_104a67a8;

extern "C" float data_104a67ac;

extern "C" unsigned data_104a67b0;

extern "C" const float data_1003a848;

extern "C" const float data_1003a84c;

extern "C" void fn_0218e430() {
    data_104a67a4 = 0;
    data_104a67a8 = data_1003a848;
    data_104a67ac = data_1003a84c;
    data_104a67b0 = 0x8004efu;
}

extern "C" bool fn_0218e470(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0218e47c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0218e488(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0218e494(void* p) { return false; }

extern "C" bool fn_0218e49c(void* p) { return false; }

extern "C" bool fn_0218e4a4(void* p) { return true; }

extern "C" bool fn_0218e4ac(void* p) { return false; }

extern "C" bool fn_0218e4b4(void* p) { return false; }

extern "C" bool fn_0218e4bc(void* p) { return true; }

extern "C" void* fn_0218e4c8(void*, void*) { return 0; }

extern "C" int fn_0218e4d0(const void*) { return 0; }

extern "C" bool fn_0218e4d8(void* p) { return true; }

extern "C" void* fn_0218e4e0(const void*) { return 0; }

extern "C" bool fn_0218e4e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0218e4fc(void*) {}

extern "C" void* fn_0218e500(const void*, unsigned int) { return 0; }

extern "C" bool fn_0218e508(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488214, data_10488218, data_1003a830, Pointer,
                            data_10486efc, data_10486f00, data_1003a820, Pointer, data_10485ed4,
                            data_10486d3c, data_1003a810, Pointer, data_10485ed0, data_10486d38,
                            data_1003a800);

extern "C" bool fn_0218e510(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
