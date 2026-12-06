#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0327a840(void* object, unsigned flags);

extern "C" void fn_0255ce98(void* object, unsigned flags) {
    teardown::destroy<fn_0327a840, 0, 0>(object, flags);
}

extern "C" bool fn_0255e764(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0255e770(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0255e77c(void* p) { return false; }

extern "C" bool fn_0255e784(void* p) { return false; }

extern "C" bool fn_0255e78c(void* p) { return true; }

extern "C" bool fn_0255e794(void* p) { return false; }

extern "C" bool fn_0255e79c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0255e7b4(const void* object) {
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

extern "C" void* fn_0255e7bc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0255e7dc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0255e7e4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0255e7f0(const unsigned char*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b940, data_1048b944, data_100df080, Pointer,
                            data_1048b520, data_1048b524, data_100df070, Pointer, data_10485ed8,
                            data_10486e88, data_100df060, Pointer, data_10485ed0, data_10486d38,
                            data_100df050);

extern "C" bool fn_0255e80c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
