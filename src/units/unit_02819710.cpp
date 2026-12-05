#include "botw/flag_byte.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02818db0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02818e04(void* p) { return true; }

extern "C" bool fn_02819938(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0281997c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02819af0(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_02819afc(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_02819b08(void* p) { return false; }

extern "C" bool fn_02819b10(void* p) { return false; }

extern "C" bool fn_02819b18(void* p) { return true; }

extern "C" bool fn_02819b20(void* p) { return false; }

extern "C" bool fn_02819b28(void* p) { return false; }

extern "C" bool fn_02819b30(void* p) { return true; }

extern "C" int fn_02819e24(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02819e2c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02819e4c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02819e54(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d344, data_1048d340, data_1013d9c0, Token,
                            data_10485ed8, data_10486e88, data_1013d9b0, Token, data_10485ed0,
                            data_10486d38, data_1013d9a0);

extern "C" bool fn_02819e60(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
