#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0278934c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0278ae08(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0278ae4c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0278ae90(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0278aed4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0278af18(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0278b08c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0278b098(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0278b0a4(void* p) { return false; }

extern "C" bool fn_0278b0ac(void* p) { return false; }

extern "C" bool fn_0278b0b4(void* p) { return true; }

extern "C" bool fn_0278b0c0(void* p) { return false; }

extern "C" bool fn_0278b0c8(void* p) { return false; }

extern "C" bool fn_0278b0d0(void* p) { return true; }

extern "C" int fn_0278b874(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0278b87c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0278b89c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0278b8a4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cdf4, data_1048cdf0, data_1012cd98, Token,
                            data_10485ed8, data_10486e88, data_1012cd88, Token, data_10485ed0,
                            data_10486d38, data_1012cd78);

extern "C" bool fn_0278b8b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
