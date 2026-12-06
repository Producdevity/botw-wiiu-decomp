#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02615804(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02615858(void* p) { return true; }

extern "C" bool fn_02615b98(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02615ba4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02615bb0(void* p) { return false; }

extern "C" bool fn_02615bb8(void* p) { return false; }

extern "C" bool fn_02615bc0(void* p) { return true; }

extern "C" bool fn_02615bc8(void* p) { return false; }

extern "C" bool fn_02615bd0(void* p) { return false; }

extern "C" bool fn_02615bd8(void* p) { return true; }

extern "C" int fn_02615bf0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02615bf8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02615c18(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02615c20(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bf9c, data_1048bfa0, data_100f7314, Token,
                            data_10485ed8, data_10486e88, data_100f7304, Token, data_10485ed0,
                            data_10486d38, data_100f72f4);

extern "C" bool fn_02615c2c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
