#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025cc8d0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025cd490(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_025cd4d4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_025cd518(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025cd68c(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_025cd698(void* p) { return false; }

extern "C" bool fn_025cd6a0(void* p) { return false; }

extern "C" bool fn_025cd6a8(void* p) { return true; }

extern "C" bool fn_025cd6b0(void* p) { return false; }

extern "C" bool fn_025cd6b8(void* p) { return false; }

extern "C" bool fn_025cd6c0(void* p) { return true; }

extern "C" int fn_025cdb44(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025cdb4c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025cdb6c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025cdb74(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bd7c, data_1048bd80, data_100ee1c8, Token,
                            data_10485ed8, data_10486e88, data_100ee1b8, Token, data_10485ed0,
                            data_10486d38, data_100ee1a8);

extern "C" bool fn_025cdb80(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
