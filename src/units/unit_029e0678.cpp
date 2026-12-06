#include "botw/teardown.h"

extern "C" bool fn_029e01c8(void* p) { return false; }

extern "C" bool fn_029e01d0(void* p) { return false; }

extern "C" bool fn_029e01dc(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029c8948(void*, const void*);

extern "C" unsigned char data_10183914[];

extern "C" void* fn_029e01e8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029c8948(storage, a);
    *(const void**)((char*)storage + 16) = data_10183914;
    *(unsigned*)((char*)storage + 40) = 0;
    return storage;
}

extern "C" void fn_029c89b4(void* object, unsigned flags);

extern "C" void fn_029e0254(void* object, unsigned flags) {
    teardown::destroy<fn_029c89b4, 0, 0>(object, flags);
}

extern "C" void fn_029c8a18(void*);

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" int data_10183900;

namespace {
struct SubobjectOwner {
    char unknown_0[0x28];
    char member_28[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_029e0618(void* object) {
    Pair pair;
    fn_029c8a18(object);
    pair.second = &data_10263910;
    pair.first = &data_10183900;
    fn_030ff7a8(object, static_cast<SubobjectOwner*>(object)->member_28, &pair);
}
