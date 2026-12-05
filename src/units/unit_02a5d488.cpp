#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_02a5cfe4(void* p) { return false; }

extern "C" bool fn_02a5cfec(void* p) { return false; }

extern "C" bool fn_02a5cff4(void* p) { return true; }

extern "C" bool fn_02a5cffc(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a5d008(void* storage) {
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

extern "C" unsigned char data_1018f42c[];

extern "C" void* fn_02a5d048(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0314b124(storage, a);
    *(const void**)((char*)storage + 12) = data_1018f42c;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a5d0b8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned char data_1018f418[];

extern "C" unsigned char data_1018f410[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0314b24c(void*, void*, void*);

extern "C" void fn_02a5d414(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1018f418;
        fn_0314b24c(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1018f410;
    }
    fn_0314b24c(self, (char*)self + 20, &key);
}
