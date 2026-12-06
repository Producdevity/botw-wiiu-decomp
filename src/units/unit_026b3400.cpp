#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1010f548[];

extern "C" void* fn_026b31cc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1010f548;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026b3230(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026b3284(void*, void*) { return true; }

extern "C" void fn_026b33f8(void*) {}

extern "C" unsigned data_104de144;

extern "C" float data_104de148;

extern "C" float data_104de14c;

extern "C" unsigned data_104de150;

extern "C" const float data_1010f540;

extern "C" const float data_1010f544;

extern "C" void fn_026b3400() {
    data_104de144 = 0;
    data_104de148 = data_1010f540;
    data_104de14c = data_1010f544;
    data_104de150 = 0x8004efu;
}

extern "C" bool fn_026b3440(void*) { return false; }

extern "C" bool fn_026b3448(void*) { return false; }

extern "C" bool fn_026b3450(void* p) { return true; }

extern "C" bool fn_026b3458(void* p) { return false; }

extern "C" bool fn_026b3460(void* p) { return false; }

extern "C" bool fn_026b3468(void*) { return true; }

extern "C" void fn_026b3470(void*) {}

extern "C" int fn_026b3480(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026b3488(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026b34a8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026b34b0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c5b8, data_1048c5bc, data_1010f510, Token,
                            data_10485ed8, data_10486e88, data_1010f500, Token, data_10485ed0,
                            data_10486d38, data_1010f4f0);

extern "C" bool fn_026b34bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
