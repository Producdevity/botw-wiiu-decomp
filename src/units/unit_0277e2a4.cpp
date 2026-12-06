#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0277d65c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0277d6b0(void* p) { return true; }

extern "C" bool fn_0277e2f8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0277e448(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0277e454(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0277e460(void* p) { return false; }

extern "C" bool fn_0277e468(void* p) { return false; }

extern "C" bool fn_0277e470(void* p) { return true; }

extern "C" bool fn_0277e478(void* p) { return false; }

extern "C" bool fn_0277e480(void* p) { return false; }

extern "C" bool fn_0277e488(void* p) { return true; }

extern "C" int fn_0277e630(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0277e638(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0277e658(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0277e660(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cd8c, data_1048cd88, data_1012b2f0, Token,
                            data_10485ed8, data_10486e88, data_1012b2e0, Token, data_10485ed0,
                            data_10486d38, data_1012b2d0);

extern "C" bool fn_0277e66c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
