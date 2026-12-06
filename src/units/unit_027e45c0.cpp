#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10135e64[];

extern "C" void* fn_027e440c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10135e64;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027e4470(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027e44c4(void*, void*) { return true; }

extern "C" void fn_027e45b8(void*) {}

extern "C" unsigned data_104e5a64;

extern "C" float data_104e5a68;

extern "C" float data_104e5a6c;

extern "C" unsigned data_104e5a70;

extern "C" const float data_10135e5c;

extern "C" const float data_10135e60;

extern "C" void fn_027e45c0() {
    data_104e5a64 = 0;
    data_104e5a68 = data_10135e5c;
    data_104e5a6c = data_10135e60;
    data_104e5a70 = 0x8004efu;
}

extern "C" bool fn_027e4600(void*) { return false; }

extern "C" bool fn_027e4608(void*) { return false; }

extern "C" bool fn_027e4610(void* p) { return true; }

extern "C" bool fn_027e4618(void* p) { return false; }

extern "C" bool fn_027e4620(void* p) { return false; }

extern "C" bool fn_027e4628(void*) { return true; }

extern "C" void fn_027e4630(void*) {}

extern "C" int fn_027e4640(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_027e4648(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_027e4668(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027e4670(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cf9c, data_1048cfa0, data_10135e10, Token,
                            data_10485ed8, data_10486e88, data_10135e00, Token, data_10485ed0,
                            data_10486d38, data_10135df0);

extern "C" bool fn_027e467c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
