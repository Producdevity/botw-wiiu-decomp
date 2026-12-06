#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" int data_100618b8;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02231908(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0224f39c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02231908(storage, a);
    *(const void**)((char*)storage + 12) = &data_100618b8;
    void* member = (char*)storage + 64;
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

extern "C" void fn_022319d8(void* object, unsigned flags);

extern "C" void fn_0224f430(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022319d8, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_02232514(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_100618a0;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0x40];
    unsigned char member_40[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0224f614(void* object) {
    TypeRecord record;

    fn_02232514(object);
    record.base = &data_10263910;
    record.type = &data_100618a0;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_40, &record.type);
}

extern "C" bool fn_0224f890(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0224f89c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0224f8a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0224f8b4(void* p) { return false; }

extern "C" bool fn_0224f8bc(void* p) { return false; }

extern "C" bool fn_0224f8c4(void* p) { return true; }

extern "C" bool fn_0224f8cc(void* p) { return false; }

extern "C" bool fn_0224f8d4(void* p) { return false; }

extern "C" bool fn_0224f8dc(void* p) { return true; }

extern "C" void* fn_0224f8e8(void*, void*) { return 0; }

extern "C" int fn_0224f8f0(const void*) { return 0; }

extern "C" bool fn_0224f8f8(void* p) { return true; }

extern "C" void* fn_0224f900(const void*) { return 0; }

extern "C" bool fn_0224f908(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0224f91c(void*) {}

extern "C" void* fn_0224f920(const void*, unsigned int) { return 0; }

extern "C" bool fn_0224f928(void*, const void*) { return true; }
