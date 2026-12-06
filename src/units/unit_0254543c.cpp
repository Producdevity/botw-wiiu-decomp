#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02545770(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0254577c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02545788(void* p) { return false; }

extern "C" bool fn_02545790(void* p) { return false; }

extern "C" bool fn_02545798(void* p) { return true; }

extern "C" bool fn_025457a0(void* p) { return false; }

extern "C" bool fn_025457a8(void* p) { return true; }

extern "C" int fn_025457c0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025457c8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025457e8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025457f0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" char data_100db0b0[];

extern "C" char data_10263910[];

extern "C" bool fn_025457fc(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100db0b0;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" char data_100dafe8[];

extern "C" bool fn_025458a8(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100dafe8;
    return fn_037b82e8(receiver, &descriptor);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b838, data_1048b83c, data_100db060, Pointer,
                            data_104892c8, data_1048b1fc, data_100db018, Pointer, data_10485ed8,
                            data_10486e88, data_100db008, Pointer, data_10485ed0, data_10486d38,
                            data_100daff8);

extern "C" bool fn_02545964(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
