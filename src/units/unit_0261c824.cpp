#include "botw/flag_byte.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0261b0c8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0261b11c(void* p) { return true; }

extern "C" bool fn_0261c878(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0261c8bc(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0261ca30(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_0261ca3c(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_0261ca48(void* p) { return false; }

extern "C" bool fn_0261ca50(void* p) { return false; }

extern "C" bool fn_0261ca58(void* p) { return true; }

extern "C" bool fn_0261ca60(void* p) { return false; }

extern "C" bool fn_0261ca68(void* p) { return false; }

extern "C" bool fn_0261ca70(void* p) { return true; }

extern "C" int fn_0261cd64(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0261cd6c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0261cd8c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0261cd94(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bfdc, data_1048bfe0, data_100f81c8, Token,
                            data_10485ed8, data_10486e88, data_100f81b8, Token, data_10485ed0,
                            data_10486d38, data_100f81a8);

extern "C" bool fn_0261cda0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
