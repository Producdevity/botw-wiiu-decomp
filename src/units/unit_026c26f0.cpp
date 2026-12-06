#include "botw/teardown.h"
#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_026c3198(void* object, unsigned flags);

extern "C" void fn_026c23fc(void* object, unsigned flags) {
    teardown::destroy<fn_026c3198, 0, 0>(object, flags);
}

extern "C" char data_10110d88[];

extern "C" char data_10263910[];

extern "C" bool fn_026c26b4(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_10110d88;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" bool fn_026c2850(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026c285c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026c2868(void* p) { return false; }

extern "C" bool fn_026c2870(void* p) { return false; }

extern "C" bool fn_026c2878(void* p) { return true; }

extern "C" bool fn_026c2880(void* p) { return false; }

extern "C" bool fn_026c2888(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026c28a0(const void* object) {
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

extern "C" void* fn_026c28a8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026c28c8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026c28d0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026c28dc(void* p) { return false; }

extern "C" unsigned fn_026c28e4(void* p) { return *(unsigned*)((char*)p + 16); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c604, data_1048c608, data_10110d44, Pointer,
                            data_1048c5fc, data_1048c600, data_10110cec, Pointer, data_10485ed8,
                            data_10486e88, data_10110cdc, Pointer, data_10485ed0, data_10486d38,
                            data_10110ccc);

extern "C" bool fn_026c28ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
