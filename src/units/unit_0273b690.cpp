#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0273a31c(void* p) { return true; }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0273a410(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0273a464(void* p) { return true; }

extern "C" bool fn_0273b6e4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0273b728(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0273b89c(void* p) { return false; }

extern "C" bool fn_0273b8a4(void* p) { return false; }

extern "C" bool fn_0273b8ac(void* p) { return true; }

extern "C" bool fn_0273b8b4(void* p) { return false; }

extern "C" bool fn_0273b8bc(void* p) { return false; }

extern "C" bool fn_0273b8c4(void* p) { return true; }

extern "C" int fn_0273bbb8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0273bbc0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0273bbe0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0273bbe8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cab8, data_1048cab4, data_10121190, Token,
                            data_10485ed8, data_10486e88, data_10121180, Token, data_10485ed0,
                            data_10486d38, data_10121170);

extern "C" bool fn_0273bbf4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
