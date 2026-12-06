#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_026a4a38(void* object, unsigned flags);

extern "C" void fn_02682ef0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_026a4a38, 0, 0>(object, release_flags);
}

extern "C" bool fn_02684a9c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02684c10(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02684c1c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02684c28(void* p) { return false; }

extern "C" bool fn_02684c30(void* p) { return false; }

extern "C" bool fn_02684c38(void* p) { return true; }

extern "C" bool fn_02684c40(void* p) { return false; }

extern "C" bool fn_02684c48(void* p) { return false; }

extern "C" bool fn_02684c50(void* p) { return true; }

extern "C" int fn_02684db4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02684dbc(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02684ddc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02684de4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048c478, data_1048c474, data_10108bc0, Pointer,
                            data_1048c470, data_1048c46c, data_10108bb0, Pointer, data_1048b6fc,
                            data_1048b700, data_10108ba0, Token, data_10485ed8, data_10486e88,
                            data_10108b90, Token, data_10485ed0, data_10486d38, data_10108b80);

extern "C" bool fn_02684df0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
