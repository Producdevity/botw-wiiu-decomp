#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029bb540(void* p) { return false; }

extern "C" bool fn_029bb548(void* p) { return false; }

extern "C" bool fn_029bb554(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017c044[];

extern "C" void* fn_029bb560(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017c044;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_029bb5cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029bb5e0(void* p) { return true; }

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" unsigned char data_1017c020[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029bb8dc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017c020;
    }
    fn_030ff810(self, (char*)self + 20, &key);
}
