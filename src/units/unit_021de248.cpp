#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" unsigned char data_10049ae8[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0245d664(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021ddea0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(76);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0245d664(storage, a);
    *(const void**)((char*)storage + 12) = data_10049ae8;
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

extern "C" void fn_0245d6d0(void* object, unsigned flags);

extern "C" void fn_021ddf3c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0245d6d0, 0, 0>(object, release_flags);
}

extern "C" void fn_0245d800(void*);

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

extern "C" void fn_021de144(void* object) {
    int state = ((Owner*)object)->state;
    if (state == 2) {
        fn_0245d800(object);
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

extern "C" void fn_0245da40(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10049ad8;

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

extern "C" void fn_021de1f4(void* object) {
    Pair pair;

    fn_0245da40(object);
    pair.second = &data_10263910;
    pair.first = &data_10049ad8;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_40, &pair.first);
}

extern "C" bool fn_021de29c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021de2a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021de2b4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021de2c0(void* p) { return false; }

extern "C" bool fn_021de2c8(void* p) { return false; }

extern "C" bool fn_021de2d0(void* p) { return true; }

extern "C" bool fn_021de2d8(void* p) { return false; }

extern "C" bool fn_021de2e0(void* p) { return false; }

extern "C" bool fn_021de2e8(void* p) { return true; }

extern "C" void* fn_021de2f4(void*, void*) { return 0; }

extern "C" int fn_021de2fc(const void*) { return 0; }

extern "C" bool fn_021de304(void* p) { return true; }

extern "C" void* fn_021de30c(const void*) { return 0; }

extern "C" bool fn_021de314(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021de328(void*) {}

extern "C" void* fn_021de32c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021de334(void*, const void*) { return true; }
