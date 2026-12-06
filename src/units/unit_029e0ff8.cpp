#include "botw/teardown.h"

extern "C" bool fn_029e0e38(void* p) { return false; }

extern "C" bool fn_029e0e40(void* p) { return false; }

extern "C" bool fn_029e0e4c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029df130(void*, const void*);

extern "C" unsigned char data_10183ae0[];

extern "C" void* fn_029e0e58(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029df130(storage, a);
    *(const void**)((char*)storage + 16) = data_10183ae0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_029df1c0(void* object, unsigned flags);

extern "C" void fn_029e0ec4(void* object, unsigned flags) {
    teardown::destroy<fn_029df1c0, 0, 0>(object, flags);
}

extern "C" void fn_029df368(void*);

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" int data_10183ab8;

namespace {
struct SubobjectOwner {
    char unknown_0[0x24];
    char member_24[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_029e0f28(void* object) {
    Pair pair;
    fn_029df368(object);
    pair.second = &data_10263910;
    pair.first = &data_10183ab8;
    fn_030ff774(object, static_cast<SubobjectOwner*>(object)->member_24, &pair);
}
