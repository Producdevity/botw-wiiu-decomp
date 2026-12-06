#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02988a14(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02988a20(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02988a2c(void* p) { return false; }

extern "C" bool fn_02988a34(void* p) { return false; }

extern "C" bool fn_02988a3c(void* p) { return true; }

extern "C" bool fn_02988a44(void* p) { return false; }

extern "C" bool fn_02988a4c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02988a64(const void* object) {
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

extern "C" void* fn_02988a6c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02988a8c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02988a94(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" char data_10174844[];

extern "C" char data_10263910[];

extern "C" bool fn_02988b18(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_10174844;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" char data_1017475c[];

extern "C" bool fn_02988bc4(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_1017475c;
    return fn_037b82e8(receiver, &descriptor);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e31c, data_1048e318, data_10174834, Pointer,
                            data_104892c8, data_1048b1fc, data_101747f4, Pointer, data_10485ed8,
                            data_10486e88, data_101747e4, Pointer, data_10485ed0, data_10486d38,
                            data_1017476c);

extern "C" bool fn_02988c80(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
