#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0275a378(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" unsigned data_104e2b00;

extern "C" float data_104e2b04;

extern "C" float data_104e2b08;

extern "C" unsigned data_104e2b0c;

extern "C" const float data_10125da8;

extern "C" const float data_10125c68;

extern "C" void fn_0275c85c() {
    data_104e2b00 = 0;
    data_104e2b04 = data_10125da8;
    data_104e2b08 = data_10125c68;
    data_104e2b0c = 0x8004efu;
}

extern "C" bool fn_0275c89c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0275c8a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0275c8b4(void* p) { return false; }

extern "C" bool fn_0275c8bc(void* p) { return false; }

extern "C" bool fn_0275c8c4(void* p) { return true; }

extern "C" bool fn_0275c8cc(void* p) { return false; }

extern "C" bool fn_0275c8d4(void* p) { return true; }

extern "C" int fn_0275c8ec(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0275c8f4(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0275c914(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0275c91c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cbc0, data_1048cbc4, data_10125c48, Token,
                            data_10485ed8, data_10486e88, data_10125c38, Token, data_10485ed0,
                            data_10486d38, data_10125c28);

extern "C" bool fn_0275c928(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
