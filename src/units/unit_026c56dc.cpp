#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025918dc(void*, const void*);

extern "C" unsigned char data_101116e0[];

extern "C" void* fn_026c532c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(188);
        if (!storage)
            return storage;
    }
    fn_025918dc(storage, arg);
    *(const void**)((char*)storage + 12) = data_101116e0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026c5390(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026c5730(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026c573c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026c5748(void*) { return false; }

extern "C" bool fn_026c5750(void*) { return false; }

extern "C" bool fn_026c5758(void* p) { return true; }

extern "C" bool fn_026c5760(void* p) { return false; }

extern "C" bool fn_026c5768(void* p) { return false; }

extern "C" bool fn_026c5770(void*) { return true; }

extern "C" void fn_026c5778(void*) {}

extern "C" int fn_026c5788(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026c5790(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026c57b0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026c57b8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c624, data_1048c628, data_101116c0, Pointer,
                            data_1048b5e0, data_1048b5e4, data_101116a0, Pointer, data_10485ed8,
                            data_10486e88, data_10111690, Pointer, data_10485ed0, data_10486d38,
                            data_10111680);

extern "C" bool fn_026c5830(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
