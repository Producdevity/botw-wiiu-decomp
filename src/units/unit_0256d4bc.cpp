#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100e2544[];

extern "C" void* fn_0256d404(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100e2544;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0256d468(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0256d704(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0256d710(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0256d71c(void*) { return false; }

extern "C" bool fn_0256d724(void*) { return false; }

extern "C" bool fn_0256d72c(void* p) { return true; }

extern "C" bool fn_0256d734(void*, void*) { return true; }

extern "C" void fn_0256d740(void*) {}

extern "C" bool fn_0256d748(void* p) { return false; }

extern "C" bool fn_0256d750(void* p) { return false; }

extern "C" bool fn_0256d758(void*) { return true; }

extern "C" void fn_0256d760(void*) {}

extern "C" int fn_0256d774(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0256d77c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0256d79c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0256d7a4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048baa0, data_1048baa4, data_100e2520, Token,
                            data_10485ed8, data_10486e88, data_100e2510, Token, data_10485ed0,
                            data_10486d38, data_100e2500);

extern "C" bool fn_0256d7b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
