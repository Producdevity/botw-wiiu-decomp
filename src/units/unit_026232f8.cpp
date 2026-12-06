#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02622004(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02622058(void* p) { return true; }

extern "C" void fn_025a1ce8(void*, void*);

extern "C" void fn_02622060(void* self, void* params) { fn_025a1ce8(self, params); }

extern "C" bool fn_02623520(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0262352c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02623538(void* p) { return false; }

extern "C" bool fn_02623540(void* p) { return false; }

extern "C" bool fn_02623548(void* p) { return true; }

extern "C" bool fn_02623550(void* p) { return false; }

extern "C" bool fn_02623558(void* p) { return false; }

extern "C" bool fn_02623560(void* p) { return true; }

extern "C" int fn_02623578(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02623580(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026235a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026235a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026235b4(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c02c, data_1048c030, data_100f959c, Pointer,
                            data_1048b1d4, data_1048b1d8, data_100f958c, Pointer, data_10485ed8,
                            data_10486e88, data_100f957c, Pointer, data_10485ed0, data_10486d38,
                            data_100f956c);

extern "C" bool fn_026235bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
