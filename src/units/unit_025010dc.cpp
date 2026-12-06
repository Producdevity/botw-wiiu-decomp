#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02501304(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02501310(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0250131c(void* p) { return false; }

extern "C" bool fn_02501324(void* p) { return false; }

extern "C" bool fn_0250132c(void* p) { return true; }

extern "C" bool fn_02501334(void* p) { return false; }

extern "C" bool fn_0250133c(void* p) { return true; }

extern "C" int fn_02501354(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0250135c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0250137c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02501384(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_02501390(void* p) { return (char*)p + 16; }

extern "C" char data_100d11fc[];

extern "C" char data_10263910[];

extern "C" bool fn_02501398(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100d11fc;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" char data_100d112c[];

extern "C" bool fn_02501444(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100d112c;
    return fn_037b82e8(receiver, &descriptor);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b480, data_1048b484, data_100d11ac, Pointer,
                            data_104892c8, data_1048b1fc, data_100d115c, Pointer, data_10485ed8,
                            data_10486e88, data_100d114c, Pointer, data_10485ed0, data_10486d38,
                            data_100d113c);

extern "C" bool fn_02501500(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
