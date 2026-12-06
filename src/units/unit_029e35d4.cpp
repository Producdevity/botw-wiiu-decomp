#include "botw/teardown.h"

extern "C" bool fn_029e3118(void* p) { return false; }

extern "C" bool fn_029e3120(void* p) { return false; }

extern "C" bool fn_029e312c(void* p) { return true; }

extern "C" float fn_029e3138(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

extern "C" void fn_029c8610(void* object, unsigned flags);

extern "C" void fn_029e3144(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_029c8610, 0, 0>(object, release_flags);
}

extern "C" void fn_029d4d34(void*);

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" int data_1018407c;

namespace {
struct SubobjectOwner {
    char unknown_0[0x18];
    char member_18[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_029e3368(void* object) {
    Pair pair;
    fn_029d4d34(object);
    pair.second = &data_10263910;
    pair.first = &data_1018407c;
    fn_030ff774(object, static_cast<SubobjectOwner*>(object)->member_18, &pair);
}

extern "C" bool fn_029e33bc(void* p) { return false; }

extern "C" bool fn_029e33c4(void* p) { return false; }

extern "C" bool fn_029e33d0(void* p) { return true; }

extern "C" void* fn_029e33dc(void* p) { return (char*)p + 28; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029c7390(void*, const void*);

extern "C" unsigned char data_10184164[];

extern "C" void* fn_029e33e4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    fn_029c7390(storage, arg);
    *(const void**)((char*)storage + 16) = data_10184164;
    return storage;
}

extern "C" void fn_029c7400(void* object, unsigned flags);

extern "C" void fn_029e3448(void* object, unsigned flags) {
    teardown::destroy<fn_029c7400, 0, 0>(object, flags);
}
