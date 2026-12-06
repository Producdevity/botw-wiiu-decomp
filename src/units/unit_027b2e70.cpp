#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027b213c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_027b2190(void* p) { return true; }

extern "C" bool fn_027b2ec4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_027b2f08(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_027b3058(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027b3064(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027b3070(void* p) { return false; }

extern "C" bool fn_027b3078(void* p) { return false; }

extern "C" bool fn_027b3080(void* p) { return true; }

extern "C" bool fn_027b3088(void* p) { return false; }

extern "C" bool fn_027b3090(void* p) { return false; }

extern "C" bool fn_027b3098(void* p) { return true; }

extern "C" int fn_027b3580(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_027b3588(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_027b35a8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027b35b0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ce80, data_1048ce84, data_101300b0, Token,
                            data_10485ed8, data_10486e88, data_101300a0, Token, data_10485ed0,
                            data_10486d38, data_10130090);

extern "C" bool fn_027b35bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
