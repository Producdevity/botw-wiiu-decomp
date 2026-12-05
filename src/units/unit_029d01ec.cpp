#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029cfd3c(void* p) { return false; }

extern "C" bool fn_029cfd44(void* p) { return false; }

extern "C" bool fn_029cfd50(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017f864[];

extern "C" void* fn_029cfd5c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017f864;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_029cfdcc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029cfde0(void* p) { return true; }

extern "C" void fn_029cfde8(void* object) {
    *(unsigned char*)(*(char**)((char*)object + 24)) =
        *(unsigned char*)(*(char**)((char*)object + 20));
}

extern "C" unsigned char data_1017f854[];

extern "C" unsigned char data_1017f838[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_030ff8e4(void*, void*, void*);

extern "C" void fn_029cfe04(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017f854;
        fn_030ff810(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017f838;
    }
    fn_030ff8e4(self, (char*)self + 24, &key);
}

extern "C" bool fn_029cfe78(void* p) { return false; }

extern "C" bool fn_029cfe80(void* p) { return false; }

extern "C" bool fn_029cfe8c(void* p) { return true; }

extern "C" void fn_029cff44(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029cff58(void* p) { return true; }

extern "C" unsigned char data_1017f914[];

extern "C" unsigned char data_1017f90c[];

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_029d0178(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017f914;
        fn_030ff810(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017f90c;
    }
    fn_030ff740(self, (char*)self + 24, &key);
}

extern "C" unsigned data_104f9314;

extern "C" float data_104f9318;

extern "C" float data_104f931c;

extern "C" unsigned data_104f9320;

extern "C" const float data_1017f924;

extern "C" const float data_1017f928;

extern "C" void fn_029d01ec() {
    data_104f9314 = 0;
    data_104f9318 = data_1017f924;
    data_104f931c = data_1017f928;
    data_104f9320 = 0x8004efu;
}
