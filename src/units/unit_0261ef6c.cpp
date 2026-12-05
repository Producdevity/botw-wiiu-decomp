#include "botw/flag_byte.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0261e134(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0261e188(void* p) { return true; }

extern "C" bool fn_0261f194(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0261f1d8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0261f34c(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_0261f358(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_0261f364(void* p) { return false; }

extern "C" bool fn_0261f36c(void* p) { return false; }

extern "C" bool fn_0261f374(void* p) { return true; }

extern "C" bool fn_0261f37c(void* p) { return false; }

extern "C" bool fn_0261f384(void* p) { return false; }

extern "C" bool fn_0261f38c(void* p) { return true; }

extern "C" int fn_0261f680(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0261f688(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0261f6a8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0261f6b0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c000, data_1048bffc, data_100f8a04, Token,
                            data_10485ed8, data_10486e88, data_100f89f4, Token, data_10485ed0,
                            data_10486d38, data_100f89e4);

extern "C" bool fn_0261f6bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
