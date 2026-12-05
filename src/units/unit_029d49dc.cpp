#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029d46d0(void* p) { return false; }

extern "C" bool fn_029d46d8(void* p) { return false; }

extern "C" bool fn_029d46e4(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029d47e0(void*, const void*);

extern "C" unsigned char data_10180968[];

extern "C" void* fn_029d46f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    fn_029d47e0(storage, arg);
    *(const void**)((char*)storage + 16) = data_10180968;
    return storage;
}

extern "C" void fn_029d4850(void* object, unsigned flags);

extern "C" void fn_029d4754(void* object, unsigned flags) {
    teardown::destroy<fn_029d4850, 0, 0>(object, flags);
}

extern "C" bool fn_029d47bc(void* p) { return false; }

extern "C" bool fn_029d47c4(void* p) { return false; }

extern "C" bool fn_029d47d0(void* p) { return true; }

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10180a10[];

extern "C" void* fn_029d47e0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_10180a10;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_029d4850(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d4864(void* p) { return true; }

extern "C" unsigned char data_101809f0[];

extern "C" unsigned char data_101809f8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_029d4968(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101809f0;
        fn_030ff810(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101809f8;
    }
    fn_030ff810(self, (char*)self + 24, &key);
}

extern "C" unsigned data_104f9c14;

extern "C" float data_104f9c18;

extern "C" float data_104f9c1c;

extern "C" unsigned data_104f9c20;

extern "C" const float data_10180a08;

extern "C" const float data_10180a0c;

extern "C" void fn_029d49dc() {
    data_104f9c14 = 0;
    data_104f9c18 = data_10180a08;
    data_104f9c1c = data_10180a0c;
    data_104f9c20 = 0x8004efu;
}
