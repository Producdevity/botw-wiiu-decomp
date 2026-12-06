#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0296b170(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_0296b778(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0296b784(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0296b790(void*) { return false; }

extern "C" bool fn_0296b798(void*) { return false; }

extern "C" bool fn_0296b7a0(void* p) { return true; }

extern "C" bool fn_0296b7a8(void* p) { return false; }

extern "C" bool fn_0296b7b0(void* p) { return false; }

extern "C" bool fn_0296b7b8(void*) { return true; }

extern "C" void fn_0296b7c0(void*) {}

extern "C" int fn_0296b7d0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0296b7d8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0296b7f8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0296b800(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e1fc, data_1048e200, data_10170154, Token,
                            data_10485ed8, data_10486e88, data_10170144, Token, data_10485ed0,
                            data_10486d38, data_10170134);

extern "C" bool fn_0296b80c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
