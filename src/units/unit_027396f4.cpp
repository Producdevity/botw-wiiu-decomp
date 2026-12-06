#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02739274(void*, const void*);

extern "C" unsigned char data_10120e60[];

extern "C" void* fn_02739628(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_02739274(storage, arg);
    *(const void**)((char*)storage + 12) = data_10120e60;
    return storage;
}

extern "C" void fn_027392e0(void* object, unsigned flags);

extern "C" void fn_0273968c(void* object, unsigned flags) {
    teardown::destroy<fn_027392e0, 0, 0>(object, flags);
}

extern "C" unsigned data_104e1ce4;

extern "C" float data_104e1ce8;

extern "C" float data_104e1cec;

extern "C" unsigned data_104e1cf0;

extern "C" const float data_10120e58;

extern "C" const float data_10120e5c;

extern "C" void fn_027396f4() {
    data_104e1ce4 = 0;
    data_104e1ce8 = data_10120e58;
    data_104e1cec = data_10120e5c;
    data_104e1cf0 = 0x8004efu;
}

extern "C" bool fn_02739734(void*) { return false; }

extern "C" bool fn_0273973c(void*) { return false; }

extern "C" bool fn_02739744(void* p) { return true; }

extern "C" bool fn_0273974c(void* p) { return false; }

extern "C" bool fn_02739754(void* p) { return false; }

extern "C" bool fn_0273975c(void*) { return true; }

extern "C" void fn_02739764(void*) {}

extern "C" int fn_02739774(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0273977c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0273979c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027397a4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048caa4, data_1048caa8, data_10120e48, Pointer,
                            data_1048ca94, data_1048ca98, data_10120e38, Pointer, data_10485ed8,
                            data_10486e88, data_10120e28, Pointer, data_10485ed0, data_10486d38,
                            data_10120e18);

extern "C" bool fn_027397b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
