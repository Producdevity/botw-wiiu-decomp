#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_02a4cffc(void* p) { return false; }

extern "C" bool fn_02a4d004(void* p) { return false; }

extern "C" bool fn_02a4d00c(void* p) { return true; }

extern "C" bool fn_02a4d014(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a4d020(void* storage) {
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

extern "C" int data_1018ba6c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0314b124(void*, const void*);

extern "C" void* fn_02a4d060(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0314b124(storage, a);
    *(const void**)((char*)storage + 12) = &data_1018ba6c;
    void* member = (char*)storage + 16;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a4d0f4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int fn_033949bc(void*, int);

namespace {
struct Object {
    char unknown_0[16];
    char member[1];
};
} // namespace

extern "C" int fn_02a4d148(void* object) {
    if (fn_033949bc(((Object*)object)->member, 0xF9C66DEC) != 0 ||
        fn_033949bc(((Object*)object)->member, 0xF321A28C) != 0) {
        return 1;
    }
    return 0;
}

extern "C" void fn_0314b1c8(void*, void*, void*);

extern "C" unsigned char data_1018ba54[];

extern "C" void fn_02a4d200(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1018ba54;
    }
    fn_0314b1c8(self, (char*)self + 16, &key);
}
