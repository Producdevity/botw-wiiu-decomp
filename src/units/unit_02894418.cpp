#include "botw/flag_byte.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028937a0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_028937f4(void* p) { return true; }

extern "C" bool fn_0289446c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_028944b0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02894624(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_02894630(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_0289463c(void* p) { return false; }

extern "C" bool fn_02894644(void* p) { return false; }

extern "C" bool fn_0289464c(void* p) { return true; }

extern "C" bool fn_02894654(void* p) { return false; }

extern "C" bool fn_0289465c(void* p) { return false; }

extern "C" bool fn_02894664(void* p) { return true; }

extern "C" int fn_02894958(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02894960(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02894980(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02894988(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d970, data_1048d974, data_101503e8, Token,
                            data_10485ed8, data_10486e88, data_101503d8, Token, data_10485ed0,
                            data_10486d38, data_101503c8);

extern "C" bool fn_02894994(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
