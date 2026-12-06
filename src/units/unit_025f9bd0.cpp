#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100f34bc[];

extern "C" void* fn_025f99b8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100f34bc;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025f9a1c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_02b67054(void*, int);

extern "C" void fn_025f9a70(void* object) { fn_02b67054(*(void**)object, 0); }

extern "C" void fn_025f9bcc(void*) {}

extern "C" bool fn_025f9c24(void*) { return false; }

extern "C" bool fn_025f9c2c(void*) { return false; }

extern "C" bool fn_025f9c34(void* p) { return true; }

extern "C" bool fn_025f9c3c(void*, void*) { return true; }

extern "C" bool fn_025f9c48(void* p) { return false; }

extern "C" bool fn_025f9c50(void* p) { return false; }

extern "C" bool fn_025f9c58(void*) { return true; }

extern "C" void fn_025f9c60(void*) {}

extern "C" int fn_025f9c70(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025f9c78(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025f9c98(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025f9ca0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048be7c, data_1048be80, data_100f3484, Token,
                            data_10485ed8, data_10486e88, data_100f3474, Token, data_10485ed0,
                            data_10486d38, data_100f3464);

extern "C" bool fn_025f9cac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
