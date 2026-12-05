#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029d2904(void* p) { return false; }

extern "C" bool fn_029d290c(void* p) { return false; }

extern "C" bool fn_029d2918(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_101800b4[];

extern "C" void* fn_029d2924(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_101800b4;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_029d2990(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d29a4(void* p) { return true; }

extern "C" void fn_029d29ac(void* object) {
    char* value = *(char**)((char*)object + 20);
    *(char**)(value) = *(char**)(value) + 1;
}

extern "C" void fn_029d29c4(void* object) {
    char* value = *(char**)((char*)object + 20);
    *(char**)(value) = *(char**)(value)-1;
}

extern "C" bool fn_030ff89c(const void*, void*, const void*);

extern "C" unsigned char data_10180098[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029d29d8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10180098;
    }
    fn_030ff89c(self, (char*)self + 20, &key);
}

extern "C" bool fn_029d2a18(void* p) { return false; }

extern "C" bool fn_029d2a20(void* p) { return false; }

extern "C" bool fn_029d2a2c(void* p) { return true; }

extern "C" unsigned char data_1018014c[];

extern "C" void* fn_029d2a38(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1018014c;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_029d2aa4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d2ab8(void* p) { return true; }

extern "C" void fn_029d2ac0(void* object) {
    char* value = *(char**)((char*)object + 20);
    *(char**)(value) = *(char**)(value) + 1;
}

extern "C" void fn_029d2ad8(void* object) {
    char* value = *(char**)((char*)object + 20);
    *(char**)(value) = *(char**)(value)-1;
}

extern "C" unsigned char data_10180134[];

extern "C" void fn_029d2aec(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10180134;
    }
    fn_030ff89c(self, (char*)self + 20, &key);
}

extern "C" bool fn_029d2b2c(void* p) { return false; }

extern "C" bool fn_029d2b34(void* p) { return false; }

extern "C" bool fn_029d2b40(void* p) { return true; }

extern "C" void fn_029d2be4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d2bf8(void* p) { return true; }

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" unsigned char data_101801dc[];

extern "C" void fn_029d2e50(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101801dc;
    }
    fn_030ff810(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104f99f8;

extern "C" float data_104f99fc;

extern "C" float data_104f9a00;

extern "C" unsigned data_104f9a04;

extern "C" const float data_101801e8;

extern "C" const float data_101801ec;

extern "C" void fn_029d2e90() {
    data_104f99f8 = 0;
    data_104f99fc = data_101801e8;
    data_104f9a00 = data_101801ec;
    data_104f9a04 = 0x8004efu;
}
