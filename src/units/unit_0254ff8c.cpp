#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0254f9a8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_0254f9fc(void* p) { return true; }

extern "C" bool fn_025501b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025501c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025501d0(void* p) { return false; }

extern "C" bool fn_025501d8(void* p) { return false; }

extern "C" bool fn_025501e0(void* p) { return true; }

extern "C" bool fn_025501e8(void* p) { return false; }

extern "C" bool fn_025501f0(void* p) { return false; }

extern "C" bool fn_025501f8(void* p) { return true; }

extern "C" int fn_02550210(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02550218(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02550238(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02550240(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b8c8, data_1048b8cc, data_100dd024, Token,
                            data_10485ed8, data_10486e88, data_100dd014, Token, data_10485ed0,
                            data_10486d38, data_100dd004);

extern "C" bool fn_0255024c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
