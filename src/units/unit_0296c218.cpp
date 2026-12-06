#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0296ca6c(void* object, unsigned flags);

extern "C" void fn_0296b9e8(void* object, unsigned flags) {
    teardown::destroy<fn_0296ca6c, 0, 0>(object, flags);
}

extern "C" void fn_0296d3b0(void* context);

extern "C" void fn_0296d228(void* context);

extern "C" void fn_0296bac0(void* context) {
    __schedule_barrier();
    fn_0296d3b0(context);
    fn_0296d228(context);
}

extern "C" bool fn_0296c364(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0296c370(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0296c37c(void* p) { return false; }

extern "C" bool fn_0296c384(void* p) { return false; }

extern "C" bool fn_0296c38c(void* p) { return true; }

extern "C" bool fn_0296c394(void* p) { return false; }

extern "C" bool fn_0296c39c(void* p) { return false; }

extern "C" bool fn_0296c3a4(void* p) { return true; }

extern "C" int fn_0296c3bc(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0296c3c4(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0296c3e4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0296c3ec(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e21c, data_1048e220, data_10170394, Pointer,
                            data_1048e214, data_1048e218, data_10170384, Pointer, data_10485ed8,
                            data_10486e88, data_10170374, Pointer, data_10485ed0, data_10486d38,
                            data_10170364);

extern "C" bool fn_0296c3f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
