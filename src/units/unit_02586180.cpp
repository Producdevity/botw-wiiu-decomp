#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100e57ac[];

extern "C" void* fn_02585f5c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100e57ac;
    return storage;
}

extern "C" bool fn_02585fc0(void*, void*) { return true; }

extern "C" void fn_02585fc8(void** object);

extern "C" void fn_02585fd8(void** object);

extern "C" int fn_0339a0d0(void* owner);

extern "C" int fn_0339a0e0(void* owner);

extern "C" void fn_02585fe8(void** object) {
    void* owner = *object;
    if (fn_0339a0d0(owner) != 0 || fn_0339a0e0(owner) == 0) {
        fn_02585fc8(object);
        return;
    }
    fn_02585fd8(object);
}

extern "C" void fn_02586178(void*) {}

extern "C" unsigned data_104d24b0;

extern "C" float data_104d24b4;

extern "C" float data_104d24b8;

extern "C" unsigned data_104d24bc;

extern "C" const float data_100e57a4;

extern "C" const float data_100e57a8;

extern "C" void fn_02586180() {
    data_104d24b0 = 0;
    data_104d24b4 = data_100e57a4;
    data_104d24b8 = data_100e57a8;
    data_104d24bc = 0x8004efu;
}

extern "C" bool fn_025861c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025861cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025861d8(void*) { return false; }

extern "C" bool fn_025861e0(void*) { return false; }

extern "C" bool fn_025861e8(void* p) { return true; }

extern "C" bool fn_025861f0(void* p) { return false; }

extern "C" bool fn_025861f8(void* p) { return false; }

extern "C" bool fn_02586200(void*) { return true; }

extern "C" void fn_02586208(void*) {}

extern "C" int fn_02586218(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02586220(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02586240(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02586248(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bb58, data_1048bb5c, data_100e5774, Token,
                            data_10485ed8, data_10486e88, data_100e5764, Token, data_10485ed0,
                            data_10486d38, data_100e5754);

extern "C" bool fn_02586254(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
