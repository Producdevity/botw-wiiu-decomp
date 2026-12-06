#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02661fd8(void* p) { return false; }

extern "C" bool fn_02664134(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02664140(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0266414c(void* p) { return false; }

extern "C" bool fn_02664154(void* p) { return false; }

extern "C" bool fn_0266415c(void* p) { return true; }

extern "C" bool fn_02664164(void* p) { return false; }

extern "C" bool fn_0266416c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02664184(const void* object) {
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

extern "C" void* fn_0266418c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026641ac(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026641b4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" char data_101036b8[];

extern "C" char data_10263910[];

extern "C" bool fn_026641c0(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_101036b8;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" char data_10103618[];

extern "C" bool fn_026641fc(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_10103618;
    return fn_037b82e8(receiver, &descriptor);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c298, data_1048c29c, data_10103668, Pointer,
                            data_104892c8, data_1048b1fc, data_10103648, Pointer, data_10485ed8,
                            data_10486e88, data_10103638, Pointer, data_10485ed0, data_10486d38,
                            data_10103628);

extern "C" bool fn_026642b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
