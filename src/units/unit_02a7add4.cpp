#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_02a7a860(void* p) { return false; }

extern "C" bool fn_02a7a868(void* p) { return false; }

extern "C" bool fn_02a7a870(void* p) { return true; }

extern "C" bool fn_02a7a878(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a7a884(void* storage) {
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

extern "C" unsigned char data_10195da8[];

extern "C" void* fn_02a7a8c4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_10195da8;
    return storage;
}

extern "C" unsigned char data_10463ecd;

extern "C" unsigned char fn_02a7a928() { return data_10463ecd; }

extern "C" bool fn_02a7a934(void* p) { return false; }

extern "C" bool fn_02a7a93c(void* p) { return false; }

extern "C" bool fn_02a7a944(void* p) { return true; }

extern "C" bool fn_02a7a954(void* p) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a7a960(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_02a7aa78(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_10196024[];

extern "C" unsigned char data_10196030[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0314b1c8(void*, void*, void*);

extern "C" void fn_02a7ad60(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10196024;
        fn_0314b1c8(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10196030;
    }
    fn_0314b1c8(self, (char*)self + 24, &key);
}
