#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_027fac3c(void*, const void*);

extern "C" unsigned char data_100e4be0[];

extern "C" void* fn_02582354(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(332);
        if (!storage)
            return storage;
    }
    fn_027fac3c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100e4be0;
    return storage;
}

extern "C" void fn_027fb01c(void* object, unsigned flags);

extern "C" void fn_025823b8(void* object, unsigned flags) {
    teardown::destroy<fn_027fb01c, 0, 0>(object, flags);
}

extern "C" bool fn_02582840(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0258284c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02582858(void*) { return false; }

extern "C" bool fn_02582860(void*) { return false; }

extern "C" bool fn_02582868(void* p) { return true; }

extern "C" bool fn_02582870(void* p) { return false; }

extern "C" bool fn_02582878(void*) { return true; }

extern "C" void fn_02582880(void*) {}

extern "C" int fn_02582890(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02582898(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025828b8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025828c0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bb20, data_1048bb24, data_100e4b74, Pointer,
                            data_1048bb18, data_1048bb1c, data_100e4b64, Pointer, data_10485ed8,
                            data_10486e88, data_100e4b54, Pointer, data_10485ed0, data_10486d38,
                            data_100e4b44);

extern "C" bool fn_025828d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
