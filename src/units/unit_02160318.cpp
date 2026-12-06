#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02160100(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0215fd0c(void*, const void*);

extern "C" unsigned char data_10031cf8[];

extern "C" void* fn_02160154(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0215fd0c(storage, a);
    *(const void**)((char*)storage + 12) = data_10031cf8;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_021601c0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_0215fda8(void* object);

extern "C" void fn_0216021c(void* object);

extern "C" void fn_02160290(void* object) {
    __schedule_barrier();
    fn_0215fda8(object);
    fn_0216021c(object);
}

typedef int s32;

extern "C" void fn_0215fe78(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10031cdc;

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

extern "C" void fn_021602c4(void* object) {
    Pair pair;

    fn_0215fe78(object);
    pair.second = &data_10263910;
    pair.first = &data_10031cdc;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_20, &pair.first);
}

extern "C" bool fn_0216036c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02160378(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02160384(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02160390(void*) { return false; }

extern "C" bool fn_02160398(void*) { return false; }

extern "C" bool fn_021603a0(void* p) { return true; }

extern "C" bool fn_021603a8(void* p) { return false; }

extern "C" bool fn_021603b0(void* p) { return false; }

extern "C" bool fn_021603b8(void*) { return true; }

extern "C" void fn_021603c0(void*) {}

extern "C" void* fn_021603c4(void*, void*) { return 0; }

extern "C" int fn_021603cc(const void*) { return 0; }

extern "C" bool fn_021603d4(void*, void*, void*) { return true; }

extern "C" void* fn_021603dc(const void*) { return 0; }

extern "C" bool fn_021603e4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021603f8(void*) {}

extern "C" void* fn_021603fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02160404(void*, const void*) { return true; }
