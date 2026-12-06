#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02586310(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void fn_02586850(float* values, float value) { values[49] = value; }

extern "C" bool fn_02587578(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02587584(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02587590(void* p) { return false; }

extern "C" bool fn_02587598(void* p) { return false; }

extern "C" bool fn_025875a0(void* p) { return true; }

extern "C" bool fn_025875a8(void* p) { return false; }

extern "C" bool fn_025875b0(void* p) { return false; }

extern "C" bool fn_025875b8(void* p) { return true; }

extern "C" int fn_025875d0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025875d8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025875f8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02587600(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bb60, data_1048bb64, data_100e58e0, Token,
                            data_10485ed8, data_10486e88, data_100e58d0, Token, data_10485ed0,
                            data_10486d38, data_100e58c0);

extern "C" bool fn_0258760c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
