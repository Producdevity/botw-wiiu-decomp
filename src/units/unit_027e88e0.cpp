#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10136e08[];

extern "C" void* fn_027e8180(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10136e08;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027e81e4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027e8238(void*, void*) { return true; }

extern "C" void fn_027e88d8(void*) {}

extern "C" bool fn_027e8c14(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027e8c20(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027e8c2c(void*) { return false; }

extern "C" bool fn_027e8c34(void*) { return false; }

extern "C" bool fn_027e8c3c(void* p) { return true; }

extern "C" bool fn_027e8c44(void* p) { return false; }

extern "C" bool fn_027e8c4c(void* p) { return false; }

extern "C" bool fn_027e8c54(void*) { return true; }

extern "C" void fn_027e8c5c(void*) {}

extern "C" int fn_027e8c6c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_027e8c74(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_027e8c94(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027e8c9c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d008, data_1048d00c, data_10136d34, Token,
                            data_10485ed8, data_10486e88, data_10136d24, Token, data_10485ed0,
                            data_10486d38, data_10136d14);

extern "C" bool fn_027e8ca8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
