#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" unsigned char data_10184608[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_029e40bc(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_029e49e4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029e40bc(storage, a);
    *(const void**)((char*)storage + 16) = data_10184608;
    void* member = (char*)storage + 60;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned*)((char*)storage + 68) = 0;
    return storage;
}

extern "C" void fn_029e4120(void* object, unsigned flags);

extern "C" void fn_029e4a80(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_029e4120, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_101845e8[];

extern "C" unsigned char data_101845e0[];

extern "C" void fn_029e4518(void*);

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_030ff7dc(void*, void*, void*);

extern "C" void fn_029e4ae4(void* self) {
    SafeString key;
    if (true) {
        fn_029e4518(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101845e8;
        fn_030ff740(self, (char*)self + 60, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101845e0;
    }
    fn_030ff7dc(self, (char*)self + 68, &key);
}
