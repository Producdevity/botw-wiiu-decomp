#include "botw/runtime_type_chain.h"

extern "C" bool fn_028bae88(const unsigned char*) { return true; }

extern "C" bool fn_028bc8ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028bc8f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028bc904(void* p) { return false; }

extern "C" bool fn_028bc90c(void* p) { return true; }

extern "C" bool fn_028bc914(void* p) { return false; }

extern "C" bool fn_028bc91c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028bc930(const void* object) {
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

extern "C" void* fn_028bc938(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028bc958(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028bc960(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028bc96c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048db18, data_1048db1c, data_101568b8, Pointer,
                            data_1048dae0, data_1048dae4, data_101568a8, Pointer, data_10485ed8,
                            data_10486e88, data_10156898, Pointer, data_10485ed0, data_10486d38,
                            data_10156888);

extern "C" bool fn_028bc974(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
