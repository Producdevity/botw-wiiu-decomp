#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025620a4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02562b80(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02562b8c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02562b98(void* p) { return false; }

extern "C" bool fn_02562ba0(void* p) { return false; }

extern "C" bool fn_02562ba8(void* p) { return true; }

extern "C" bool fn_02562bb0(void* p) { return false; }

extern "C" bool fn_02562bb8(void* p) { return false; }

extern "C" bool fn_02562bc0(void* p) { return true; }

extern "C" int fn_02562bd8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02562be0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02562c00(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02562c08(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b9ec, data_1048b9e8, data_100e0468, Token,
                            data_10485ed8, data_10486e88, data_100e0458, Token, data_10485ed0,
                            data_10486d38, data_100e0448);

extern "C" bool fn_02562c14(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
