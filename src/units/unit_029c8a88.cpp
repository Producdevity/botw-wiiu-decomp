#include "botw/teardown.h"

extern "C" float fn_029c893c(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029df130(void*, const void*);

extern "C" unsigned char data_1017e168[];

extern "C" void* fn_029c8948(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029df130(storage, a);
    *(const void**)((char*)storage + 16) = data_1017e168;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_029df1c0(void* object, unsigned flags);

extern "C" void fn_029c89b4(void* object, unsigned flags) {
    teardown::destroy<fn_029df1c0, 0, 0>(object, flags);
}

extern "C" void fn_029df2b0();

extern "C" void fn_029c8a10() { fn_029df2b0(); }

extern "C" void fn_029df368(void*);

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" int data_1017e148;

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

extern "C" void fn_029c8a18(void* object) {
    Pair pair;
    fn_029df368(object);
    pair.second = &data_10263910;
    pair.first = &data_1017e148;
    fn_030ff7a8(object, static_cast<SubobjectOwner*>(object)->member_24, &pair);
}
