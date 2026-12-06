#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0268ba18(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_0268c720(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0268c764(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0268c770(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0268c77c(void* p) { return false; }

extern "C" bool fn_0268c784(void* p) { return false; }

extern "C" bool fn_0268c78c(void* p) { return true; }

extern "C" bool fn_0268c794(void* p) { return true; }

extern "C" bool fn_0268c79c(void* p) { return false; }

extern "C" bool fn_0268c7a4(void* p) { return false; }

extern "C" bool fn_0268c7ac(void* p) { return true; }

extern "C" int fn_0268c954(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0268c95c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0268c97c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0268c984(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c4b8, data_1048c4b4, data_1010a028, Token,
                            data_10485ed8, data_10486e88, data_1010a018, Token, data_10485ed0,
                            data_10486d38, data_1010a008);

extern "C" bool fn_0268c990(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
