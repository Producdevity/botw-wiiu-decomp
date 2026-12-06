#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0299d040(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0299d04c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0299d058(void* p) { return false; }

extern "C" bool fn_0299d060(void* p) { return false; }

extern "C" bool fn_0299d068(void* p) { return true; }

extern "C" bool fn_0299d070(void* p) { return false; }

extern "C" bool fn_0299d078(void* p) { return true; }

extern "C" int fn_0299d090(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0299d098(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0299d0b8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0299d0c0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e380, data_1048e384, data_1017670c, Token,
                            data_10485ed8, data_10486e88, data_101766fc, Token, data_10485ed0,
                            data_10486d38, data_101766ec);

extern "C" bool fn_0299d0cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
