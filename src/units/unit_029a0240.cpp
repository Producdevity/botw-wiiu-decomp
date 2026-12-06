#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0299fd38(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0299fd8c(void*, void*) { return true; }

extern "C" void fn_029a00a0(void*) {}

extern "C" bool fn_029a0468(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_029a05b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029a05c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029a05d0(void*) { return false; }

extern "C" bool fn_029a05d8(void*) { return false; }

extern "C" bool fn_029a05e0(void* p) { return true; }

extern "C" bool fn_029a05e8(void* p) { return false; }

extern "C" bool fn_029a05f0(void* p) { return false; }

extern "C" bool fn_029a05f8(void*) { return true; }

extern "C" void fn_029a0600(void*) {}

extern "C" int fn_029a07a0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_029a07a8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_029a07c8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029a07d0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e39c, data_1048e398, data_10176f44, Token,
                            data_10485ed8, data_10486e88, data_10176f34, Token, data_10485ed0,
                            data_10486d38, data_10176f24);

extern "C" bool fn_029a07dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
