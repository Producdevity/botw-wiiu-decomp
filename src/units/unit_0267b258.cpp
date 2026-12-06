#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_026749c0(void*, const void*);

extern "C" unsigned char data_101073b4[];

extern "C" void* fn_0267b18c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_026749c0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101073b4;
    return storage;
}

extern "C" void fn_02674a24(void* object, unsigned flags);

extern "C" void fn_0267b1f0(void* object, unsigned flags) {
    teardown::destroy<fn_02674a24, 0, 0>(object, flags);
}

extern "C" bool fn_0267b480(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0267b48c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0267b498(void*) { return false; }

extern "C" bool fn_0267b4a0(void*) { return false; }

extern "C" bool fn_0267b4a8(void* p) { return true; }

extern "C" bool fn_0267b4b0(void* p) { return false; }

extern "C" bool fn_0267b4b8(void* p) { return false; }

extern "C" bool fn_0267b4c0(void*) { return true; }

extern "C" void fn_0267b4c8(void*) {}

extern "C" int fn_0267b4d8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0267b4e0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0267b500(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0267b508(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c390, data_1048c394, data_10107390, Pointer,
                            data_1048c33c, data_1048c340, data_10107380, Pointer, data_10485ed8,
                            data_10486e88, data_10107370, Pointer, data_10485ed0, data_10486d38,
                            data_10107360);

extern "C" bool fn_0267b514(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
