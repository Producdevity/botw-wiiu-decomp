#include "botw/teardown.h"

extern "C" bool fn_029c4534(void* p) { return false; }

extern "C" bool fn_029c453c(void* p) { return false; }

extern "C" bool fn_029c4548(void* p) { return true; }

extern "C" float fn_029c4554(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

extern "C" void fn_029c8610(void* object, unsigned flags);

extern "C" void fn_029c4560(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_029c8610, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029c2ed8(void*, const void*);

extern "C" unsigned char data_1017d61c[];

extern "C" void* fn_029c45b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029c2ed8(storage, a);
    *(const void**)((char*)storage + 16) = data_1017d61c;
    *(unsigned*)((char*)storage + 64) = 0;
    *(unsigned*)((char*)storage + 68) = 0;
    return storage;
}

extern "C" void fn_029c2fc4(void* object, unsigned flags);

extern "C" void fn_029c4624(void* object, unsigned flags) {
    teardown::destroy<fn_029c2fc4, 0, 0>(object, flags);
}

extern "C" void fn_029c36d8(void*);

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" int data_1017d5f4;

namespace {
struct SubobjectOwner {
    char unknown_0[0x40];
    char member_40[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_029c491c(void* object) {
    Pair pair;
    fn_029c36d8(object);
    pair.second = &data_10263910;
    pair.first = &data_1017d5f4;
    fn_030ff7a8(object, static_cast<SubobjectOwner*>(object)->member_40, &pair);
}
