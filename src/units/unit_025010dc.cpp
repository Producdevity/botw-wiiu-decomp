#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02501304(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02501310(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0250131c(void* p) { return false; }

extern "C" bool fn_02501324(void* p) { return false; }

extern "C" bool fn_0250132c(void* p) { return true; }

extern "C" bool fn_02501334(void* p) { return false; }

extern "C" bool fn_0250133c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02501354(const void* object) {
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

extern "C" void* fn_0250135c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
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
