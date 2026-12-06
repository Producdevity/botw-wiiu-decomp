#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0277c1e4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0277c238(void* p) { return true; }

extern "C" unsigned data_104e3fb0;

extern "C" float data_104e3fb4;

extern "C" float data_104e3fb8;

extern "C" unsigned data_104e3fbc;

extern "C" const float data_1012b054;

extern "C" const float data_1012b058;

extern "C" void fn_0277ce94() {
    data_104e3fb0 = 0;
    data_104e3fb4 = data_1012b054;
    data_104e3fb8 = data_1012b058;
    data_104e3fbc = 0x8004efu;
}

extern "C" bool fn_0277ced4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0277d024(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0277d030(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0277d03c(void* p) { return false; }

extern "C" bool fn_0277d044(void* p) { return false; }

extern "C" bool fn_0277d04c(void* p) { return true; }

extern "C" bool fn_0277d054(void* p) { return false; }

extern "C" bool fn_0277d05c(void* p) { return false; }

extern "C" bool fn_0277d064(void* p) { return true; }

extern "C" int fn_0277d20c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0277d214(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0277d234(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0277d23c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cd0c, data_1048cd08, data_1012af24, Token,
                            data_10485ed8, data_10486e88, data_1012af14, Token, data_10485ed0,
                            data_10486d38, data_1012af04);

extern "C" bool fn_0277d248(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
