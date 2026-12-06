#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0273f174(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0273f1c8(void* p) { return true; }

extern "C" bool fn_0273f280(char* self, float limit) {
    return limit > **(float**)(self + 40) + **(float**)(self + 48);
}

extern "C" bool fn_0273f77c(char* self, float limit) {
    return limit > **(float**)(self + 40) + **(float**)(self + 44);
}

extern "C" bool fn_0273ffc0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02740134(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02740140(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0274014c(void* p) { return false; }

extern "C" bool fn_02740154(void* p) { return false; }

extern "C" bool fn_0274015c(void* p) { return true; }

extern "C" bool fn_02740164(void* p) { return false; }

extern "C" bool fn_0274016c(void* p) { return false; }

extern "C" bool fn_02740174(void* p) { return true; }

extern "C" int fn_027402d8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_027402e0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02740300(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02740308(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cac8, data_1048cac4, data_10121990, Token,
                            data_10485ed8, data_10486e88, data_10121980, Token, data_10485ed0,
                            data_10486d38, data_10121970);

extern "C" bool fn_02740314(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
