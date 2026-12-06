#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025b56f8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025b5d40(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" int fn_025b5e90(void* object) { return (*(unsigned char*)((char*)object + 11)) & 1; }

extern "C" bool fn_025b5e9c(void* p) { return false; }

extern "C" bool fn_025b5ea4(void* p) { return false; }

extern "C" bool fn_025b5eac(void* p) { return true; }

extern "C" bool fn_025b5eb4(void* p) { return true; }

extern "C" bool fn_025b5ebc(void* p) { return false; }

extern "C" bool fn_025b5ec4(void* p) { return false; }

extern "C" bool fn_025b5ecc(void* p) { return true; }

extern "C" int fn_025b6074(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025b607c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025b609c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025b60a4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bd10, data_1048bd14, data_100ebe8c, Token,
                            data_10485ed8, data_10486e88, data_100ebe7c, Token, data_10485ed0,
                            data_10486d38, data_100ebe6c);

extern "C" bool fn_025b60b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
