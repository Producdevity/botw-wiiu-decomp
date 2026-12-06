#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100e5644[];

extern "C" void* fn_02585b90(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100e5644;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02585bf4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void fn_02585dc4(void*) {}

extern "C" unsigned data_104d24a0;

extern "C" float data_104d24a4;

extern "C" float data_104d24a8;

extern "C" unsigned data_104d24ac;

extern "C" const float data_100e563c;

extern "C" const float data_100e5640;

extern "C" void fn_02585dcc() {
    data_104d24a0 = 0;
    data_104d24a4 = data_100e563c;
    data_104d24a8 = data_100e5640;
    data_104d24ac = 0x8004efu;
}

extern "C" bool fn_02585e0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02585e18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02585e24(void*) { return false; }

extern "C" bool fn_02585e2c(void*) { return false; }

extern "C" bool fn_02585e34(void* p) { return true; }

extern "C" bool fn_02585e3c(void* p) { return false; }

extern "C" bool fn_02585e44(void* p) { return false; }

extern "C" bool fn_02585e4c(void*) { return true; }

extern "C" void fn_02585e54(void*) {}

extern "C" int fn_02585e64(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02585e6c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02585e8c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02585e94(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bb50, data_1048bb54, data_100e5600, Token,
                            data_10485ed8, data_10486e88, data_100e55f0, Token, data_10485ed0,
                            data_10486d38, data_100e55e0);

extern "C" bool fn_02585ea0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
