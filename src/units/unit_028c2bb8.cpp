#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_scalar.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0271d534(void* object, unsigned flags);

extern "C" void fn_028c1b74(void* object, unsigned flags) {
    teardown::destroy<fn_0271d534, 0, 0>(object, flags);
}

extern "C" bool fn_028c2e00(void* owner, const unsigned char* input, const void* key) {
    return lookup_copy::store_scalar<4>(owner, input, key);
}

extern "C" bool fn_028c2f60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028c2f6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028c2f78(void* p) { return false; }

extern "C" bool fn_028c2f80(void* p) { return false; }

extern "C" bool fn_028c2f88(void* p) { return true; }

extern "C" bool fn_028c2f90(void* p) { return false; }

extern "C" bool fn_028c2f98(void* p) { return false; }

extern "C" bool fn_028c2fa0(void* p) { return true; }

extern "C" int fn_028c3104(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028c310c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028c312c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028c3134(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048db48, data_1048db4c, data_10157964, Pointer,
                            data_1048c8d4, data_1048c8d8, data_10157954, Pointer, data_10485ed8,
                            data_10486e88, data_10157944, Pointer, data_10485ed0, data_10486d38,
                            data_10157934);

extern "C" bool fn_028c3140(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
