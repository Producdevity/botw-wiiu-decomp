#include "botw/flag_byte.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024cf868(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024cf8bc(void* p) { return true; }

extern "C" bool fn_024d0c2c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_024d0c70(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_024d0de4(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_024d0df0(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_024d0dfc(void* p) { return false; }

extern "C" bool fn_024d0e04(void* p) { return false; }

extern "C" bool fn_024d0e0c(void* p) { return true; }

extern "C" bool fn_024d0e14(void* p) { return false; }

extern "C" bool fn_024d0e1c(void* p) { return false; }

extern "C" bool fn_024d0e24(void* p) { return true; }

extern "C" int fn_024d1118(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_024d1120(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_024d1140(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024d1148(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b298, data_1048b294, data_100c98d4, Token,
                            data_10485ed8, data_10486e88, data_100c98c4, Token, data_10485ed0,
                            data_10486d38, data_100c98b4);

extern "C" bool fn_024d1154(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
