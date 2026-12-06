#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0252dc30(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0252dc3c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0252dc48(void* p) { return false; }

extern "C" bool fn_0252dc50(void* p) { return false; }

extern "C" bool fn_0252dc58(void* p) { return true; }

extern "C" bool fn_0252dc60(void* p) { return false; }

extern "C" bool fn_0252dc68(void* p) { return false; }

extern "C" bool fn_0252dc70(void* p) { return true; }

extern "C" int fn_0252dc88(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0252dc90(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0252dcb0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0252dcb8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b6e0, data_1048b6e4, data_100d6ea4, Token,
                            data_10485ed8, data_10486e88, data_100d6e94, Token, data_10485ed0,
                            data_10486d38, data_100d6e84);

extern "C" bool fn_0252ddf0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
