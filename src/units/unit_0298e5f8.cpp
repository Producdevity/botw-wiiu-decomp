#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0298c640(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0298e820(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0298e970(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0298e97c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0298e988(void* p) { return false; }

extern "C" bool fn_0298e990(void* p) { return false; }

extern "C" bool fn_0298e998(void* p) { return true; }

extern "C" bool fn_0298e9a0(void* p) { return false; }

extern "C" bool fn_0298e9a8(void* p) { return false; }

extern "C" bool fn_0298e9b0(void* p) { return true; }

extern "C" int fn_0298eb58(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0298eb60(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0298eb80(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0298eb88(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e330, data_1048e334, data_10174f88, Token,
                            data_10485ed8, data_10486e88, data_10174f78, Token, data_10485ed0,
                            data_10486d38, data_10174f68);

extern "C" bool fn_0298eb94(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
