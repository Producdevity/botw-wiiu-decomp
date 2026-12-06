#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

struct Opaque_028a4cfc_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_028a4cfc {
    unsigned char unknown_00[76];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_69[3];
    Opaque_028a4cfc_vtable* vtable;
};

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_028a4cfc(Opaque_028a4cfc* self) {
    unsigned char cleared = 0;
    self->flag = cleared;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
}

extern "C" char data_10153bf4[];

extern "C" char data_10263910[];

extern "C" bool fn_028a5270(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_10153bf4;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" bool fn_028a5300(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028a530c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028a5318(void* p) { return false; }

extern "C" bool fn_028a5320(void* p) { return false; }

extern "C" bool fn_028a5328(void* p) { return true; }

extern "C" bool fn_028a5330(void* p) { return true; }

extern "C" bool fn_028a5340(void* p) { return false; }

extern "C" bool fn_028a5348(void* p) { return true; }

extern "C" int fn_028a5360(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028a5368(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028a5388(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028a5390(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b260, data_1048b25c, data_10153b5c, Token,
                            data_10485ed8, data_10486e88, data_10153b4c, Token, data_10485ed0,
                            data_10486d38, data_10153b3c);

extern "C" bool fn_028a53a0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
