#include "botw/teardown.h"
#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_025e7324(void* object, unsigned flags);

extern "C" void fn_0253c560(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_025e7324, 0, 0>(object, release_flags);
}

extern "C" bool fn_0253c67c(void* context);

extern "C" unsigned char fn_0253c7dc(void* context) {
    return static_cast<unsigned char>(fn_0253c67c(context) ^ 1u);
}

extern "C" bool fn_0253cb08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0253cb14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0253cb20(void* p) { return false; }

extern "C" bool fn_0253cb28(void* p) { return false; }

extern "C" bool fn_0253cb30(void* p) { return true; }

extern "C" bool fn_0253cb38(void* p) { return false; }

extern "C" bool fn_0253cb40(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0253cb58(const void* object) {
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

extern "C" void* fn_0253cb60(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0253cb80(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0253cb88(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" char data_100d95b0[];

extern "C" char data_10263910[];

extern "C" bool fn_0253cb94(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100d95b0;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" char data_100d9560[];

extern "C" bool fn_0253cc40(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100d9560;
    return fn_037b82e8(receiver, &descriptor);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b798, data_1048b79c, data_100d95a0, Pointer,
                            data_104892c8, data_1048b1fc, data_100d9590, Pointer, data_10485ed8,
                            data_10486e88, data_100d9580, Pointer, data_10485ed0, data_10486d38,
                            data_100d9570);

extern "C" bool fn_0253ccfc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
