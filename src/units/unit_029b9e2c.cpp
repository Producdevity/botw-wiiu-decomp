#include "botw/teardown.h"

extern "C" bool fn_029b9bec(void* p) { return false; }

extern "C" bool fn_029b9bf4(void* p) { return false; }

extern "C" bool fn_029b9c00(void* p) { return true; }

extern "C" bool fn_029b9c0c(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029b995c(void*, const void*);

extern "C" unsigned char data_1017bb54[];

extern "C" void* fn_029b9c14(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029b995c(storage, a);
    *(const void**)((char*)storage + 16) = data_1017bb54;
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" void fn_029b99c0(void* object, unsigned flags);

extern "C" void fn_029b9c80(void* object, unsigned flags) {
    teardown::destroy<fn_029b99c0, 0, 0>(object, flags);
}

extern "C" void fn_029b9a24(void*);

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" int data_1017bb2c;

namespace {
struct SubobjectOwner {
    char unknown_0[0x1c];
    char member_1c[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_029b9ce4(void* object) {
    Pair pair;
    fn_029b9a24(object);
    pair.second = &data_10263910;
    pair.first = &data_1017bb2c;
    fn_030ff7a8(object, static_cast<SubobjectOwner*>(object)->member_1c, &pair);
}
