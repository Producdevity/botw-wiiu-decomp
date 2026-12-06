#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025e45c8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_025e46f8(void* p) { return true; }

extern "C" void fn_025e55e8(void* p) { *((unsigned char*)p + 76) = 0; }

extern "C" bool fn_025e59a8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_025e5af8(void* p) { return false; }

extern "C" bool fn_025e5b00(void* p) { return false; }

extern "C" bool fn_025e5b08(void* p) { return true; }

extern "C" bool fn_025e5b10(void* p) { return false; }

extern "C" bool fn_025e5b18(void* p) { return false; }

extern "C" bool fn_025e5b20(void* p) { return true; }

extern "C" int fn_025e5cc8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025e5cd0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025e5cf0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025e5cf8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048be14, data_1048be18, data_100f0f50, Token,
                            data_10485ed8, data_10486e88, data_100f0f40, Token, data_10485ed0,
                            data_10486d38, data_100f0f30);

extern "C" bool fn_025e5d04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
