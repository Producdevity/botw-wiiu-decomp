#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_02a50a4c(void* p) { return false; }

extern "C" bool fn_02a50a54(void* p) { return false; }

extern "C" bool fn_02a50a5c(void* p) { return true; }

extern "C" bool fn_02a50a64(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a50a70(void* storage) {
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

extern "C" int data_1018c87c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0314b124(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02a50ab0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0314b124(storage, a);
    *(const void**)((char*)storage + 12) = &data_1018c87c;
    *(int*)((char*)storage + 16) = 0;
    void* field = (char*)storage + 16;
    void* member = (char*)field + 4;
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

extern "C" void fn_02a50b50(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_1018c868[];

extern "C" unsigned char data_1018c870[];

extern "C" void fn_0314b24c(void*, void*, void*);

extern "C" void fn_0314b1c8(void*, void*, void*);

extern "C" void fn_02a50d38(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1018c868;
        fn_0314b24c(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1018c870;
    }
    fn_0314b1c8(self, (char*)self + 20, &key);
}
