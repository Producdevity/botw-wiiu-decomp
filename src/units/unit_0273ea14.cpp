#include "botw/lookup_copy.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0273ca60(void* p) { return true; }

extern "C" bool fn_0273ec9c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0273ee10(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0273ee1c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0273ee28(void* p) { return false; }

extern "C" bool fn_0273ee30(void* p) { return false; }

extern "C" bool fn_0273ee38(void* p) { return true; }

extern "C" bool fn_0273ee40(void* p) { return false; }

extern "C" bool fn_0273ee48(void* p) { return false; }

extern "C" bool fn_0273ee50(void* p) { return true; }

extern "C" int fn_0273efb4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0273efbc(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0273efdc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0273efe4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b73c, data_1048b740, data_101215b0, Token,
                            data_10485ed8, data_10486e88, data_101215a0, Token, data_10485ed0,
                            data_10486d38, data_10121590);

extern "C" bool fn_0273eff0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
