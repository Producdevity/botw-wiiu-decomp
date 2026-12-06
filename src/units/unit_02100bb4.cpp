#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" bool fn_02100910(const unsigned char*) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0210091c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int data_100210f0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0230afec(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02100970(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(144);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0230afec(storage, a);
    *(const void**)((char*)storage + 12) = &data_100210f0;
    void* member = (char*)storage + 136;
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

extern "C" void fn_0230b068(void* object, unsigned flags);

extern "C" void fn_02100a04(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0230b068, 0, 0>(object, release_flags);
}

extern "C" void fn_0230b260(void* context);

extern "C" void fn_02100ad0(void* context);

extern "C" void fn_02100b2c(void* context) {
    __schedule_barrier();
    fn_0230b260(context);
    fn_02100ad0(context);
}

typedef int s32;

extern "C" void fn_0230b268(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_100210e0;

namespace {
struct MemberPairBinder {
    char unknown_0[0x88];
    char member_88[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02100b60(void* object) {
    Pair pair;

    fn_0230b268(object);
    pair.second = &data_10263910;
    pair.first = &data_100210e0;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_88, &pair.first);
}

extern "C" unsigned data_1049f490;

extern "C" float data_1049f494;

extern "C" float data_1049f498;

extern "C" unsigned data_1049f49c;

extern "C" const float data_100210e8;

extern "C" const float data_100210ec;

extern "C" void fn_02100bb4() {
    data_1049f490 = 0;
    data_1049f494 = data_100210e8;
    data_1049f498 = data_100210ec;
    data_1049f49c = 0x8004efu;
}

extern "C" bool fn_02100bf4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02100c00(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02100c0c(void* p) { return false; }

extern "C" bool fn_02100c14(void* p) { return false; }

extern "C" bool fn_02100c1c(void* p) { return true; }

extern "C" bool fn_02100c24(void* p) { return false; }

extern "C" bool fn_02100c2c(void* p) { return false; }

extern "C" bool fn_02100c34(void* p) { return true; }

extern "C" void* fn_02100c40(void*, void*) { return 0; }

extern "C" int fn_02100c48(const void*) { return 0; }

extern "C" bool fn_02100c50(void* p) { return true; }

extern "C" void* fn_02100c58(const void*) { return 0; }

extern "C" bool fn_02100c60(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02100c74(void*) {}

extern "C" void* fn_02100c78(const void*, unsigned int) { return 0; }

extern "C" bool fn_02100c80(void*, const void*) { return true; }

extern "C" bool fn_02100c88(const unsigned char*) { return true; }
