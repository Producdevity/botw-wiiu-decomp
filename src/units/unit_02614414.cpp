#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0261336c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02613458(void* p) { return true; }

extern "C" bool fn_02614468(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_026144ac(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_026144f0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02614664(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02614670(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0261467c(void* p) { return false; }

extern "C" bool fn_02614684(void* p) { return false; }

extern "C" bool fn_0261468c(void* p) { return true; }

extern "C" bool fn_02614694(void* p) { return false; }

extern "C" bool fn_0261469c(void* p) { return false; }

extern "C" bool fn_026146a4(void* p) { return true; }

extern "C" int fn_02614b28(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02614b30(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02614b50(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02614b58(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bf88, data_1048bf84, data_100f6d44, Token,
                            data_10485ed8, data_10486e88, data_100f6d34, Token, data_10485ed0,
                            data_10486d38, data_100f6d24);

extern "C" bool fn_02614b64(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
