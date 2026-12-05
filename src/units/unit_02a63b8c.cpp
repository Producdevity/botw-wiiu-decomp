#include "botw/teardown.h"

extern "C" bool fn_02a639fc(void* p) { return false; }

extern "C" bool fn_02a63a04(void* p) { return false; }

extern "C" bool fn_02a63a0c(void* p) { return true; }

extern "C" bool fn_02a63a14(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a63a20(void* storage) {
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

extern "C" unsigned char data_10190a68[];

extern "C" void* fn_02a63a60(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_10190a68;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a63ac4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned int fn_02e1a9bc(int);

extern "C" int fn_02e1a9fc(int);

extern "C" unsigned int fn_02a63b18() {
    unsigned int mode;

    if (fn_02e1a9fc(0) != 0) {
        mode = fn_02e1a9bc(0);
        switch (mode) {
        case 0:
            return mode;
        case 15:
            return 1U;
        default:
            return 2U;
        }
    } else {
        return 2U;
    }
}
