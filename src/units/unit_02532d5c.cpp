#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100d7bc8[];

extern "C" void* fn_02532b5c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100d7bc8;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02532bcc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02532c20(void*, void*) { return true; }

extern "C" void fn_02532ce0(void*) {}

extern "C" unsigned data_104cf73c;

extern "C" float data_104cf740;

extern "C" float data_104cf744;

extern "C" unsigned data_104cf748;

extern "C" const float data_100d7bc0;

extern "C" const float data_100d7bc4;

extern "C" void fn_02532d5c() {
    data_104cf73c = 0;
    data_104cf740 = data_100d7bc0;
    data_104cf744 = data_100d7bc4;
    data_104cf748 = 0x8004efu;
}

extern "C" bool fn_02532d9c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02532da8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02532db4(void*) { return false; }

extern "C" bool fn_02532dbc(void*) { return false; }

extern "C" bool fn_02532dc4(void* p) { return true; }

extern "C" bool fn_02532dcc(void* p) { return false; }

extern "C" bool fn_02532dd4(void* p) { return false; }

extern "C" bool fn_02532ddc(void*) { return true; }

extern "C" void fn_02532de4(void*) {}

extern "C" int fn_02532df4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02532dfc(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02532e1c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02532e24(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b71c, data_1048b720, data_100d7b78, Token,
                            data_10485ed8, data_10486e88, data_100d7b68, Token, data_10485ed0,
                            data_10486d38, data_100d7b58);

extern "C" bool fn_02532e30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
