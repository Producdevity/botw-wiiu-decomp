#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024eaa3c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_024eaa90(void* p) { return true; }

extern "C" bool fn_024eb784(void* p) { return false; }

extern "C" bool fn_024eb9d4(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_024ebb48(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024ebb54(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024ebb60(void* p) { return false; }

extern "C" bool fn_024ebb68(void* p) { return false; }

extern "C" bool fn_024ebb70(void* p) { return true; }

extern "C" bool fn_024ebb78(void* p) { return false; }

extern "C" bool fn_024ebb80(void* p) { return true; }

extern "C" int fn_024ebce4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_024ebcec(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_024ebd0c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024ebd14(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b40c, data_1048b408, data_100cd718, Token,
                            data_10485ed8, data_10486e88, data_100cd708, Token, data_10485ed0,
                            data_10486d38, data_100cd6f8);

extern "C" bool fn_024ebd20(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
