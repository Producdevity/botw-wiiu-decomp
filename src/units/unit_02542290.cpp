#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025419a0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025419f4(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025422f0(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_0254231c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02542328(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02542334(void* p) { return false; }

extern "C" bool fn_0254233c(void* p) { return false; }

extern "C" bool fn_02542344(void* p) { return true; }

extern "C" bool fn_0254234c(void* p) { return false; }

extern "C" bool fn_02542354(void* p) { return false; }

extern "C" bool fn_0254235c(void* p) { return true; }

extern "C" int fn_02542374(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0254237c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0254239c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025423a4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b7f4, data_1048b7f8, data_100da748, Token,
                            data_10485ed8, data_10486e88, data_100da738, Token, data_10485ed0,
                            data_10486d38, data_100da728);

extern "C" bool fn_025423b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
