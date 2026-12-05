#include "botw/teardown.h"

extern "C" bool fn_029b5214(void* p) { return false; }

extern "C" bool fn_029b521c(void* p) { return false; }

extern "C" bool fn_029b5228(void* p) { return true; }

typedef void (*Action)(void*);

extern "C" unsigned fn_029b5234(void* p) {
    char* object = (char*)p + 24;
    void* const* vtable = *(void* const* const*)((char*)p + 28);
    ((Action)vtable[7])(object);
    return *(unsigned*)object;
}

extern "C" bool fn_029b5274(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029b4d08(void*, const void*);

extern "C" unsigned char data_1017a598[];

extern "C" void* fn_029b527c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_029b4d08(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017a598;
    return storage;
}

extern "C" void fn_029b4dd0(void* object, unsigned flags);

extern "C" void fn_029b52e0(void* object, unsigned flags) {
    teardown::destroy<fn_029b4dd0, 0, 0>(object, flags);
}

extern "C" unsigned data_104f6a10;

extern "C" float data_104f6a14;

extern "C" float data_104f6a18;

extern "C" unsigned data_104f6a1c;

extern "C" const float data_1017a590;

extern "C" const float data_1017a594;

extern "C" void fn_029b53a4() {
    data_104f6a10 = 0;
    data_104f6a14 = data_1017a590;
    data_104f6a18 = data_1017a594;
    data_104f6a1c = 0x8004efu;
}
