#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100db408[];

extern "C" void* fn_02545c88(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100db408;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02545cec(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02545d40(void*, void*) { return true; }

extern "C" void fn_02545dcc(void*) {}

extern "C" unsigned data_104d0234;

extern "C" float data_104d0238;

extern "C" float data_104d023c;

extern "C" unsigned data_104d0240;

extern "C" const float data_100db400;

extern "C" const float data_100db404;

extern "C" void fn_02545dd4() {
    data_104d0234 = 0;
    data_104d0238 = data_100db400;
    data_104d023c = data_100db404;
    data_104d0240 = 0x8004efu;
}

extern "C" bool fn_02545e14(void*) { return false; }

extern "C" bool fn_02545e1c(void*) { return false; }

extern "C" bool fn_02545e24(void* p) { return true; }

extern "C" bool fn_02545e2c(void* p) { return false; }

extern "C" bool fn_02545e34(void* p) { return false; }

extern "C" bool fn_02545e3c(void*) { return true; }

extern "C" void fn_02545e44(void*) {}

extern "C" int fn_02545e54(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02545e5c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02545e7c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02545e84(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b848, data_1048b84c, data_100db3ac, Token,
                            data_10485ed8, data_10486e88, data_100db39c, Token, data_10485ed0,
                            data_10486d38, data_100db38c);

extern "C" bool fn_02545e90(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
