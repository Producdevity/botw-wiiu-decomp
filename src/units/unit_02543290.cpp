#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02563d28(void*, const void*);

extern "C" unsigned char data_100dab14[];

extern "C" void* fn_02543080(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_02563d28(storage, arg);
    *(const void**)((char*)storage + 12) = data_100dab14;
    return storage;
}

extern "C" void fn_02563d8c(void* object, unsigned flags);

extern "C" void fn_025430e4(void* object, unsigned flags) {
    teardown::destroy<fn_02563d8c, 0, 0>(object, flags);
}

extern "C" unsigned data_104cff5c;

extern "C" float data_104cff60;

extern "C" float data_104cff64;

extern "C" unsigned data_104cff68;

extern "C" const float data_100dab0c;

extern "C" const float data_100dab10;

extern "C" void fn_02543290() {
    data_104cff5c = 0;
    data_104cff60 = data_100dab0c;
    data_104cff64 = data_100dab10;
    data_104cff68 = 0x8004efu;
}

extern "C" bool fn_025432d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025432dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025432e8(void*) { return false; }

extern "C" bool fn_025432f0(void*) { return false; }

extern "C" bool fn_025432f8(void* p) { return true; }

extern "C" bool fn_02543300(void* p) { return false; }

extern "C" bool fn_02543308(void* p) { return false; }

extern "C" bool fn_02543310(void*) { return true; }

extern "C" void fn_02543318(void*) {}

extern "C" int fn_02543328(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02543330(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02543350(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02543358(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02543364(const unsigned char*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b814, data_1048b818, data_100daae8, Pointer,
                            data_1048b80c, data_1048b810, data_100daad8, Pointer, data_1048b804,
                            data_1048b808, data_100daac8, Token, data_10485ed8, data_10486e88,
                            data_100daab8, Token, data_10485ed0, data_10486d38, data_100daaa8);

extern "C" bool fn_02543370(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
