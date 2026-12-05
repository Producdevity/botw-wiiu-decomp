#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029b8270(void* p) { return false; }

extern "C" bool fn_029b8278(void* p) { return false; }

extern "C" bool fn_029b8284(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_029b8290(void* storage) {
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

extern "C" int data_1017b574;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_029b82d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = &data_1017b574;
    void* member = (char*)storage + 20;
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

extern "C" void fn_029b8364(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029b8378(void* p) { return true; }

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" unsigned char data_1017b560[];

extern "C" void fn_029b847c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017b560;
    }
    fn_030ff740(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104f6ec8;

extern "C" float data_104f6ecc;

extern "C" float data_104f6ed0;

extern "C" unsigned data_104f6ed4;

extern "C" const float data_1017b56c;

extern "C" const float data_1017b570;

extern "C" void fn_029b84bc() {
    data_104f6ec8 = 0;
    data_104f6ecc = data_1017b56c;
    data_104f6ed0 = data_1017b570;
    data_104f6ed4 = 0x8004efu;
}
