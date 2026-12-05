#include "botw/teardown.h"
#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026c29e8(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_026c3064(void*, const void*);

extern "C" unsigned char data_10110f48[];

extern "C" void* fn_026c29f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(84);
        if (!storage)
            return storage;
    }
    fn_026c3064(storage, arg);
    *(const void**)((char*)storage + 12) = data_10110f48;
    return storage;
}

extern "C" void fn_026c3198(void* object, unsigned flags);

extern "C" void fn_026c2a54(void* object, unsigned flags) {
    teardown::destroy<fn_026c3198, 0, 0>(object, flags);
}

extern "C" char data_10110f38[];

extern "C" char data_10263910[];

extern "C" bool fn_026c2d3c(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_10110f38;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" bool fn_026c2ed8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026c2ee4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026c2ef0(void*) { return false; }

extern "C" bool fn_026c2ef8(void*) { return false; }

extern "C" bool fn_026c2f00(void* p) { return true; }

extern "C" bool fn_026c2f08(void* p) { return false; }

extern "C" bool fn_026c2f10(void*) { return true; }

extern "C" void fn_026c2f18(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026c2f28(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_026c2f30(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026c2f50(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026c2f58(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c60c, data_1048c610, data_10110ef0, Pointer,
                            data_1048c5fc, data_1048c600, data_10110ee0, Pointer, data_10485ed8,
                            data_10486e88, data_10110ed0, Pointer, data_10485ed0, data_10486d38,
                            data_10110ec0);

extern "C" bool fn_026c2f64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
