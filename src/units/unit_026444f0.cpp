#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02644800(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0264480c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02644818(void* p) { return false; }

extern "C" bool fn_02644820(void* p) { return false; }

extern "C" bool fn_02644828(void* p) { return true; }

extern "C" bool fn_02644830(void* p) { return false; }

extern "C" bool fn_02644838(void* p) { return false; }

extern "C" bool fn_02644840(void* p) { return true; }

extern "C" int fn_02644858(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02644860(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02644880(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02644888(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c158, data_1048c15c, data_100fe540, Token,
                            data_10485ed8, data_10486e88, data_100fe530, Token, data_10485ed0,
                            data_10486d38, data_100fe520);

extern "C" bool fn_02644894(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
