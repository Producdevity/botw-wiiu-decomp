#include "botw/teardown.h"

extern "C" bool fn_02a432a4(void* p) { return false; }

extern "C" bool fn_02a432ac(void* p) { return false; }

extern "C" bool fn_02a432b4(void* p) { return true; }

extern "C" bool fn_02a432bc(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a432c8(void* storage) {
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

extern "C" unsigned char data_1018a030[];

extern "C" void* fn_02a43308(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_1018a030;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a4336c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned int fn_03077c54(void* context);

extern "C" unsigned int fn_02a433c0(void* context) { return fn_03077c54(context) ^ 1u; }
