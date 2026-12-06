#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_024f15e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024f15ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024f15f8(void* p) { return false; }

extern "C" bool fn_024f1600(void* p) { return false; }

extern "C" bool fn_024f1608(void* p) { return true; }

extern "C" bool fn_024f1610(void* p) { return false; }

extern "C" bool fn_024f1618(void* p) { return true; }

extern "C" int fn_024f1630(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_024f1638(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_024f1658(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024f1660(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" char data_100ce474[];

extern "C" char data_10263910[];

extern "C" bool fn_024f166c(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100ce474;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" char data_100ce3d0[];

extern "C" bool fn_024f1718(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100ce3d0;
    return fn_037b82e8(receiver, &descriptor);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b440, data_1048b444, data_100ce448, Pointer,
                            data_1048b438, data_1048b43c, data_100ce438, Pointer, data_104892c8,
                            data_1048b1fc, data_100ce400, Token, data_10485ed8, data_10486e88,
                            data_100ce3f0, Token, data_10485ed0, data_10486d38, data_100ce3e0);

extern "C" bool fn_024f17e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
