#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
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

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028a5360(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_028a5368(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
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
