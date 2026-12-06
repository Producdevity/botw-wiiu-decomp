#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0296f450(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0296f45c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0296f468(void* p) { return false; }

extern "C" bool fn_0296f470(void* p) { return false; }

extern "C" bool fn_0296f478(void* p) { return true; }

extern "C" bool fn_0296f480(void* p) { return false; }

extern "C" bool fn_0296f488(void* p) { return true; }

extern "C" int fn_0296f4a0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0296f4a8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0296f4c8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0296f4d0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c2bc, data_1048c2c0, data_1017094c, Token,
                            data_10485ed8, data_10486e88, data_1017093c, Token, data_10485ed0,
                            data_10486d38, data_10170904);

extern "C" bool fn_0296f4e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
