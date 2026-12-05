#include "botw/teardown.h"

extern "C" bool fn_02a78540(void* p) { return false; }

extern "C" bool fn_02a78548(void* p) { return false; }

extern "C" bool fn_02a78550(void* p) { return true; }

extern "C" bool fn_02a78558(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a78564(void* storage) {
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

extern "C" unsigned char data_101957ac[];

extern "C" void* fn_02a785a4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_101957ac;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a78608(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef unsigned int u32;

extern "C" unsigned int fn_02e1a9bc(int);

extern "C" int fn_02e1a9fc(int);

extern "C" u32 fn_02a7865c(void) {
    if (fn_02e1a9fc(0) == 0) {
        return 3U;
    }
    u32 mode = fn_02e1a9bc(0);
    switch (mode) {
    case 0:
        return mode;
    case 13:
        return 1U;
    case 14:
        return 2U;
    }
    return 3U;
}
