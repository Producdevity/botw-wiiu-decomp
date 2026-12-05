#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029b556c(void* p) { return false; }

extern "C" bool fn_029b5574(void* p) { return false; }

extern "C" bool fn_029b5580(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017a6d4[];

extern "C" void* fn_029b558c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017a6d4;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_029b55fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029b5610(void* p) { return true; }

extern "C" void fn_029b5618(void* p) { *(int*)((char*)p + 24) = 0; }

extern "C" void fn_029b5674(void* p) { *(int*)((char*)p + 24) = 0; }

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" unsigned char data_1017a6c8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029b5680(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017a6c8;
    }
    fn_030ff7a8(self, (char*)self + 20, &key);
}
