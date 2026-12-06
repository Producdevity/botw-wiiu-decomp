#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02537f84(void* p) { return true; }

extern "C" bool fn_02538f90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02538f9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02538fa8(void* p) { return false; }

extern "C" bool fn_02538fb0(void* p) { return false; }

extern "C" bool fn_02538fb8(void* p) { return true; }

extern "C" bool fn_02538fc0(void* p) { return false; }

extern "C" bool fn_02538fc8(void* p) { return false; }

extern "C" bool fn_02538fd0(void* p) { return true; }

extern "C" int fn_02538fe8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02538ff0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02539010(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02539018(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b754, data_1048b758, data_100d8878, Token,
                            data_10485ed8, data_10486e88, data_100d8868, Token, data_10485ed0,
                            data_10486d38, data_100d8858);

extern "C" bool fn_02539024(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
