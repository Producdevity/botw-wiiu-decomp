#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" unsigned char data_10049954[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02231908(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021dd884(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(76);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02231908(storage, a);
    *(const void**)((char*)storage + 12) = data_10049954;
    void* member = (char*)storage + 64;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned*)((char*)storage + 72) = 0;
    return storage;
}

extern "C" void fn_022319d8(void* object, unsigned flags);

extern "C" void fn_021dd920(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022319d8, 0, 0>(object, release_flags);
}

extern "C" void fn_02232060(void*);

extern "C" void fn_0339e0c0(void*, void*);

extern "C" void fn_0339e1a4(void*, void*);

extern "C" const unsigned char data_10549dd0[];

namespace {
struct Owner {
    void* target;
    char unknown_4[0x44];
    int state;
};
} // namespace

extern "C" void fn_021ddb28(void* object) {
    int state = ((Owner*)object)->state;
    if (state == 2) {
        fn_02232060(object);
        return;
    }
    if (state == 1) {
        fn_0339e0c0(((Owner*)object)->target, (void*)(data_10549dd0));
        fn_0339e1a4(((Owner*)object)->target, (void*)(data_10549dd0));
        ((Owner*)object)->state += 1;
        return;
    }
    ((Owner*)object)->state = 1;
}

typedef int s32;

extern "C" void fn_02232514(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10049944;

namespace {
struct MemberPairBinder {
    char unknown_0[0x40];
    char member_40[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_021ddbd8(void* object) {
    Pair pair;

    fn_02232514(object);
    pair.second = &data_10263910;
    pair.first = &data_10049944;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_40, &pair.first);
}

extern "C" bool fn_021ddc80(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ddc8c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ddc98(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ddca4(void* p) { return false; }

extern "C" bool fn_021ddcac(void* p) { return false; }

extern "C" bool fn_021ddcb4(void* p) { return true; }

extern "C" bool fn_021ddcbc(void* p) { return false; }

extern "C" bool fn_021ddcc4(void* p) { return false; }

extern "C" bool fn_021ddccc(void* p) { return true; }

extern "C" void* fn_021ddcd8(void*, void*) { return 0; }

extern "C" int fn_021ddce0(const void*) { return 0; }

extern "C" bool fn_021ddce8(void* p) { return true; }

extern "C" void* fn_021ddcf0(const void*) { return 0; }

extern "C" bool fn_021ddcf8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ddd0c(void*) {}

extern "C" void* fn_021ddd10(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ddd18(void*, const void*) { return true; }
