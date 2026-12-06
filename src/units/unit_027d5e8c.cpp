#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_027d16a0(void* p) { return true; }

extern "C" void fn_027c4bd0(void* object, unsigned flags);

extern "C" void fn_027d1844(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_027c4bd0, 0, 0>(object, release_flags);
}

extern "C" bool fn_027d5f3c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_027d5f80(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_027d60f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027d6100(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027d610c(void* p) { return false; }

extern "C" bool fn_027d6114(void* p) { return false; }

extern "C" bool fn_027d611c(void* p) { return true; }

extern "C" bool fn_027d6124(void* p) { return false; }

extern "C" bool fn_027d612c(void* p) { return false; }

extern "C" bool fn_027d6134(void* p) { return true; }

extern "C" int fn_027d6428(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_027d6430(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_027d6450(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027d6458(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cf04, data_1048cf00, data_10133358, Pointer,
                            data_1048ceb4, data_1048ceb0, data_10133318, Pointer, data_10485ed8,
                            data_10486e88, data_10133308, Pointer, data_10485ed0, data_10486d38,
                            data_101332f8);

extern "C" bool fn_027d6464(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
