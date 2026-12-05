#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_payload.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032bf354(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fcf0, data_10492ccc, data_102a7000, Pointer,
                            data_104881d4, data_104881d0, data_102a6ff0, Pointer, data_10485ed4,
                            data_10486d3c, data_102a6fe0, Pointer, data_10485ed0, data_10486d38,
                            data_102a6fd0);

extern "C" bool fn_032c041c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_032c06a8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_032c06fc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}
