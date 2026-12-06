#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_0296a84c(void* object) {
    *(unsigned char*)((char*)object + 76) = 0;
    return 1;
}

extern "C" bool fn_0296b020(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0296b02c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0296b038(void* p) { return false; }

extern "C" bool fn_0296b040(void* p) { return false; }

extern "C" bool fn_0296b048(void* p) { return true; }

extern "C" bool fn_0296b050(void* p) { return false; }

extern "C" bool fn_0296b058(void* p) { return false; }

extern "C" bool fn_0296b060(void* p) { return true; }

extern "C" int fn_0296b078(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0296b080(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0296b0a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0296b0a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e1f4, data_1048e1f8, data_1016ffdc, Token,
                            data_10485ed8, data_10486e88, data_1016ffcc, Token, data_10485ed0,
                            data_10486d38, data_1016ffbc);

extern "C" bool fn_0296b0b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
