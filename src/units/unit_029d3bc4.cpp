#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029d39fc(void* p) { return false; }

extern "C" bool fn_029d3a04(void* p) { return false; }

extern "C" bool fn_029d3a10(void* p) { return true; }

extern "C" int data_10180624;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_029d3a1c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = &data_10180624;
    *(int*)((char*)storage + 20) = 0;
    void* field = (char*)storage + 20;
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

extern "C" void fn_029d3abc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d3ad0(void* p) { return true; }

extern "C" unsigned char data_10180610[];

extern "C" unsigned char data_10180608[];

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_029d3b50(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10180610;
        fn_030ff774(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10180608;
    }
    fn_030ff740(self, (char*)self + 24, &key);
}

extern "C" unsigned data_104f9b68;

extern "C" float data_104f9b6c;

extern "C" float data_104f9b70;

extern "C" unsigned data_104f9b74;

extern "C" const float data_1018061c;

extern "C" const float data_10180620;

extern "C" void fn_029d3bc4() {
    data_104f9b68 = 0;
    data_104f9b6c = data_1018061c;
    data_104f9b70 = data_10180620;
    data_104f9b74 = 0x8004efu;
}
