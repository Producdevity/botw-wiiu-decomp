#include "botw/lookup_copy.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0254bfac(void* p) { return true; }

extern "C" bool fn_0254d674(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0254d7e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0254d7f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0254d800(void* p) { return false; }

extern "C" bool fn_0254d808(void* p) { return false; }

extern "C" bool fn_0254d810(void* p) { return true; }

extern "C" bool fn_0254d818(void* p) { return false; }

extern "C" bool fn_0254d820(void* p) { return false; }

extern "C" bool fn_0254d828(void* p) { return true; }

extern "C" int fn_0254d98c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0254d994(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0254d9b4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0254d9bc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b8a4, data_1048b8a0, data_100dc6dc, Token,
                            data_10485ed8, data_10486e88, data_100dc6cc, Token, data_10485ed0,
                            data_10486d38, data_100dc6bc);

extern "C" bool fn_0254d9c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
