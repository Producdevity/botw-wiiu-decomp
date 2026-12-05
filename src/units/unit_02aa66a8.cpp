#include "botw/teardown.h"

extern "C" bool fn_02aa5c80(void* p) { return false; }

extern "C" bool fn_02aa5c88(void* p) { return false; }

extern "C" bool fn_02aa5c90(void* p) { return true; }

extern "C" bool fn_02aa5c98(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02aa5ca4(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_101a0980[];

extern "C" void* fn_02aa5ce4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_101a0980;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02aa5d48(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02aa5dc8(void* p) { return false; }

extern "C" bool fn_02aa5dd0(void* p) { return false; }

extern "C" bool fn_02aa5dd8(void* p) { return true; }

extern "C" bool fn_02aa5de8(void* p) { return true; }

extern "C" unsigned char data_101a09f8[];

extern "C" void* fn_02aa5df4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_101a09f8;
    return storage;
}

extern "C" void fn_02aa5e58(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02aa5ed8(void* p) { return false; }

extern "C" bool fn_02aa5ee0(void* p) { return false; }

extern "C" bool fn_02aa5ee8(void* p) { return true; }

extern "C" bool fn_02aa5ef8(void* p) { return true; }

extern "C" void fn_02aa60e0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}
