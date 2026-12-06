#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" bool fn_02228fa0(void* p) { return false; }

extern "C" int data_1005bbf8;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_022285c4(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02228fa8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022285c4(storage, a);
    *(const void**)((char*)storage + 12) = &data_1005bbf8;
    void* member = (char*)storage + 60;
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

extern "C" void fn_02228630(void* object, unsigned flags);

extern "C" void fn_0222903c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02228630, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_02228684(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_1005bbd8;

namespace {
struct MemberPairBinder {
    char unknown_0[0x3C];
    char member_3c[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_022290a0(void* object) {
    Pair pair;

    fn_02228684(object);
    pair.second = &data_10263910;
    pair.first = &data_1005bbd8;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_3c, &pair.first);
}

extern "C" bool fn_02229480(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0222948c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02229498(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022294a4(void* p) { return false; }

extern "C" bool fn_022294ac(void* p) { return false; }

extern "C" bool fn_022294b4(void* p) { return true; }

extern "C" bool fn_022294bc(void* p) { return false; }

extern "C" bool fn_022294c4(void* p) { return false; }

extern "C" bool fn_022294cc(void* p) { return true; }

extern "C" void* fn_022294d8(void*, void*) { return 0; }

extern "C" int fn_022294e0(const void*) { return 0; }

extern "C" bool fn_022294e8(void* p) { return true; }

extern "C" void* fn_022294f0(const void*) { return 0; }

extern "C" bool fn_022294f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0222950c(void*) {}

extern "C" void* fn_02229510(const void*, unsigned int) { return 0; }

extern "C" bool fn_02229518(void*, const void*) { return true; }

extern "C" unsigned fn_02229520(void* p) { return *(unsigned*)(*(char**)((char*)p + 56) + 0); }
