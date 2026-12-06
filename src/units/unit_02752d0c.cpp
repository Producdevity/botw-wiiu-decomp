#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_025e83d8(void*);

extern "C" void fn_0294f828(void*, void*);

extern "C" void fn_02b3a988(void*, void*);

namespace {
struct OwnerSubobjectContext {
    void* owner;
    char unknown_4[0x1A4];
    char member_1a8[0x134];
    char member_2dc[8];
    int value_2e4;
};
} // namespace

extern "C" void fn_02752968(void* object) {
    fn_025e83d8(object);
    if (static_cast<OwnerSubobjectContext*>(object)->value_2e4 != 0) {
        fn_0294f828(static_cast<OwnerSubobjectContext*>(object)->owner,
                    static_cast<OwnerSubobjectContext*>(object)->member_2dc);
    }
    fn_02b3a988(static_cast<OwnerSubobjectContext*>(object)->member_1a8,
                static_cast<OwnerSubobjectContext*>(object)->owner);
}

extern "C" bool fn_02752dc0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02752dcc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02752dd8(void* p) { return false; }

extern "C" bool fn_02752de0(void* p) { return false; }

extern "C" bool fn_02752de8(void* p) { return true; }

extern "C" bool fn_02752df0(void* p) { return false; }

extern "C" bool fn_02752df8(void* p) { return true; }

extern "C" int fn_02752e10(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02752e18(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02752e38(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02752e40(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" char data_10124168[];

extern "C" char data_10263910[];

extern "C" bool fn_02752ec4(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_10124168;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" char data_10124070[];

extern "C" bool fn_02752f70(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_10124070;
    return fn_037b82e8(receiver, &descriptor);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cb5c, data_1048cb60, data_10124118, Pointer,
                            data_104892c8, data_1048b1fc, data_101240a0, Pointer, data_10485ed8,
                            data_10486e88, data_10124090, Pointer, data_10485ed0, data_10486d38,
                            data_10124080);

extern "C" bool fn_0275302c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
